#include "Desktop.h"
#include "Logic.h"
#include "TextLayout.h"
#include <sstream>

static void RequireTest(bool Valid, const char* Check)
{
	if (!Valid)
	{
		throw std::runtime_error(Check);
	}
}

static void Tap(HWND Window, int Key)
{
	SendMessageW(Window, WM_KEYDOWN, Key, 0);
	SendMessageW(Window, WM_KEYUP, Key, 0);
}

void Desktop::TestTrainer()
{
	RequireTest(!TrainerOpen && !Paused && Active->Combat() == CombatSettings{}, "trainer defaults");
	Tap(Window, '2');
	RequireTest(TrainerOpen && Paused && Pulses.empty(), "trainer pause");
	Tap(Window, 'J');
	Tap(Window, 'S');
	Tap(Window, VK_RIGHT);
	Tap(Window, 'S');
	Tap(Window, 'D');
	Tap(Window, 'S');
	Tap(Window, 'A');
	const CombatSettings Edited{true, true, 100 + CombatRules::TrainerStep, 100 - CombatRules::TrainerStep};
	RequireTest(Active->Combat() == Edited, "trainer independent fields");
	CaptureWindow();

	for (int Index = 0; Index < 64; ++Index)
	{
		Tap(Window, VK_RIGHT);
	}

	RequireTest(Active->Combat().Attack == CombatRules::TrainerMaximum, "trainer speed limit");

	for (int Index = 0; Index < 64; ++Index)
	{
		Tap(Window, VK_LEFT);
	}

	RequireTest(Active->Combat().Attack == CombatRules::TrainerMinimum, "trainer lower limit");
	Tap(Window, 'J');
	RequireTest(Active->Combat().Attack == 100 && Active->Combat().Movement == Edited.Movement, "reset one field");
	Tap(Window, VK_ESCAPE);
	RequireTest(!Paused && !TrainerOpen && Pressed.empty() && Pulses.empty(), "trainer close leaked keys");
	Tap(Window, VK_OEM_4);
	Tap(Window, '2');
	const RECT Box = TrainerBounds();
	const int Step = (Box.bottom - Box.top - 106) / 5;
	SendMessageW(Window, WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(Box.left + 50, Box.top + 75 + Step * 4));
	SendMessageW(Window, WM_LBUTTONUP, 0, 0);
	Tap(Window, '2');
	RequireTest(!TrainerOpen && Paused && Active->Combat() == CombatSettings{}, "trainer reset and pause restore");
	Tap(Window, 'J');
	RequireTest(!Paused && Pulses.empty(), "resume via J");
	Log(L"PASS trainer keyboard, mouse, reset and previous pause");
}

void Engine::ExerciseCombat()
{
	const GameValue Session = Field(Canvas, FieldId::GameCanvasSession);
	const GameValue Hero = Field(Session, FieldId::GameSessionHero);
	RequireTest(Hero && FinishedIntro() && !Failures, "playable room");
	const GameValue ScreenId = Field(Session, FieldId::GameSessionScreen);
	const GameValue Timer = Field(Session, FieldId::GameSessionDefeatState);
	SetAt(ScreenId, 0, 14);
	SetAt(Timer, 2, 1);
	GameSessionLogic::UpdateDialog(*this, Session);
	RequireTest(At(Field(Session, FieldId::SessionTablesCounters), 34) == 1, "checkpoint");
	SetAt(ScreenId, 0, 0);
	SetField(Session, FieldId::GameSessionDialogState, 0);
	SetField(Session, FieldId::GameSessionMenuOpen, 0);
	CheckControls(Session, Hero);
	CheckContact(Session, Hero);
	RequireTest(!Failures, "unexpected combat exception");
}

void Engine::ExerciseHints()
{
	RequireTest(FinishedIntro(), "hint scene");
	const GameValue Session = Field(Canvas, FieldId::GameCanvasSession);
	const GameValue Font = At(Field(Canvas, FieldId::GameCanvasFonts), 0);
	CheckGlyphs();
	const int Unit = int(FontHeight(Font));
	const std::vector<TextRow> Exact = TextLayout::Wrap(*this, Font, L"甲乙#1丙#0丁", 1, Unit * 2);
	RequireTest(Exact.size() == 2 && Exact[0].Text == L"甲乙" && Exact[1].Text == L"丙丁" &&
			Exact[1].Colors[0] == RenderColors::Red && Exact[1].Colors[1] == 1,
		"exact width or color");
	const std::vector<TextRow> Last = TextLayout::Wrap(*this, Font, L"甲乙丙#nLT+X", 1, Unit * 2);
	RequireTest(Last.size() == 3 && Last[1].Text == L"丙" && Last[2].Text == L"LT+X", "last character or hard break");
	const std::vector<TextRow> Stop = TextLayout::Wrap(*this, Font, L"甲乙。", 1, Unit * 2);
	RequireTest(Stop.size() == 2 && Stop[1].Text == L"乙。", "leading punctuation");
	CheckTutorial(Session, Font, false);
	UseController(true);
	CheckTutorial(Session, Font, true);

	std::ifstream File(Host.Folder() / L"Controls.yaml");
	std::ostringstream Contents;
	Contents << File.rdbuf();
	std::string Custom = Contents.str();
	Custom.replace(Custom.find("J, PadRT"), 1, "Z");
	Custom.replace(Custom.find("W, Up"), 1, "V");
	Controls Default = Host.Bindings;
	Host.Bindings.Parse(Custom);
	UseController(false);
	RequireTest(ToString(Intern(GameMessages::HintAttack)) == L"Z 武器攻击" &&
			ToString(Intern(GameMessages::HintUp)) == L"V" && ToString(Intern(GameMessages::HintAccept)) == L"Z",
		"custom weapon, confirm and navigation");
	Custom.replace(Custom.find("Z, PadRT"), 3, "");
	Host.Bindings.Parse(Custom);
	RequireTest(Host.Bindings.Expand(L"{Accept} {Up}", false) == L"Enter V", "alternate keyboard confirmation");
	Host.Bindings = std::move(Default);
	UseController(true);
	UseController(false);
	const GameValue Hero = Field(Session, FieldId::GameSessionHero);
	const GameValue Wallet = Field(Hero, FieldId::HeroStatsWallet);
	const GameValue Start = At(Wallet, 0);
	Reward(3);
	ExerciseKey(Session, 'S');
	ExerciseKey(Session, 'J');
	RequireTest(At(Wallet, 0) == Start + RewardRules::LargePurse && !Failures, "J reward confirmation");
	Host.Log(L"PASS glyphs, wrapping, dynamic keys, tutorial overlays and J confirmation");
}

void Engine::ExerciseTitle(bool Saved)
{
	const GameValue Session = Field(Canvas, FieldId::GameCanvasSession);
	const GameValue Counters = Field(Session, FieldId::SessionTablesCounters);
	const GameValue ScreenId = Field(Session, FieldId::GameSessionScreen);
	const GameValue Choices =
		Field(Session, Saved ? FieldId::SessionTablesMainChoices : FieldId::SessionTablesMenuChoices);
	const GameValue Frames =
		Field(Canvas, Saved ? FieldId::GameCanvasOverwriteLayout : FieldId::GameCanvasConfirmationLayout);
	const GameValue Selection = At(At(Field(Session, FieldId::GameSessionMenuSelections), 0), 0);
	const int Count = Saved ? 6 : 5;
	const int Initial = Saved ? 1 : 0;
	constexpr int Commands[] = {0, 1, 6, 2, 3, 7};
	RequireTest(At(ScreenId, 0) == 1 && (At(Counters, 34) > 0) == Saved, "title save detection");
	RequireTest(Length(Choices) == Count && Length(Frames) == Count && At(Selection, 0) == Initial, "title layout");

	for (int Index = 0; Index < Count; ++Index)
	{
		const int Slot = (Initial + Index) % Count;
		const int Label = Slot + int(!Saved && Slot != 0);
		Host.Log(L"title " + std::to_wstring(At(Selection, 0)) + L" action " + std::to_wstring(At(Choices, Slot)) +
			L" sprite " + std::to_wstring(At(Frames, Slot)));
		RequireTest(At(Selection, 0) == Slot && At(Choices, Slot) == Commands[Label] && At(Frames, Slot) == Label + 1,
			"title navigation or sprite");
		ExerciseKey(Session, 'D');
	}

	ExerciseKey(Session, 'L');
	RequireTest(
		At(ScreenId, 0) == 1 && At(Selection, 0) == Count - 1 && !Field(Canvas, FieldId::GameCanvasExitRequested),
		"title back");
	ExerciseKey(Session, 'D');
	RequireTest(At(Selection, 0) == 0, "title wrap");

	if (Saved)
	{
		ExerciseKey(Session, 'J');
		RequireTest(Field(Session, FieldId::GameSessionDialogState) == 1, "overwrite confirmation");
		ExerciseKey(Session, 'L');
		RequireTest(!Field(Session, FieldId::GameSessionDialogState), "cancel overwrite");
		ExerciseKey(Session, 'D');
	}

	ExerciseKey(Session, 'J');
	RequireTest(
		At(Field(Session, FieldId::GameSessionMode), 0) == (Saved ? 32 : 37) && !Failures, "title start or continue");
	Host.Log(Saved ? L"PASS checkpoint reload, continue and cancel overwrite" : L"PASS title navigation and start");
}

void Engine::CheckContact(GameValue Session, GameValue Hero)
{
	const GameValue Counters = Field(Session, FieldId::SessionTablesCounters);
	const GameValue Health = Field(Hero, FieldId::BattleActorHealth);
	const GameValue StartHealth = At(Health, 0);
	const GameValue Defense = Field(Hero, FieldId::BattleActorCombatValues);
	SetAt(Defense, 0, At(Defense, 1));
	SetField(Hero, FieldId::BattleActorReactionFlag, 1);
	SetAt(Counters, 5, 1);
	ApplyCombat({false, true});
	const GameValue Body = AnimationLibraryLogic::ReadPoseBounds(*this, Session, Hero);
	const GameValue X = At(Body, 0);
	const GameValue Y = At(Body, 1);
	const GameValue Width = At(Body, 2);
	const GameValue Height = At(Body, 3);
	const GameValue Blocked =
		GameSessionLogic::ResolveAttackContact(*this, Session, Hero, X, Y, Width, Height, 10, 1, 100, -1);
	RequireTest(Blocked == 3000 && At(Health, 0) == StartHealth, "invincible contact");
	ApplyCombat({});
	const GameValue Hit =
		GameSessionLogic::ResolveAttackContact(*this, Session, Hero, X, Y, Width, Height, 10, 1, 100, -1);
	RequireTest(Hit == 1000 && At(Health, 0) == StartHealth - 10, "normal contact restored");
	SetAt(Counters, 5, 0);
	ExerciseKey(Session, 'D', 100);
	const GameValue Enemies = Field(Session, FieldId::GameSessionEnemies);
	RequireTest(Enemies && Length(Enemies) > 3, "enemy room");
	const GameValue Enemy = At(Enemies, 3);
	const GameValue EnemyHealth = Field(Enemy, FieldId::BattleActorHealth);
	const GameValue CombatState = Field(Enemy, FieldId::BattleActorCombatValues);
	const GameValue Bounds = AnimationLibraryLogic::ReadPoseBounds(*this, Session, Enemy);
	SetAt(Field(Session, FieldId::ProgressDataMessageValues), 0, 0);
	SetAt(Counters, 44, 0);
	SetAt(Counters, 5, 0);
	SetField(Session, FieldId::ProgressDataItemEnabled, 0);
	SetField(Enemy, FieldId::BattleActorReactionFlag, 1);
	SetAt(CombatState, 0, At(CombatState, 1));
	SetAt(EnemyHealth, 0, 70000);
	ApplyCombat({true, false});
	const GameValue Miss =
		GameSessionLogic::ResolveAttackContact(*this, Session, Enemy, -1000, -1000, 5, 5, 100, 1, 100, 0);
	RequireTest(Miss != 1000 && At(EnemyHealth, 0) == 70000, "miss killed enemy");
	const GameValue Result = GameSessionLogic::ResolveAttackContact(
		*this, Session, Enemy, At(Bounds, 0), At(Bounds, 1), At(Bounds, 2), At(Bounds, 3), 100, 1, 100, 0);
	RequireTest(
		Result == 1000 && !At(EnemyHealth, 0) && At(Field(Enemy, FieldId::BattleActorFlags), 1), "one hit and defeat");
	ApplyCombat({});
	Host.Log(L"PASS invincible, normal damage, miss and 70000 HP defeat");
}

void Engine::CheckControls(GameValue Session, GameValue Hero)
{
	const GameValue History = Field(Hero, FieldId::StageDataStateHistory);
	const GameValue Floor = Field(Hero, FieldId::StageDataWorldY);
	const GameValue Start = Field(Hero, FieldId::StageDataWorldX);
	ExerciseKey(Session, 'D', 4);
	const GameValue Normal = Field(Hero, FieldId::StageDataWorldX) - Start;
	ApplyCombat({false, false, 200, 100});
	ExerciseKey(Session, 'D', 4);
	RequireTest(Normal > 0 && Field(Hero, FieldId::StageDataWorldX) == Start + 3 * Normal, "movement speed");
	ApplyCombat({});
	ExerciseKey(Session, 'A', 4);
	RequireTest(Field(Hero, FieldId::StageDataWorldX) < Start + 3 * Normal, "left");
	ExerciseKey(Session, 0, 8);
	const GameValue Origin = Field(Hero, FieldId::StageDataWorldX);
	ExerciseKey(Session, 'W', 4);
	RequireTest(Field(Hero, FieldId::StageDataWorldY) > Floor && Field(Hero, FieldId::StageDataWorldX) == Origin,
		"vertical jump");
	ExerciseKey(Session, 0, 22);
	ExerciseKey(Session, 'Q', 4);
	RequireTest(
		Field(Hero, FieldId::StageDataWorldY) > Floor && Field(Hero, FieldId::StageDataWorldX) < Origin, "left jump");
	ExerciseKey(Session, 0, 22);
	const GameValue LeftEdge = Field(Hero, FieldId::StageDataWorldX);
	ExerciseKey(Session, 'E', 4);
	RequireTest(Field(Hero, FieldId::StageDataWorldY) > Floor && Field(Hero, FieldId::StageDataWorldX) > LeftEdge,
		"right jump");
	ExerciseKey(Session, 0, 22);
	ExerciseKey(Session, 'S');
	RequireTest(At(History, 0) == 17, "crouch");
	ExerciseKey(Session, 'K');
	RequireTest(At(History, 0) == 13 || At(History, 0) == 22 || At(History, 0) == 23, "magic");
	ExerciseKey(Session, 0, 20);
	ExerciseKey(Session, 'M');
	RequireTest(At(Field(Session, FieldId::GameSessionScreen), 0) == 13, "map");
	ExerciseKey(Session, 'L');
	RequireTest(FinishedIntro(), "return from map");
	ExerciseKey(Session, 'J', 3);
	const GameValue Frame = Field(Hero, FieldId::StageDataFrameIndex);
	RequireTest(At(History, 0) == 11, "weapon");
	ExerciseKey(Session, 0, 30);
	ApplyCombat({false, false, 100, 200});
	ExerciseKey(Session, 'J', 3);
	RequireTest(Field(Hero, FieldId::StageDataFrameIndex) > Frame, "weapon speed");
	ApplyCombat({});
	ExerciseKey(Session, 0, 30);
	ApplyCombat({false, false, 125, 75});
	int Running = 0;
	int Attacking = 0;
	GameValue Travel = 0;

	for (int Tick = 0; Tick < 4; ++Tick)
	{
		Running += HeroFrameTicks(Hero, 1);
		Travel += MovementDistance(Hero, 1, 3);
	}

	for (int Tick = 0; Tick < 4; ++Tick)
	{
		Attacking += HeroFrameTicks(Hero, 11);
	}

	RequireTest(Running == 5 && Travel == 15 && Attacking == 3, "fractional speed accumulation");
	RequireTest(HeroFrameTicks(Hero, 13) == 1 && MovementDistance(Hero, 15, 8) == 8, "unscaled cast or knockback");
	ApplyCombat({});
	Host.Log(L"PASS keyboard movement, jumps, crouch, magic, map and independent speeds");
}

void Engine::CheckGlyphs()
{
	// Oversized ink on all four edges must survive fitting into a half-width cell.
	std::array<uint32_t, 12 * 14> Ink{};
	Ink[2 * 12 + 1] = 255;
	Ink[2 * 12 + 10] = 160;
	Ink[12 * 12 + 1] = 96;
	Ink[12 * 12 + 10] = 64;
	Glyph Cell{4, 6, std::vector<uint8_t>(24)};
	FitGlyph(Cell, Ink.data(), 12, 14, 4);
	RequireTest(Cell.Mask[0] == 255 && Cell.Mask[3] == 160 && Cell.Mask[20] == 96 && Cell.Mask[23] == 64,
		"overhanging glyph strokes");

	for (int Height : {12, 24, 48})
	{
		for (wchar_t Letter : std::wstring_view(L"WQJMKgj跳蹲器。"))
		{
			const Glyph& Shape = FontGlyph(Height, Letter, Height != 12);
			RequireTest(Shape.Height == Height && Shape.Width == (Letter < 128 ? Height / 2 : Height) &&
					*std::max_element(Shape.Mask.begin(), Shape.Mask.end()) != 0,
				"empty or invalid glyph");
		}
	}
}

void Engine::CheckTutorial(GameValue Session, GameValue Font, bool Controller)
{
	const GameValue Menu = Field(Session, FieldId::SessionResourcesMenuText);
	const GameValue Tips = At(At(Menu, 0), 0);
	const GameValue Enchantments = At(At(At(Menu, 1), 0), 7);
	const GameValue Labels = Field(Session, FieldId::SessionTablesMenuLabels);
	RequireTest(ToString(At(At(Tips, 0), 0)).starts_with(Controller ? L"RT " : L"J ") &&
			ToString(At(At(Tips, 1), 0)).starts_with(Controller ? L"LT+X " : L"K ") &&
			ToString(At(At(Tips, 3), 0)).starts_with(Controller ? L"LT+Y " : L"M ") &&
			ToString(Intern(GameMessages::HintJump)) == (Controller ? L"X / ↑ / Y 跳跃" : L"Q / W / E 跳跃") &&
			ToString(At(At(Labels, 0), 1)) == (Controller ? L"按 A 免费领取" : L"按 J 免费领取"),
		"device-specific labels");

	for (GameValue Index = 0; Index < Length(Tips); ++Index)
	{
		const Wide Caption = ToString(At(At(Tips, Index), 0));
		const std::vector<TextRow> Rows = TextLayout::Wrap(*this, Font, Caption, 0, 225);
		RequireTest(Caption.find(L'{') == Wide::npos && Rows.size() <= 3, "tutorial text overflow");
	}

	for (GameValue Index = 0; Index < Length(Enchantments); ++Index)
	{
		const std::vector<TextRow> Rows = TextLayout::Wrap(*this, Font, ToString(At(Enchantments, Index)), 0, 174);
		RequireTest(Rows.size() <= 2, "enchantment text overflow");
	}

	const GameValue Position = Field(Session, FieldId::GameSessionPlayerPosition);
	const GameValue Counters = Field(Session, FieldId::SessionTablesCounters);
	const GameValue CameraX = At(Position, 0) + At(Counters, 19);
	const GameValue CameraY = At(Position, 1) + At(Counters, 20);
	const GameValue Prompt = Array(Kind::ArrayOfInt, 12);
	SetAt(Prompt, 0, 32);
	SetAt(Prompt, 7, 1);
	SetAt(Prompt, 8, 1);
	SetAt(Prompt, 11, 1);
	const GameValue Graphics = Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	SetClip(Graphics, 0, 0, CanvasSize::Width, CanvasSize::Height);
	SetBrushColor(Graphics, RenderColors::Black);
	FillRectangle(Graphics, 0, 0, CanvasSize::Width, CanvasSize::Height);
	constexpr const wchar_t* Captions[] = {GameMessages::HintAttack,
		GameMessages::HintCast,
		GameMessages::HintDodge,
		GameMessages::HintMap,
		GameMessages::HintJump,
		GameMessages::HintDoubleJump,
		GameMessages::HintCrouch};

	for (int Action = 0; Action < int(std::size(Captions)); ++Action)
	{
		const int Y = 50 + Action * 32;
		SetAt(Prompt, 1, Action);
		GameSessionLogic::DrawObjectParts(*this, Session, Prompt, CameraX + CanvasSize::CenterX, CameraY + 290 - Y);
		const std::vector<uint32_t> Actual = Screen().Pixels;
		SetBrushColor(Graphics, RenderColors::Black);
		FillRectangle(Graphics, 0, Y - 12, CanvasSize::Width, 24);
		GameCanvasLogic::DrawOutlinedText(*this,
			Intern(Captions[Action]),
			CanvasSize::CenterX,
			Y - 7,
			17,
			Graphics,
			Font,
			RenderColors::RgbFFD900,
			RenderColors::Black);
		RequireTest(Actual == Screen().Pixels, "legacy phone sprite in floating prompt");
	}

	Host.Capture(Screen(), Controller ? 720 : 710);
}

void Engine::ExerciseKey(GameValue Session, int Source, int Ticks)
{
	if (Source)
	{
		Host.Route(Source, true);
	}

	Host.Input(*this);

	for (int Tick = 0; Tick < Ticks; ++Tick)
	{
		GameSessionLogic::ProcessInput(*this, Session);
	}

	if (Source)
	{
		Host.Route(Source, false);
		Host.Input(*this);
	}
}
