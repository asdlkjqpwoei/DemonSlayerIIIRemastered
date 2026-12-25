#include "ControlHints.h"
#include "Logic.h"

void ControlHints::DrawHud(Engine& Runtime, GameValue Canvas)
{
	const GameValue Session = Runtime.Field(Canvas, FieldId::GameCanvasSession);
	const GameValue Guide = Runtime.At(Runtime.Field(Session, FieldId::SessionTablesRewardRows), 0);
	const bool ShowGuide = Runtime.At(Guide, 3) >= Runtime.At(Guide, 2);
	const bool ShowShop = Runtime.At(Runtime.Field(Session, FieldId::SessionTablesInventory), 0) == 1;

	if (!ShowGuide && !ShowShop)
	{
		return;
	}

	const wchar_t* Label = ShowGuide && ShowShop ? GameMessages::HintHudBoth
		: ShowGuide                              ? GameMessages::GameCanvasDrawBattleHudLabel5
												 : GameMessages::GameCanvasDrawBattleHudLabel6;
	const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	const GameValue Font = Runtime.At(Runtime.Field(Canvas, FieldId::GameCanvasFonts), 0);
	const Wide Caption = Runtime.ToString(Runtime.Intern(Label));
	GameCanvasLogic::ConfigureFont(Runtime, RenderColors::Black, Font);
	Runtime.DrawTextRun(Graphics, Caption, CanvasSize::CenterX + 1, HintLayout::HudTop + 1, 17, HintLayout::HudWidth);
	Runtime.SetBrushColor(Graphics, RenderColors::White);
	Runtime.DrawTextRun(Graphics, Caption, CanvasSize::CenterX, HintLayout::HudTop, 17, HintLayout::HudWidth);
}

bool ControlHints::DrawMenuPart(
	Engine& Runtime, GameValue Canvas, GameValue Sheet, GameValue Region, GameValue Index, int X, int Y)
{
	// Model 27 has three kinds of phone labels. Only these regions are controls.
	// Keep the title art in the middle of each tab, excluding both printed digits.
	const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	const int Width = int(Runtime.At(Region, 3));
	const int Height = int(Runtime.At(Region, 4));

	if ((Index >= 1 && Index <= 7) || Index == 10)
	{
		constexpr int Edge = 17;
		// Model 27 places the five active titles off center to leave room for its old arrows.
		// Align each title to the lettering on the inactive strip (region 9).
		constexpr int TabOffsets[] = {7, 8, 6, 4, 4};
		const int Offset = Index >= 3 && Index <= 7 ? TabOffsets[Index - 3] : 0;
		Runtime.DrawRegion(Graphics,
			Sheet,
			Runtime.At(Region, 1) + Edge,
			Runtime.At(Region, 2),
			Width - Edge * 2,
			Height,
			0,
			X + Edge + Offset,
			Y,
			20);
		// The adjacent 40-pixel tabs share both edges. Keep navigation outside the entire strip.
		DrawKey(Runtime, Canvas, GameMessages::HintLeft, 10, Y + 21);
		DrawKey(Runtime, Canvas, GameMessages::HintRight, CanvasSize::Width - 10, Y + 21);
		return true;
	}

	if (Index >= 14 && Index <= 17)
	{
		constexpr const wchar_t* Directions[] = {
			GameMessages::HintLeft, GameMessages::HintUp, GameMessages::HintRight, GameMessages::HintDown};
		DrawKey(Runtime, Canvas, Directions[Index - 14], X + Width / 2, Y + Height / 2);
		return true;
	}

	// The old "press 5" animation split the sentence and the blinking digit into separate pieces.
	if (Index == 43)
	{
		DrawLabel(Runtime, Canvas, GameMessages::DialogueHint, X + Width / 2, Y + 2, RenderColors::RgbFDFFCA);
		return true;
	}

	if (Index >= 19 && Index <= 25)
	{
		Runtime.DrawRegion(Graphics, Sheet, Runtime.At(Region, 1), Runtime.At(Region, 2), Width, Height, 0, X, Y, 20);
		const bool ReturnButton = Index >= 24;
		DrawKey(Runtime,
			Canvas,
			ReturnButton ? GameMessages::HintBack : GameMessages::HintAccept,
			ReturnButton ? X - 8 : X + Width + 8,
			Y + 20);
		return true;
	}

	return Index == 44 || Index == 45;
}

void ControlHints::DrawTutorial(Engine& Runtime, GameValue Canvas, GameValue Pose, int X, int Y)
{
	// Model 32 stores two frames of each floating prompt. Its coin, phone digit and
	// explanatory words must be replaced as a unit, including the alternate magic key.
	constexpr const wchar_t* Labels[] = {GameMessages::HintMap,
		GameMessages::HintMap,
		GameMessages::HintJump,
		GameMessages::HintJump,
		GameMessages::HintAttack,
		GameMessages::HintAttack,
		GameMessages::HintCrouch,
		GameMessages::HintCrouch,
		GameMessages::HintCast,
		GameMessages::HintCast,
		GameMessages::HintDodge,
		GameMessages::HintDoubleJump,
		nullptr,
		nullptr,
		GameMessages::HintInteract,
		GameMessages::HintInteract};

	if (Pose < 0 || Pose >= GameValue(std::size(Labels)) || !Labels[Pose])
	{
		return;
	}

	const int Top = std::clamp(Y - 7, HintLayout::StageTop, HintLayout::StageBottom - 14);
	DrawLabel(Runtime, Canvas, Labels[Pose], X, Top, RenderColors::RgbFFD900);
}

void ControlHints::DrawKey(Engine& Runtime, GameValue Canvas, const wchar_t* Token, int CenterX, int CenterY)
{
	const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	const GameValue Font = Runtime.At(Runtime.Field(Canvas, FieldId::GameCanvasFonts), 0);
	const GameValue Label = Runtime.Intern(Token);
	const int Width = std::max(15, int(Runtime.MeasureText(Font, Label)) + 4);
	const int Height = HintLayout::KeyHeight;
	const int X = std::clamp(CenterX - Width / 2, 1, CanvasSize::Width - Width - 1);
	const int Y = std::clamp(CenterY - Height / 2, 1, CanvasSize::Height - Height - 1);
	const GameValue Previous = Runtime.BrushColor(Graphics);
	Runtime.SetBrushFont(Graphics, Font);
	Runtime.SetBrushColor(Graphics, RenderColors::Black);
	Runtime.FillRectangle(Graphics, X - 1, Y + 1, Width + 2, Height);
	Runtime.SetBrushColor(Graphics, HintLayout::KeyBorder);
	Runtime.FillRectangle(Graphics, X, Y, Width, Height);
	Runtime.SetBrushColor(Graphics, HintLayout::KeyBackground);
	Runtime.FillRectangle(Graphics, X + 1, Y + 1, Width - 2, Height - 2);
	Runtime.SetBrushColor(Graphics, RenderColors::RgbFDFFCA);
	Runtime.DrawTextLine(Graphics, Label, X + Width / 2, Y + Height / 2, 3);
	Runtime.SetBrushColor(Graphics, Previous);
}

void ControlHints::DrawLabel(
	Engine& Runtime, GameValue Canvas, const wchar_t* Template, int CenterX, int Top, int Color)
{
	const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	const GameValue Font = Runtime.At(Runtime.Field(Canvas, FieldId::GameCanvasFonts), 0);
	const GameValue Label = Runtime.Intern(Template);
	const int Half = int(Runtime.MeasureText(Font, Label)) / 2 + HintLayout::StageMargin;

	if (Half > CanvasSize::CenterX)
	{
		GameCanvasLogic::ConfigureFont(Runtime, Color, Font);
		Runtime.DrawTextRun(Graphics,
			Runtime.ToString(Label),
			CanvasSize::CenterX,
			Top,
			17,
			CanvasSize::Width - 2 * HintLayout::StageMargin);
		return;
	}

	const int Center = std::clamp(CenterX, Half, CanvasSize::Width - Half);
	GameCanvasLogic::DrawOutlinedText(Runtime, Label, Center, Top, 17, Graphics, Font, Color, RenderColors::Black);
}
