#include "Logic.h"
#include "ControlHints.h"
#include "TextLayout.h"
#include "Symbols.h"
#include "IntegerMath.h"

void GameCanvasLogic::DrawActorPose(Engine& Runtime,
	GameValue Canvas,
	GameValue Actor,
	GameValue Atlases,
	GameValue Regions,
	GameValue Poses,
	GameValue Animations,
	GameValue CameraX,
	GameValue CameraY)
{
	GameValue* Live[] = {&Canvas, &Actor, &Atlases, &Regions, &Poses, &Animations};
	Frame Scope(Runtime, Canvas, __FUNCTION__, Live);

	GameValue Model = Runtime.Field(Actor, FieldId::StageDataModelIndex);

	if (Model >= 1 && Model < 26)
	{
		Runtime.Check(Actor, Kind::EnemyActor);

		if (!Runtime.Field(Actor, FieldId::BattleActorPoseVisible))
		{
			return;
		}
	}

	GameValue FrameIndex = Runtime.Field(Actor, FieldId::StageDataFrameIndex);
	GameValue Action = Runtime.At(Runtime.Field(Actor, FieldId::StageDataActionState), 0);
	GameValue Sequence = Runtime.At(Runtime.At(Animations, Model), Action);
	GameValue PoseIndex = Runtime.At(Runtime.At(Sequence, FrameIndex), 1);

	if (Model == 32)
	{
		ControlHints::DrawTutorial(Runtime,
			Canvas,
			PoseIndex,
			int(Runtime.Field(Actor, FieldId::StageDataWorldX) - CameraX),
			int(290 + CameraY - Runtime.Field(Actor, FieldId::StageDataWorldY)));
		return;
	}

	GameValue Parts = Runtime.At(Runtime.At(Poses, Model), PoseIndex);
	Scope.SetAnchor({Actor,
		Action,
		Runtime.Field(Actor, FieldId::StageDataFacing),
		Runtime.Field(Actor, FieldId::StageDataWorldX) - CameraX,
		290 + CameraY - Runtime.Field(Actor, FieldId::StageDataWorldY),
		false,
		Model >= 26 ? SpriteMotion::Effect : SpriteMotion::Rigid});
	OrderedCall(GameCanvasLogic::DrawSpriteParts,
		Runtime,
		{Canvas,
			Runtime.At(Atlases, Model),
			Parts,
			Runtime.Field(Actor, FieldId::StageDataWorldX),
			Runtime.Field(Actor, FieldId::StageDataWorldY),
			Runtime.At(Regions, Model),
			Runtime.Field(Actor, FieldId::StageDataFacing),
			CameraX,
			CameraY,
			0,
			30,
			CanvasSize::Width,
			260});

	if (Model >= 0 && Model < 26 && Action == 0)
	{
		const int Duration = int(Runtime.At(Runtime.At(Sequence, FrameIndex), 0));
		const int Elapsed = int(Runtime.Field(Actor, FieldId::StageDataFramePhase));
		Runtime.RecordPose(Actor, {Sequence, int(FrameIndex), Elapsed, std::max(0, Duration - 1)});
	}
}

void GameCanvasLogic::DrawSpriteParts(Engine& Runtime,
	GameValue Self,
	GameValue Sheets,
	GameValue Parts,
	GameValue ActorX,
	GameValue ActorY,
	GameValue Regions,
	GameValue TransformMode,
	GameValue CameraX,
	GameValue CameraY,
	GameValue,
	GameValue Top,
	GameValue,
	GameValue Height)
{
	bool Mirrored = TransformMode == 2;

	GameValue* Live[] = {&Sheets, &Parts, &Regions};
	Frame Scope(Runtime, Self, __FUNCTION__, Live);

	GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	Runtime.SetClip(Graphics, 0, Top, LayoutRules::GameCanvasDrawSpritePartsSetClipBoxWidth, Height);

	const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
	const GameValue Frames = Runtime.Field(Session, FieldId::AnimationLibraryModelFrames);
	const bool Menu = Frames && Runtime.Length(Frames) > 27 && Regions == Runtime.At(Frames, 27);

	// Each part stores a region index, two offsets and a transform. Regions refer to atlas pixels.
	for (GameValue Index = 0; Index < Runtime.Length(Parts); ++Index)
	{
		GameValue Part = Runtime.At(Parts, Index);
		GameValue Region = Runtime.At(Regions, Runtime.At(Part, 0));
		GameValue Transform = Runtime.At(Part, 3);

		if (Mirrored)
		{
			Transform =
				Runtime.At(Runtime.Static(Kind::DrawingContext, Shared::DrawingContextMirroredTransforms), Transform);
		}

		bool SwapAxes = Transform != 0 && Transform != 2 && Transform != 4 && Transform != 6;
		GameValue Width = Runtime.At(Region, SwapAxes ? 4 : 3);
		GameValue PartHeight = Runtime.At(Region, SwapAxes ? 3 : 4);
		GameValue OffsetX = Runtime.At(Part, 1);
		GameValue WorldX =
			Mirrored ? IntMath::Subtract(ActorX, IntMath::Add(OffsetX, Width)) : IntMath::Add(ActorX, OffsetX);
		GameValue X = IntMath::Subtract(WorldX, CameraX);
		GameValue AboveFloor = IntMath::Subtract(IntMath::Subtract(ActorY, Runtime.At(Part, 2)), CameraY);
		GameValue Y = IntMath::Add(IntMath::Subtract(Height, AboveFloor), Top);

		if (!DrawingContextLogic::Intersects(Runtime,
				X,
				Y,
				Width,
				PartHeight,
				-Rendering::MaximumEffectTravel,
				Top - Rendering::MaximumEffectTravel,
				CanvasSize::Width + 2 * Rendering::MaximumEffectTravel,
				Height + 2 * Rendering::MaximumEffectTravel))
		{
			continue;
		}

		GameValue Sheet = Runtime.At(Sheets, Runtime.At(Region, 0));

		if (Menu && ControlHints::DrawMenuPart(Runtime, Self, Sheet, Region, Runtime.At(Part, 0), int(X), int(Y)))
		{
			continue;
		}

		OrderedCall(DrawingContextLogic::Render,
			Runtime,
			{Graphics,
				Sheet,
				X,
				Y,
				20,
				Transform,
				Runtime.At(Region, 1),
				Runtime.At(Region, 2),
				Runtime.At(Region, 3),
				Runtime.At(Region, 4)});
	}
}

void GameCanvasLogic::HideNotify(Engine& Runtime, GameValue Self)
{
	GameValue* Live[] = {&Self};
	Frame Scope(Runtime, Self, __FUNCTION__, Live);

	GameSessionLogic::PauseForHiddenCanvas(Runtime, Runtime.Field(Self, FieldId::GameCanvasSession));
}

void GameCanvasLogic::InitializeGameCanvas(Engine& Runtime, GameValue Self, GameValue SlayerApp)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::GameCanvasScreenArea, Runtime.Array(Kind::ArrayOfInt, 4));
	Runtime.SetField(Self, FieldId::GameCanvasMapAnimation, 2);
	Runtime.SetField(Self, FieldId::GameCanvasHelpHeight, 0);
	Runtime.SetField(Self, FieldId::GameCanvasHudWidth, 0);
	Runtime.SetField(Self, FieldId::GameCanvasFonts, Runtime.Static(Kind::DrawingContext, Shared::DrawingContextFonts));
	Runtime.SetField(Self, FieldId::GameCanvasExitRequested, 0);
	Runtime.SetField(Self, FieldId::GameCanvasHudHeight, 0);
	Runtime.SetField(
		Self, FieldId::GameCanvasOverwriteLayout, Runtime.LoadTable(GameTables::GameCanvasOverwriteLayout));
	Runtime.SetField(
		Self, FieldId::GameCanvasConfirmationLayout, Runtime.LoadTable(GameTables::GameCanvasConfirmationLayout));
	Runtime.SetField(Self, FieldId::GameCanvasTrainingText, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
	Runtime.SetField(Self, FieldId::GameCanvasClipOrigin, Runtime.LoadTable(GameTables::GameCanvasClipOrigin));
	Runtime.SetField(Self, FieldId::GameCanvasClipSize, Runtime.LoadTable(GameTables::GameCanvasClipSize));
	Runtime.SetField(Self, FieldId::GameCanvasInitialFrame, 0);
	Runtime.SetField(Self, FieldId::GameCanvasScoreCursor, 0);
	Runtime.SetField(Self, FieldId::GameCanvasApplication, SlayerApp);
	const GameValue GameSession = Runtime.New(Kind::GameSession);
	GameSessionLogic::InitializeGameSession(Runtime, GameSession, Self);
	Runtime.SetField(Self, FieldId::GameCanvasSession, GameSession);
	const GameValue Thread = Runtime.New(Kind::Thread);
	Runtime.BindGameLoop(Thread, Self);
	Runtime.StartGameLoop(Thread);
	Runtime.SetField(Self,
		FieldId::GameCanvasCharacterWidth,
		DrawingContextLogic::CharacterWidth(Runtime, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0)));
	Runtime.SetField(Self,
		FieldId::GameCanvasLineHeight,
		Runtime.FontHeight(Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0)));
}

void GameCanvasLogic::KeyPressed(Engine& Runtime, GameValue Self, GameValue Key)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);

	GameSessionLogic::PressKey(Runtime, Session, Key);
	GameSessionLogic::SetKeyState(Runtime, Session, Key, 1);
}

void GameCanvasLogic::KeyReleased(Engine& Runtime, GameValue Self, GameValue Key)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);

	GameSessionLogic::ReleaseKey(Runtime, Session);
	GameSessionLogic::SetKeyState(Runtime, Session, Key, 0);
}

void GameCanvasLogic::Paint(Engine& Runtime, GameValue Self, GameValue Canvas)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetStatic(Kind::GameCanvas, Shared::GameCanvasGraphics, Canvas);

	if (Canvas == 0)
	{
		return;
	}

	Runtime.SetClip(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
		0,
		0,
		LayoutRules::GameCanvasPaintSetClipBoxWidth,
		LayoutRules::GameCanvasPaintSetClipBoxHeight);
	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::Black);
	Runtime.FillRectangle(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
		0,
		0,
		LayoutRules::GameCanvasPaintFillRectangleBoxWidth,
		LayoutRules::GameCanvasPaintFillRectangleBoxHeight);
	GameSessionLogic::Paint(Runtime, Runtime.Field(Self, FieldId::GameCanvasSession));
}

void GameCanvasLogic::Render(Engine& Runtime,
	GameValue Canvas,
	GameValue Text,
	GameValue Color,
	GameValue Left,
	GameValue Top,
	GameValue LineStep,
	GameValue MaxWidth,
	GameValue Font,
	GameValue Bottom)
{
	Frame Scope(Runtime, Kind::GameCanvas, __FUNCTION__);
	Runtime.SetClip(
		Canvas, 0, 0, LayoutRules::GameCanvasRenderSetClipBoxWidth, LayoutRules::GameCanvasRenderSetClipBoxHeight);
	const int Width = int(std::min<GameValue>(MaxWidth, CanvasSize::Width - Left));
	const std::vector<TextRow> Rows = TextLayout::Wrap(Runtime, Font, Runtime.ToString(Text), Color, Width);
	int Step = int(LineStep);

	if (Rows.size() > 1)
	{
		const int Available = int(Bottom - Top - Runtime.FontHeight(Font));
		Step = std::min(Step, std::max(int(Runtime.FontHeight(Font)), Available / (int(Rows.size()) - 1)));
	}

	TextLayout::Draw(Runtime, Canvas, Font, Rows, int(Left), int(Top), Step);
}

void GameCanvasLogic::RequestExit(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::GameCanvasExitRequested, 1);
	Runtime.SetField(Self, FieldId::GameCanvasSuspended, 1);
}

void GameCanvasLogic::Run(Engine& Runtime, GameValue Canvas)
{
	GameValue* Live[] = {&Canvas};
	Frame Scope(Runtime, Canvas, __FUNCTION__, Live);

	while (!Runtime.Field(Canvas, FieldId::GameCanvasExitRequested))
	{
		if (Runtime.Field(Canvas, FieldId::GameCanvasSuspended))
		{
			Runtime.WaitForTick(Runtime.GameTime(), 16);
			continue;
		}

		GameValue Session = Runtime.Field(Canvas, FieldId::GameCanvasSession);
		GameValue Started = Runtime.GameTime();
		GameSessionLogic::ProcessInput(Runtime, Session);

		Runtime.PresentCanvas(Canvas);

		// The current scene owns its tick length. Read it after updating the game.
		Runtime.WaitForTick(Started, Runtime.Field(Session, FieldId::SessionTablesTickMilliseconds));
	}

	GameValue App = Runtime.Field(Canvas, FieldId::GameCanvasApplication);
	SlayerAppLogic::DestroyApp(Runtime, App, 1);
	Runtime.ExitGame(App);
}

void GameCanvasLogic::ShowNotify(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameSessionLogic::ResumeCanvas(Runtime, Runtime.Field(Self, FieldId::GameCanvasSession));
}
