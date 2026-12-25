#include "Logic.h"
#include "ControlHints.h"
#include "TextLayout.h"
#include "Symbols.h"
#include "IntegerMath.h"

void GameCanvasLogic::ConfigureFont(Engine& Runtime, GameValue FontSize, GameValue Font)
{
	Frame Scope(Runtime, Kind::GameCanvas, __FUNCTION__);

	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), FontSize);
	Runtime.SetBrushFont(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), Font);
	Runtime.SetClip(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
		0,
		0,
		LayoutRules::GameCanvasConfigureFontSetClipBoxWidth,
		LayoutRules::GameCanvasConfigureFontSetClipBoxHeight);
}

void GameCanvasLogic::DrawBattleHud(Engine& Runtime,
	GameValue Self,
	GameValue ImageRows,
	GameValue HeroStats,
	GameValue DrawBattleHudCode,
	GameValue DrawBattleHudData,
	GameValue ModelFrames,
	GameValue ModelFrameGroups)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetClip(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
		0,
		0,
		LayoutRules::GameCanvasDrawBattleHudSetClipBoxWidth,
		LayoutRules::GameCanvasDrawBattleHudSetClipBoxHeight);
	const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	Runtime.SetBrushFont(Graphics, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	GameCanvasLogic::FillRectangle(Runtime,
		0,
		0,
		LayoutRules::GameCanvasDrawBattleHudFillRectangleWidth,
		LayoutRules::GameCanvasDrawBattleHudFillRectangleHeight,
		RenderColors::Black);
	GameCanvasLogic::FillRectangle(Runtime,
		0,
		LayoutRules::GameCanvasDrawBattleHudFillRectangleY,
		LayoutRules::GameCanvasDrawBattleHudFillRectangleWidth,
		LayoutRules::GameCanvasDrawBattleHudFillRectangleHeight,
		RenderColors::Black);
	const GameValue HealthEntry = Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorHealth), 0);
	GameCanvasLogic::DrawProgressBar(Runtime,
		Self,
		LayoutRules::GameCanvasDrawBattleHudProgressBarLeft,
		LayoutRules::GameCanvasDrawBattleHudProgressBarTop,
		LayoutRules::GameCanvasDrawBattleHudProgressBarWidth,
		7,
		HealthEntry,
		Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorHealth), 1),
		RenderColors::RgbA40000,
		RenderColors::RgbEA361A);
	const GameValue EnergyEntry = Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorEnergy), 0);
	GameCanvasLogic::DrawProgressBar(Runtime,
		Self,
		LayoutRules::GameCanvasDrawBattleHudProgressBarLeftStep2,
		LayoutRules::GameCanvasDrawBattleHudProgressBarTopStep2,
		LayoutRules::GameCanvasDrawBattleHudProgressBarWidthStep2,
		7,
		EnergyEntry,
		Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorEnergy), 1),
		30121,
		RenderColors::Rgb00B5FF);
	const GameValue HealthEntry2 = Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorHealth), 0);

	if (HealthEntry2 <
		Runtime.Divide(IntMath::ShiftLeft(Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorHealth), 1), 1), 5))
	{
		const GameValue HudHeight = IntMath::Add(Runtime.Field(Self, FieldId::GameCanvasHudHeight), 1);
		Runtime.SetField(Self, FieldId::GameCanvasHudHeight, HudHeight);
		const GameValue HudHeight2 = HudHeight > 1 ? 0 : Runtime.Field(Self, FieldId::GameCanvasHudHeight);
		Runtime.SetField(Self, FieldId::GameCanvasHudHeight, HudHeight2);

		if (Runtime.Remainder(Runtime.Field(Self, FieldId::GameCanvasHudHeight), 2) == 0)
		{
			const GameValue ScaledHeroStats =
				IntMath::Multiply(119, Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorHealth), 0));
			GameCanvasLogic::FillRectangle(Runtime,
				LayoutRules::GameCanvasDrawBattleHudFillRectangleX,
				LayoutRules::GameCanvasDrawBattleHudFillRectangleYStep2,
				Runtime.Divide(ScaledHeroStats, Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorHealth), 1)),
				LayoutRules::GameCanvasDrawBattleHudFillRectangleHeightStep2,
				RenderColors::White);
		}
	}

	if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesCounters), 6) >
			0 &&
		Runtime.Remainder(
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesCounters), 6),
			2) == 0)
	{
		const GameValue ScaledHeroStats =
			IntMath::Multiply(112, Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorEnergy), 0));
		GameCanvasLogic::FillRectangle(Runtime,
			LayoutRules::GameCanvasDrawBattleHudFillRectangleXStep2,
			LayoutRules::GameCanvasDrawBattleHudFillRectangleYStep3,
			Runtime.Divide(ScaledHeroStats, Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorEnergy), 1)),
			LayoutRules::GameCanvasDrawBattleHudFillRectangleHeightStep2,
			RenderColors::White);
	}

	const GameValue ImageRow = Runtime.At(ImageRows, 26);
	const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 26), 0);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow,
		ModelFrameGroupsEntry,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 26),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawBattleHudSpritePartsHeight);
	GameCanvasLogic::DrawDigits(Runtime,
		Self,
		ImageRows,
		26,
		LayoutRules::GameCanvasDrawBattleHudDigitsLeft,
		Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorHealth), 0),
		200,
		2,
		LayoutRules::GameCanvasDrawBattleHudDigitsSpacing,
		1,
		ModelFrames,
		ModelFrameGroups);
	GameCanvasLogic::DrawDigits(Runtime,
		Self,
		ImageRows,
		26,
		LayoutRules::GameCanvasDrawBattleHudDigitsLeft,
		Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorHealth), 1),
		209,
		2,
		LayoutRules::GameCanvasDrawBattleHudDigitsSpacing,
		0,
		ModelFrames,
		ModelFrameGroups);
	GameCanvasLogic::DrawDigits(Runtime,
		Self,
		ImageRows,
		26,
		LayoutRules::GameCanvasDrawBattleHudDigitsLeft,
		Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorEnergy), 0),
		190,
		12,
		LayoutRules::GameCanvasDrawBattleHudDigitsSpacing,
		1,
		ModelFrames,
		ModelFrameGroups);
	GameCanvasLogic::DrawDigits(Runtime,
		Self,
		ImageRows,
		26,
		LayoutRules::GameCanvasDrawBattleHudDigitsLeft,
		Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorEnergy), 1),
		199,
		12,
		LayoutRules::GameCanvasDrawBattleHudDigitsSpacing,
		0,
		ModelFrames,
		ModelFrameGroups);
	GameCanvasLogic::DrawDigits(Runtime,
		Self,
		ImageRows,
		26,
		LayoutRules::GameCanvasDrawBattleHudDigitsLeft,
		Runtime.At(Runtime.Field(HeroStats, FieldId::HeroStatsWallet), 0),
		177,
		23,
		LayoutRules::GameCanvasDrawBattleHudDigitsSpacing,
		1,
		ModelFrames,
		ModelFrameGroups);
	const GameValue ImageRow2 = Runtime.At(ImageRows, 26);
	const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 26), 4);
	const GameValue AdjustedHeroStats = IntMath::Subtract(173,
		IntMath::Multiply(IntMath::Subtract(DrawingContextLogic::DigitCount(Runtime,
												Runtime.At(Runtime.Field(HeroStats, FieldId::HeroStatsWallet), 0)),
							  1),
			6));
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow2,
		ModelFrameGroupsEntry2,
		AdjustedHeroStats,
		299,
		Runtime.At(ModelFrames, 26),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawBattleHudSpritePartsHeight);
	GameCanvasLogic::DrawDigits(Runtime,
		Self,
		ImageRows,
		26,
		LayoutRules::GameCanvasDrawBattleHudDigitsLeft,
		Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorProgressValues), 0),
		82,
		23,
		LayoutRules::GameCanvasDrawBattleHudDigitsSpacing,
		0,
		ModelFrames,
		ModelFrameGroups);
	const GameValue FindHealingItem =
		GameSessionLogic::FindHealingItem(Runtime, Runtime.Field(Self, FieldId::GameCanvasSession));
	GameValue Index = 0;

	switch (int(FindHealingItem))
	{
		case -1:
		{
			Index = 18;
			break;
		}
		case 12:
		{
			Index = 18;
			break;
		}
		case 13:
		{
			Index = 19;
			break;
		}
		case 14:
		{
			Index = 20;
			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue ImageRow3 = Runtime.At(ImageRows, 26);
	const GameValue ModelFrameGroupsEntry3 = Runtime.At(Runtime.At(ModelFrameGroups, 26), Index);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow3,
		ModelFrameGroupsEntry3,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 26),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawBattleHudSpritePartsHeight);
	const GameValue Matches = FindHealingItem >= 0;
	const GameValue DrawBattleHudPart = 26;
	const GameValue DrawBattleHudPart2 = 23;

	GameValue SessionEntry = 0;

	if (Matches == 0)
	{
		SessionEntry = Runtime.At(
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesInventory), 12);
	}
	else
	{
		SessionEntry =
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesInventory),
				FindHealingItem);
	}

	GameCanvasLogic::DrawDigits(Runtime,
		Self,
		ImageRows,
		DrawBattleHudPart,
		DrawBattleHudPart2,
		SessionEntry,
		215,
		26,
		LayoutRules::GameCanvasDrawBattleHudDigitsSpacingStep2,
		0,
		ModelFrames,
		ModelFrameGroups);
	const GameValue FindManaItem =
		GameSessionLogic::FindManaItem(Runtime, Runtime.Field(Self, FieldId::GameCanvasSession));

	switch (int(FindManaItem))
	{
		case -1:
		{
			Index = 21;
			break;
		}
		case 15:
		{
			Index = 21;
			break;
		}
		case 16:
		{
			Index = 22;
			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue ImageRow4 = Runtime.At(ImageRows, 26);
	const GameValue ModelFrameGroupsEntry4 = Runtime.At(Runtime.At(ModelFrameGroups, 26), Index);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow4,
		ModelFrameGroupsEntry4,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 26),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawBattleHudSpritePartsHeight);
	const GameValue Matches2 = FindManaItem >= 0;
	const GameValue DrawBattleHudPart3 = 26;
	const GameValue DrawBattleHudPart4 = 23;

	GameValue SessionEntry2 = 0;

	if (Matches2 == 0)
	{
		SessionEntry2 = Runtime.At(
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesInventory), 15);
	}
	else
	{
		SessionEntry2 =
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesInventory),
				FindManaItem);
	}

	GameCanvasLogic::DrawDigits(Runtime,
		Self,
		ImageRows,
		DrawBattleHudPart3,
		DrawBattleHudPart4,
		SessionEntry2,
		215,
		44,
		LayoutRules::GameCanvasDrawBattleHudDigitsSpacingStep2,
		0,
		ModelFrames,
		ModelFrameGroups);

	if (Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::AnimationLibraryStageIndex) == 6 ||
		Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::AnimationLibraryStageIndex) == 14 ||
		Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::AnimationLibraryStageIndex) == 19)
	{
		const GameValue SessionEntry5 = GameCanvasLogic::SplitTime(Runtime,
			Self,
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesCounters), 51));
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel));
		const GameValue TextBuilder2 = Runtime.AppendNumber(TextBuilder, Runtime.At(SessionEntry5, 1));
		const GameValue TextBuilder3 =
			Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel2));
		const GameValue TextBuilder4 = Runtime.AppendNumber(TextBuilder3, Runtime.At(SessionEntry5, 2));
		const GameValue Text = Runtime.FinishText(
			Runtime.AppendText(TextBuilder4, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel3)));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text,
			LayoutRules::GameCanvasDrawBattleHudStringLeft,
			LayoutRules::GameCanvasDrawBattleHudStringTop,
			20,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	}

	if (Runtime.At(
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesCounters), 22) >= 0 &&
		(Runtime.Field(
			 Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionEnemies), 0),
			 FieldId::StageDataModelIndex) == 17 ||
			Runtime.Field(
				Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionEnemies), 0),
				FieldId::StageDataModelIndex) == 18 ||
			Runtime.Field(
				Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionEnemies), 0),
				FieldId::StageDataModelIndex) == 19 ||
			Runtime.Field(
				Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionEnemies), 0),
				FieldId::StageDataModelIndex) == 16))
	{
		const GameValue SessionEntry5 = GameCanvasLogic::SplitTime(Runtime,
			Self,
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionEnemyCounter));
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel4));
		const GameValue TextBuilder2 = Runtime.AppendNumber(TextBuilder, Runtime.At(SessionEntry5, 1));
		const GameValue TextBuilder3 =
			Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel2));
		const GameValue TextBuilder4 = Runtime.AppendNumber(TextBuilder3, Runtime.At(SessionEntry5, 2));
		const GameValue Text = Runtime.FinishText(
			Runtime.AppendText(TextBuilder4, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel3)));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text,
			LayoutRules::GameCanvasDrawBattleHudStringLeft,
			LayoutRules::GameCanvasDrawBattleHudStringTop,
			20,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	}

	const GameValue DrawBattleHudCells = Runtime.LoadTable(GameTables::GameCanvasDrawBattleHudCells);

	if (DrawBattleHudCode >= 0 &&
		Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionEnemies) != 0 &&
		Runtime.Length(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionEnemies)) > 0)
	{
		const GameValue AdjustedByteTables =
			IntMath::Subtract(Runtime.At(Runtime.At(Runtime.At(DrawBattleHudData, DrawBattleHudCode), 1), 1), 12);
		const GameValue SessionEntry3 = Runtime.At(
			Runtime.Field(
				Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionEnemies), 0),
				FieldId::BattleActorHealth),
			0);
		GameCanvasLogic::DrawProgressBar(Runtime,
			Self,
			LayoutRules::GameCanvasDrawBattleHudProgressBarLeftStep3,
			LayoutRules::GameCanvasDrawBattleHudProgressBarTopStep3,
			LayoutRules::GameCanvasDrawBattleHudProgressBarWidthStep3,
			7,
			SessionEntry3,
			Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
													FieldId::GameSessionEnemies),
										 0),
						   FieldId::BattleActorHealth),
				1),
			RenderColors::RgbA40000,
			RenderColors::RgbEA361A);
		const GameValue ImageRow5 = Runtime.At(ImageRows, 26);
		const GameValue ShortTables2 = Runtime.At(ModelFrameGroups, 26);
		const GameValue ShortTable = Runtime.At(ShortTables2, Runtime.At(DrawBattleHudCells, AdjustedByteTables));
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow5,
			ShortTable,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 26),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawBattleHudSpritePartsHeight);
		return;
	}

	const GameValue HudValueEntry = Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorHudValues), 0);
	GameCanvasLogic::DrawProgressBar(Runtime,
		Self,
		LayoutRules::GameCanvasDrawBattleHudProgressBarLeftStep4,
		LayoutRules::GameCanvasDrawBattleHudProgressBarTopStep4,
		LayoutRules::GameCanvasDrawBattleHudProgressBarWidthStep4,
		7,
		HudValueEntry,
		Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorHudValues), 1),
		24084,
		RenderColors::Rgb4E9100);

	if (Runtime.Field(HeroStats, FieldId::BattleActorUpgradeIndex) >= 4)
	{
		GameCanvasLogic::DrawProgressBar(Runtime,
			Self,
			LayoutRules::GameCanvasDrawBattleHudProgressBarLeftStep5,
			LayoutRules::GameCanvasDrawBattleHudProgressBarTopStep4,
			LayoutRules::GameCanvasDrawBattleHudProgressBarWidthStep4,
			7,
			LayoutRules::GameCanvasDrawBattleHudProgressBarHeight,
			1,
			RenderColors::RgbC96800,
			RenderColors::RgbEBA600);
	}
	else
	{
		const GameValue Session2 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesHudValues);
		const GameValue UpgradeCategoryEntry =
			Runtime.At(Session2, Runtime.Field(HeroStats, FieldId::BattleActorUpgradeCategory));
		const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
		const GameValue VariantIndex = Runtime.Field(HeroStats, FieldId::StageDataVariantIndex);
		GameCanvasLogic::DrawProgressBar(Runtime,
			Self,
			LayoutRules::GameCanvasDrawBattleHudProgressBarLeftStep5,
			LayoutRules::GameCanvasDrawBattleHudProgressBarTopStep4,
			LayoutRules::GameCanvasDrawBattleHudProgressBarWidthStep4,
			7,
			UpgradeCategoryEntry,
			GameSessionLogic::ScaleByColor(
				Runtime, Session, VariantIndex, Runtime.Field(HeroStats, FieldId::BattleActorUpgradeIndex)),
			RenderColors::RgbC96800,
			RenderColors::RgbEBA600);
	}

	const GameValue ImageRow6 = Runtime.At(ImageRows, 26);
	const GameValue ModelFrameGroupsEntry5 = Runtime.At(Runtime.At(ModelFrameGroups, 26), 2);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow6,
		ModelFrameGroupsEntry5,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 26),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawBattleHudSpritePartsHeight);
	ControlHints::DrawHud(Runtime, Self);

	if (Runtime.At(
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesCounters), 97) != 1)
	{
		return;
	}

	const GameValue HudWidth = IntMath::Add(Runtime.Field(Self, FieldId::GameCanvasHudWidth), 1);
	Runtime.SetField(Self, FieldId::GameCanvasHudWidth, HudWidth);
	const GameValue HudWidth2 = HudWidth > 3 ? 0 : Runtime.Field(Self, FieldId::GameCanvasHudWidth);
	Runtime.SetField(Self, FieldId::GameCanvasHudWidth, HudWidth2);

	if (Runtime.Field(Self, FieldId::GameCanvasHudWidth) <= 0)
	{
		return;
	}

	const GameValue Text3 = Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel7);
	const GameValue LineHeight = IntMath::Subtract(128, Runtime.Field(Self, FieldId::GameCanvasLineHeight));
	const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	GameCanvasLogic::DrawOutlinedText(Runtime,
		Text3,
		LayoutRules::GameCanvasDrawBattleHudOutlinedTextLeft,
		LineHeight,
		17,
		Graphics2,
		Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0),
		RenderColors::RgbFFD900,
		0);
}

void GameCanvasLogic::DrawCenteredImage(Engine& Runtime, GameValue ImageRows, GameValue CenterX, GameValue CenterY)
{
	Frame Scope(Runtime, Kind::GameCanvas, __FUNCTION__);

	const GameValue ScaledImageRows = Runtime.Divide(
		IntMath::Subtract(CanvasSize::Width, Runtime.BitmapWidth(Runtime.At(Runtime.At(ImageRows, 34), 0))), 2);
	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::RgbD84000);
	const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	const GameValue AdjustedScaledImageRows = IntMath::Add(ScaledImageRows, 40);
	Runtime.FillRectangle(Graphics,
		AdjustedScaledImageRows,
		LayoutRules::GameCanvasDrawCenteredImageFillRectangleOriginY,
		Runtime.Divide(IntMath::Multiply(CenterX, LayoutRules::GameCanvasDrawCenteredImageCenterXOffset), CenterY),
		LayoutRules::GameCanvasDrawCenteredImageFillRectangleBoxHeight);
	const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	Runtime.DrawImage(Graphics2,
		Runtime.At(Runtime.At(ImageRows, 34), 0),
		ScaledImageRows,
		LayoutRules::GameCanvasDrawCenteredImageImageAnchorY,
		20);
}

void GameCanvasLogic::DrawClippedArea(Engine& Runtime,
	GameValue Self,
	GameValue InClipX,
	GameValue InClipY,
	GameValue Width,
	GameValue Height,
	GameValue Left,
	GameValue Top,
	GameValue Text,
	GameValue Anchor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ClipX = Runtime.ClipX(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics));
	const GameValue ClipY = Runtime.ClipY(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics));
	const GameValue ClipWidth = Runtime.ClipWidth(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics));
	const GameValue ClipHeight = Runtime.ClipHeight(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics));
	const GameValue Color = Runtime.BrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics));
	Runtime.SetClip(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), InClipY, Width, Height, Left);
	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), Anchor);

	if (InClipX == 0)
	{
		const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		const GameValue Font = Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0);
		const std::vector<TextRow> Rows = TextLayout::Wrap(Runtime, Font, Runtime.ToString(Text), Anchor, int(Height));
		const int RowHeight = int(Runtime.FontHeight(Font));
		const int Y = int(Width) + std::max(0, (int(Left) - int(Rows.size()) * RowHeight) / 2);
		TextLayout::Draw(Runtime, Graphics, Font, Rows, int(InClipY), Y, RowHeight, int(Height));
	}
	else
	{
		if (InClipX == 1)
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue AdjustedTop = IntMath::Add(Top, Left);
			Runtime.DrawTextLine(Graphics,
				Text,
				InClipY,
				IntMath::Subtract(AdjustedTop, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasClipSize), 0)),
				20);
		}
	}

	Runtime.SetClip(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), ClipX, ClipY, ClipWidth, ClipHeight);
	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), Color);
}

void GameCanvasLogic::DrawDigits(Engine& Runtime,
	GameValue Self,
	GameValue ImageRows,
	GameValue,
	GameValue Left,
	GameValue Top,
	GameValue Number,
	GameValue Digits,
	GameValue Spacing,
	GameValue Anchor,
	GameValue DrawDigitsData,
	GameValue InDrawDigitsData)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue DigitCount = DrawingContextLogic::DigitCount(Runtime, Top);
	GameValue DrawDigitsPart = Number;

	switch (int(Anchor))
	{
		case 0:
		{
			DrawDigitsPart = Number;
			break;
		}
		case 1:
		{
			DrawDigitsPart = IntMath::Subtract(Number, IntMath::Multiply(IntMath::Subtract(DigitCount, 1), Spacing));
			break;
		}
		case 2:
		{
			DrawDigitsPart = IntMath::Subtract(
				Number, Runtime.Divide(IntMath::Multiply(IntMath::Subtract(DigitCount, 1), Spacing), 2));
			break;
		}
		default:
		{
			break;
		}
	}

	for (GameValue Index = 0; Index < DigitCount; Index = IntMath::Add(Index, 1))
	{
		const GameValue Remainder = Runtime.Remainder(
			Top, DrawingContextLogic::DecimalPlace(Runtime, IntMath::Subtract(IntMath::Add(DigitCount, 1), Index)));
		const GameValue ScaledRemainder =
			Runtime.Divide(Remainder, DrawingContextLogic::DecimalPlace(Runtime, IntMath::Subtract(DigitCount, Index)));
		const GameValue ImageRow = Runtime.At(ImageRows, 26);
		const GameValue ShortTables2 = Runtime.At(InDrawDigitsData, 26);
		const GameValue ShortTable = Runtime.At(ShortTables2, IntMath::Add(Left, ScaledRemainder));
		const GameValue AdjustedSelectedValue = IntMath::Add(DrawDigitsPart, IntMath::Multiply(Index, Spacing));
		const GameValue AdjustedDigits = IntMath::Subtract(CanvasSize::Height, Digits);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow,
			ShortTable,
			AdjustedSelectedValue,
			AdjustedDigits,
			Runtime.At(DrawDigitsData, 26),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawDigitsSpritePartsHeight);
	}
}

void GameCanvasLogic::DrawHudParts(Engine& Runtime,
	GameValue Self,
	GameValue ImageRows,
	GameValue,
	GameValue,
	GameValue PositionX,
	GameValue PositionY,
	GameValue DrawHudPartsData,
	GameValue InDrawHudPartsData)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ImageRow = Runtime.At(ImageRows, 27);
	const GameValue InDrawHudPartsDataEntry = Runtime.At(Runtime.At(InDrawHudPartsData, 27), 14);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow,
		InDrawHudPartsDataEntry,
		200,
		271,
		Runtime.At(DrawHudPartsData, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawHudPartsSpritePartsHeight);
	GameValue Total = IntMath::Add(49,
		Runtime.Divide(IntMath::Multiply(PositionX, LayoutRules::GameCanvasDrawHudPartsPositionXOffset), PositionY));

	if (PositionX == 0)
	{
		Total = 49;
	}
	else
	{
		if (PositionX == IntMath::Subtract(PositionY, 1))
		{
			Total = 150;
		}
	}

	const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
	const GameValue InDrawHudPartsDataEntry2 = Runtime.At(Runtime.At(InDrawHudPartsData, 27), 13);
	const GameValue DeltaTotal = IntMath::Subtract(CanvasSize::Height, Total);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow2,
		InDrawHudPartsDataEntry2,
		200,
		DeltaTotal,
		Runtime.At(DrawHudPartsData, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawHudPartsSpritePartsHeight);
}

void GameCanvasLogic::DrawOutlinedText(Engine& Runtime,
	GameValue Text,
	GameValue Left,
	GameValue Top,
	GameValue Anchor,
	GameValue Canvas,
	GameValue Font,
	GameValue InColor,
	GameValue OutlineColor)
{
	Frame Scope(Runtime, Kind::GameCanvas, __FUNCTION__);

	const GameValue Color = Runtime.BrushColor(Canvas);
	Runtime.SetBrushFont(Canvas, Font);
	Runtime.SetClip(Canvas,
		0,
		0,
		LayoutRules::GameCanvasDrawOutlinedTextSetClipBoxWidth,
		LayoutRules::GameCanvasDrawOutlinedTextSetClipBoxHeight);
	const GameValue DrawOutlinedTextRows = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.Fill(DrawOutlinedTextRows,
		0,
		{Runtime.LoadTable(GameTables::GameCanvasDrawOutlinedTextRow),
			Runtime.LoadTable(GameTables::GameCanvasDrawOutlinedTextRow2)});
	Runtime.SetBrushColor(Canvas, OutlineColor);

	for (GameValue Index = 0; Index < Runtime.Length(DrawOutlinedTextRows); Index = IntMath::Add(Index, 1))
	{
		const GameValue TotalLeft = IntMath::Add(Left, Runtime.At(Runtime.At(DrawOutlinedTextRows, Index), 0));
		Runtime.DrawTextLine(
			Canvas, Text, TotalLeft, IntMath::Add(Top, Runtime.At(Runtime.At(DrawOutlinedTextRows, Index), 1)), Anchor);
	}

	Runtime.SetBrushColor(Canvas, InColor);
	Runtime.DrawTextLine(Canvas, Text, Left, Top, Anchor);
	Runtime.SetBrushColor(Canvas, Color);
}

void GameCanvasLogic::DrawProgressBar(Engine& Runtime,
	GameValue Self,
	GameValue Left,
	GameValue Top,
	GameValue Width,
	GameValue,
	GameValue Height,
	GameValue Current,
	GameValue Maximum,
	GameValue Color)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameCanvasLogic::FillRectangle(Runtime,
		Left,
		Top,
		Runtime.Divide(IntMath::Multiply(Width, Height), Current),
		LayoutRules::GameCanvasDrawProgressBarFillRectangleHeight,
		Maximum);
	const GameValue AdjustedTop = IntMath::Add(Top, 1);
	GameCanvasLogic::FillRectangle(Runtime,
		Left,
		AdjustedTop,
		Runtime.Divide(IntMath::Multiply(Width, Height), Current),
		LayoutRules::GameCanvasDrawProgressBarFillRectangleHeightStep2,
		Color);
}

void GameCanvasLogic::DrawRectangle(
	Engine& Runtime, GameValue X, GameValue Y, GameValue Width, GameValue Height, GameValue Color)
{
	Frame Scope(Runtime, Kind::GameCanvas, __FUNCTION__);

	const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	const GameValue AdjustedWidth = IntMath::Add(Width, 1);
	Runtime.SetClip(Graphics, X, Y, AdjustedWidth, IntMath::Add(Height, 1));
	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), Color);
	Runtime.DrawRectangle(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), X, Y, Width, Height);
}

void GameCanvasLogic::DrawScreenOverlay(Engine& Runtime,
	GameValue Color,
	GameValue Alpha,
	GameValue,
	GameValue,
	GameValue,
	GameValue,
	GameValue DrawContext)
{
	Frame Scope(Runtime, Kind::GameCanvas, __FUNCTION__);

	const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	const GameValue DrawScreenOverlayRows = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.Fill(DrawScreenOverlayRows,
		0,
		{Runtime.LoadTable(GameTables::GameCanvasDrawScreenOverlayRow),
			Runtime.LoadTable(GameTables::GameCanvasDrawScreenOverlayRow2)});

	Runtime.SetClip(Graphics,
		0,
		0,
		LayoutRules::GameCanvasDrawScreenOverlaySetClipBoxWidth,
		LayoutRules::GameCanvasDrawScreenOverlaySetClipBoxHeight);

	if (Color < 255)
	{
		const GameValue Row = Runtime.At(DrawScreenOverlayRows, 0);
		const GameValue Row2 = Runtime.At(DrawScreenOverlayRows, 1);
		Runtime.FillPolygon(Graphics, Row, 0, Row2, 0, 4, IntMath::Add(IntMath::ShiftLeft(Color, 24), Alpha));
		return;
	}

	Runtime.SetBrushColor(Graphics, Alpha);
	Runtime.FillRectangle(Graphics,
		0,
		0,
		LayoutRules::GameCanvasDrawScreenOverlayFillRectangleBoxWidth,
		LayoutRules::GameCanvasDrawScreenOverlayFillRectangleBoxHeight);
}

void GameCanvasLogic::DrawString(Engine& Runtime,
	GameValue Self,
	GameValue Text,
	GameValue Left,
	GameValue Top,
	GameValue Anchor,
	GameValue Color,
	GameValue Font)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameCanvasLogic::ConfigureFont(Runtime, Color, Font);
	Runtime.DrawTextLine(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), Text, Left, Top, Anchor);
}

void GameCanvasLogic::DrawTileLayer(Engine& Runtime,
	GameValue LayerCells,
	GameValue TileSheets,
	GameValue CameraX,
	GameValue CameraY,
	GameValue TileRegions,
	GameValue DrawContext,
	GameValue,
	GameValue,
	GameValue,
	GameValue)
{
	Frame Scope(Runtime, Kind::GameCanvas, __FUNCTION__);

	if (Runtime.Length(LayerCells) == 0)
	{
		return;
	}

	Scope.SetAnchor({LayerCells, TileRegions, 0, -CameraX, CameraY, true, SpriteMotion::Scenery});
	const GameValue DrawTileLayerCells = Runtime.LoadTable(GameTables::GameCanvasDrawTileLayerCells);

	const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);

	Runtime.SetClip(Graphics,
		0,
		LayoutRules::GameCanvasDrawTileLayerSetClipOriginY,
		LayoutRules::GameCanvasDrawTileLayerSetClipBoxWidth,
		LayoutRules::GameCanvasDrawTileLayerSetClipBoxHeight);
	GameValue ShortIndex = 0;

	GameValue CollectionItem = 0;
	GameValue CollectionItem2 = 0;

	while (ShortIndex < Runtime.Length(LayerCells))
	{
		if (Runtime.At(LayerCells, IntMath::Add(ShortIndex, 2)) >= 0)
		{
			const GameValue RegionIndex = IntMath::ShiftRight(Runtime.At(LayerCells, IntMath::Add(ShortIndex, 2)), 3);
			const GameValue Bits = IntMath::And(Runtime.At(LayerCells, IntMath::Add(ShortIndex, 2)), 7);

			if (Bits != 0 && Bits != 2 && Bits != 4 && Bits != 6)
			{
				CollectionItem = Runtime.At(Runtime.At(TileRegions, RegionIndex), 4);
				CollectionItem2 = Runtime.At(Runtime.At(TileRegions, RegionIndex), 3);
			}
			else
			{
				CollectionItem = Runtime.At(Runtime.At(TileRegions, RegionIndex), 3);
				CollectionItem2 = Runtime.At(Runtime.At(TileRegions, RegionIndex), 4);
			}

			const GameValue TileCoordinate =
				IntMath::Subtract(IntMath::Multiply(Runtime.At(LayerCells, ShortIndex), 20), CameraX);
			const GameValue TileCoordinate2 = IntMath::Add(
				IntMath::Subtract(260,
					IntMath::Add(
						IntMath::Subtract(
							IntMath::Multiply(Runtime.At(LayerCells, IntMath::Add(ShortIndex, 1)), 20), CameraY),
						CollectionItem2)),
				30);

			if (DrawingContextLogic::Intersects(Runtime,
					TileCoordinate,
					TileCoordinate2,
					CollectionItem,
					CollectionItem2,
					-Rendering::MaximumSpriteTravel,
					30 - Rendering::MaximumSpriteTravel,
					CanvasSize::Width + 2 * Rendering::MaximumSpriteTravel,
					260 + 2 * Rendering::MaximumSpriteTravel) != 0)
			{
				const GameValue ImageEntry =
					Runtime.At(TileSheets, Runtime.At(Runtime.At(TileRegions, RegionIndex), 0));
				const GameValue DrawTileLayerCells2Entry = Runtime.At(DrawTileLayerCells, Bits);
				const GameValue TileRegionsEntry = Runtime.At(Runtime.At(TileRegions, RegionIndex), 1);
				const GameValue TileRegionsEntry2 = Runtime.At(Runtime.At(TileRegions, RegionIndex), 2);
				const GameValue TileRegionsEntry3 = Runtime.At(Runtime.At(TileRegions, RegionIndex), 3);
				DrawingContextLogic::Render(Runtime,
					Graphics,
					ImageEntry,
					TileCoordinate,
					TileCoordinate2,
					20,
					DrawTileLayerCells2Entry,
					TileRegionsEntry,
					TileRegionsEntry2,
					TileRegionsEntry3,
					Runtime.At(Runtime.At(TileRegions, RegionIndex), 4));
			}
		}

		ShortIndex = IntMath::Add(ShortIndex, 3);
	}
}

void GameCanvasLogic::FillRectangle(
	Engine& Runtime, GameValue X, GameValue Y, GameValue Width, GameValue Height, GameValue Color)
{
	Frame Scope(Runtime, Kind::GameCanvas, __FUNCTION__);

	const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	const GameValue AdjustedWidth = IntMath::Add(Width, 1);
	Runtime.SetClip(Graphics, X, Y, AdjustedWidth, IntMath::Add(Height, 1));
	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), Color);
	Runtime.FillRectangle(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), X, Y, Width, Height);
}

GameValue GameCanvasLogic::FormatTimePart(Engine& Runtime, GameValue TimePart)
{
	Frame Scope(Runtime, Kind::GameCanvas, __FUNCTION__);

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue FormatTimePartStep = TimePart < 10 ? Runtime.Intern(GameMessages::GameCanvasFormatTimePartLabel)
													   : Runtime.Intern(GameMessages::SlayerAppInitializeLabel);
	return Runtime.FinishText(Runtime.AppendNumber(Runtime.AppendText(TextBuffer, FormatTimePartStep), TimePart));
}

void GameCanvasLogic::HandleExternalText(Engine& Runtime, GameValue Self, GameValue InputText)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

void GameCanvasLogic::LayoutMenuText(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionScreen), 0) == 11)
	{
		const GameValue MenuPages =
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesMenuPages);

		if (Runtime.At(MenuPages,
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionActivePage)) == 24)
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameCanvasClipOrigin), 0, 120);
			const GameValue ClipOrigin = Runtime.Field(Self, FieldId::GameCanvasClipOrigin);
			const GameValue CharacterWidth = Runtime.Field(Self, FieldId::GameCanvasCharacterWidth);
			const GameValue SessionEntry =
				Runtime.At(Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
													 FieldId::SessionResourcesMenuText),
										  1),
							   0),
					7);
			const GameValue Session =
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesMenuLayout);
			const GameValue MenuSelections =
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionMenuSelections);
			const GameValue MenuSelection = Runtime.At(MenuSelections,
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionActivePage));
			const GameValue MenuLayers =
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionMenuLayers);
			Runtime.SetAt(ClipOrigin,
				1,
				IntMath::Multiply(CharacterWidth,
					Runtime.TextLength(Runtime.At(SessionEntry,
						Runtime.At(Session,
							Runtime.At(Runtime.At(MenuSelection,
										   Runtime.At(MenuLayers,
											   Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
												   FieldId::GameSessionActivePage))),
								0))))));
		}
		else
		{
			if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionScreen),
					0) == 28)
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::GameCanvasClipOrigin), 0, 120);
				const GameValue ClipOrigin = Runtime.Field(Self, FieldId::GameCanvasClipOrigin);
				const GameValue CharacterWidth = Runtime.Field(Self, FieldId::GameCanvasCharacterWidth);
				const GameValue SessionEntry =
					Runtime.At(Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
														 FieldId::SessionResourcesMenuText),
											  1),
								   0),
						7);
				const GameValue Session =
					Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesMenuLayout);
				const GameValue MenuSelections =
					Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionMenuSelections);
				const GameValue MenuSelection = Runtime.At(MenuSelections,
					Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionActivePage));
				const GameValue MenuLayers =
					Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionMenuLayers);
				Runtime.SetAt(ClipOrigin,
					1,
					IntMath::Multiply(CharacterWidth,
						Runtime.TextLength(Runtime.At(SessionEntry,
							Runtime.At(Session,
								Runtime.At(Runtime.At(MenuSelection,
											   Runtime.At(MenuLayers,
												   Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
													   FieldId::GameSessionActivePage))),
									0))))));
			}
		}
	}
	else
	{
		if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionScreen), 0) ==
			28)
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameCanvasClipOrigin), 0, 120);
			const GameValue ClipOrigin = Runtime.Field(Self, FieldId::GameCanvasClipOrigin);
			const GameValue CharacterWidth = Runtime.Field(Self, FieldId::GameCanvasCharacterWidth);
			const GameValue SessionEntry =
				Runtime.At(Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
													 FieldId::SessionResourcesMenuText),
										  1),
							   0),
					7);
			const GameValue Session =
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesMenuLayout);
			const GameValue MenuSelections =
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionMenuSelections);
			const GameValue MenuSelection = Runtime.At(MenuSelections,
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionActivePage));
			const GameValue MenuLayers =
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionMenuLayers);
			Runtime.SetAt(ClipOrigin,
				1,
				IntMath::Multiply(CharacterWidth,
					Runtime.TextLength(Runtime.At(SessionEntry,
						Runtime.At(Session,
							Runtime.At(Runtime.At(MenuSelection,
										   Runtime.At(MenuLayers,
											   Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
												   FieldId::GameSessionActivePage))),
								0))))));
		}
	}

	if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionScreen), 0) != 11)
	{
		return;
	}

	const GameValue MenuPages2 =
		Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesMenuPages);

	if (Runtime.At(MenuPages2,
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionActivePage)) != 25)
	{
		return;
	}

	const GameValue LayoutMenuTextRows = Runtime.Array(Kind::ArrayOfObject, 11);
	Runtime.Fill(LayoutMenuTextRows,
		0,
		{Runtime.LoadTable(GameTables::GameCanvasLayoutMenuTextRow),
			Runtime.LoadTable(GameTables::GameCanvasLayoutMenuTextRow2),
			Runtime.LoadTable(GameTables::GameCanvasLayoutMenuTextRow3),
			Runtime.LoadTable(GameTables::GameCanvasLayoutMenuTextRow4),
			Runtime.LoadTable(GameTables::GameCanvasLayoutMenuTextRow5),
			Runtime.LoadTable(GameTables::GameCanvasLayoutMenuTextRow6),
			Runtime.LoadTable(GameTables::GameCanvasLayoutMenuTextRow7),
			Runtime.LoadTable(GameTables::GameCanvasLayoutMenuTextRow8),
			Runtime.LoadTable(GameTables::GameCanvasLayoutMenuTextRow9),
			Runtime.LoadTable(GameTables::GameCanvasLayoutMenuTextRow10),
			Runtime.LoadTable(GameTables::GameCanvasLayoutMenuTextRow11)});

	const GameValue Session2 =
		Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesMenuSpacing);
	const GameValue MenuSelections2 =
		Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionMenuSelections);
	const GameValue MenuSelection2 = Runtime.At(MenuSelections2,
		Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionActivePage));
	const GameValue MenuLayers2 =
		Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionMenuLayers);
	const GameValue SessionEntry2 =
		Runtime.At(Runtime.At(LayoutMenuTextRows,
					   Runtime.At(Session2,
						   Runtime.At(Runtime.At(MenuSelection2,
										  Runtime.At(MenuLayers2,
											  Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
												  FieldId::GameSessionActivePage))),
							   0))),
			0);
	const GameValue Session3 =
		Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesMenuSpacing);
	const GameValue MenuSelections3 =
		Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionMenuSelections);
	const GameValue MenuSelection3 = Runtime.At(MenuSelections3,
		Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionActivePage));
	const GameValue MenuLayers3 =
		Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionMenuLayers);

	if (SessionEntry2 <=
		Runtime.At(Runtime.At(LayoutMenuTextRows,
					   Runtime.At(Session3,
						   Runtime.At(Runtime.At(MenuSelection3,
										  Runtime.At(MenuLayers3,
											  Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
												  FieldId::GameSessionActivePage))),
							   0))),
			1))
	{
		return;
	}

	Runtime.SetAt(Runtime.Field(Self, FieldId::GameCanvasClipSize), 0, 30);
	const GameValue ClipSize = Runtime.Field(Self, FieldId::GameCanvasClipSize);
	const GameValue Session4 =
		Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesMenuSpacing);
	const GameValue MenuSelections4 =
		Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionMenuSelections);
	const GameValue MenuSelection4 = Runtime.At(MenuSelections4,
		Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionActivePage));
	const GameValue MenuLayers4 =
		Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionMenuLayers);
	Runtime.SetAt(ClipSize,
		1,
		IntMath::Multiply(
			Runtime.At(Runtime.At(LayoutMenuTextRows,
						   Runtime.At(Session4,
							   Runtime.At(Runtime.At(MenuSelection4,
											  Runtime.At(MenuLayers4,
												  Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
													  FieldId::GameSessionActivePage))),
								   0))),
				0),
			24));
}

GameValue GameCanvasLogic::LookupColor(Engine& Runtime, GameValue PaletteIndex)
{
	Frame Scope(Runtime, Kind::GameCanvas, __FUNCTION__);

	GameValue LookupColorResult = RenderColors::RgbFDFFCA;

	const int PaletteId = int(PaletteIndex);

	if (PaletteId == 0)
	{
		LookupColorResult = RenderColors::White;
	}
	else if (PaletteId == 1 || PaletteId == 2 || PaletteId == 3)
	{
		LookupColorResult = RenderColors::Rgb65D86D;
	}
	else if (PaletteId == 4 || PaletteId == 5 || PaletteId == 6)
	{
		LookupColorResult = RenderColors::Rgb3DB4EB;
	}
	else if (PaletteId == 7 || PaletteId == 8 || PaletteId == 9)
	{
		LookupColorResult = RenderColors::RgbB25FF9;
	}

	return LookupColorResult;
}

GameValue GameCanvasLogic::SplitTime(Engine& Runtime, GameValue Self, GameValue TotalSeconds)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SplitTimeRow = Runtime.LoadTable(GameTables::GameCanvasSplitTimeRow);
	const GameValue DividedTotalSeconds = Runtime.Divide(IntMath::Multiply(TotalSeconds, 80), 1000);
	Runtime.SetAt(SplitTimeRow, 0, Runtime.Divide(DividedTotalSeconds, 3600));
	Runtime.SetAt(SplitTimeRow,
		1,
		Runtime.Divide(
			IntMath::Subtract(DividedTotalSeconds, IntMath::Multiply(Runtime.At(SplitTimeRow, 0), 3600)), 60));
	const GameValue AdjustedQuotient =
		IntMath::Subtract(DividedTotalSeconds, IntMath::Multiply(Runtime.At(SplitTimeRow, 0), 3600));
	Runtime.SetAt(
		SplitTimeRow, 2, IntMath::Subtract(AdjustedQuotient, IntMath::Multiply(Runtime.At(SplitTimeRow, 1), 60)));
	return SplitTimeRow;
}
