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
	const CombatSettings Edited{
		true, true, CombatRules::DefaultMovementPercent + CombatRules::TrainerStep, 100 - CombatRules::TrainerStep};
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
	Tap(Window, 'S');
	Tap(Window, 'J');
	RequireTest(Active->Combat().FreeMagic, "free spell toggle");
	Tap(Window, 'E');
	RequireTest(Selection.Page == TrainerPage::Weapon && Sheet.Entries.size() == 8, "weapon tab");
	Tap(Window, 'S');
	const int Base = Sheet.Entries[1].Value;
	Tap(Window, 'J');
	Tap(Window, '2');
	Tap(Window, '0');
	Tap(Window, '1');
	Tap(Window, VK_RETURN);
	RequireTest(TrainerOpen && !EditingNumber && Sheet.Entries[1].Value == 201, "numeric input including trainer key");
	CaptureWindow(1);
	Tap(Window, 'J');
	Tap(Window, '3');
	Tap(Window, VK_ESCAPE);
	RequireTest(!EditingNumber && Sheet.Entries[1].Value == 201, "cancel edit");
	CommitTrainer(Base);
	Tap(Window, 'E');
	RequireTest(Selection.Page == TrainerPage::Sockets && Sheet.Entries.size() == 7, "socket tab");
	CaptureWindow(2);
	Tap(Window, 'E');
	RequireTest(Selection.Page == TrainerPage::Grant, "only weapons have enchantments");
	Tap(Window, 'Q');
	const TrainerLayout Tabs = TrainerBounds();
	const LPARAM Position = MAKELPARAM(Tabs.Box.right - 20, Tabs.Tabs + 5);
	SendMessageW(Window, WM_LBUTTONDOWN, MK_LBUTTON, Position);
	SendMessageW(Window, WM_LBUTTONUP, 0, Position);
	RequireTest(Selection.Page == TrainerPage::Grant && Selection.Item == 12, "grant mouse tab");
	Tap(Window, 'S');
	Tap(Window, 'D');
	Tap(Window, 'S');
	Tap(Window, 'D');
	Tap(Window, 'S');
	Tap(Window, 'J');
	RequireTest(
		Selection.Item == 13 && Selection.Quantity == 1 && TrainerNotice.starts_with(DesktopMessages::TrainerReceived),
		"item grant");
	CaptureWindow(3);
	Tap(Window, 'W');
	Tap(Window, 'W');
	Tap(Window, 'W');
	Tap(Window, 'D');
	RequireTest(Selection.Item == 18, "weapon category");
	Tap(Window, 'S');
	CommitTrainer(24);
	RequireTest(Selection.Item == 24 && Sheet.Entries[2].Maximum == 9, "starting weapon counts toward capacity");
	CommitTrainer(18);
	Tap(Window, 'W');
	Tap(Window, 'W');
	Tap(Window, 'J');
	RequireTest(TrainerNotice.starts_with(DesktopMessages::TrainerReceived), "weapon grant");
	Tap(Window, VK_ESCAPE);
	RequireTest(!Paused && !TrainerOpen && Pressed.empty() && Pulses.empty(), "trainer close leaked keys");
	Tap(Window, VK_OEM_4);
	Tap(Window, '2');
	const TrainerLayout Panel = TrainerBounds();
	SendMessageW(Window, WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(Panel.Box.left + 50, Panel.Rows + Panel.Step * 5 + 5));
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
	CheckEquipment(Session, Hero);
	WriteTestCheckpoint(Session);
	// Leave the later combat simulation at its original settings without changing the checkpoint.
	ReadEquipmentSave(Session, 0, 0);
	CheckControls(Session, Hero);
	CheckMagic(Session, Hero);
	CheckContact(Session, Hero);
	RequireTest(!Failures, "unexpected combat exception");
}

void Engine::ExerciseCombatSave()
{
	RequireTest(FinishedIntro(), Diagnostics::IntroDidNotEndCleanlyInGameplay);
	const GameValue Session = Field(Canvas, FieldId::GameCanvasSession);
	const GameValue Inventory = Field(Session, FieldId::SessionTablesInventory);
	const GameValue Weapon = At(Field(Session, FieldId::SessionTablesUpgradeRows), 3);
	RequireTest(At(Inventory, 13) == 2 && At(Inventory, 27) == 2 &&
			At(Field(Session, FieldId::SessionTablesEnchantmentValues), 3) == 123 && At(Weapon, 1) == 9 &&
			At(Weapon, 2) == 3 && At(Weapon, 3) == 1 && At(Weapon, 4) == 0 &&
			At(Field(Session, FieldId::SessionTablesHudValues), 3) == 4,
		"grant and weapon save roundtrip");
	RequireTest(Combat() == CombatSettings{}, "temporary combat changes persisted");
	CheckEquipmentSave(Session);
	Host.Log(L"PASS equipment and inventory checkpoint roundtrip");
	const int Remaining = int(Field(Session, FieldId::SessionTablesUpgradeRowCount) -
		Length(Field(Session, FieldId::SessionTablesEquipmentOrder)));
	RequireTest(
		GrantItem(2, 1) && !GrantItem(2, 1) && GrantItem(13, 997) && !GrantItem(13, 1) && At(Inventory, 13) == 999,
		"expanded capacity or duplicate key item");
	const GameValue Owned = At(Inventory, 24);
	RequireTest(Remaining > 0 && !GrantItem(24, Remaining + 1), "oversized weapon grant");
	RequireTest(GrantItem(24, Remaining), "fill weapon bag");
	RequireTest(!GrantItem(27, 1) && At(Inventory, 24) == Owned + Remaining && At(Inventory, 27) == 2 &&
			At(Field(Session, FieldId::SessionTablesEnchantmentValues), 3) == 123,
		"full weapon bag overwrote a slot");
	Host.Log(L"PASS expanded inventory and full weapon bag");

	// Exercise the last physical slot, then update just the wallet without saving subsequent edits.
	RequireTest(EditEquipment(TrainerField::Enchantment, 29, 2, 17) &&
			EditEquipment(TrainerField::Strength, 29, 2, 299) && EditEquipment(TrainerField::Spell, 29, 0, 4),
		"last slot and equipped weapon type");
	SetField(Session, FieldId::SessionTablesRewardIndex, 5);
	GameSessionLogic::SaveProgress(*this, Session);
	RequireTest(EditEquipment(TrainerField::Strength, 29, 2, 45), "unsaved equipment changes");
	SetField(Session, FieldId::SessionTablesRewardIndex, 0);
	GameSessionLogic::SaveProgress(*this, Session);

	GameSessionLogic::StartGame(*this, Session);
	const GameValue Attributes = Field(Session, FieldId::ProgressDataHeroAttributes);
	RequireTest(SocketEdits.empty() && At(At(Attributes, 6), 12) == 7 && At(At(Attributes, 9), 0) == 0 &&
			At(At(Attributes, 9), 12) == 8,
		"new game inherited weapon edits");
	GameSessionLogic::SaveGame(*this, Session);
	const GameValue Images = At(Field(Session, FieldId::GameSessionEquipmentImages), 0);
	RequireTest(EnchantmentStrength(Session, 29, 2, 17) == 299 && At(At(Attributes, 6), 12) == 4 &&
			At(Images, At(Field(Session, FieldId::ProgressDataEquipmentImages), 1)) == At(Images, 28) &&
			At(At(Attributes, 9), 12) == 2 && !Failures,
		"reward save, new game or equipment reload");
	Host.Log(L"PASS weapon reward, last socket, new game reset and unsaved edits discarded");
	CheckStageExits(Session);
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
	Host.Log(L"PASS glyphs, wrapping, dynamic keys and tutorial overlays");
	CheckCoinPrompts(Session);
	CheckMenuExit(Session);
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

void Engine::CheckCoinPrompts(GameValue Session)
{
	const GameValue Hero = Field(Session, FieldId::GameSessionHero);
	const GameValue Wallet = Field(Hero, FieldId::HeroStatsWallet);
	const GameValue Start = At(Wallet, 0);
	ExerciseKey(Session, VK_F5);
	GameSessionLogic::GrantBonus(*this, Session, 1);
	GameSessionLogic::GrantBonus(*this, Session, 2);
	RequireTest(At(Wallet, 0) == Start && FinishedIntro() && !Failures, "obsolete coin offer");

	const GameValue Screen = Field(Session, FieldId::GameSessionScreen);
	SetAt(Wallet, 0, 0);
	GameSessionLogic::OpenMenuPage(*this, Session);
	ExerciseKey(Session, 'M');
	RequireTest(At(Screen, 0) == 12, "shop map key opened offer");
	ExerciseKey(Session, 'J');
	RequireTest(At(Screen, 0) == 12 && Field(Session, FieldId::GameSessionDialogState) == 1, "insufficient gold");
	ExerciseKey(Session, 'J');
	RequireTest(At(Screen, 0) == 12 && !Field(Session, FieldId::GameSessionDialogState) && At(Wallet, 0) == 0,
		"insufficient gold redirected the shop");
	ExerciseKey(Session, VK_ESCAPE);
	RequireTest(FinishedIntro(), "leave shop");

	const GameValue Counters = Field(Session, FieldId::SessionTablesCounters);
	const GameValue Mode = Field(Session, FieldId::GameSessionMode);
	GameSessionLogic::ResetMenus(*this, Session);
	const GameValue Layers = Field(Session, FieldId::GameSessionMenuLayers);
	SetField(Session, FieldId::GameSessionMenuOpen, 1);
	SetAt(Counters, 32, 1);
	SetAt(Mode, 0, 4);
	SetAt(Screen, 0, 28);
	SetAt(Layers, 0, 1);
	ExerciseKey(Session, 'J');
	RequireTest(At(Layers, 0) == 3 && Field(Session, FieldId::GameSessionDialogState) == 1, "enchantment cost");
	ExerciseKey(Session, 'J');
	RequireTest(At(Screen, 0) == 28 && !At(Layers, 0) && !At(Wallet, 0), "enchantment redirected to offer");
	ExerciseKey(Session, VK_ESCAPE);
	RequireTest(FinishedIntro(), "leave enchantment");

	const GameValue Message = Field(Session, FieldId::ProgressDataMessageValues);
	SetAt(Message, 0, 161);
	SetAt(Counters, 43, 0);
	SetAt(Counters, 44, 1);
	SetAt(Counters, 47, 1);
	SetAt(Counters, 68, 0);
	ExerciseKey(Session, 'J');
	RequireTest(FinishedIntro() && !At(Message, 0) && !At(Wallet, 0) && !Failures, "training redirected to offer");
	SetAt(Wallet, 0, Start);
	Host.Log(L"PASS no coin offers from shortcuts, shop, enchantment or training");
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
	CheckDrops(Session, Hero, Enemy);
}

void Engine::CheckControls(GameValue Session, GameValue Hero)
{
	const GameValue Page = Field(Session, FieldId::GameSessionScreen);
	ExerciseKey(Session, VK_ESCAPE, 3);
	RequireTest(At(Page, 0) == 2 && Field(Session, FieldId::GameSessionMenuOpen), "Esc pause menu");
	ExerciseKey(Session, VK_ESCAPE);
	RequireTest(FinishedIntro(), "Esc closes pause");
	ExerciseKey(Session, 'L');
	RequireTest(At(Page, 0) == 11, "equipment shortcut");
	ExerciseKey(Session, VK_ESCAPE);
	RequireTest(FinishedIntro(), "Esc closes equipment");
	Host.Log(L"PASS Esc pause, resume and return from equipment");

	const GameValue History = Field(Hero, FieldId::StageDataStateHistory);
	const GameValue Floor = Field(Hero, FieldId::StageDataWorldY);
	const GameValue Start = Field(Hero, FieldId::StageDataWorldX);
	ApplyCombat({false, false, 100, 100});
	ExerciseKey(Session, 'D', 4);
	const GameValue Normal = Field(Hero, FieldId::StageDataWorldX) - Start;
	ApplyCombat({false, false, 200, 100});
	ExerciseKey(Session, 'D', 4);
	RequireTest(Normal > 0 && Field(Hero, FieldId::StageDataWorldX) == Start + 3 * Normal, "movement speed");
	ApplyCombat({});
	ExerciseKey(Session, 'A', 4);
	const GameValue DefaultTravel = Start + 3 * Normal - Field(Hero, FieldId::StageDataWorldX);
	RequireTest(DefaultTravel == Normal * CombatRules::DefaultMovementPercent / 100, "default running speed");
	Host.Log(L"Run in four ticks at 100%, default and 200%: " + std::to_wstring(Normal) + L", " +
		std::to_wstring(DefaultTravel) + L", " + std::to_wstring(2 * Normal));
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

void Engine::CheckDrops(GameValue Session, GameValue Hero, GameValue Enemy)
{
	const GameValue Inventory = Field(Session, FieldId::SessionTablesInventory);
	const GameValue Money = Field(Hero, FieldId::HeroStatsWallet);
	const GameValue Before = At(Money, 0);

	// Resume this room after the tutorial prompt and the killing blow's hit stop.
	SetField(Session, FieldId::GameSessionMenuOpen, 0);
	SetField(Session, FieldId::GameSessionDialogState, 0);
	SetAt(Field(Session, FieldId::SessionTablesCounters), 3, 0);

	const GameValue Groups = Array(Kind::ArrayOfObject, 1);
	constexpr int Items[] = {9, 11, 12, 13, 19, 14};
	constexpr int PlacedIndex = int(std::size(Items)) - 1;
	const GameValue Drops = Array(Kind::ArrayOfObject, PlacedIndex);
	const GameValue Placed = Array(Kind::ArrayOfObject, 1);
	SetField(Session, FieldId::GameSessionMapActors, Placed);
	SetField(Enemy, FieldId::BattleActorBattleActors, Groups);
	SetAt(Groups, 0, Drops);
	SetAt(Inventory, 12, 0);
	SetAt(Inventory, 13, 10);
	SetAt(Inventory, 14, 0);
	SetField(Session, FieldId::GameSessionModelPlacement, AnimationLibraryLogic::ReadPoseBounds(*this, Session, Enemy));
	const GameValue HeroX = Field(Hero, FieldId::StageDataWorldX);
	const GameValue DropX = HeroX > 252 ? 12 : Field(Session, FieldId::AnimationLibraryMapWidth) - 12;

	for (int Index = 0; Index <= PlacedIndex; ++Index)
	{
		const GameValue Drop = New(Kind::BattleActor);
		BattleActorLogic::InitializeBattleActor(*this, Drop);
		GameSessionLogic::BindActorModel(*this, Session, 1, Drop, Items[Index], 1);
		BattleActorLogic::SetWorldPosition(*this, Drop, DropX, Field(Hero, FieldId::StageDataWorldY));
		SetAt(Index == PlacedIndex ? Placed : Drops, Index == PlacedIndex ? 0 : Index, Drop);
	}

	// Collect the weapon last because the game opens a reward message when it is found.
	const GameValue WeaponDrop = At(Drops, 4);
	SetAt(Drops, 4, 0);
	Host.Log(L"Drop test " + std::to_wstring(HeroX) + L" / " + std::to_wstring(DropX));
	RequireTest(std::abs(HeroX - DropX) > 240, "drop must be offscreen");
	ExerciseKey(Session, 0);
	RequireTest(
		At(Money, 0) == Before + 101 && At(Inventory, 12) == 1 && !At(Drops, 0) && !At(Drops, 1) && !At(Drops, 2),
		"distant item and two coins");
	RequireTest(
		At(Inventory, 13) == 10 && At(Drops, 3) && At(Placed, 0) && !At(Inventory, 14), "full stack or map item lost");
	SetAt(Inventory, 13, 9);
	ExerciseKey(Session, 0, 2);
	RequireTest(At(Inventory, 13) == 10 && !At(Drops, 3) && At(Money, 0) == Before + 101 && At(Inventory, 12) == 1 &&
			At(Placed, 0),
		"drop retry, duplication or map collision");

	SetAt(Drops, 4, WeaponDrop);
	ExerciseKey(Session, 0);
	const GameValue Counters = Field(Session, FieldId::SessionTablesCounters);
	const GameValue Power = Field(Session, FieldId::SessionTablesEnchantmentValues);
	const GameValue Base = At(At(Field(Session, FieldId::SessionTablesEquipmentRows), 1), 0);
	RequireTest(!At(Drops, 4) && At(Inventory, 19) == 1 && At(Power, At(Counters, 12)) == Base, "distant weapon drop");

	const GameValue Stage = Field(Session, FieldId::AnimationLibraryStageIndex);
	const GameValue Boss = At(Counters, 22);
	SetField(Session, FieldId::AnimationLibraryStageIndex, 3);
	SetAt(Counters, 22, 0);
	SetAt(Counters, 100, 9);
	GameSessionLogic::TriggerItemEvent(*this, Session, 19);
	RequireTest(At(Power, At(Counters, 12)) == Base * 120 / 100 && At(Counters, 100) == 9, "boss weapon quality cap");
	SetField(Session, FieldId::AnimationLibraryStageIndex, Stage);
	SetAt(Counters, 22, Boss);
	Host.Log(L"PASS distant drops, boss quality, placed items and retry at capacity");
}

void Engine::CheckEquipment(GameValue Session, GameValue Hero)
{
	const GameValue Inventory = Field(Session, FieldId::SessionTablesInventory);
	const int Original = int(Field(Hero, FieldId::BattleActorUpgradeCategory));
	RequireTest(At(Inventory, 13) == 2 && Length(Field(Session, FieldId::SessionTablesEquipmentOrder)) == 2,
		"trainer UI inventory");
	RequireTest(!GrantItem(-1, 1) && !GrantItem(9, 1) && !GrantItem(28, 1) && !GrantItem(13, 0) && !GrantItem(13, 9) &&
			At(Inventory, 13) == 2,
		"invalid or oversized grants");
	RequireTest(GrantItem(27, 2) && At(Inventory, 27) == 2, "duplicate weapon copies");
	const int Slot = int(At(Field(Session, FieldId::SessionTablesCounters), 12));
	const GameValue Weapon = At(Field(Session, FieldId::SessionTablesUpgradeRows), Slot);
	const GameValue Power = Field(Session, FieldId::SessionTablesEnchantmentValues);
	const GameValue Stats = At(Field(Session, FieldId::SessionTablesEquipmentRows), 9);
	const GameValue Attributes = At(Field(Session, FieldId::ProgressDataHeroAttributes), 9);
	RequireTest(Slot == 3 && At(Weapon, 1) == 9 && At(Power, Slot) == At(Stats, 0) &&
			Field(Hero, FieldId::BattleActorUpgradeCategory) == Original,
		"grant changed equipment");
	RequireTest(EditEquipment(TrainerField::Power, Slot, 0, 123) && EditEquipment(TrainerField::Speed, Slot, 0, 1) &&
			EditEquipment(TrainerField::Critical, Slot, 0, 85) &&
			EditEquipment(TrainerField::Multiplier, Slot, 0, 350) && At(Power, 2) == At(Stats, 0) &&
			At(Attributes, 0) == 1 && At(Stats, 1) == 85 && At(Stats, 2) == 350,
		"weapon base, attack speed or critical statistics");
	RequireTest(!EditEquipment(TrainerField::Power, Slot, 0, 0) &&
			!EditEquipment(TrainerField::Critical, Slot, 0, 101) && !EditEquipment(TrainerField::Speed, Slot, 0, 3) &&
			!EditEquipment(TrainerField::Spell, Slot, 0, 9) && !EditEquipment(TrainerField::Enchantment, Slot, 3, 1) &&
			!EditEquipment(TrainerField::Strength, Slot, 0, 1),
		"invalid edits");
	RequireTest(EditEquipment(TrainerField::Enchantment, Slot, 0, 0) &&
			EditEquipment(TrainerField::Enchantment, Slot, 1, 1) && At(Weapon, 2) == 3 &&
			EditEquipment(TrainerField::Strength, Slot, 0, 37) && EditEquipment(TrainerField::Strength, Slot, 1, 81) &&
			EditEquipment(TrainerField::Mastery, Slot, 0, 4) && !EditEquipment(TrainerField::Rank, Slot, 0, 1),
		"enchantment slots, rank and mastery");
	GameSessionLogic::EquipItem(*this, Session, Slot);
	GameSessionLogic::UpdateHero(*this, Session);
	const GameValue Bonuses = Field(Session, FieldId::ProgressDataHitModifiers);
	const GameValue AttackValues = Field(Hero, FieldId::BattleActorAttackValues);
	RequireTest(At(Bonuses, 0) == 118 && At(AttackValues, 1) == At(AttackValues, 0) + 246,
		"combat failed to apply weapon stats");
	GameSessionLogic::EquipItem(*this, Session, 2);
	RefreshEnchantments(Session);
	RequireTest(At(Bonuses, 0) == 0, "slot edits leaked to duplicate weapon");
	GameSessionLogic::EquipItem(*this, Session, Original);
	RequireTest(EditEquipment(TrainerField::Spell, Slot, 0, 2) && EditEquipment(TrainerField::Enchantment, 2, 0, 0) &&
			EditEquipment(TrainerField::Strength, 2, 0, 0) && EditEquipment(TrainerField::Strength, Original, 2, 123),
		"spell or separate socket values");

	Host.Log(L"PASS weapon grants, attack, proficiency, and equipped sockets");
}

void Engine::CheckEquipmentSave(GameValue Session)
{
	const GameValue Hero = Field(Session, FieldId::GameSessionHero);
	const GameValue Original = Field(Hero, FieldId::BattleActorUpgradeCategory);
	const GameValue Stats = At(Field(Session, FieldId::SessionTablesEquipmentRows), 9);
	const GameValue Attributes = At(Field(Session, FieldId::ProgressDataHeroAttributes), 9);
	const GameValue Bonuses = Field(Session, FieldId::ProgressDataHitModifiers);
	RequireTest(At(Attributes, 0) == 1 && At(Attributes, 1) == 2 && At(Attributes, 12) == 2 && At(Stats, 1) == 85 &&
			At(Stats, 2) == 350 && Length(At(Field(Hero, FieldId::BattleActorActionValues), 9)) == 15,
		"saved weapon stats and projectiles");
	RequireTest(At(Bonuses, 5) == 123, "saved weapon enchantment");
	GameSessionLogic::EquipItem(*this, Session, 3);
	RefreshEnchantments(Session);
	RequireTest(At(Bonuses, 0) == 118 && EnchantmentStrength(Session, 3, 0, 0) == 37 &&
			EnchantmentStrength(Session, 3, 1, 1) == 81,
		"saved socket strengths");
	GameSessionLogic::EquipItem(*this, Session, 2);
	RefreshEnchantments(Session);
	RequireTest(At(Bonuses, 0) == 0 && EnchantmentStrength(Session, 2, 0, 0) == 0, "saved zero on duplicate");
	GameSessionLogic::EquipItem(*this, Session, Original);
	RefreshEnchantments(Session);

	const GameValue Cells = Array(Kind::ArrayOfInt, 2000);
	WriteEquipmentSave(Session, Cells, 1722);
	ReadEquipmentSave(Session, Array(Kind::ArrayOfInt, 2000), 1722);
	RequireTest(SocketEdits.empty() && At(Stats, 1) == 10 && At(Stats, 2) == 200 && At(Attributes, 0) == 0 &&
			At(Attributes, 12) == 8 && Length(At(Field(Hero, FieldId::BattleActorActionValues), 9)) == 1 &&
			EnchantmentStrength(Session, 3, 0, 0) == 30,
		"legacy save defaults");
	// Checkpoints written before the removal of character bonuses still use these offsets.
	SetAt(Cells, 1774, 13);
	SetAt(Cells, 1779, 55);
	ReadEquipmentSave(Session, Cells, 1722);
	RequireTest(At(Bonuses, 0) == 0 && At(Bonuses, 5) == 123, "obsolete bonus applied to weapon");
	WriteEquipmentSave(Session, Cells, 1722);
	RequireTest(!At(Cells, 1774) && !At(Cells, 1779), "obsolete bonus saved again");
	RequireTest(At(Stats, 1) == 85 && At(Attributes, 12) == 2 && EnchantmentStrength(Session, 3, 0, 0) == 37,
		"same-process equipment reload");
	Host.Log(L"PASS persistent weapon stats, per-slot strengths, retired fields and legacy defaults");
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

static void CheckShieldMotion(Engine& Runtime, Presentation& Video, GameValue Session, GameValue Hero, int Scale)
{
	const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	const GameValue Position = Runtime.Field(Session, FieldId::GameSessionPlayerPosition);
	const GameValue Counters = Runtime.Field(Session, FieldId::SessionTablesCounters);
	const GameValue PreviousX = Runtime.At(Position, 0);
	const GameValue PreviousY = Runtime.At(Position, 1);
	const GameValue CameraX = Runtime.Field(Hero, FieldId::StageDataWorldX) - CanvasSize::CenterX;
	Video.Reset();

	// Hold the current animation cel and move the view. The first ascent also tests a newly visible shield.
	for (int Step = 0; Step < 3; ++Step)
	{
		const int ScreenY = Step == 1 ? 160 : 210;
		const GameValue CameraY = Runtime.Field(Hero, FieldId::StageDataWorldY) + ScreenY - 290;
		Runtime.SetAt(Position, 0, CameraX - Runtime.At(Counters, 19));
		Runtime.SetAt(Position, 1, CameraY - Runtime.At(Counters, 20));
		Video.Begin(Runtime.Screen(), Scale);
		Runtime.SetClip(Graphics, 0, 0, CanvasSize::Width, CanvasSize::Height);
		Runtime.SetBrushColor(Graphics, RenderColors::Black);
		Runtime.FillRectangle(Graphics, 0, 0, CanvasSize::Width, CanvasSize::Height);
		GameCanvasLogic::DrawActorPose(Runtime,
			Runtime.Field(Session, FieldId::GameSessionCanvas),
			Hero,
			Runtime.Field(Session, FieldId::GameSessionEquipmentImages),
			Runtime.Field(Session, FieldId::AnimationLibraryModelFrames),
			Runtime.Field(Session, FieldId::AnimationLibraryModelFrameGroups),
			Runtime.Field(Session, FieldId::AnimationLibraryAnimationGroups),
			CameraX,
			CameraY);

		if (Step)
		{
			const std::vector<uint32_t> Body = Runtime.Screen().Pixels;
			GameSessionLogic::DrawBattleActor(Runtime, Session, Hero);
			RequireTest(Body != Runtime.Screen().Pixels, "lightning shield missing from character");
		}

		Video.End(Runtime.Screen());

		if (Step == 0)
		{
			continue;
		}

		Video.Compose(1.0);
		const Bitmap End = Video.FrameImage();
		const int Pitch = Scale * End.Width;

		for (int Phase = 0; Phase < 5; ++Phase)
		{
			Video.Compose(Phase / 5.0);
			const int Shift = (Step == 1 ? 10 : -10) * (5 - Phase);
			const std::vector<uint32_t>& Pixels = Video.FrameImage().Pixels;
			RequireTest(std::equal(End.Pixels.begin() + (ScreenY - 100) * Pitch,
							End.Pixels.begin() + (ScreenY + 30) * Pitch,
							Pixels.begin() + (ScreenY + Shift - 100) * Pitch),
				"lightning shield separated from character between ticks");
		}
	}

	Runtime.SetAt(Position, 0, PreviousX);
	Runtime.SetAt(Position, 1, PreviousY);
	Video.Reset();
}

void Engine::CheckMagic(GameValue Session, GameValue Hero)
{
	const int Slot = int(Field(Hero, FieldId::BattleActorUpgradeCategory));
	const GameValue Variant = Field(Hero, FieldId::StageDataVariantIndex);
	const GameValue Attributes = At(Field(Session, FieldId::ProgressDataHeroAttributes), Variant);
	const int Original = int(At(Attributes, 12));
	const GameValue Energy = Field(Hero, FieldId::BattleActorEnergy);
	const GameValue Stage = Field(Session, FieldId::AnimationLibraryStageIndex);
	const GameValue Counters = Field(Session, FieldId::SessionTablesCounters);
	const GameValue Charge = At(Counters, 6);
	const GameValue Balance = At(Energy, 0);
	SetAt(Counters, 6, 0);

	CombatSettings Free;
	Free.FreeMagic = true;
	ApplyCombat(Free);

	for (int Spell = 0; Spell < 9; ++Spell)
	{
		RequireTest(EditEquipment(TrainerField::Spell, Slot, 0, Spell), "switch spell");
		const int Group = Spell / 3;
		const GameValue Projectiles = At(Field(Hero, FieldId::BattleActorActionValues), Variant);
		RequireTest(At(Attributes, 1) == Spell && At(Attributes, 4) == Group && At(Attributes, 12) == Spell &&
				Length(Projectiles) == (Group == 0 ? (Spell + 1) * 5 : 1),
			"spell metadata or projectile pool");
		SetAt(Energy, 0, 0);
		ExerciseKey(Session, 'K');
		const GameValue Action = At(Field(Hero, FieldId::StageDataStateHistory), 0);
		RequireTest(Action ==
					(Group == 0          ? 13
							: Group == 1 ? 22
										 : 23) &&
				!EditEquipment(TrainerField::Spell, Slot, 0, Original),
			"cast at zero mana or active spell edit");
		ExerciseKey(Session, 0, 60);

		if (Group == 1)
		{
			const GameValue Floor = Field(Hero, FieldId::StageDataWorldY);
			ExerciseKey(Session, 'W', 4);
			RequireTest(Field(Hero, FieldId::StageDataWorldY) > Floor && At(At(Projectiles, 0), 0) == 1,
				"shield not active during jump");

			for (int Scale : {2, 4})
			{
				CheckShieldMotion(*this, Host.Video, Session, Hero, Scale);
			}

			ExerciseKey(Session, 0, 22);
			RequireTest(Field(Hero, FieldId::StageDataWorldY) == Floor && At(At(Projectiles, 0), 0) == 1,
				"shield not active on landing");
			// A shield can stay active indefinitely with zero drain. Re-equipping it dismisses it.
			GameSessionLogic::EquipItem(*this, Session, Slot);
		}
	}

	ApplyCombat({});
	RequireTest(EditEquipment(TrainerField::Spell, Slot, 0, Original), "restore original magic");
	SetField(Session, FieldId::AnimationLibraryStageIndex, 1);
	const GameValue Cost = GameSessionLogic::TierPercent(*this, Original);
	SetAt(Energy, 0, 0);
	RequireTest(Cost > 0 && !GameSessionLogic::TryCastMagic(*this, Session), "normal magic cost");
	ApplyCombat(Free);
	RequireTest(GameSessionLogic::TryCastMagic(*this, Session) && GameSessionLogic::TryCastMagic(*this, Session) &&
			At(Energy, 0) == 0 && !GameSessionLogic::TierBonus(*this, 8),
		"free cast, repeat and channel cost");
	SetAt(Counters, 6, -1);
	RequireTest(!GameSessionLogic::TryCastMagic(*this, Session), "magic bypassed lock");
	ApplyCombat({});
	SetAt(Counters, 6, 0);
	SetAt(Energy, 0, 100);
	RequireTest(GameSessionLogic::TryCastMagic(*this, Session) && At(Energy, 0) == 100 - Cost &&
			GameSessionLogic::TierBonus(*this, 8) > 0,
		"magic costs not restored");
	SetField(Session, FieldId::AnimationLibraryStageIndex, Stage);
	SetAt(Counters, 6, Charge);
	SetAt(Energy, 0, Balance);
	Host.Log(L"PASS all nine spell configurations, mana gates and all three shield levels at 2x and 4x");
}

void Engine::CheckMenuExit(GameValue Session)
{
	const GameValue Screen = Field(Session, FieldId::GameSessionScreen);
	ExerciseKey(Session, VK_ESCAPE);
	RequireTest(At(Screen, 0) == 2, "pause before exit");
	ExerciseKey(Session, 'S');
	ExerciseKey(Session, 'S');
	ExerciseKey(Session, 'J');
	RequireTest(At(Field(Session, FieldId::GameSessionMode), 0) == 38, "return to title command");
	ExerciseKey(Session, 0, 80);
	RequireTest(At(Screen, 0) == 1 && !Field(Canvas, FieldId::GameCanvasExitRequested), "return to title");
	ExerciseKey(Session, VK_ESCAPE);
	RequireTest(!Field(Canvas, FieldId::GameCanvasExitRequested), "exit needs confirmation");
	ExerciseKey(Session, VK_RETURN);
	RequireTest(Field(Canvas, FieldId::GameCanvasExitRequested) && !Failures, "confirm exit");
	Host.Log(L"PASS Esc pause, return to title and confirm exit");
}

void Engine::CheckStageExits(GameValue Session)
{
	const GameValue Hero = Field(Session, FieldId::GameSessionHero);
	const GameValue Position = Field(Session, FieldId::GameSessionPlayerPosition);
	const GameValue Mode = Field(Session, FieldId::GameSessionMode);
	const GameValue Screen = Field(Session, FieldId::GameSessionScreen);
	const GameValue Counters = Field(Session, FieldId::SessionTablesCounters);
	const GameValue Rooms = Field(Session, FieldId::ProgressDataPlayerLocations);

	// All eight boss rooms are two screens wide. Walk across their right edge.
	SetField(Hero, FieldId::StageDataWorldX, 2 * Field(Session, FieldId::AnimationLibraryViewWidth) - 2);
	SetField(Hero, FieldId::StageDataWorldY, Field(Session, FieldId::AnimationLibraryViewHeight) / 2);
	SetField(Hero, FieldId::StageDataFacing, 1);
	SetAt(Field(Hero, FieldId::StageDataStateHistory), 0, 1);
	SetAt(Position, 0, CanvasSize::Width);
	SetAt(Position, 1, 0);

	for (int Stage : {3, 7, 9, 11, 13, 16, 18, 21})
	{
		const int Room = Stage < 13 ? 2 : 6;
		SetAt(Mode, 0, 7);
		SetAt(Screen, 0, 0);
		SetField(Session, FieldId::GameSessionMenuOpen, 0);
		SetField(Session, FieldId::AnimationLibraryStageIndex, Stage);
		SetField(Session, FieldId::AnimationLibraryCameraLocation, Room);
		GameSessionLogic::UpdateCamera(*this, Session, Room);
		RequireTest(At(Mode, 0) == 34 && At(Screen, 0) == 0 &&
				Field(Session, FieldId::AnimationLibraryCameraLocation) == Room + 1 &&
				At(Counters, 17) == At(At(Rooms, Stage), Room * 4 + 1) + 1 && !At(Counters, 18) && !Failures,
			"boss exit did not transfer directly to the adjacent room");
	}

	Host.Log(L"PASS all eight boss exits go directly to stage transfer");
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
			ToString(Intern(GameMessages::HintHelpMenu)) ==
				(Controller ? L"A 暂停菜单    B 装备" : L"Esc 暂停菜单    L 装备") &&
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

void Engine::WriteTestCheckpoint(GameValue Session)
{
	const GameValue ScreenId = Field(Session, FieldId::GameSessionScreen);
	const GameValue Timer = Field(Session, FieldId::GameSessionDefeatState);
	SetAt(ScreenId, 0, 14);
	SetAt(Timer, 2, 1);
	GameSessionLogic::UpdateDialog(*this, Session);
	RequireTest(At(Field(Session, FieldId::SessionTablesCounters), 34) == 1, "checkpoint");
	SetAt(ScreenId, 0, 0);
	SetField(Session, FieldId::GameSessionDialogState, 0);
	SetField(Session, FieldId::GameSessionMenuOpen, 0);
}
