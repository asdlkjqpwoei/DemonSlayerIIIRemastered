#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

void GameCanvasLogic::DrawAudioOptions(Engine& Runtime,
	GameValue Self,
	GameValue ImageRows,
	GameValue IncomingGameAudio,
	GameValue ModelFrames,
	GameValue ModelFrameGroups)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ImageRow = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 0);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow,
		ModelFrameGroupsEntry,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawAudioOptionsSpritePartsHeight);
	const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	Runtime.SetBrushFont(Graphics, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	Runtime.SetClip(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
		0,
		0,
		LayoutRules::GameCanvasDrawAudioOptionsSetClipBoxWidth,
		LayoutRules::GameCanvasDrawAudioOptionsSetClipBoxHeight);
	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::RgbFDFFCA);
	const GameValue Font = Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0);
	const GameValue FontStringWidth =
		Runtime.MeasureText(Font, Runtime.Intern(GameMessages::GameCanvasDrawAudioOptionsLabel));
	const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	Runtime.DrawTextLine(Graphics2,
		Runtime.Intern(GameMessages::GameCanvasDrawAudioOptionsLabel2),
		LayoutRules::GameCanvasDrawAudioOptionsTextLineAnchorX,
		LayoutRules::GameCanvasDrawAudioOptionsTextLineAnchorY,
		17);
	const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	Runtime.DrawTextLine(Graphics3,
		Runtime.Intern(GameMessages::GameCanvasDrawAudioOptionsLabel),
		LayoutRules::GameCanvasDrawAudioOptionsTextLineAnchorXStep2,
		LayoutRules::GameCanvasDrawAudioOptionsTextLineAnchorYStep2,
		20);
	const GameValue AdjustedFontStringWidth =
		IntMath::Add(FontStringWidth, LayoutRules::GameCanvasDrawAudioOptionsFontStringWidthOffset);
	const GameValue TrackSetting = GameAudioLogic::TrackSetting(Runtime, 1);
	const GameValue Index = RenderColors::RgbFDFFCA;
	const GameValue DrawAudioOptionsPart = RenderColors::RgbFDFFCA;

	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), Index);
	const GameValue FontEntry = IntMath::Subtract(
		IntMath::Add(150, Runtime.FontHeight(Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0))), 3);

	for (GameValue Index2 = 0; Index2 < 4; Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue Graphics4 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		const GameValue TotalAdjustedFontStringWidth2 =
			IntMath::Add(AdjustedFontStringWidth, IntMath::Multiply(Index2, 5));
		const GameValue AdjustedDifference =
			IntMath::Subtract(FontEntry, IntMath::ShiftLeft(IntMath::Add(Index2, 1), 2));
		Runtime.DrawRectangle(Graphics4,
			TotalAdjustedFontStringWidth2,
			AdjustedDifference,
			LayoutRules::GameCanvasDrawAudioOptionsRectangleBoxWidth,
			IntMath::ShiftLeft(IntMath::Add(Index2, 1), 2));
	}

	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), DrawAudioOptionsPart);

	for (GameValue Index3 = 0; Index3 < TrackSetting; Index3 = IntMath::Add(Index3, 1))
	{
		const GameValue Graphics4 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		const GameValue TotalAdjustedFontStringWidth2 =
			IntMath::Add(AdjustedFontStringWidth, IntMath::Multiply(Index3, 5));
		const GameValue AdjustedDifference =
			IntMath::Subtract(FontEntry, IntMath::ShiftLeft(IntMath::Add(Index3, 1), 2));
		Runtime.FillRectangle(Graphics4,
			TotalAdjustedFontStringWidth2,
			AdjustedDifference,
			LayoutRules::GameCanvasDrawAudioOptionsFillRectangleBoxWidth,
			IntMath::ShiftLeft(IntMath::Add(Index3, 1), 2));
	}

	Runtime.SetClip(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
		0,
		0,
		LayoutRules::GameCanvasDrawAudioOptionsSetClipBoxWidth,
		LayoutRules::GameCanvasDrawAudioOptionsSetClipBoxHeight);
	const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 48);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow2,
		ModelFrameGroupsEntry2,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawAudioOptionsSpritePartsHeight);
}

void GameCanvasLogic::DrawConsumablePrompt(Engine& Runtime,
	GameValue Self,
	GameValue ImageRows,
	GameValue ActivePageEntry,
	GameValue StageData,
	GameValue ItemOrder,
	GameValue SourceActivePageEntry,
	GameValue Inventory,
	GameValue MenuTextEntry,
	GameValue ModelFrames,
	GameValue ModelFrameGroups)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ImageRow = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 3);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow,
		ModelFrameGroupsEntry,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawConsumablePromptSpritePartsHeight);
	const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
	GameSessionLogic::DrawObjectParts(
		Runtime, Session, Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 0), 0, 0);
	const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 21);
	const GameValue AdjustedByteRows = IntMath::Subtract(CanvasSize::Height,
		IntMath::Add(67, IntMath::Multiply(26, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 1))));
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow2,
		ModelFrameGroupsEntry2,
		0,
		AdjustedByteRows,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawConsumablePromptSpritePartsHeight);

	for (GameValue Index = 0; Index < 3 && Index < Runtime.Length(ItemOrder); Index = IntMath::Add(Index, 1))
	{
		const GameValue ImageRow3 = Runtime.At(ImageRows, 28);
		const GameValue ShortTables2 = Runtime.At(ModelFrameGroups, 28);
		const GameValue Session3 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::ProgressDataConsumableValues);
		const GameValue ShortTable = Runtime.At(ShortTables2,
			Runtime.At(Session3,
				Runtime.At(ItemOrder, IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index))));
		const GameValue AdjustedIndex =
			IntMath::Subtract(CanvasSize::Height, IntMath::Add(67, IntMath::Multiply(Index, 26)));
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow3,
			ShortTable,
			25,
			AdjustedIndex,
			Runtime.At(ModelFrames, 28),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawConsumablePromptSpritePartsHeight);

		if (Index == Runtime.At(Runtime.At(SourceActivePageEntry, 0), 1))
		{
			const GameValue StringRow = Runtime.At(MenuTextEntry, 4);
			const GameValue StringRowEntry = Runtime.At(StringRow,
				Runtime.At(ItemOrder, IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)));
			const GameValue AdjustedIndex2 = IntMath::Add(68, IntMath::Multiply(Index, 26));
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			GameCanvasLogic::DrawOutlinedText(Runtime,
				StringRowEntry,
				LayoutRules::GameCanvasDrawConsumablePromptOutlinedTextLeft,
				AdjustedIndex2,
				17,
				Graphics,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0),
				RenderColors::RgbFDFFCA,
				0);
		}
		else
		{
			const GameValue StringRow = Runtime.At(MenuTextEntry, 4);
			const GameValue StringRowEntry = Runtime.At(StringRow,
				Runtime.At(ItemOrder, IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)));
			const GameValue AdjustedIndex2 = IntMath::Add(68, IntMath::Multiply(Index, 26));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				StringRowEntry,
				LayoutRules::GameCanvasDrawConsumablePromptStringLeft,
				AdjustedIndex2,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		}

		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawConsumablePromptLabel));
		const GameValue Text = Runtime.FinishText(Runtime.AppendNumber(TextBuilder,
			Runtime.At(Inventory,
				Runtime.At(ItemOrder, IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)))));
		const GameValue AdjustedIndex3 = IntMath::Add(68, IntMath::Multiply(Index, 26));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text,
			LayoutRules::GameCanvasDrawConsumablePromptStringLeftStep2,
			AdjustedIndex3,
			20,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	}

	const GameValue Session2 = Runtime.Field(Self, FieldId::GameCanvasSession);
	const GameValue ItemRowEntry = Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 10);
	GameSessionLogic::DrawObjectParts(Runtime,
		Session2,
		ItemRowEntry,
		LayoutRules::GameCanvasDrawConsumablePromptObjectPartsOffsetX,
		IntMath::Subtract(
			0, IntMath::Add(67, IntMath::Multiply(26, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 1)))));
	const GameValue SourceActivePageEntryEntry = Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0);
	GameCanvasLogic::DrawHudParts(Runtime,
		Self,
		ImageRows,
		200,
		49,
		SourceActivePageEntryEntry,
		Runtime.Length(ItemOrder),
		ModelFrames,
		ModelFrameGroups);
	const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	const GameValue StringRow2 = Runtime.At(MenuTextEntry, 5);
	const GameValue StringRowEntry2 =
		Runtime.At(StringRow2, Runtime.At(ItemOrder, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)));
	GameCanvasLogic::Render(Runtime,
		Graphics2,
		StringRowEntry2,
		RenderColors::RgbFDFFCA,
		LayoutRules::GameCanvasDrawConsumablePromptTop,
		LayoutRules::GameCanvasDrawConsumablePromptWidth,
		LayoutRules::GameCanvasDrawConsumablePromptHeight,
		205,
		Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));

	if (Runtime.At(ItemOrder, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)) >= 12 &&
		Runtime.At(ItemOrder, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)) <= 17)
	{
		const GameValue ImageRow3 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry3 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 15);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow3,
			ModelFrameGroupsEntry3,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawConsumablePromptSpritePartsHeight);
	}

	if (ActivePageEntry == 2)
	{
		const GameValue ImageRow3 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry3 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow3,
			ModelFrameGroupsEntry3,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawConsumablePromptSpritePartsHeight);
		const GameValue ImageRow4 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry4 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 10);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow4,
			ModelFrameGroupsEntry4,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawConsumablePromptSpritePartsHeight);
		const GameValue ImageRow5 = Runtime.At(ImageRows, 28);
		const GameValue ShortTables2 = Runtime.At(ModelFrameGroups, 28);
		const GameValue Session3 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::ProgressDataConsumableValues);
		const GameValue ShortTable = Runtime.At(ShortTables2,
			Runtime.At(Session3, Runtime.At(ItemOrder, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0))));
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow5,
			ShortTable,
			50,
			200,
			Runtime.At(ModelFrames, 28),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawConsumablePromptSpritePartsHeight);
		const GameValue StringRow = Runtime.At(MenuTextEntry, 4);
		const GameValue StringRowEntry =
			Runtime.At(StringRow, Runtime.At(ItemOrder, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			StringRowEntry,
			LayoutRules::GameCanvasDrawConsumablePromptStringLeftStep3,
			LayoutRules::GameCanvasDrawConsumablePromptStringTop,
			20,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawConsumablePromptLabel2);
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text,
			LayoutRules::GameCanvasDrawConsumablePromptStringLeftStep4,
			LayoutRules::GameCanvasDrawConsumablePromptStringTopStep2,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue ImageRow6 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry5 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 15);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow6,
			ModelFrameGroupsEntry5,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawConsumablePromptSpritePartsHeight);
		const GameValue ImageRow7 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry6 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 47);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow7,
			ModelFrameGroupsEntry6,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawConsumablePromptSpritePartsHeight);
	}

	if (ActivePageEntry != 3)
	{
		return;
	}

	const GameValue ImageRow8 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry7 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow8,
		ModelFrameGroupsEntry7,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawConsumablePromptSpritePartsHeight);
	const GameValue ImageRow9 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry8 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 10);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow9,
		ModelFrameGroupsEntry8,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawConsumablePromptSpritePartsHeight);

	if (Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionDialogState) == 0)
	{
		const int ItemType = int(Runtime.At(ItemOrder, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)));

		if (ItemType == 12 || ItemType == 13 || ItemType == 14)
		{
			const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawConsumablePromptLabel3);
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text,
				LayoutRules::GameCanvasDrawConsumablePromptStringLeftStep4,
				LayoutRules::GameCanvasDrawConsumablePromptStringTop,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
			const GameValue TextBuilder2 = Runtime.AppendNumber(TextBuilder,
				Runtime.At(Runtime.Field(
							   Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionHero),
							   FieldId::BattleActorHealth),
					0));
			const GameValue TextBuilder3 = Runtime.AppendText(TextBuilder2, Runtime.Intern(ResourceNames::Path));
			const GameValue Text2 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder3,
				Runtime.At(Runtime.Field(
							   Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionHero),
							   FieldId::BattleActorHealth),
					1)));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text2,
				LayoutRules::GameCanvasDrawConsumablePromptStringLeftStep4,
				LayoutRules::GameCanvasDrawConsumablePromptStringTopStep2,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		}
		else
		{
			switch (ItemType)
			{
				case 15:
				{
					const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawConsumablePromptLabel4);
					GameCanvasLogic::DrawString(Runtime,
						Self,
						Text,
						LayoutRules::GameCanvasDrawConsumablePromptStringLeftStep4,
						LayoutRules::GameCanvasDrawConsumablePromptStringTop,
						17,
						RenderColors::RgbFDFFCA,
						Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
					const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

					const GameValue TextBuilder =
						Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
					const GameValue TextBuilder2 = Runtime.AppendNumber(TextBuilder,
						Runtime.At(Runtime.Field(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
													 FieldId::GameSessionHero),
									   FieldId::BattleActorEnergy),
							0));
					const GameValue TextBuilder3 =
						Runtime.AppendText(TextBuilder2, Runtime.Intern(ResourceNames::Path));
					const GameValue Text2 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder3,
						Runtime.At(Runtime.Field(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
													 FieldId::GameSessionHero),
									   FieldId::BattleActorEnergy),
							1)));
					GameCanvasLogic::DrawString(Runtime,
						Self,
						Text2,
						LayoutRules::GameCanvasDrawConsumablePromptStringLeftStep4,
						LayoutRules::GameCanvasDrawConsumablePromptStringTopStep2,
						17,
						RenderColors::RgbFDFFCA,
						Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
					break;
				}
				case 16:
				{
					const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawConsumablePromptLabel5);
					GameCanvasLogic::DrawString(Runtime,
						Self,
						Text,
						LayoutRules::GameCanvasDrawConsumablePromptStringLeftStep4,
						LayoutRules::GameCanvasDrawConsumablePromptStringTopStep3,
						17,
						RenderColors::RgbFDFFCA,
						Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
					break;
				}
				default:
				{
					break;
				}
			}
		}
	}
	else
	{
		if (Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionDialogState) == 1)
		{
			const int ItemType = int(Runtime.At(ItemOrder, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)));

			if (ItemType == 12 || ItemType == 13 || ItemType == 14)
			{
				const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawConsumablePromptLabel6);
				GameCanvasLogic::DrawString(Runtime,
					Self,
					Text,
					LayoutRules::GameCanvasDrawConsumablePromptStringLeftStep4,
					LayoutRules::GameCanvasDrawConsumablePromptStringTopStep3,
					17,
					RenderColors::RgbFDFFCA,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			}
			else
			{
				switch (ItemType)
				{
					case 15:
					{
						const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawConsumablePromptLabel7);
						GameCanvasLogic::DrawString(Runtime,
							Self,
							Text,
							LayoutRules::GameCanvasDrawConsumablePromptStringLeftStep4,
							LayoutRules::GameCanvasDrawConsumablePromptStringTopStep3,
							17,
							RenderColors::RgbFDFFCA,
							Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
						break;
					}
					case 17:
					{
						const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawConsumablePromptLabel8);
						GameCanvasLogic::DrawString(Runtime,
							Self,
							Text,
							LayoutRules::GameCanvasDrawConsumablePromptStringLeftStep4,
							LayoutRules::GameCanvasDrawConsumablePromptStringTop,
							17,
							RenderColors::RgbFDFFCA,
							Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
						const GameValue Text2 = Runtime.Intern(GameMessages::GameCanvasDrawConsumablePromptLabel9);
						GameCanvasLogic::DrawString(Runtime,
							Self,
							Text2,
							LayoutRules::GameCanvasDrawConsumablePromptStringLeftStep4,
							LayoutRules::GameCanvasDrawConsumablePromptStringTopStep2,
							17,
							RenderColors::RgbFDFFCA,
							Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
						break;
					}
					default:
					{
						break;
					}
				}
			}
		}
	}

	const GameValue ImageRow10 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry9 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 16);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow10,
		ModelFrameGroupsEntry9,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawConsumablePromptSpritePartsHeight);
}

void GameCanvasLogic::DrawEnchantmentPanel(Engine& Runtime,
	GameValue Self,
	GameValue ImageRows,
	GameValue UpgradeRows,
	GameValue Configuration,
	GameValue MenuLayout,
	GameValue StageData,
	GameValue DialogEvents,
	GameValue ActivePageEntry,
	GameValue DialogState,
	GameValue SourceActivePageEntry,
	GameValue HeroStats,
	GameValue MenuTextEntry,
	GameValue ModelFrames,
	GameValue ModelFrameGroups)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ActivePageEntry != 0 && (ActivePageEntry != 3 || DialogState < 1 || DialogState > 5) &&
		(ActivePageEntry != 2 || DialogState != 1))
	{
		if (ActivePageEntry == 1 || ActivePageEntry == 2 || ActivePageEntry == 3)
		{
			const GameValue ImageRow = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 9);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow,
				ModelFrameGroupsEntry,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);
			const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
			GameSessionLogic::DrawObjectParts(
				Runtime, Session, Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 0), 0, 0);
			const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 21);
			const GameValue AdjustedByteRows = IntMath::Subtract(CanvasSize::Height,
				IntMath::Add(67, IntMath::Multiply(26, Runtime.At(Runtime.At(SourceActivePageEntry, 1), 1))));
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow2,
				ModelFrameGroupsEntry2,
				0,
				AdjustedByteRows,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);
			GameValue Index = 0;

			while (Index < 3)
			{
				const GameValue ImageRow3 = Runtime.At(ImageRows, 28);
				const GameValue ShortTables2 = Runtime.At(ModelFrameGroups, 28);
				const GameValue Session3 = Runtime.Field(
					Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::ProgressDataEquipmentLevels);
				const GameValue ShortTable = Runtime.At(ShortTables2,
					Runtime.At(Session3,
						Runtime.At(
							MenuLayout, IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 1), 2), Index))));
				const GameValue AdjustedIndex =
					IntMath::Subtract(CanvasSize::Height, IntMath::Add(67, IntMath::Multiply(Index, 26)));
				GameCanvasLogic::DrawSpriteParts(Runtime,
					Self,
					ImageRow3,
					ShortTable,
					25,
					AdjustedIndex,
					Runtime.At(ModelFrames, 28),
					1,
					0,
					0,
					0,
					0,
					CanvasSize::Width,
					LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);

				if (Index != Runtime.At(Runtime.At(SourceActivePageEntry, 1), 1))
				{
					const GameValue StringRow = Runtime.At(MenuTextEntry, 6);
					const GameValue StringRowEntry = Runtime.At(StringRow,
						Runtime.At(
							MenuLayout, IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 1), 2), Index)));
					const GameValue AdjustedIndex2 = IntMath::Add(69, IntMath::Multiply(Index, 26));
					const GameValue Matches =
						Runtime.At(Runtime.At(DialogEvents,
									   Runtime.At(MenuLayout,
										   IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 1), 2), Index))),
							0) != 1;
					const GameValue DrawEnchantmentPanelPart = 103;
					const GameValue DrawEnchantmentPanelPart2 = 17;
					const GameValue DrawEnchantmentPanelPart3 =
						Matches == 0 ? RenderColors::RgbFDFFCA : RenderColors::Red;
					GameCanvasLogic::DrawString(Runtime,
						Self,
						StringRowEntry,
						DrawEnchantmentPanelPart,
						AdjustedIndex2,
						DrawEnchantmentPanelPart2,
						DrawEnchantmentPanelPart3,
						Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
				}
				else
				{
					const GameValue StringRow = Runtime.At(MenuTextEntry, 6);
					const GameValue StringRowEntry = Runtime.At(StringRow,
						Runtime.At(
							MenuLayout, IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 1), 2), Index)));
					const GameValue AdjustedIndex2 = IntMath::Add(69, IntMath::Multiply(Index, 26));
					const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
					const GameValue Font = Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0);
					const GameValue Matches =
						Runtime.At(Runtime.At(DialogEvents,
									   Runtime.At(MenuLayout,
										   IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 1), 2), Index))),
							0) != 1;
					const GameValue DrawEnchantmentPanelPart = 103;
					const GameValue DrawEnchantmentPanelPart2 = 17;
					const GameValue DrawEnchantmentPanelPart3 =
						Matches == 0 ? RenderColors::RgbFDFFCA : RenderColors::Red;
					GameCanvasLogic::DrawOutlinedText(Runtime,
						StringRowEntry,
						DrawEnchantmentPanelPart,
						AdjustedIndex2,
						DrawEnchantmentPanelPart2,
						Graphics,
						Font,
						DrawEnchantmentPanelPart3,
						0);
				}

				const GameValue CollectionItem =
					Runtime.At(Runtime.At(DialogEvents,
								   Runtime.At(MenuLayout,
									   IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 1), 2), Index))),
						0) == 1
					? Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel)
					: Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel2);
				const GameValue AdjustedIndex3 = IntMath::Add(69, IntMath::Multiply(Index, 26));
				GameCanvasLogic::DrawString(Runtime,
					Self,
					CollectionItem,
					LayoutRules::GameCanvasDrawEnchantmentPanelStringLeft,
					AdjustedIndex3,
					20,
					RenderColors::RgbFDFFCA,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
				Index = IntMath::Add(Index, 1);
			}

			const GameValue SourceActivePageEntryEntry = Runtime.At(Runtime.At(SourceActivePageEntry, 1), 0);
			GameCanvasLogic::DrawHudParts(Runtime,
				Self,
				ImageRows,
				200,
				49,
				SourceActivePageEntryEntry,
				Runtime.Length(MenuLayout),
				ModelFrames,
				ModelFrameGroups);
			const GameValue StringRow2 = Runtime.At(MenuTextEntry, 0);
			const GameValue StringRowEntry2 =
				Runtime.At(StringRow2, Runtime.At(MenuLayout, Runtime.At(Runtime.At(SourceActivePageEntry, 1), 0)));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				StringRowEntry2,
				LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep2,
				LayoutRules::GameCanvasDrawEnchantmentPanelStringTop,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			GameValue Text = Runtime.Intern(GameMessages::SlayerAppInitializeLabel);
			GameCanvasLogic::ConfigureFont(
				Runtime, RenderColors::RgbFDFFCA, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue StringRow3 = Runtime.At(MenuTextEntry, 7);
			GameCanvasLogic::DrawClippedArea(Runtime,
				Self,
				0,
				33,
				LayoutRules::GameCanvasDrawEnchantmentPanelClippedAreaWidth,
				LayoutRules::GameCanvasDrawEnchantmentPanelClippedAreaHeight,
				LayoutRules::GameCanvasDrawEnchantmentPanelClippedAreaLeft,
				LayoutRules::GameCanvasDrawEnchantmentPanelClippedAreaTop,
				Runtime.At(StringRow3, Runtime.At(MenuLayout, Runtime.At(Runtime.At(SourceActivePageEntry, 1), 0))),
				RenderColors::RgbFDFFCA);
			const GameValue ClipOrigin = Runtime.Field(Self, FieldId::GameCanvasClipOrigin);
			Runtime.SetAt(ClipOrigin, 0, IntMath::Add(Runtime.At(ClipOrigin, 0), 2));
			const GameValue ClipOriginEntry = Runtime.At(Runtime.Field(Self, FieldId::GameCanvasClipOrigin), 0);

			if (ClipOriginEntry >=
				IntMath::Subtract(
					IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameCanvasClipOrigin), 1), CanvasSize::Width),
					66))
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::GameCanvasClipOrigin), 0, 0);
			}

			GameCanvasLogic::ConfigureFont(
				Runtime, RenderColors::RgbFDFFCA, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));

			if (Runtime.At(Runtime.At(DialogEvents,
							   Runtime.At(MenuLayout, Runtime.At(Runtime.At(SourceActivePageEntry, 1), 0))),
					0) == 1)
			{
				const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder =
					Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel3));
				const GameValue Session2 = Runtime.Field(Self, FieldId::GameCanvasSession);
				const GameValue Session7 = Runtime.Field(
					Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionHero),
					FieldId::BattleActorUpgradeIndex);
				const GameValue LookupColor = GameCanvasLogic::LookupColor(Runtime,
					Runtime.Field(
						Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionHero),
						FieldId::StageDataVariantIndex));
				const GameValue Text2 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder,
					GameSessionLogic::EnchantmentValue(Runtime,
						Session2,
						Session7,
						LookupColor,
						Runtime.At(MenuLayout, Runtime.At(Runtime.At(SourceActivePageEntry, 1), 0)))));
				Runtime.DrawTextLine(Graphics,
					Text2,
					LayoutRules::GameCanvasDrawEnchantmentPanelTextLineAnchorX,
					LayoutRules::GameCanvasDrawEnchantmentPanelTextLineAnchorY,
					20);
				const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
				const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder2 =
					Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel4));
				Runtime.DrawTextLine(Graphics2,
					Runtime.FinishText(Runtime.AppendNumber(TextBuilder2,
						Runtime.At(Runtime.Field(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
													 FieldId::GameSessionHero),
									   FieldId::HeroStatsWallet),
							0))),
					LayoutRules::GameCanvasDrawEnchantmentPanelTextLineAnchorX,
					LayoutRules::GameCanvasDrawEnchantmentPanelTextLineAnchorYStep2,
					20);
			}
			else
			{
				Runtime.SetBrushColor(
					Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::Rgb00FFFF);
				const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder =
					Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel5));
				const GameValue StringRow = Runtime.At(MenuTextEntry, 9);
				Runtime.DrawTextLine(Graphics,
					Runtime.FinishText(Runtime.AppendText(TextBuilder,
						Runtime.At(
							StringRow, Runtime.At(MenuLayout, Runtime.At(Runtime.At(SourceActivePageEntry, 1), 0))))),
					LayoutRules::GameCanvasDrawEnchantmentPanelTextLineAnchorX,
					LayoutRules::GameCanvasDrawEnchantmentPanelTextLineAnchorY,
					20);

				const int MenuItem = int(Runtime.At(MenuLayout, Runtime.At(Runtime.At(SourceActivePageEntry, 1), 0)));

				if (MenuItem == 4 || MenuItem == 7 || MenuItem == 9 || MenuItem == 15)
				{
					Text = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel9);
				}
				else if (MenuItem == 10 || MenuItem == 11)
				{
					const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

					const GameValue TextBuilder2 = Runtime.AppendText(
						TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel10));
					Text = Runtime.FinishText(Runtime.AppendNumber(TextBuilder2,
						Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
									   FieldId::ProgressDataRewardThresholds),
							0)));
				}
				else
				{
					switch (MenuItem)
					{
						case 1:
						{
							const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

							const GameValue TextBuilder2 = Runtime.AppendText(
								TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel6));
							Text = Runtime.FinishText(Runtime.AppendNumber(TextBuilder2,
								Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorAttackValues), 1)));
							break;
						}
						case 2:
						{
							const GameValue SessionEntry = GameCanvasLogic::SplitTime(Runtime,
								Self,
								Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
											   FieldId::SessionTablesEquipmentValues),
									8));
							const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

							const GameValue TextBuilder2 = Runtime.AppendText(
								TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel7));
							const GameValue TextBuilder3 =
								Runtime.AppendNumber(TextBuilder2, Runtime.At(SessionEntry, 1));
							const GameValue TextBuilder4 = Runtime.AppendText(
								TextBuilder3, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel2));
							const GameValue TextBuilder5 =
								Runtime.AppendNumber(TextBuilder4, Runtime.At(SessionEntry, 2));
							Text = Runtime.FinishText(Runtime.AppendText(
								TextBuilder5, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel3)));
							break;
						}
						case 3:
						{
							const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

							const GameValue TextBuilder2 = Runtime.AppendText(
								TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel8));
							Text = Runtime.FinishText(Runtime.AppendNumber(
								TextBuilder2, Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorEnergy), 1)));
							break;
						}
						case 5:
						{
							const GameValue SessionEntry = GameCanvasLogic::SplitTime(Runtime,
								Self,
								Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
											   FieldId::SessionTablesEquipmentValues),
									7));
							const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

							const GameValue TextBuilder2 = Runtime.AppendText(
								TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel7));
							const GameValue TextBuilder3 =
								Runtime.AppendNumber(TextBuilder2, Runtime.At(SessionEntry, 1));
							const GameValue TextBuilder4 = Runtime.AppendText(
								TextBuilder3, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel2));
							const GameValue TextBuilder5 =
								Runtime.AppendNumber(TextBuilder4, Runtime.At(SessionEntry, 2));
							Text = Runtime.FinishText(Runtime.AppendText(
								TextBuilder5, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel3)));
							break;
						}
						case 8:
						{
							const GameValue SessionEntry = GameCanvasLogic::SplitTime(Runtime,
								Self,
								Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
											   FieldId::SessionTablesEquipmentValues),
									6));
							const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

							const GameValue TextBuilder2 = Runtime.AppendText(
								TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel7));
							const GameValue TextBuilder3 =
								Runtime.AppendNumber(TextBuilder2, Runtime.At(SessionEntry, 1));
							const GameValue TextBuilder4 = Runtime.AppendText(
								TextBuilder3, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel2));
							const GameValue TextBuilder5 =
								Runtime.AppendNumber(TextBuilder4, Runtime.At(SessionEntry, 2));
							Text = Runtime.FinishText(Runtime.AppendText(
								TextBuilder5, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel3)));
							break;
						}
						case 13:
						{
							const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

							const GameValue TextBuilder2 = Runtime.AppendText(
								TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel11));
							Text = Runtime.FinishText(Runtime.AppendNumber(TextBuilder2,
								Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorProgressValues), 0)));
							break;
						}
						case 14:
						{
							const GameValue SessionEntry = GameCanvasLogic::SplitTime(Runtime,
								Self,
								Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
											   FieldId::ProgressDataPlayTimeValues),
									1));
							const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

							const GameValue TextBuilder2 = Runtime.AppendText(
								TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel7));
							const GameValue TextBuilder3 = Runtime.AppendNumber(TextBuilder2,
								Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
											   FieldId::ProgressDataPlayTimeValues),
									0));
							const GameValue TextBuilder4 = Runtime.AppendText(
								TextBuilder3, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel12));
							const GameValue TextBuilder5 =
								Runtime.AppendNumber(TextBuilder4, Runtime.At(SessionEntry, 1));
							const GameValue TextBuilder6 = Runtime.AppendText(
								TextBuilder5, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel2));
							const GameValue TextBuilder7 =
								Runtime.AppendNumber(TextBuilder6, Runtime.At(SessionEntry, 2));
							Text = Runtime.FinishText(Runtime.AppendText(
								TextBuilder7, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel3)));
							break;
						}
						case 16:
						{
							const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

							const GameValue TextBuilder2 = Runtime.AppendText(
								TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel13));
							Text = Runtime.FinishText(Runtime.AppendNumber(
								TextBuilder2, Runtime.At(Runtime.Field(HeroStats, FieldId::HeroStatsWallet), 0)));
							break;
						}
						case 17:
						{
							const GameValue SessionEntry = GameCanvasLogic::SplitTime(Runtime,
								Self,
								Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
											   FieldId::SessionTablesEquipmentValues),
									5));
							const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

							const GameValue TextBuilder2 = Runtime.AppendText(
								TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel7));
							const GameValue TextBuilder3 =
								Runtime.AppendNumber(TextBuilder2, Runtime.At(SessionEntry, 1));
							const GameValue TextBuilder4 = Runtime.AppendText(
								TextBuilder3, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel2));
							const GameValue TextBuilder5 =
								Runtime.AppendNumber(TextBuilder4, Runtime.At(SessionEntry, 2));
							Text = Runtime.FinishText(Runtime.AppendText(
								TextBuilder5, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel3)));
							break;
						}
						default:
						{
							break;
						}
					}
				}

				Runtime.DrawTextLine(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
					Text,
					LayoutRules::GameCanvasDrawEnchantmentPanelTextLineAnchorX,
					LayoutRules::GameCanvasDrawEnchantmentPanelTextLineAnchorYStep2,
					20);
			}
		}
	}
	else
	{
		const GameValue ImageRow = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 8);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow,
			ModelFrameGroupsEntry,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);
		const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel14);
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text,
			LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep3,
			LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep2,
			20,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue ImageRow2 = Runtime.At(ImageRows, 28);
		const GameValue ShortTables2 = Runtime.At(ModelFrameGroups, 28);
		const GameValue Session4 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::ProgressDataEnchantmentLevels);
		const GameValue ShortTable =
			Runtime.At(ShortTables2, Runtime.At(Session4, Runtime.Field(HeroStats, FieldId::StageDataVariantIndex)));
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow2,
			ShortTable,
			24,
			228,
			Runtime.At(ModelFrames, 28),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);
		const GameValue StringRow = Runtime.At(MenuTextEntry, 1);
		const GameValue StringRowEntry =
			Runtime.At(StringRow, Runtime.Field(HeroStats, FieldId::StageDataVariantIndex));
		const GameValue LookupColor =
			GameCanvasLogic::LookupColor(Runtime, Runtime.Field(HeroStats, FieldId::StageDataVariantIndex));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			StringRowEntry,
			LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep4,
			LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep3,
			17,
			LookupColor,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel15));
		const GameValue Session5 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesEnchantmentValues);
		const GameValue UpgradeCategoryEntry =
			Runtime.At(Session5, Runtime.Field(HeroStats, FieldId::BattleActorUpgradeCategory));
		const GameValue Session6 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesEquipmentBonuses);
		const GameValue Text2 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder,
			Runtime.Divide(IntMath::Multiply(UpgradeCategoryEntry,
							   Runtime.At(Session6, Runtime.Field(HeroStats, FieldId::BattleActorUpgradeIndex))),
				100)));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text2,
			LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep5,
			LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep3,
			20,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder2 =
			Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel16));
		const GameValue Text3 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder2,
			Runtime.At(Runtime.At(UpgradeRows, Runtime.Field(HeroStats, FieldId::BattleActorUpgradeCategory)), 2)));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text3,
			LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep3,
			LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep4,
			20,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue TextBuffer3 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder3 =
			Runtime.AppendText(TextBuffer3, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel17));

		GameValue Text4 = 0;

		if (Runtime.At(Runtime.At(UpgradeRows, Runtime.Field(HeroStats, FieldId::BattleActorUpgradeCategory)), 2) < 4)
		{
			const GameValue TextBuffer4 = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder4 = Runtime.AppendNumber(
				TextBuffer4, Runtime.At(Configuration, Runtime.Field(HeroStats, FieldId::BattleActorUpgradeCategory)));
			const GameValue TextBuilder5 = Runtime.AppendText(TextBuilder4, Runtime.Intern(ResourceNames::Path));
			const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
			const GameValue UpgradeCategoryEntry2 =
				Runtime.At(Runtime.At(UpgradeRows, Runtime.Field(HeroStats, FieldId::BattleActorUpgradeCategory)), 1);
			Text4 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder5,
				GameSessionLogic::ScaleByColor(Runtime,
					Session,
					UpgradeCategoryEntry2,
					Runtime.At(
						Runtime.At(UpgradeRows, Runtime.Field(HeroStats, FieldId::BattleActorUpgradeCategory)), 2))));
		}
		else
		{
			Text4 = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel18);
		}

		const GameValue Text5 = Runtime.FinishText(Runtime.AppendText(TextBuilder3, Text4));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text5,
			LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep6,
			LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep4,
			20,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue ImageRow3 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 21);
		const GameValue AdjustedByteRows = IntMath::Subtract(CanvasSize::Height,
			IntMath::Add(144, IntMath::Multiply(26, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 1))));
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow3,
			ModelFrameGroupsEntry2,
			0,
			AdjustedByteRows,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);

		for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
		{
			const GameValue ByteRow =
				Runtime.At(UpgradeRows, Runtime.Field(HeroStats, FieldId::BattleActorUpgradeCategory));

			if (Runtime.At(ByteRow, IntMath::Add(3, IntMath::ShiftLeft(Index, 1))) == -1)
			{
				const GameValue ImageRow4 = Runtime.At(ImageRows, 28);
				const GameValue CollectionItem = Runtime.At(Runtime.At(ModelFrameGroups, 28), 43);
				const GameValue AdjustedIndex =
					IntMath::Subtract(CanvasSize::Height, IntMath::Add(144, IntMath::Multiply(Index, 26)));
				GameCanvasLogic::DrawSpriteParts(Runtime,
					Self,
					ImageRow4,
					CollectionItem,
					43,
					AdjustedIndex,
					Runtime.At(ModelFrames, 28),
					1,
					0,
					0,
					0,
					0,
					CanvasSize::Width,
					LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);
				const GameValue Text6 = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel19);
				const GameValue AdjustedIndex2 = IntMath::Add(146, IntMath::Multiply(Index, 26));
				GameCanvasLogic::DrawString(Runtime,
					Self,
					Text6,
					LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep7,
					AdjustedIndex2,
					20,
					RenderColors::RgbFDFFCA,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			}
			else
			{
				const GameValue ByteRow2 =
					Runtime.At(UpgradeRows, Runtime.Field(HeroStats, FieldId::BattleActorUpgradeCategory));

				if (Runtime.At(ByteRow2, IntMath::Add(3, IntMath::ShiftLeft(Index, 1))) == 0)
				{
					const GameValue ImageRow4 = Runtime.At(ImageRows, 28);
					const GameValue CollectionItem = Runtime.At(Runtime.At(ModelFrameGroups, 28), 43);
					const GameValue AdjustedIndex =
						IntMath::Subtract(CanvasSize::Height, IntMath::Add(144, IntMath::Multiply(Index, 26)));
					GameCanvasLogic::DrawSpriteParts(Runtime,
						Self,
						ImageRow4,
						CollectionItem,
						43,
						AdjustedIndex,
						Runtime.At(ModelFrames, 28),
						1,
						0,
						0,
						0,
						0,
						CanvasSize::Width,
						LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);
					const GameValue Text6 = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel20);
					const GameValue AdjustedIndex2 = IntMath::Add(146, IntMath::Multiply(Index, 26));
					GameCanvasLogic::DrawString(Runtime,
						Self,
						Text6,
						LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep7,
						AdjustedIndex2,
						20,
						RenderColors::RgbFDFFCA,
						Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
				}
				else
				{
					const GameValue ImageRow4 = Runtime.At(ImageRows, 28);
					const GameValue ShortTables3 = Runtime.At(ModelFrameGroups, 28);
					const GameValue Session3 = Runtime.Field(
						Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::ProgressDataEquipmentLevels);
					const GameValue ByteRow3 =
						Runtime.At(UpgradeRows, Runtime.Field(HeroStats, FieldId::BattleActorUpgradeCategory));
					const GameValue ShortTable2 = Runtime.At(ShortTables3,
						Runtime.At(Session3,
							Runtime.At(ByteRow3, IntMath::Add(IntMath::Add(3, IntMath::Multiply(Index, 2)), 1))));
					const GameValue AdjustedIndex =
						IntMath::Subtract(CanvasSize::Height, IntMath::Add(144, IntMath::Multiply(Index, 26)));
					GameCanvasLogic::DrawSpriteParts(Runtime,
						Self,
						ImageRow4,
						ShortTable2,
						43,
						AdjustedIndex,
						Runtime.At(ModelFrames, 28),
						1,
						0,
						0,
						0,
						0,
						CanvasSize::Width,
						LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);
					const GameValue StringRow2 = Runtime.At(MenuTextEntry, 6);
					const GameValue ByteRow4 =
						Runtime.At(UpgradeRows, Runtime.Field(HeroStats, FieldId::BattleActorUpgradeCategory));
					const GameValue StringRowEntry2 = Runtime.At(StringRow2,
						Runtime.At(ByteRow4, IntMath::Add(IntMath::Add(3, IntMath::ShiftLeft(Index, 1)), 1)));
					const GameValue AdjustedIndex2 = IntMath::Add(146, IntMath::Multiply(Index, 26));
					GameCanvasLogic::DrawString(Runtime,
						Self,
						StringRowEntry2,
						LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep7,
						AdjustedIndex2,
						20,
						RenderColors::RgbFDFFCA,
						Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
				}
			}
		}

		const GameValue ByteRow5 =
			Runtime.At(UpgradeRows, Runtime.Field(HeroStats, FieldId::BattleActorUpgradeCategory));

		if (Runtime.At(ByteRow5,
				IntMath::Add(3, IntMath::ShiftLeft(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 1), 1))) == 1)
		{
			const GameValue StringRow2 = Runtime.At(MenuTextEntry, 0);
			const GameValue ByteRow =
				Runtime.At(UpgradeRows, Runtime.Field(HeroStats, FieldId::BattleActorUpgradeCategory));
			const GameValue StringRowEntry2 = Runtime.At(StringRow2,
				Runtime.At(ByteRow,
					IntMath::Add(
						IntMath::Add(3, IntMath::Multiply(2, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 1))),
						1)));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				StringRowEntry2,
				LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep8,
				LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep5,
				20,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			GameCanvasLogic::ConfigureFont(
				Runtime, RenderColors::RgbFDFFCA, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue StringRow3 = Runtime.At(MenuTextEntry, 7);
			const GameValue ByteRow2 =
				Runtime.At(UpgradeRows, Runtime.Field(HeroStats, FieldId::BattleActorUpgradeCategory));
			GameCanvasLogic::DrawClippedArea(Runtime,
				Self,
				0,
				33,
				LayoutRules::GameCanvasDrawEnchantmentPanelClippedAreaWidthStep2,
				LayoutRules::GameCanvasDrawEnchantmentPanelClippedAreaHeight,
				LayoutRules::GameCanvasDrawEnchantmentPanelClippedAreaLeft,
				LayoutRules::GameCanvasDrawEnchantmentPanelClippedAreaTop,
				Runtime.At(StringRow3,
					Runtime.At(ByteRow2,
						IntMath::Add(
							IntMath::Add(3, IntMath::Multiply(2, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 1))),
							1))),
				RenderColors::RgbFDFFCA);
			const GameValue ClipOrigin = Runtime.Field(Self, FieldId::GameCanvasClipOrigin);
			Runtime.SetAt(ClipOrigin, 0, IntMath::Add(Runtime.At(ClipOrigin, 0), 2));
			const GameValue ClipOriginEntry = Runtime.At(Runtime.Field(Self, FieldId::GameCanvasClipOrigin), 0);

			if (ClipOriginEntry >=
				IntMath::Subtract(
					IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameCanvasClipOrigin), 1), CanvasSize::Width),
					66))
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::GameCanvasClipOrigin), 0, 0);
			}
		}

		const GameValue Text7 = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel21);
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text7,
			LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep2,
			LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep6,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue ImageRow5 = Runtime.At(ImageRows, 27);
		const GameValue SourceActivePageEntryEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 17);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow5,
			SourceActivePageEntryEntry,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);
	}

	if (ActivePageEntry == 1 && DialogState == 1)
	{
		const GameValue ImageRow = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow,
			ModelFrameGroupsEntry,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);
		const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 10);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow2,
			ModelFrameGroupsEntry2,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);
		const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel22);
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text,
			LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep2,
			LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep7,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue Text2 = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel23);
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text2,
			LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep2,
			LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep8,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	}
	else
	{
		if (ActivePageEntry == 2)
		{
			const GameValue ImageRow = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow,
				ModelFrameGroupsEntry,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);

			if (DialogState == 0)
			{
				const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
				const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 11);
				GameCanvasLogic::DrawSpriteParts(Runtime,
					Self,
					ImageRow2,
					ModelFrameGroupsEntry2,
					0,
					CanvasSize::Height,
					Runtime.At(ModelFrames, 27),
					1,
					0,
					0,
					0,
					0,
					CanvasSize::Width,
					LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);
				const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel24);
				GameCanvasLogic::DrawString(Runtime,
					Self,
					Text,
					LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep2,
					LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep9,
					17,
					RenderColors::RgbFDFFCA,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
				const GameValue StringRow = Runtime.At(MenuTextEntry, 6);
				const GameValue StringRowEntry =
					Runtime.At(StringRow, Runtime.At(MenuLayout, Runtime.At(Runtime.At(SourceActivePageEntry, 1), 0)));
				GameCanvasLogic::DrawString(Runtime,
					Self,
					StringRowEntry,
					LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep2,
					LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep10,
					17,
					RenderColors::White,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
				const GameValue StringRow2 = Runtime.At(MenuTextEntry, 0);
				const GameValue StringRowEntry2 =
					Runtime.At(StringRow2, Runtime.At(MenuLayout, Runtime.At(Runtime.At(SourceActivePageEntry, 1), 0)));
				GameCanvasLogic::DrawString(Runtime,
					Self,
					StringRowEntry2,
					LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep2,
					LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep11,
					17,
					RenderColors::White,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder =
					Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel25));
				const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
				const GameValue Session7 = Runtime.Field(
					Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionHero),
					FieldId::BattleActorUpgradeIndex);
				const GameValue LookupColor =
					GameCanvasLogic::LookupColor(Runtime, Runtime.Field(HeroStats, FieldId::StageDataVariantIndex));
				const GameValue TextBuilder2 = Runtime.AppendNumber(TextBuilder,
					GameSessionLogic::EnchantmentValue(Runtime,
						Session,
						Session7,
						LookupColor,
						Runtime.At(MenuLayout, Runtime.At(Runtime.At(SourceActivePageEntry, 1), 0))));
				const GameValue Text2 = Runtime.FinishText(Runtime.AppendText(
					TextBuilder2, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel26)));
				GameCanvasLogic::DrawString(Runtime,
					Self,
					Text2,
					LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep2,
					LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep12,
					17,
					RenderColors::RgbFDFFCA,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			}
			else
			{
				if (DialogState == 1)
				{
					const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
					const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 10);
					GameCanvasLogic::DrawSpriteParts(Runtime,
						Self,
						ImageRow2,
						ModelFrameGroupsEntry2,
						0,
						CanvasSize::Height,
						Runtime.At(ModelFrames, 27),
						1,
						0,
						0,
						0,
						0,
						CanvasSize::Width,
						LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);
					const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel27);
					GameCanvasLogic::DrawString(Runtime,
						Self,
						Text,
						LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep2,
						LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep7,
						17,
						RenderColors::RgbFDFFCA,
						Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
					const GameValue Text2 = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel28);
					GameCanvasLogic::DrawString(Runtime,
						Self,
						Text2,
						LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep2,
						LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep8,
						17,
						RenderColors::RgbFDFFCA,
						Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
				}
			}

			const GameValue ImageRow3 = Runtime.At(ImageRows, 27);
			const GameValue CollectionItem = Runtime.At(Runtime.At(ModelFrameGroups, 27), 16);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow3,
				CollectionItem,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);
			const GameValue ImageRow4 = Runtime.At(ImageRows, 27);
			const GameValue SourceActivePageEntryEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 48);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow4,
				SourceActivePageEntryEntry,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);
			return;
		}

		if (ActivePageEntry != 3)
		{
			return;
		}

		const GameValue ImageRow5 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry3 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow5,
			ModelFrameGroupsEntry3,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);
		const GameValue ImageRow6 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry4 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 10);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow6,
			ModelFrameGroupsEntry4,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);

		if (DialogState == 0)
		{
			const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel29);
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text,
				LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep2,
				LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep13,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		}
		else
		{
			if (DialogState == 1)
			{
				const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel30);
				GameCanvasLogic::DrawString(Runtime,
					Self,
					Text,
					LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep2,
					LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep13,
					17,
					RenderColors::RgbFDFFCA,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			}
			else
			{
				if (DialogState == 2)
				{
					const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel31);
					GameCanvasLogic::DrawString(Runtime,
						Self,
						Text,
						LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep2,
						LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep13,
						17,
						RenderColors::RgbFDFFCA,
						Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
				}
				else
				{
					if (DialogState == 3)
					{
						const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel32);
						GameCanvasLogic::DrawString(Runtime,
							Self,
							Text,
							LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep2,
							LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep13,
							17,
							RenderColors::RgbFDFFCA,
							Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
					}
					else
					{
						if (DialogState == 4)
						{
							const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel33);
							GameCanvasLogic::DrawString(Runtime,
								Self,
								Text,
								LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep2,
								LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep13,
								17,
								RenderColors::RgbFDFFCA,
								Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
						}
						else
						{
							if (DialogState == 5)
							{
								const GameValue Text =
									Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel34);
								GameCanvasLogic::DrawString(Runtime,
									Self,
									Text,
									LayoutRules::GameCanvasDrawEnchantmentPanelStringLeftStep2,
									LayoutRules::GameCanvasDrawEnchantmentPanelStringTopStep13,
									17,
									RenderColors::RgbFDFFCA,
									Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
							}
						}
					}
				}
			}
		}
	}

	const GameValue ImageRow7 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry5 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 16);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow7,
		ModelFrameGroupsEntry5,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawEnchantmentPanelSpritePartsHeight);
}

void GameCanvasLogic::DrawEquipmentOptions(Engine& Runtime,
	GameValue Self,
	GameValue ImageRows,
	GameValue Index,
	GameValue Column,
	GameValue Row,
	GameValue MenuLabels,
	GameValue ModelFrames,
	GameValue ModelFrameGroups)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ImageRow = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 0);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow,
		ModelFrameGroupsEntry,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawEquipmentOptionsSpritePartsHeight);

	if (Index >= 5 && Index <= 6)
	{
		const GameValue ImageRow2 = Runtime.At(ImageRows, 28);
		const GameValue ShortTables2 = Runtime.At(ModelFrameGroups, 28);
		const GameValue Session =
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::ProgressDataEnchantmentLevels);
		const GameValue ShortTable = Runtime.At(ShortTables2,
			Runtime.At(Session,
				Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesCounters),
					85)));
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow2,
			ShortTable,
			25,
			275,
			Runtime.At(ModelFrames, 28),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawEquipmentOptionsSpritePartsHeight);
		const GameValue SessionEntry =
			Runtime.At(Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
												 FieldId::SessionResourcesMenuText),
									  1),
						   0),
				1);
		const GameValue SessionEntry2 = Runtime.At(SessionEntry,
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesCounters), 85));
		const GameValue LookupColor = GameCanvasLogic::LookupColor(Runtime,
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesCounters), 85));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			SessionEntry2,
			LayoutRules::GameCanvasDrawEquipmentOptionsStringLeft,
			LayoutRules::GameCanvasDrawEquipmentOptionsStringTop,
			20,
			LookupColor,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel15));
		const GameValue Session2 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesEquipmentRows);
		const GameValue SessionEntry3 = Runtime.At(
			Runtime.At(Session2,
				Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesCounters),
					85)),
			0);
		const GameValue Session3 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesEquipmentGroups);
		const GameValue ScaledSessionEntry = IntMath::Multiply(SessionEntry3,
			Runtime.At(Runtime.At(Runtime.At(Runtime.At(Session3,
												 Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
													 FieldId::AnimationLibraryStageIndex)),
									  0),
						   1),
				6));
		const GameValue Text = Runtime.FinishText(Runtime.AppendNumber(TextBuilder,
			Runtime.Divide(IntMath::Multiply(ScaledSessionEntry,
							   Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
											  FieldId::SessionTablesEquipmentBonuses),
								   4)),
				10000)));
		const GameValue CharacterWidth = IntMath::Add(55,
			IntMath::Multiply(Runtime.Field(Self, FieldId::GameCanvasCharacterWidth),
				LayoutRules::GameCanvasDrawEquipmentOptionsCharacterWidthOffset));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text,
			CharacterWidth,
			LayoutRules::GameCanvasDrawEquipmentOptionsStringTop,
			20,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue Text2 = Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel);
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text2,
			LayoutRules::GameCanvasDrawEquipmentOptionsStringLeftStep2,
			LayoutRules::GameCanvasDrawEquipmentOptionsStringTopStep2,
			20,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		GameValue Index2 = 0;

		while (Index2 < 3)
		{
			const GameValue ImageRow3 = Runtime.At(ImageRows, 28);
			const GameValue ShortTables3 = Runtime.At(ModelFrameGroups, 28);
			const GameValue Session4 =
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::ProgressDataEquipmentLevels);
			const GameValue Session5 =
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesEquipmentGroups);
			const GameValue SessionEntry4 =
				Runtime.At(Runtime.At(Runtime.At(Session5,
										  Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
											  FieldId::AnimationLibraryStageIndex)),
							   0),
					1);
			const GameValue ShortTable2 =
				Runtime.At(ShortTables3, Runtime.At(Session4, Runtime.At(SessionEntry4, IntMath::Add(Index2, 7))));
			const GameValue CharacterWidth2 = IntMath::Add(
				IntMath::Add(25, IntMath::ShiftLeft(Runtime.Field(Self, FieldId::GameCanvasCharacterWidth), 1)), 5);
			const GameValue AdjustedIndex = IntMath::Subtract(
				CanvasSize::Height, IntMath::Subtract(IntMath::Add(70, IntMath::Multiply(Index2, 22)), 3));
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow3,
				ShortTable2,
				CharacterWidth2,
				AdjustedIndex,
				Runtime.At(ModelFrames, 28),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawEquipmentOptionsSpritePartsHeight);
			const GameValue SessionEntry5 =
				Runtime.At(Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
													 FieldId::SessionResourcesMenuText),
										  1),
							   0),
					0);
			const GameValue Session6 =
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesEquipmentGroups);
			const GameValue SessionEntry6 =
				Runtime.At(Runtime.At(Runtime.At(Session6,
										  Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
											  FieldId::AnimationLibraryStageIndex)),
							   0),
					1);
			const GameValue SessionEntry7 =
				Runtime.At(SessionEntry5, Runtime.At(SessionEntry6, IntMath::Add(Index2, 7)));
			const GameValue CharacterWidth3 = IntMath::Add(
				IntMath::Add(
					IntMath::Add(25, IntMath::ShiftLeft(Runtime.Field(Self, FieldId::GameCanvasCharacterWidth), 1)), 5),
				30);
			const GameValue AdjustedIndex2 = IntMath::Add(70, IntMath::Multiply(Index2, 22));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				SessionEntry7,
				CharacterWidth3,
				AdjustedIndex2,
				20,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			Index2 = IntMath::Add(Index2, 1);
		}

		GameCanvasLogic::ConfigureFont(
			Runtime, RenderColors::RgbFDFFCA, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder2 =
			Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel2));
		const GameValue Session7 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesEnchantmentValues);
		const GameValue SessionEntry9 = Runtime.At(Session7,
			Runtime.Field(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionHero),
				FieldId::BattleActorUpgradeCategory));
		const GameValue Session8 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesEquipmentBonuses);
		const GameValue Session9 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesUpgradeRows);
		const GameValue TextBuilder3 = Runtime.AppendNumber(TextBuilder2,
			Runtime.Divide(
				IntMath::Multiply(SessionEntry9,
					Runtime.At(Session8,
						Runtime.At(Runtime.At(Session9,
									   Runtime.Field(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
														 FieldId::GameSessionHero),
										   FieldId::BattleActorUpgradeCategory)),
							2))),
				100));
		Runtime.DrawTextLine(Graphics,
			Runtime.FinishText(TextBuilder3),
			LayoutRules::GameCanvasDrawEquipmentOptionsTextLineAnchorX,
			LayoutRules::GameCanvasDrawEquipmentOptionsTextLineAnchorY,
			20);
		const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		const GameValue TextBuffer3 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder4 =
			Runtime.AppendText(TextBuffer3, Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel3));
		const GameValue TextBuilder5 = Runtime.AppendNumber(TextBuilder4,
			Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
									  FieldId::SessionTablesRewardRows),
						   Index),
				2));
		Runtime.DrawTextLine(Graphics2,
			Runtime.FinishText(
				Runtime.AppendText(TextBuilder5, Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel4))),
			LayoutRules::GameCanvasDrawEquipmentOptionsTextLineAnchorX,
			LayoutRules::GameCanvasDrawEquipmentOptionsTextLineAnchorYStep2,
			20);

		if (Index == 10)
		{
			const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics3,
				Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel5),
				LayoutRules::GameCanvasDrawEquipmentOptionsTextLineAnchorX,
				LayoutRules::GameCanvasDrawEquipmentOptionsTextLineAnchorYStep3,
				20);
		}
		else
		{
			const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics3,
				Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel6),
				LayoutRules::GameCanvasDrawEquipmentOptionsTextLineAnchorX,
				LayoutRules::GameCanvasDrawEquipmentOptionsTextLineAnchorYStep3,
				20);
		}

		const GameValue Graphics4 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		const GameValue TextBuffer4 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder6 =
			Runtime.AppendText(TextBuffer4, Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel3));
		const GameValue TextBuilder7 = Runtime.AppendNumber(TextBuilder6,
			Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
									  FieldId::SessionTablesRewardRows),
						   Index),
				1));
		Runtime.DrawTextLine(Graphics4,
			Runtime.FinishText(
				Runtime.AppendText(TextBuilder7, Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel7))),
			LayoutRules::GameCanvasDrawEquipmentOptionsTextLineAnchorX,
			LayoutRules::GameCanvasDrawEquipmentOptionsTextLineAnchorYStep4,
			20);
		const GameValue TextBuffer5 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder8 = Runtime.AppendNumber(
			Runtime.AppendText(TextBuffer5, Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel8)), Row);
		const GameValue TextBuilder9 = Runtime.AppendText(TextBuilder8, Runtime.Intern(ResourceNames::Path));
		const GameValue SessionEntry8 = Runtime.At(
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesRewardRows),
				Index),
			2);
		const GameValue TextBuilder10 = Runtime.AppendNumber(TextBuilder9,
			Runtime.Divide(SessionEntry8,
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
										  FieldId::SessionTablesRewardRows),
							   Index),
					1)));
		const GameValue Text3 = Runtime.FinishText(
			Runtime.AppendText(TextBuilder10, Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel9)));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text3,
			LayoutRules::GameCanvasDrawEquipmentOptionsStringLeftStep2,
			LayoutRules::GameCanvasDrawEquipmentOptionsStringTopStep3,
			20,
			RenderColors::Red,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	}
	else
	{
		if (Index != 1 && Index != 3)
		{
			if (Index == 2 || Index == 4)
			{
				const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
				const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 21);
				GameCanvasLogic::DrawSpriteParts(Runtime,
					Self,
					ImageRow2,
					ModelFrameGroupsEntry2,
					0,
					209,
					Runtime.At(ModelFrames, 27),
					1,
					0,
					0,
					0,
					0,
					CanvasSize::Width,
					LayoutRules::GameCanvasDrawEquipmentOptionsSpritePartsHeight);
			}
		}
		else
		{
			const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 21);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow2,
				ModelFrameGroupsEntry2,
				0,
				231,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawEquipmentOptionsSpritePartsHeight);
		}

		GameCanvasLogic::ConfigureFont(
			Runtime, RenderColors::RgbFDFFCA, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));

		for (GameValue Index2 = 0; Index2 < Runtime.Length(Runtime.At(MenuLabels, Index));
			Index2 = IntMath::Add(Index2, 1))
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(MenuLabels, Index), Index2);
			Runtime.DrawTextLine(Graphics,
				ModelFrameGroupsEntry2,
				LayoutRules::GameCanvasDrawEquipmentOptionsTextLineAnchorX,
				IntMath::Add(48, IntMath::Multiply(Index2, 22)),
				20);
		}

		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder = Runtime.AppendNumber(
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel8)), Row);
		const GameValue TextBuilder2 = Runtime.AppendText(TextBuilder, Runtime.Intern(ResourceNames::Path));
		const GameValue SessionEntry = Runtime.At(
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesRewardRows),
				Index),
			2);
		const GameValue TextBuilder3 = Runtime.AppendNumber(TextBuilder2,
			Runtime.Divide(SessionEntry,
				Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
										  FieldId::SessionTablesRewardRows),
							   Index),
					1)));
		const GameValue Text = Runtime.FinishText(
			Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel9)));
		const GameValue AdjustedStringRows =
			IntMath::Add(48, IntMath::Multiply(Runtime.Length(Runtime.At(MenuLabels, Index)), 22));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text,
			LayoutRules::GameCanvasDrawEquipmentOptionsStringLeftStep2,
			AdjustedStringRows,
			20,
			RenderColors::Red,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	}

	const GameValue ImageRow4 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry3 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 16);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow4,
		ModelFrameGroupsEntry3,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawEquipmentOptionsSpritePartsHeight);
	const GameValue ImageRow5 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry4 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 47);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow5,
		ModelFrameGroupsEntry4,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawEquipmentOptionsSpritePartsHeight);

	switch (int(Column))
	{
		case 1:
		{
			const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow2,
				ModelFrameGroupsEntry2,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawEquipmentOptionsSpritePartsHeight);
			const GameValue ImageRow3 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry5 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 10);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow3,
				ModelFrameGroupsEntry5,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawEquipmentOptionsSpritePartsHeight);
			const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel10);
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text,
				LayoutRules::GameCanvasDrawEquipmentOptionsStringLeftStep3,
				LayoutRules::GameCanvasDrawEquipmentOptionsStringTopStep4,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			return;
		}
		case 2:
		{
			const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow2,
				ModelFrameGroupsEntry2,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawEquipmentOptionsSpritePartsHeight);
			const GameValue ImageRow3 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry5 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 10);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow3,
				ModelFrameGroupsEntry5,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawEquipmentOptionsSpritePartsHeight);
			const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel11);
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text,
				LayoutRules::GameCanvasDrawEquipmentOptionsStringLeftStep3,
				LayoutRules::GameCanvasDrawEquipmentOptionsStringTopStep4,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue ImageRow6 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry6 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 16);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow6,
				ModelFrameGroupsEntry6,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawEquipmentOptionsSpritePartsHeight);
			return;
		}
		case 3:
		{
			const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow2,
				ModelFrameGroupsEntry2,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawEquipmentOptionsSpritePartsHeight);
			const GameValue ImageRow3 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry5 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 10);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow3,
				ModelFrameGroupsEntry5,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawEquipmentOptionsSpritePartsHeight);
			const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel12);
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text,
				LayoutRules::GameCanvasDrawEquipmentOptionsStringLeftStep3,
				LayoutRules::GameCanvasDrawEquipmentOptionsStringTopStep4,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue ImageRow6 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry6 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 16);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow6,
				ModelFrameGroupsEntry6,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawEquipmentOptionsSpritePartsHeight);
			return;
		}
		case 4:
		{
			const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow2,
				ModelFrameGroupsEntry2,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawEquipmentOptionsSpritePartsHeight);
			const GameValue ImageRow3 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry5 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 11);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow3,
				ModelFrameGroupsEntry5,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawEquipmentOptionsSpritePartsHeight);
			const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel11);
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text,
				LayoutRules::GameCanvasDrawEquipmentOptionsStringLeftStep3,
				LayoutRules::GameCanvasDrawEquipmentOptionsStringTopStep5,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder = Runtime.AppendNumber(
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel8)),
				Row);
			const GameValue Text2 = Runtime.FinishText(
				Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel13)));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text2,
				LayoutRules::GameCanvasDrawEquipmentOptionsStringLeftStep3,
				LayoutRules::GameCanvasDrawEquipmentOptionsStringTopStep6,
				17,
				RenderColors::Red,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue Text3 = Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel14);
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text3,
				LayoutRules::GameCanvasDrawEquipmentOptionsStringLeftStep3,
				LayoutRules::GameCanvasDrawEquipmentOptionsStringTopStep7,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue ImageRow6 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry6 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 16);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow6,
				ModelFrameGroupsEntry6,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawEquipmentOptionsSpritePartsHeight);
			const GameValue ImageRow7 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry7 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 47);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow7,
				ModelFrameGroupsEntry7,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawEquipmentOptionsSpritePartsHeight);
			return;
		}
		default:
		{
			return;
		}
	}
}

void GameCanvasLogic::DrawItemPanel(Engine& Runtime,
	GameValue Self,
	GameValue ImageRows,
	GameValue StageData,
	GameValue DialogState,
	GameValue Inventory,
	GameValue StatChanges,
	GameValue ActivePageEntry,
	GameValue SourceActivePageEntry,
	GameValue HeroStats,
	GameValue MenuTextEntry,
	GameValue ModelFrames,
	GameValue ModelFrameGroups)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ImageRow = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 6);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow,
		ModelFrameGroupsEntry,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);

	if (ActivePageEntry != 0 &&
		(ActivePageEntry != 2 && ActivePageEntry != 3 ||
			Runtime.At(StatChanges, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)) >= 8 &&
				Runtime.At(StatChanges, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)) <= 17))
	{
		if (ActivePageEntry == 1 ||
			(ActivePageEntry == 2 || ActivePageEntry == 3) &&
				Runtime.At(StatChanges, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)) >= 8 &&
				Runtime.At(StatChanges, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)) <= 17)
		{
			const GameValue ImageRow2 = Runtime.At(ImageRows, 28);
			const GameValue ShortTables2 = Runtime.At(ModelFrameGroups, 28);
			const GameValue Session4 =
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::ProgressDataConsumableValues);
			const GameValue ShortTable = Runtime.At(ShortTables2,
				Runtime.At(Session4, Runtime.At(StatChanges, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0))));
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow2,
				ShortTable,
				28,
				260,
				Runtime.At(ModelFrames, 28),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
			const GameValue StringRow = Runtime.At(MenuTextEntry, 4);
			const GameValue TextBuilder2 = Runtime.AppendText(TextBuilder,
				Runtime.At(StringRow, Runtime.At(StatChanges, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0))));
			const GameValue TextBuilder3 =
				Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel));
			const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
			const GameValue Text = Runtime.FinishText(Runtime.AppendNumber(TextBuilder3,
				GameSessionLogic::ItemValue(Runtime,
					Session,
					Runtime.At(StatChanges, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)),
					1)));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text,
				LayoutRules::GameCanvasDrawItemPanelStringLeft,
				LayoutRules::GameCanvasDrawItemPanelStringTop,
				20,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue Text2 = Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel2);
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text2,
				LayoutRules::GameCanvasDrawItemPanelStringLeftStep2,
				LayoutRules::GameCanvasDrawItemPanelStringTopStep2,
				20,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue Session2 = Runtime.Field(Self, FieldId::GameCanvasSession);
			GameSessionLogic::DrawObjectParts(
				Runtime, Session2, Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 7), 0, 0);
			const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder4 =
				Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
			const GameValue Text3 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder4,
				Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesCounters),
					8)));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text3,
				LayoutRules::GameCanvasDrawItemPanelStringLeftStep3,
				LayoutRules::GameCanvasDrawItemPanelStringTopStep3,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue TextBuffer3 = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder5 =
				Runtime.AppendText(TextBuffer3, Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel3));
			const GameValue Session3 = Runtime.Field(Self, FieldId::GameCanvasSession);
			const GameValue ByteEntry = Runtime.At(StatChanges, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0));
			const GameValue Text4 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder5,
				GameSessionLogic::ItemValue(Runtime,
					Session3,
					ByteEntry,
					Runtime.At(
						Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesCounters),
						8))));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text4,
				LayoutRules::GameCanvasDrawItemPanelStringLeftStep2,
				LayoutRules::GameCanvasDrawItemPanelStringTopStep4,
				20,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue TextBuffer4 = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder6 =
				Runtime.AppendText(TextBuffer4, Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel4));
			const GameValue Text5 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder6,
				Runtime.At(Inventory, Runtime.At(StatChanges, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)))));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text5,
				LayoutRules::GameCanvasDrawItemPanelStringLeftStep2,
				LayoutRules::GameCanvasDrawItemPanelStringTopStep5,
				20,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue TextBuffer5 = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder7 =
				Runtime.AppendText(TextBuffer5, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
			const GameValue Text6 = Runtime.FinishText(
				Runtime.AppendNumber(TextBuilder7, Runtime.At(Runtime.Field(HeroStats, FieldId::HeroStatsWallet), 0)));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text6,
				LayoutRules::GameCanvasDrawItemPanelStringLeftStep4,
				LayoutRules::GameCanvasDrawItemPanelStringTopStep6,
				20,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		}
	}
	else
	{
		const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
		GameSessionLogic::DrawObjectParts(
			Runtime, Session, Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 0), 0, 0);
		const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel5);
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text,
			LayoutRules::GameCanvasDrawItemPanelStringLeftStep5,
			LayoutRules::GameCanvasDrawItemPanelStringTopStep7,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel6));
		const GameValue Text2 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder,
			Runtime.At(Inventory, Runtime.At(StatChanges, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)))));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text2,
			LayoutRules::GameCanvasDrawItemPanelStringLeftStep6,
			LayoutRules::GameCanvasDrawItemPanelStringTopStep8,
			20,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 21);
		const GameValue AdjustedByteRows = IntMath::Subtract(CanvasSize::Height,
			IntMath::Add(67, IntMath::Multiply(26, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 1))));
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow2,
			ModelFrameGroupsEntry2,
			0,
			AdjustedByteRows,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);
		GameValue Index = 0;

		GameValue LookupColor = 0;
		GameValue LookupColor2 = 0;

		while (Index < 3 && Index < Runtime.Length(StatChanges))
		{
			const GameValue ImageRow3 = Runtime.At(ImageRows, 28);
			const GameValue ShortTables2 = Runtime.At(ModelFrameGroups, 28);
			const GameValue Session4 =
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::ProgressDataConsumableValues);
			const GameValue ShortTable = Runtime.At(ShortTables2,
				Runtime.At(Session4,
					Runtime.At(StatChanges, IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index))));
			const GameValue AdjustedIndex =
				IntMath::Subtract(CanvasSize::Height, IntMath::Add(67, IntMath::Multiply(Index, 26)));
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow3,
				ShortTable,
				25,
				AdjustedIndex,
				Runtime.At(ModelFrames, 28),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);

			if (Index != Runtime.At(Runtime.At(SourceActivePageEntry, 0), 1))
			{
				const GameValue StringRow = Runtime.At(MenuTextEntry, 4);
				const GameValue StringRowEntry = Runtime.At(StringRow,
					Runtime.At(StatChanges, IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)));
				const GameValue AdjustedIndex2 = IntMath::Add(68, IntMath::Multiply(Index, 26));
				const GameValue Matches =
					Runtime.At(StatChanges, IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)) <
					18;
				const GameValue DrawItemPanelPart = 105;
				const GameValue DrawItemPanelPart2 = 17;

				if (Matches == 0)
				{
					if (Runtime.At(StatChanges,
							IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)) <= 27)
					{
						LookupColor = GameCanvasLogic::LookupColor(Runtime,
							IntMath::Subtract(
								Runtime.At(StatChanges,
									IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)),
								18));
					}
					else
					{
						if (Runtime.At(StatChanges,
								IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)) >= 0)
						{
							if (Runtime.At(StatChanges,
									IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)) <= 2)
							{
								LookupColor = Runtime.At(Inventory,
												  Runtime.At(StatChanges,
													  IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2),
														  Index))) == 1
									? RenderColors::Rgb3F3F3F
									: RenderColors::RgbFDFFCA;
							}
							else
							{
								LookupColor = RenderColors::RgbFDFFCA;
							}
						}
						else
						{
							LookupColor = RenderColors::RgbFDFFCA;
						}
					}
				}
				else
				{
					if (Runtime.At(
							StatChanges, IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)) >= 0)
					{
						if (Runtime.At(StatChanges,
								IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)) <= 2)
						{
							LookupColor =
								Runtime.At(Inventory,
									Runtime.At(StatChanges,
										IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index))) == 1
								? RenderColors::Rgb3F3F3F
								: RenderColors::RgbFDFFCA;
						}
						else
						{
							LookupColor = RenderColors::RgbFDFFCA;
						}
					}
					else
					{
						LookupColor = RenderColors::RgbFDFFCA;
					}
				}

				GameCanvasLogic::DrawString(Runtime,
					Self,
					StringRowEntry,
					DrawItemPanelPart,
					AdjustedIndex2,
					DrawItemPanelPart2,
					LookupColor,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			}
			else
			{
				const GameValue StringRow = Runtime.At(MenuTextEntry, 4);
				const GameValue StringRowEntry = Runtime.At(StringRow,
					Runtime.At(StatChanges, IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)));
				const GameValue AdjustedIndex2 = IntMath::Add(68, IntMath::Multiply(Index, 26));
				const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
				const GameValue Font = Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0);
				const GameValue Matches =
					Runtime.At(StatChanges, IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)) <
					18;
				const GameValue DrawItemPanelPart = 105;
				const GameValue DrawItemPanelPart2 = 17;

				if (Matches == 0)
				{
					if (Runtime.At(StatChanges,
							IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)) <= 27)
					{
						LookupColor2 = GameCanvasLogic::LookupColor(Runtime,
							IntMath::Subtract(
								Runtime.At(StatChanges,
									IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)),
								18));
					}
					else
					{
						if (Runtime.At(StatChanges,
								IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)) >= 0)
						{
							if (Runtime.At(StatChanges,
									IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)) <= 2)
							{
								LookupColor2 = Runtime.At(Inventory,
												   Runtime.At(StatChanges,
													   IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2),
														   Index))) == 1
									? RenderColors::Rgb3F3F3F
									: RenderColors::RgbFDFFCA;
							}
							else
							{
								LookupColor2 = RenderColors::RgbFDFFCA;
							}
						}
						else
						{
							LookupColor2 = RenderColors::RgbFDFFCA;
						}
					}
				}
				else
				{
					if (Runtime.At(
							StatChanges, IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)) >= 0)
					{
						if (Runtime.At(StatChanges,
								IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)) <= 2)
						{
							LookupColor2 =
								Runtime.At(Inventory,
									Runtime.At(StatChanges,
										IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index))) == 1
								? RenderColors::Rgb3F3F3F
								: RenderColors::RgbFDFFCA;
						}
						else
						{
							LookupColor2 = RenderColors::RgbFDFFCA;
						}
					}
					else
					{
						LookupColor2 = RenderColors::RgbFDFFCA;
					}
				}

				GameCanvasLogic::DrawOutlinedText(Runtime,
					StringRowEntry,
					DrawItemPanelPart,
					AdjustedIndex2,
					DrawItemPanelPart2,
					Graphics,
					Font,
					LookupColor2,
					0);
			}

			const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder2 =
				Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
			const GameValue Session2 = Runtime.Field(Self, FieldId::GameCanvasSession);
			const GameValue Text3 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder2,
				GameSessionLogic::ItemValue(Runtime,
					Session2,
					Runtime.At(StatChanges, IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index)),
					1)));
			const GameValue AdjustedIndex3 = IntMath::Add(68, IntMath::Multiply(Index, 26));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text3,
				LayoutRules::GameCanvasDrawItemPanelStringLeftStep5,
				AdjustedIndex3,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			Index = IntMath::Add(Index, 1);
		}

		const GameValue Session3 = Runtime.Field(Self, FieldId::GameCanvasSession);
		const GameValue ItemRowEntry = Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 10);
		GameSessionLogic::DrawObjectParts(Runtime,
			Session3,
			ItemRowEntry,
			LayoutRules::GameCanvasDrawItemPanelObjectPartsOffsetX,
			IntMath::Subtract(
				0, IntMath::Add(67, IntMath::Multiply(26, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 1)))));
		const GameValue SourceActivePageEntryEntry = Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0);
		GameCanvasLogic::DrawHudParts(Runtime,
			Self,
			ImageRows,
			200,
			49,
			SourceActivePageEntryEntry,
			Runtime.Length(StatChanges),
			ModelFrames,
			ModelFrameGroups);

		if (Runtime.At(StatChanges, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)) < 18)
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue StringRow = Runtime.At(MenuTextEntry, 5);
			const GameValue StringRowEntry =
				Runtime.At(StringRow, Runtime.At(StatChanges, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)));
			GameCanvasLogic::Render(Runtime,
				Graphics,
				StringRowEntry,
				RenderColors::RgbFDFFCA,
				LayoutRules::GameCanvasDrawItemPanelTop,
				LayoutRules::GameCanvasDrawItemPanelWidth,
				LayoutRules::GameCanvasDrawItemPanelHeight,
				205,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		}
		else
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder2 =
				Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel7));
			const GameValue Session5 =
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesEquipmentRows);
			const GameValue TextBuilder3 = Runtime.AppendNumber(TextBuilder2,
				Runtime.At(Runtime.At(Session5,
							   IntMath::Subtract(
								   Runtime.At(StatChanges, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)), 18)),
					0));
			const GameValue TextBuilder4 =
				Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel8));
			const GameValue StringRow = Runtime.At(MenuTextEntry, 3);
			const GameValue Text3 = Runtime.FinishText(Runtime.AppendText(TextBuilder4,
				Runtime.At(StringRow,
					IntMath::Subtract(
						Runtime.At(StatChanges, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)), 18))));
			GameCanvasLogic::Render(Runtime,
				Graphics,
				Text3,
				RenderColors::RgbFDFFCA,
				LayoutRules::GameCanvasDrawItemPanelTop,
				LayoutRules::GameCanvasDrawItemPanelWidth,
				LayoutRules::GameCanvasDrawItemPanelHeight,
				205,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		}

		const GameValue TextBuffer3 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder5 =
			Runtime.AppendText(TextBuffer3, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
		const GameValue Text4 = Runtime.FinishText(
			Runtime.AppendNumber(TextBuilder5, Runtime.At(Runtime.Field(HeroStats, FieldId::HeroStatsWallet), 0)));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text4,
			LayoutRules::GameCanvasDrawItemPanelStringLeftStep4,
			LayoutRules::GameCanvasDrawItemPanelStringTopStep6,
			20,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));

		if (ActivePageEntry == 0 && DialogState == 1)
		{
			const GameValue ImageRow3 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry3 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow3,
				ModelFrameGroupsEntry3,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);
			const GameValue ImageRow4 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry4 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 10);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow4,
				ModelFrameGroupsEntry4,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue Text3 = Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel9);
			GameCanvasLogic::Render(Runtime,
				Graphics,
				Text3,
				RenderColors::RgbFDFFCA,
				LayoutRules::GameCanvasDrawItemPanelTopStep2,
				LayoutRules::GameCanvasDrawItemPanelWidthStep2,
				LayoutRules::GameCanvasDrawItemPanelHeightStep2,
				151,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue ImageRow5 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry5 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 16);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow5,
				ModelFrameGroupsEntry5,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);
			const GameValue ImageRow6 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry6 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 47);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow6,
				ModelFrameGroupsEntry6,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);
		}
		else
		{
			if (ActivePageEntry == 0 && DialogState == 2)
			{
				const GameValue ImageRow3 = Runtime.At(ImageRows, 27);
				const GameValue ModelFrameGroupsEntry3 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
				GameCanvasLogic::DrawSpriteParts(Runtime,
					Self,
					ImageRow3,
					ModelFrameGroupsEntry3,
					0,
					CanvasSize::Height,
					Runtime.At(ModelFrames, 27),
					1,
					0,
					0,
					0,
					0,
					CanvasSize::Width,
					LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);
				const GameValue ImageRow4 = Runtime.At(ImageRows, 27);
				const GameValue ModelFrameGroupsEntry4 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 10);
				GameCanvasLogic::DrawSpriteParts(Runtime,
					Self,
					ImageRow4,
					ModelFrameGroupsEntry4,
					0,
					CanvasSize::Height,
					Runtime.At(ModelFrames, 27),
					1,
					0,
					0,
					0,
					0,
					CanvasSize::Width,
					LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);
				const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
				const GameValue Text3 = Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel10);
				GameCanvasLogic::Render(Runtime,
					Graphics,
					Text3,
					RenderColors::RgbFDFFCA,
					LayoutRules::GameCanvasDrawItemPanelTopStep2,
					LayoutRules::GameCanvasDrawItemPanelWidthStep2,
					LayoutRules::GameCanvasDrawItemPanelHeightStep2,
					151,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
				const GameValue ImageRow5 = Runtime.At(ImageRows, 27);
				const GameValue ModelFrameGroupsEntry5 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 16);
				GameCanvasLogic::DrawSpriteParts(Runtime,
					Self,
					ImageRow5,
					ModelFrameGroupsEntry5,
					0,
					CanvasSize::Height,
					Runtime.At(ModelFrames, 27),
					1,
					0,
					0,
					0,
					0,
					CanvasSize::Width,
					LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);
				const GameValue ImageRow6 = Runtime.At(ImageRows, 27);
				const GameValue ModelFrameGroupsEntry6 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 47);
				GameCanvasLogic::DrawSpriteParts(Runtime,
					Self,
					ImageRow6,
					ModelFrameGroupsEntry6,
					0,
					CanvasSize::Height,
					Runtime.At(ModelFrames, 27),
					1,
					0,
					0,
					0,
					0,
					CanvasSize::Width,
					LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);
			}
		}

		const GameValue Text5 = Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel11);
		const GameValue LineHeight =
			IntMath::Add(IntMath::Subtract(CanvasSize::Height, Runtime.Field(Self, FieldId::GameCanvasLineHeight)), 2);
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text5,
			LayoutRules::GameCanvasDrawItemPanelStringLeftStep7,
			LineHeight,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	}

	if (ActivePageEntry == 2)
	{
		const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow2,
			ModelFrameGroupsEntry2,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);
		const GameValue ImageRow3 = Runtime.At(ImageRows, 27);
		const GameValue SourceActivePageEntryEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 11);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow3,
			SourceActivePageEntryEntry,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel12));
		const GameValue TextBuilder2 = Runtime.AppendNumber(TextBuilder,
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesCounters), 8));
		const GameValue Text = Runtime.FinishText(
			Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel13)));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text,
			LayoutRules::GameCanvasDrawItemPanelStringLeftStep7,
			LayoutRules::GameCanvasDrawItemPanelStringTopStep9,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue ImageRow4 = Runtime.At(ImageRows, 28);
		const GameValue ShortTables2 = Runtime.At(ModelFrameGroups, 28);
		const GameValue Session4 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::ProgressDataConsumableValues);
		const GameValue ShortTable = Runtime.At(ShortTables2,
			Runtime.At(Session4, Runtime.At(StatChanges, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0))));
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow4,
			ShortTable,
			59,
			201,
			Runtime.At(ModelFrames, 28),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);
		const GameValue StringRow = Runtime.At(MenuTextEntry, 4);
		const GameValue StringRowEntry =
			Runtime.At(StringRow, Runtime.At(StatChanges, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			StringRowEntry,
			LayoutRules::GameCanvasDrawItemPanelStringLeftStep8,
			LayoutRules::GameCanvasDrawItemPanelStringTopStep10,
			20,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder3 =
			Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel14));
		const GameValue Text2 = Runtime.FinishText(
			Runtime.AppendNumber(TextBuilder3, Runtime.At(Runtime.Field(HeroStats, FieldId::HeroStatsWallet), 1)));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text2,
			LayoutRules::GameCanvasDrawItemPanelStringLeftStep7,
			LayoutRules::GameCanvasDrawItemPanelStringTopStep3,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue Text3 = Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel15);
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text3,
			LayoutRules::GameCanvasDrawItemPanelStringLeftStep7,
			LayoutRules::GameCanvasDrawItemPanelStringTopStep11,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue ImageRow5 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry3 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 45);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow5,
			ModelFrameGroupsEntry3,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);
		const GameValue ImageRow6 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry4 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 47);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow6,
			ModelFrameGroupsEntry4,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);
	}

	if (ActivePageEntry != 3)
	{
		return;
	}

	const GameValue ImageRow7 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry7 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow7,
		ModelFrameGroupsEntry7,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);
	const GameValue ImageRow8 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry8 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 10);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow8,
		ModelFrameGroupsEntry8,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);
	const GameValue DrawItemPanelRows = Runtime.Array(Kind::ArrayOfObject, 5);
	const GameValue DrawItemPanelRows2 = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.Fill(DrawItemPanelRows2, 0, {Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel11)});
	Runtime.SetAt(DrawItemPanelRows, 0, DrawItemPanelRows2);
	const GameValue DrawItemPanelRows3 = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.Fill(DrawItemPanelRows3, 0, {Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel16)});
	Runtime.SetAt(DrawItemPanelRows, 1, DrawItemPanelRows3);
	const GameValue DrawItemPanelRows4 = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.Fill(DrawItemPanelRows4, 0, {Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel17)});
	Runtime.SetAt(DrawItemPanelRows, 2, DrawItemPanelRows4);
	const GameValue DrawItemPanelRows5 = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.Fill(DrawItemPanelRows5,
		0,
		{Runtime.Intern(GameMessages::GameCanvasDrawEquipmentOptionsLabel11),
			Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel18)});
	Runtime.SetAt(DrawItemPanelRows, 3, DrawItemPanelRows5);
	const GameValue DrawItemPanelRows6 = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.Fill(DrawItemPanelRows6, 0, {Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel19)});
	Runtime.SetAt(DrawItemPanelRows, 4, DrawItemPanelRows6);

	if (DialogState == 3)
	{
		const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(DrawItemPanelRows, DialogState), 0);
		GameCanvasLogic::DrawString(Runtime,
			Self,
			ModelFrameGroupsEntry2,
			LayoutRules::GameCanvasDrawItemPanelStringLeftStep7,
			LayoutRules::GameCanvasDrawItemPanelStringTopStep12,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue SourceActivePageEntryEntry = Runtime.At(Runtime.At(DrawItemPanelRows, DialogState), 1);
		GameCanvasLogic::DrawString(Runtime,
			Self,
			SourceActivePageEntryEntry,
			LayoutRules::GameCanvasDrawItemPanelStringLeftStep7,
			LayoutRules::GameCanvasDrawItemPanelStringTopStep13,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	}
	else
	{
		const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(DrawItemPanelRows, DialogState), 0);
		GameCanvasLogic::DrawString(Runtime,
			Self,
			ModelFrameGroupsEntry2,
			LayoutRules::GameCanvasDrawItemPanelStringLeftStep7,
			LayoutRules::GameCanvasDrawItemPanelStringTopStep14,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	}

	const GameValue ImageRow9 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry9 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 16);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow9,
		ModelFrameGroupsEntry9,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawItemPanelSpritePartsHeight);
}

void GameCanvasLogic::DrawPlayTimeRewards(Engine& Runtime,
	GameValue Self,
	GameValue ImageRows,
	GameValue StageData,
	GameValue MenuSpacing,
	GameValue ActivePageEntry,
	GameValue MenuTextEntry,
	GameValue ModelFrames,
	GameValue ModelFrameGroups)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ImageRow = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 5);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow,
		ModelFrameGroupsEntry,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawPlayTimeRewardsSpritePartsHeight);
	const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
	GameSessionLogic::DrawObjectParts(
		Runtime, Session, Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 0), 0, 0);
	const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 21);
	const GameValue AdjustedByteRows = IntMath::Subtract(
		CanvasSize::Height, IntMath::Add(67, IntMath::Multiply(26, Runtime.At(Runtime.At(ActivePageEntry, 0), 1))));
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow2,
		ModelFrameGroupsEntry2,
		0,
		AdjustedByteRows,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawPlayTimeRewardsSpritePartsHeight);

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		if (Index == Runtime.At(Runtime.At(ActivePageEntry, 0), 1))
		{
			const GameValue StringRow = Runtime.At(MenuTextEntry, 8);
			const GameValue StringRowEntry = Runtime.At(
				StringRow, Runtime.At(MenuSpacing, IntMath::Add(Runtime.At(Runtime.At(ActivePageEntry, 0), 2), Index)));
			const GameValue AdjustedIndex = IntMath::Add(68, IntMath::Multiply(Index, 26));
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			GameCanvasLogic::DrawOutlinedText(Runtime,
				StringRowEntry,
				LayoutRules::GameCanvasDrawPlayTimeRewardsOutlinedTextLeft,
				AdjustedIndex,
				17,
				Graphics,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0),
				RenderColors::RgbFDFFCA,
				0);
		}
		else
		{
			const GameValue StringRow = Runtime.At(MenuTextEntry, 8);
			const GameValue StringRowEntry = Runtime.At(
				StringRow, Runtime.At(MenuSpacing, IntMath::Add(Runtime.At(Runtime.At(ActivePageEntry, 0), 2), Index)));
			const GameValue AdjustedIndex = IntMath::Add(68, IntMath::Multiply(Index, 26));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				StringRowEntry,
				LayoutRules::GameCanvasDrawPlayTimeRewardsStringLeft,
				AdjustedIndex,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		}
	}

	const GameValue ActivePageEntryEntry = Runtime.At(Runtime.At(ActivePageEntry, 0), 0);
	GameCanvasLogic::DrawHudParts(Runtime,
		Self,
		ImageRows,
		200,
		49,
		ActivePageEntryEntry,
		Runtime.Length(MenuSpacing),
		ModelFrames,
		ModelFrameGroups);
	GameCanvasLogic::ConfigureFont(
		Runtime, RenderColors::RgbFDFFCA, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));

	switch (int(Runtime.At(MenuSpacing, Runtime.At(Runtime.At(ActivePageEntry, 0), 0))))
	{
		case 0:
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorY,
				20);
			const GameValue SessionEntry = GameCanvasLogic::SplitTime(Runtime,
				Self,
				Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::ProgressDataPlayTimeValues),
					1));
			const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder = Runtime.AppendText(TextBuffer,
				GameCanvasLogic::FormatTimePart(Runtime,
					Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
								   FieldId::ProgressDataPlayTimeValues),
						0)));
			const GameValue TextBuilder2 =
				Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel2));
			const GameValue TextBuilder3 =
				Runtime.AppendText(TextBuilder2, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 1)));
			const GameValue TextBuilder4 =
				Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel2));
			Runtime.DrawTextLine(Graphics2,
				Runtime.FinishText(Runtime.AppendText(
					TextBuilder4, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 2)))),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorXStep2,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorYStep2,
				17);
			const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics3,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel3),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorYStep3,
				20);
			const GameValue Graphics4 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics4,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel4),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorXStep3,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorYStep4,
				20);
			break;
		}
		case 1:
		{
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel5));
			GameCanvasLogic::DrawClippedArea(Runtime,
				Self,
				1,
				15,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaWidth,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaHeight,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaLeft,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaTop,
				Runtime.FinishText(Runtime.AppendNumber(TextBuilder,
					Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
								   FieldId::ProgressDataRewardThresholds),
						0))),
				RenderColors::RgbFDFFCA);
			GameCanvasLogic::DrawClippedArea(Runtime,
				Self,
				1,
				15,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaWidth,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaHeight,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaLeft,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaTopStep2,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel6),
				RenderColors::RgbFDFFCA);
			GameCanvasLogic::DrawClippedArea(Runtime,
				Self,
				1,
				70,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaWidth,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaHeight,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaLeft,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaTopStep3,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel7),
				RenderColors::RgbFDFFCA);
			GameCanvasLogic::DrawClippedArea(Runtime,
				Self,
				1,
				15,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaWidth,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaHeight,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaLeft,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaTopStep4,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel8),
				RenderColors::RgbFDFFCA);
			GameCanvasLogic::DrawClippedArea(Runtime,
				Self,
				1,
				70,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaWidth,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaHeight,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaLeft,
				LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaTopStep5,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel9),
				RenderColors::RgbFDFFCA);
			break;
		}
		case 2:
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel10));
			const GameValue TextBuilder2 = Runtime.AppendNumber(TextBuilder,
				GameSessionLogic::UnlockPercentage(Runtime, Runtime.Field(Self, FieldId::GameCanvasSession)));
			Runtime.DrawTextLine(Graphics,
				Runtime.FinishText(Runtime.AppendText(
					TextBuilder2, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel11))),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorY,
				20);
			GameValue Index2 = 0;

			while (Index2 < 22)
			{
				if (Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
											  FieldId::ProgressDataProgressFlags),
								   Index2),
						0) == 0)
				{
					const GameValue AdjustedIndex =
						IntMath::Add(196, IntMath::Multiply(IntMath::ShiftLeft(Index2, 1), 24));
					GameCanvasLogic::DrawClippedArea(Runtime,
						Self,
						1,
						15,
						LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaWidthStep2,
						LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaHeight,
						LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaLeftStep2,
						AdjustedIndex,
						Runtime.At(Runtime.At(MenuTextEntry, 11), Index2),
						RenderColors::Red);
					const GameValue AdjustedIndex2 =
						IntMath::Add(196, IntMath::Multiply(IntMath::Add(IntMath::ShiftLeft(Index2, 1), 1), 24));
					GameCanvasLogic::DrawClippedArea(Runtime,
						Self,
						1,
						15,
						LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaWidthStep2,
						LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaHeight,
						LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaLeftStep2,
						AdjustedIndex2,
						Runtime.At(Runtime.At(MenuTextEntry, 12), Index2),
						RenderColors::Red);
				}
				else
				{
					const GameValue AdjustedIndex =
						IntMath::Add(196, IntMath::Multiply(IntMath::ShiftLeft(Index2, 1), 24));
					GameCanvasLogic::DrawClippedArea(Runtime,
						Self,
						1,
						15,
						LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaWidthStep2,
						LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaHeight,
						LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaLeftStep2,
						AdjustedIndex,
						Runtime.At(Runtime.At(MenuTextEntry, 11), Index2),
						RenderColors::RgbFDFFCA);
					const GameValue AdjustedIndex2 =
						IntMath::Add(196, IntMath::Multiply(IntMath::Add(IntMath::ShiftLeft(Index2, 1), 1), 24));
					GameCanvasLogic::DrawClippedArea(Runtime,
						Self,
						1,
						15,
						LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaWidthStep2,
						LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaHeight,
						LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaLeftStep2,
						AdjustedIndex2,
						Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel12),
						RenderColors::RgbFDFFCA);
				}

				Index2 = IntMath::Add(Index2, 1);
			}

			break;
		}
		case 3:
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel13));
			const GameValue TextBuilder2 = Runtime.AppendNumber(TextBuilder,
				Runtime.Divide(
					GameSessionLogic::CountProgressFlags(Runtime, Runtime.Field(Self, FieldId::GameCanvasSession)),
					22));
			Runtime.DrawTextLine(Graphics,
				Runtime.FinishText(Runtime.AppendText(
					TextBuilder2, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel11))),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorY,
				20);
			GameValue Index2 = 0;

			while (Index2 < 22)
			{
				const GameValue AdjustedIndex = IntMath::Add(196, IntMath::Multiply(Index2, 24));
				const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder3 =
					Runtime.AppendText(TextBuffer2, Runtime.At(Runtime.At(MenuTextEntry, 11), Index2));
				const GameValue TextBuilder4 = Runtime.AppendText(
					TextBuilder3, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel14));
				const GameValue TextBuilder5 = Runtime.AppendNumber(TextBuilder4,
					Runtime.At(Runtime.Field(
								   Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::ProgressDataRewardClaims),
						Index2));
				GameCanvasLogic::DrawClippedArea(Runtime,
					Self,
					1,
					15,
					LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaWidthStep2,
					LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaHeight,
					LayoutRules::GameCanvasDrawPlayTimeRewardsClippedAreaLeftStep2,
					AdjustedIndex,
					Runtime.FinishText(Runtime.AppendText(
						TextBuilder5, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel11))),
					RenderColors::RgbFDFFCA);
				Index2 = IntMath::Add(Index2, 1);
			}

			break;
		}
		case 4:
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel15));
			const GameValue TextBuilder2 = Runtime.AppendNumber(
				TextBuilder, GameSessionLogic::ProgressScore(Runtime, Runtime.Field(Self, FieldId::GameCanvasSession)));
			Runtime.DrawTextLine(Graphics,
				Runtime.FinishText(Runtime.AppendText(
					TextBuilder2, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel11))),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorY,
				20);

			for (GameValue Index2 = 0; Index2 < 10; Index2 = IntMath::Add(Index2, 1))
			{
				const GameValue AdjustedIndex = IntMath::Add(196, IntMath::Multiply(Index2, 24));
				const GameValue MenuTextEntryEntry = Runtime.At(Runtime.At(MenuTextEntry, 10), Index2);
				const GameValue Matches = Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
														 FieldId::ProgressDataRewardStatus),
											  Index2) != 0;
				const GameValue DrawPlayTimeRewardsPart = 1;
				const GameValue DrawPlayTimeRewardsPart2 = 15;
				const GameValue DrawPlayTimeRewardsPart3 = 196;
				const GameValue DrawPlayTimeRewardsPart4 = 210;
				const GameValue DrawPlayTimeRewardsPart5 = 72;
				const GameValue DrawPlayTimeRewardsPart6 = Matches == 0 ? RenderColors::Red : RenderColors::RgbFDFFCA;
				GameCanvasLogic::DrawClippedArea(Runtime,
					Self,
					DrawPlayTimeRewardsPart,
					DrawPlayTimeRewardsPart2,
					DrawPlayTimeRewardsPart3,
					DrawPlayTimeRewardsPart4,
					DrawPlayTimeRewardsPart5,
					AdjustedIndex,
					MenuTextEntryEntry,
					DrawPlayTimeRewardsPart6);
			}

			break;
		}
		case 5:
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel15));
			const GameValue TextBuilder2 = Runtime.AppendNumber(TextBuilder,
				GameSessionLogic::CompletionPercentage(Runtime, Runtime.Field(Self, FieldId::GameCanvasSession)));
			Runtime.DrawTextLine(Graphics,
				Runtime.FinishText(Runtime.AppendText(
					TextBuilder2, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel11))),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorY,
				20);
			const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics2,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel16),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorYStep2,
				20);
			const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics3,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel17),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorYStep3,
				20);
			break;
		}
		case 6:
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel18),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorY,
				20);
			const GameValue SessionEntry = GameCanvasLogic::SplitTime(Runtime,
				Self,
				Runtime.At(Runtime.Field(
							   Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesEquipmentValues),
					5));
			const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel19));
			const GameValue TextBuilder2 =
				Runtime.AppendText(TextBuilder, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 1)));
			const GameValue TextBuilder3 =
				Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel2));
			Runtime.DrawTextLine(Graphics2,
				Runtime.FinishText(Runtime.AppendText(
					TextBuilder3, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 2)))),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorYStep2,
				20);
			const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics3,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel20),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorYStep3,
				20);
			const GameValue Graphics4 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics4,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel21),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorXStep3,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorYStep4,
				20);
			break;
		}
		case 7:
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel22),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorY,
				20);
			const GameValue SessionEntry = GameCanvasLogic::SplitTime(Runtime,
				Self,
				Runtime.At(Runtime.Field(
							   Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesEquipmentValues),
					6));
			const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel19));
			const GameValue TextBuilder2 =
				Runtime.AppendText(TextBuilder, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 1)));
			const GameValue TextBuilder3 =
				Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel2));
			Runtime.DrawTextLine(Graphics2,
				Runtime.FinishText(Runtime.AppendText(
					TextBuilder3, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 2)))),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorYStep2,
				20);
			const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics3,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel20),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorYStep3,
				20);
			const GameValue Graphics4 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics4,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel23),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorXStep3,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorYStep4,
				20);
			break;
		}
		case 8:
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel24),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorY,
				20);
			const GameValue SessionEntry = GameCanvasLogic::SplitTime(Runtime,
				Self,
				Runtime.At(Runtime.Field(
							   Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesEquipmentValues),
					7));
			const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel19));
			const GameValue TextBuilder2 =
				Runtime.AppendText(TextBuilder, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 1)));
			const GameValue TextBuilder3 =
				Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel2));
			Runtime.DrawTextLine(Graphics2,
				Runtime.FinishText(Runtime.AppendText(
					TextBuilder3, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 2)))),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorYStep2,
				20);
			const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics3,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel20),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorYStep3,
				20);
			const GameValue Graphics4 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics4,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel25),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorXStep3,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorYStep4,
				20);
			break;
		}
		case 9:
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel26),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorY,
				20);
			const GameValue SessionEntry = GameCanvasLogic::SplitTime(Runtime,
				Self,
				Runtime.At(Runtime.Field(
							   Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesEquipmentValues),
					8));
			const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel19));
			const GameValue TextBuilder2 =
				Runtime.AppendText(TextBuilder, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 1)));
			const GameValue TextBuilder3 =
				Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel2));
			Runtime.DrawTextLine(Graphics2,
				Runtime.FinishText(Runtime.AppendText(
					TextBuilder3, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 2)))),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorYStep2,
				20);
			const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics3,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel20),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorX,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorYStep3,
				20);
			const GameValue Graphics4 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics4,
				Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel27),
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorXStep3,
				LayoutRules::GameCanvasDrawPlayTimeRewardsTextLineAnchorYStep4,
				20);
			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue ClipSize = Runtime.Field(Self, FieldId::GameCanvasClipSize);
	Runtime.SetAt(ClipSize, 0, IntMath::Add(Runtime.At(ClipSize, 0), 2));
	const GameValue ClipSizeEntry = Runtime.At(Runtime.Field(Self, FieldId::GameCanvasClipSize), 0);

	if (ClipSizeEntry < IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameCanvasClipSize), 1), 72))
	{
		return;
	}

	Runtime.SetAt(Runtime.Field(Self, FieldId::GameCanvasClipSize), 0, 0);
}

void GameCanvasLogic::DrawSellDialog(Engine& Runtime,
	GameValue Self,
	GameValue ImageRows,
	GameValue StageData,
	GameValue DialogState,
	GameValue Inventory,
	GameValue ItemChanges,
	GameValue EquipmentMenuOrder,
	GameValue UpgradeRows,
	GameValue ActivePageEntry,
	GameValue SourceActivePageEntry,
	GameValue HeroStats,
	GameValue MenuTextEntry,
	GameValue ModelFrames,
	GameValue ModelFrameGroups)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ImageRow = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 7);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow,
		ModelFrameGroupsEntry,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawSellDialogSpritePartsHeight);
	const GameValue SourceActivePageEntryEntry = Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0);
	const GameValue DrawSellDialogPart = SourceActivePageEntryEntry >= Runtime.Length(ItemChanges);

	const GameValue SourceActivePageEntryEntry2 = Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0);

	GameValue Total = 0;

	if (SourceActivePageEntryEntry2 >= Runtime.Length(ItemChanges))
	{
		Total = IntMath::Add(
			Runtime.At(Runtime.At(UpgradeRows,
						   Runtime.At(EquipmentMenuOrder, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0))),
				1),
			18);
	}
	else
	{
		Total = Runtime.At(EquipmentMenuOrder, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0));
	}

	const GameValue Total2 = Total;
	const GameValue SourceActivePageEntryEntry3 = Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0);
	const GameValue EquipmentMenuOrderEntry = SourceActivePageEntryEntry3 >= Runtime.Length(ItemChanges)
		? Runtime.At(EquipmentMenuOrder, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0))
		: Total2;

	if (ActivePageEntry != 0 &&
		(ActivePageEntry != 2 && ActivePageEntry != 3 ||
			DrawSellDialogPart == 0 &&
				(DrawSellDialogPart != 0 ||
					Runtime.At(EquipmentMenuOrder, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)) >= 8 &&
						Runtime.At(EquipmentMenuOrder, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)) <= 17)))
	{
		if (ActivePageEntry == 1 || (ActivePageEntry == 2 || ActivePageEntry == 3) && Total2 >= 8 && Total2 <= 17)
		{
			const GameValue ImageRow2 = Runtime.At(ImageRows, 28);
			const GameValue ShortTables2 = Runtime.At(ModelFrameGroups, 28);
			const GameValue ShortTable = Runtime.At(ShortTables2,
				Runtime.At(Runtime.Field(
							   Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::ProgressDataConsumableValues),
					Total2));
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow2,
				ShortTable,
				28,
				260,
				Runtime.At(ModelFrames, 28),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawSellDialogSpritePartsHeight);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
			const GameValue TextBuilder2 =
				Runtime.AppendText(TextBuilder, Runtime.At(Runtime.At(MenuTextEntry, 4), Total2));
			const GameValue TextBuilder3 =
				Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel));
			const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
			const GameValue Text = Runtime.FinishText(Runtime.AppendNumber(
				TextBuilder3, GameSessionLogic::SellPrice(Runtime, Session, 0, int8_t(EquipmentMenuOrderEntry), 1)));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text,
				LayoutRules::GameCanvasDrawSellDialogStringLeft,
				LayoutRules::GameCanvasDrawSellDialogStringTop,
				20,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue Text2 = Runtime.Intern(GameMessages::GameCanvasDrawSellDialogLabel);
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text2,
				LayoutRules::GameCanvasDrawSellDialogStringLeftStep2,
				LayoutRules::GameCanvasDrawSellDialogStringTopStep2,
				20,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue Session2 = Runtime.Field(Self, FieldId::GameCanvasSession);
			GameSessionLogic::DrawObjectParts(
				Runtime, Session2, Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 7), 0, 0);
			const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder4 =
				Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
			const GameValue Text3 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder4,
				Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesCounters),
					8)));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text3,
				LayoutRules::GameCanvasDrawSellDialogStringLeftStep3,
				LayoutRules::GameCanvasDrawSellDialogStringTopStep3,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue TextBuffer3 = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder5 =
				Runtime.AppendText(TextBuffer3, Runtime.Intern(GameMessages::GameCanvasDrawSellDialogLabel2));
			const GameValue Session3 = Runtime.Field(Self, FieldId::GameCanvasSession);
			const GameValue ByteValue = int8_t(EquipmentMenuOrderEntry);
			const GameValue Text4 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder5,
				GameSessionLogic::SellPrice(Runtime,
					Session3,
					0,
					ByteValue,
					Runtime.At(
						Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesCounters),
						8))));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text4,
				LayoutRules::GameCanvasDrawSellDialogStringLeftStep2,
				LayoutRules::GameCanvasDrawSellDialogStringTopStep4,
				20,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue TextBuffer4 = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder6 =
				Runtime.AppendText(TextBuffer4, Runtime.Intern(GameMessages::GameCanvasDrawSellDialogLabel3));
			const GameValue Text5 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder6,
				Runtime.At(
					Inventory, Runtime.At(EquipmentMenuOrder, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)))));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text5,
				LayoutRules::GameCanvasDrawSellDialogStringLeftStep2,
				LayoutRules::GameCanvasDrawSellDialogStringTopStep5,
				20,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue TextBuffer5 = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder7 =
				Runtime.AppendText(TextBuffer5, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
			const GameValue Text6 = Runtime.FinishText(
				Runtime.AppendNumber(TextBuilder7, Runtime.At(Runtime.Field(HeroStats, FieldId::HeroStatsWallet), 0)));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text6,
				LayoutRules::GameCanvasDrawSellDialogStringLeftStep4,
				LayoutRules::GameCanvasDrawSellDialogStringTopStep6,
				20,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		}
	}
	else
	{
		const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
		GameSessionLogic::DrawObjectParts(
			Runtime, Session, Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 0), 0, 0);
		const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel5);
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text,
			LayoutRules::GameCanvasDrawSellDialogStringLeftStep5,
			LayoutRules::GameCanvasDrawSellDialogStringTopStep7,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));

		if (DrawSellDialogPart != 0)
		{
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel6));
			const GameValue Text2 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder,
				Runtime.At(Inventory,
					IntMath::Add(18,
						Runtime.At(
							Runtime.At(UpgradeRows,
								Runtime.At(EquipmentMenuOrder, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0))),
							1)))));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text2,
				LayoutRules::GameCanvasDrawSellDialogStringLeftStep6,
				LayoutRules::GameCanvasDrawSellDialogStringTopStep8,
				20,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		}
		else
		{
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel6));
			const GameValue Text2 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder,
				Runtime.At(
					Inventory, Runtime.At(EquipmentMenuOrder, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)))));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text2,
				LayoutRules::GameCanvasDrawSellDialogStringLeftStep6,
				LayoutRules::GameCanvasDrawSellDialogStringTopStep8,
				20,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		}

		const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 21);
		const GameValue AdjustedByteRows = IntMath::Subtract(CanvasSize::Height,
			IntMath::Add(67, IntMath::Multiply(26, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 1))));
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow2,
			ModelFrameGroupsEntry2,
			0,
			AdjustedByteRows,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawSellDialogSpritePartsHeight);
		GameValue Index = 0;

		GameValue Total3 = 0;
		GameValue ByteEntry = 0;
		GameValue LookupColor = 0;
		GameValue LookupColor2 = 0;

		while (Index < 3)
		{
			const GameValue AdjustedByteRows2 =
				IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index);

			if (AdjustedByteRows2 >= Runtime.Length(EquipmentMenuOrder))
			{
				break;
			}
			else
			{
				const GameValue AdjustedByteRows3 =
					IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index);
				const GameValue DrawSellDialogPart3 = AdjustedByteRows3 >= Runtime.Length(ItemChanges);

				if (DrawSellDialogPart3 != 0)
				{
					Total3 = IntMath::Add(
						Runtime.At(Runtime.At(UpgradeRows,
									   Runtime.At(EquipmentMenuOrder,
										   IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index))),
							1),
						18);
				}
				else
				{
					Total3 = Runtime.At(
						EquipmentMenuOrder, IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index));
				}

				if (DrawSellDialogPart3 != 0)
				{
					ByteEntry = Runtime.At(
						EquipmentMenuOrder, IntMath::Add(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 2), Index));
				}
				else
				{
					ByteEntry = Total3;
				}

				const GameValue ImageRow3 = Runtime.At(ImageRows, 28);
				const GameValue ShortTables2 = Runtime.At(ModelFrameGroups, 28);
				const GameValue ShortTable = Runtime.At(ShortTables2,
					Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
								   FieldId::ProgressDataConsumableValues),
						Total3));
				const GameValue AdjustedIndex =
					IntMath::Subtract(CanvasSize::Height, IntMath::Add(67, IntMath::Multiply(Index, 26)));
				GameCanvasLogic::DrawSpriteParts(Runtime,
					Self,
					ImageRow3,
					ShortTable,
					25,
					AdjustedIndex,
					Runtime.At(ModelFrames, 28),
					1,
					0,
					0,
					0,
					0,
					CanvasSize::Width,
					LayoutRules::GameCanvasDrawSellDialogSpritePartsHeight);

				if (Index != Runtime.At(Runtime.At(SourceActivePageEntry, 0), 1))
				{
					const GameValue MenuTextEntryEntry = Runtime.At(Runtime.At(MenuTextEntry, 4), Total3);
					const GameValue AdjustedIndex2 = IntMath::Add(68, IntMath::Multiply(Index, 26));
					const GameValue Matches = DrawSellDialogPart3 == 0;
					const GameValue DrawSellDialogPart4 = 105;
					const GameValue DrawSellDialogPart5 = 17;

					if (Matches == 0)
					{
						LookupColor =
							GameCanvasLogic::LookupColor(Runtime, Runtime.At(Runtime.At(UpgradeRows, ByteEntry), 1));
					}
					else
					{
						LookupColor = RenderColors::RgbFDFFCA;
					}

					GameCanvasLogic::DrawString(Runtime,
						Self,
						MenuTextEntryEntry,
						DrawSellDialogPart4,
						AdjustedIndex2,
						DrawSellDialogPart5,
						LookupColor,
						Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
				}
				else
				{
					const GameValue MenuTextEntryEntry = Runtime.At(Runtime.At(MenuTextEntry, 4), Total3);
					const GameValue AdjustedIndex2 = IntMath::Add(68, IntMath::Multiply(Index, 26));
					const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
					const GameValue Font = Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0);
					const GameValue Matches = DrawSellDialogPart3 == 0;
					const GameValue DrawSellDialogPart4 = 105;
					const GameValue DrawSellDialogPart5 = 17;

					if (Matches == 0)
					{
						LookupColor2 =
							GameCanvasLogic::LookupColor(Runtime, Runtime.At(Runtime.At(UpgradeRows, ByteEntry), 1));
					}
					else
					{
						LookupColor2 = RenderColors::RgbFDFFCA;
					}

					GameCanvasLogic::DrawOutlinedText(Runtime,
						MenuTextEntryEntry,
						DrawSellDialogPart4,
						AdjustedIndex2,
						DrawSellDialogPart5,
						Graphics,
						Font,
						LookupColor2,
						0);
				}

				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder =
					Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
				const GameValue Session2 = Runtime.Field(Self, FieldId::GameCanvasSession);
				const GameValue DrawSellDialogPart6 = DrawSellDialogPart3 != 0;
				const GameValue Text2 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder,
					GameSessionLogic::SellPrice(Runtime, Session2, DrawSellDialogPart6, int8_t(ByteEntry), 1)));
				const GameValue AdjustedIndex3 = IntMath::Add(68, IntMath::Multiply(Index, 26));
				GameCanvasLogic::DrawString(Runtime,
					Self,
					Text2,
					LayoutRules::GameCanvasDrawSellDialogStringLeftStep5,
					AdjustedIndex3,
					17,
					RenderColors::RgbFDFFCA,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
				Index = IntMath::Add(Index, 1);
			}
		}

		const GameValue Session3 = Runtime.Field(Self, FieldId::GameCanvasSession);
		const GameValue ItemRowEntry = Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 10);
		GameSessionLogic::DrawObjectParts(Runtime,
			Session3,
			ItemRowEntry,
			LayoutRules::GameCanvasDrawSellDialogObjectPartsOffsetX,
			IntMath::Subtract(
				0, IntMath::Add(67, IntMath::Multiply(26, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 1)))));
		const GameValue SourceActivePageEntryEntry4 = Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0);
		GameCanvasLogic::DrawHudParts(Runtime,
			Self,
			ImageRows,
			200,
			49,
			SourceActivePageEntryEntry4,
			Runtime.Length(EquipmentMenuOrder),
			ModelFrames,
			ModelFrameGroups);

		if (DrawSellDialogPart != 0)
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel7));
			const GameValue TextBuilder2 = Runtime.AppendNumber(TextBuilder,
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
							   FieldId::SessionTablesEnchantmentValues),
					EquipmentMenuOrderEntry));
			const GameValue TextBuilder3 =
				Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel8));
			const GameValue StringRow = Runtime.At(MenuTextEntry, 3);
			const GameValue Text2 = Runtime.FinishText(Runtime.AppendText(
				TextBuilder3, Runtime.At(StringRow, Runtime.At(Runtime.At(UpgradeRows, EquipmentMenuOrderEntry), 1))));
			GameCanvasLogic::Render(Runtime,
				Graphics,
				Text2,
				RenderColors::RgbFDFFCA,
				LayoutRules::GameCanvasDrawSellDialogTop,
				LayoutRules::GameCanvasDrawSellDialogWidth,
				LayoutRules::GameCanvasDrawSellDialogHeight,
				205,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		}
		else
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue MenuTextEntryEntry = Runtime.At(Runtime.At(MenuTextEntry, 5), Total2);
			GameCanvasLogic::Render(Runtime,
				Graphics,
				MenuTextEntryEntry,
				RenderColors::RgbFDFFCA,
				LayoutRules::GameCanvasDrawSellDialogTop,
				LayoutRules::GameCanvasDrawSellDialogWidth,
				LayoutRules::GameCanvasDrawSellDialogHeight,
				205,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		}

		const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder4 =
			Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
		const GameValue Text3 = Runtime.FinishText(
			Runtime.AppendNumber(TextBuilder4, Runtime.At(Runtime.Field(HeroStats, FieldId::HeroStatsWallet), 0)));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text3,
			LayoutRules::GameCanvasDrawSellDialogStringLeftStep4,
			LayoutRules::GameCanvasDrawSellDialogStringTopStep6,
			20,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	}

	if (ActivePageEntry == 2)
	{
		const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow2,
			ModelFrameGroupsEntry2,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawSellDialogSpritePartsHeight);
		const GameValue ImageRow3 = Runtime.At(ImageRows, 27);
		const GameValue MenuTextEntryEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 11);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow3,
			MenuTextEntryEntry,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawSellDialogSpritePartsHeight);
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawSellDialogLabel4));
		const GameValue TextBuilder2 = Runtime.AppendNumber(TextBuilder,
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesCounters), 8));
		const GameValue Text = Runtime.FinishText(
			Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel13)));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text,
			LayoutRules::GameCanvasDrawSellDialogStringLeftStep7,
			LayoutRules::GameCanvasDrawSellDialogStringTopStep9,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue ImageRow4 = Runtime.At(ImageRows, 28);
		const GameValue ShortTables2 = Runtime.At(ModelFrameGroups, 28);
		const GameValue ShortTable = Runtime.At(ShortTables2,
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::ProgressDataConsumableValues),
				Total2));
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow4,
			ShortTable,
			59,
			201,
			Runtime.At(ModelFrames, 28),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawSellDialogSpritePartsHeight);
		const GameValue SourceActivePageEntryEntry4 = Runtime.At(Runtime.At(MenuTextEntry, 4), Total2);
		GameCanvasLogic::DrawString(Runtime,
			Self,
			SourceActivePageEntryEntry4,
			LayoutRules::GameCanvasDrawSellDialogStringLeftStep8,
			LayoutRules::GameCanvasDrawSellDialogStringTopStep10,
			20,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder3 =
			Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel14));
		const GameValue Text2 = Runtime.FinishText(
			Runtime.AppendNumber(TextBuilder3, Runtime.At(Runtime.Field(HeroStats, FieldId::HeroStatsWallet), 1)));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text2,
			LayoutRules::GameCanvasDrawSellDialogStringLeftStep7,
			LayoutRules::GameCanvasDrawSellDialogStringTopStep3,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue Text3 = Runtime.Intern(GameMessages::GameCanvasDrawSellDialogLabel5);
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text3,
			LayoutRules::GameCanvasDrawSellDialogStringLeftStep7,
			LayoutRules::GameCanvasDrawSellDialogStringTopStep11,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue ImageRow5 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry3 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 46);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow5,
			ModelFrameGroupsEntry3,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawSellDialogSpritePartsHeight);
		const GameValue ImageRow6 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry4 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 47);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow6,
			ModelFrameGroupsEntry4,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawSellDialogSpritePartsHeight);
	}

	if (ActivePageEntry != 3)
	{
		return;
	}

	const GameValue ImageRow7 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry5 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow7,
		ModelFrameGroupsEntry5,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawSellDialogSpritePartsHeight);
	const GameValue ImageRow8 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry6 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 10);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow8,
		ModelFrameGroupsEntry6,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawSellDialogSpritePartsHeight);
	const GameValue DrawSellDialogRows = Runtime.Array(Kind::ArrayOfObject, 2);
	const GameValue DrawSellDialogRows2 = Runtime.Array(Kind::ArrayOfObject, 1);
	Runtime.Fill(DrawSellDialogRows2, 0, {Runtime.Intern(GameMessages::GameCanvasDrawSellDialogLabel6)});
	Runtime.SetAt(DrawSellDialogRows, 0, DrawSellDialogRows2);
	const GameValue DrawSellDialogRows3 = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.Fill(DrawSellDialogRows3,
		0,
		{Runtime.Intern(GameMessages::GameCanvasDrawSellDialogLabel7),
			Runtime.Intern(GameMessages::GameCanvasDrawSellDialogLabel8)});
	Runtime.SetAt(DrawSellDialogRows, 1, DrawSellDialogRows3);

	if (DialogState == 1)
	{
		const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(DrawSellDialogRows, DialogState), 0);
		GameCanvasLogic::DrawString(Runtime,
			Self,
			ModelFrameGroupsEntry2,
			LayoutRules::GameCanvasDrawSellDialogStringLeftStep7,
			LayoutRules::GameCanvasDrawSellDialogStringTopStep12,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue MenuTextEntryEntry = Runtime.At(Runtime.At(DrawSellDialogRows, DialogState), 1);
		GameCanvasLogic::DrawString(Runtime,
			Self,
			MenuTextEntryEntry,
			LayoutRules::GameCanvasDrawSellDialogStringLeftStep7,
			LayoutRules::GameCanvasDrawSellDialogStringTopStep13,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	}
	else
	{
		const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(DrawSellDialogRows, DialogState), 0);
		GameCanvasLogic::DrawString(Runtime,
			Self,
			ModelFrameGroupsEntry2,
			LayoutRules::GameCanvasDrawSellDialogStringLeftStep7,
			LayoutRules::GameCanvasDrawSellDialogStringTopStep14,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	}

	const GameValue ImageRow9 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry7 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 16);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow9,
		ModelFrameGroupsEntry7,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawSellDialogSpritePartsHeight);
}

void GameCanvasLogic::DrawUnlockConditions(Engine& Runtime,
	GameValue Self,
	GameValue ImageRows,
	GameValue StageData,
	GameValue MenuLayout,
	GameValue DialogEvents,
	GameValue ActivePageEntry,
	GameValue HeroStats,
	GameValue MenuTextEntry,
	GameValue ModelFrames,
	GameValue ModelFrameGroups)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ImageRow = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 4);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow,
		ModelFrameGroupsEntry,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawUnlockConditionsSpritePartsHeight);
	const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
	GameSessionLogic::DrawObjectParts(
		Runtime, Session, Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 0), 0, 0);
	const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 21);
	const GameValue AdjustedByteRows = IntMath::Subtract(
		CanvasSize::Height, IntMath::Add(67, IntMath::Multiply(26, Runtime.At(Runtime.At(ActivePageEntry, 0), 1))));
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow2,
		ModelFrameGroupsEntry2,
		0,
		AdjustedByteRows,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawUnlockConditionsSpritePartsHeight);

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		const GameValue ImageRow3 = Runtime.At(ImageRows, 28);
		const GameValue ShortTables2 = Runtime.At(ModelFrameGroups, 28);
		const GameValue Session3 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::ProgressDataEquipmentLevels);
		const GameValue ShortTable = Runtime.At(ShortTables2,
			Runtime.At(
				Session3, Runtime.At(MenuLayout, IntMath::Add(Runtime.At(Runtime.At(ActivePageEntry, 0), 2), Index))));
		const GameValue AdjustedIndex =
			IntMath::Subtract(CanvasSize::Height, IntMath::Add(67, IntMath::Multiply(Index, 26)));
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow3,
			ShortTable,
			25,
			AdjustedIndex,
			Runtime.At(ModelFrames, 28),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawUnlockConditionsSpritePartsHeight);

		if (Index != Runtime.At(Runtime.At(ActivePageEntry, 0), 1))
		{
			const GameValue StringRow = Runtime.At(MenuTextEntry, 6);
			const GameValue StringRowEntry = Runtime.At(
				StringRow, Runtime.At(MenuLayout, IntMath::Add(Runtime.At(Runtime.At(ActivePageEntry, 0), 2), Index)));
			const GameValue AdjustedIndex2 = IntMath::Add(68, IntMath::Multiply(Index, 26));
			const GameValue Matches =
				Runtime.At(
					Runtime.At(DialogEvents,
						Runtime.At(MenuLayout, IntMath::Add(Runtime.At(Runtime.At(ActivePageEntry, 0), 2), Index))),
					0) != 1;
			const GameValue DrawUnlockConditionsPart = 105;
			const GameValue DrawUnlockConditionsPart2 = 17;
			const GameValue DrawUnlockConditionsPart3 = Matches == 0 ? RenderColors::RgbFDFFCA : RenderColors::Red;
			GameCanvasLogic::DrawString(Runtime,
				Self,
				StringRowEntry,
				DrawUnlockConditionsPart,
				AdjustedIndex2,
				DrawUnlockConditionsPart2,
				DrawUnlockConditionsPart3,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		}
		else
		{
			const GameValue StringRow = Runtime.At(MenuTextEntry, 6);
			const GameValue StringRowEntry = Runtime.At(
				StringRow, Runtime.At(MenuLayout, IntMath::Add(Runtime.At(Runtime.At(ActivePageEntry, 0), 2), Index)));
			const GameValue AdjustedIndex2 = IntMath::Add(68, IntMath::Multiply(Index, 26));
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue Font = Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0);
			const GameValue Matches =
				Runtime.At(
					Runtime.At(DialogEvents,
						Runtime.At(MenuLayout, IntMath::Add(Runtime.At(Runtime.At(ActivePageEntry, 0), 2), Index))),
					0) != 1;
			const GameValue DrawUnlockConditionsPart = 105;
			const GameValue DrawUnlockConditionsPart2 = 17;
			const GameValue DrawUnlockConditionsPart3 = Matches == 0 ? RenderColors::RgbFDFFCA : RenderColors::Red;
			GameCanvasLogic::DrawOutlinedText(Runtime,
				StringRowEntry,
				DrawUnlockConditionsPart,
				AdjustedIndex2,
				DrawUnlockConditionsPart2,
				Graphics,
				Font,
				DrawUnlockConditionsPart3,
				0);
		}

		const GameValue CollectionItem =
			Runtime.At(Runtime.At(DialogEvents,
						   Runtime.At(MenuLayout, IntMath::Add(Runtime.At(Runtime.At(ActivePageEntry, 0), 2), Index))),
				0) == 1
			? Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel)
			: Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel2);
		const GameValue AdjustedIndex3 = IntMath::Add(68, IntMath::Multiply(Index, 26));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			CollectionItem,
			LayoutRules::GameCanvasDrawUnlockConditionsStringLeft,
			AdjustedIndex3,
			20,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	}

	const GameValue Session2 = Runtime.Field(Self, FieldId::GameCanvasSession);
	const GameValue ItemRowEntry = Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 10);
	GameSessionLogic::DrawObjectParts(Runtime,
		Session2,
		ItemRowEntry,
		LayoutRules::GameCanvasDrawUnlockConditionsObjectPartsOffsetX,
		IntMath::Subtract(0, IntMath::Add(67, IntMath::Multiply(26, Runtime.At(Runtime.At(ActivePageEntry, 0), 1)))));
	const GameValue ActivePageEntryEntry = Runtime.At(Runtime.At(ActivePageEntry, 0), 0);
	GameCanvasLogic::DrawHudParts(Runtime,
		Self,
		ImageRows,
		200,
		49,
		ActivePageEntryEntry,
		Runtime.Length(MenuLayout),
		ModelFrames,
		ModelFrameGroups);
	const GameValue StringRow2 = Runtime.At(MenuTextEntry, 0);
	const GameValue StringRowEntry2 =
		Runtime.At(StringRow2, Runtime.At(MenuLayout, Runtime.At(Runtime.At(ActivePageEntry, 0), 0)));
	GameCanvasLogic::DrawString(Runtime,
		Self,
		StringRowEntry2,
		LayoutRules::GameCanvasDrawUnlockConditionsStringLeftStep2,
		LayoutRules::GameCanvasDrawUnlockConditionsStringTop,
		17,
		RenderColors::RgbFDFFCA,
		Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	GameValue Text = Runtime.Intern(GameMessages::SlayerAppInitializeLabel);
	GameCanvasLogic::ConfigureFont(
		Runtime, RenderColors::RgbFDFFCA, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	const GameValue StringRow3 = Runtime.At(MenuTextEntry, 7);
	GameCanvasLogic::DrawClippedArea(Runtime,
		Self,
		0,
		28,
		LayoutRules::GameCanvasDrawUnlockConditionsClippedAreaWidth,
		LayoutRules::GameCanvasDrawUnlockConditionsClippedAreaHeight,
		LayoutRules::GameCanvasDrawUnlockConditionsClippedAreaLeft,
		LayoutRules::GameCanvasDrawUnlockConditionsClippedAreaTop,
		Runtime.At(StringRow3, Runtime.At(MenuLayout, Runtime.At(Runtime.At(ActivePageEntry, 0), 0))),
		RenderColors::RgbFDFFCA);
	const GameValue ClipOrigin = Runtime.Field(Self, FieldId::GameCanvasClipOrigin);
	Runtime.SetAt(ClipOrigin, 0, IntMath::Add(Runtime.At(ClipOrigin, 0), 2));
	const GameValue ClipOriginEntry = Runtime.At(Runtime.Field(Self, FieldId::GameCanvasClipOrigin), 0);

	if (ClipOriginEntry >=
		IntMath::Subtract(
			IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameCanvasClipOrigin), 1), CanvasSize::Width), 56))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::GameCanvasClipOrigin), 0, 0);
	}

	GameCanvasLogic::ConfigureFont(
		Runtime, RenderColors::RgbFDFFCA, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));

	if (Runtime.At(
			Runtime.At(DialogEvents, Runtime.At(MenuLayout, Runtime.At(Runtime.At(ActivePageEntry, 0), 0))), 0) == 1)
	{
		const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel5));
		const GameValue StringRow = Runtime.At(MenuTextEntry, 9);
		Runtime.DrawTextLine(Graphics,
			Runtime.FinishText(Runtime.AppendText(TextBuilder,
				Runtime.At(StringRow, Runtime.At(MenuLayout, Runtime.At(Runtime.At(ActivePageEntry, 0), 0))))),
			LayoutRules::GameCanvasDrawUnlockConditionsTextLineAnchorX,
			LayoutRules::GameCanvasDrawUnlockConditionsTextLineAnchorY,
			20);
		const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		Runtime.DrawTextLine(Graphics2,
			Runtime.Intern(GameMessages::GameCanvasDrawUnlockConditionsLabel),
			LayoutRules::GameCanvasDrawUnlockConditionsTextLineAnchorX,
			LayoutRules::GameCanvasDrawUnlockConditionsTextLineAnchorYStep2,
			20);
		return;
	}

	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::Rgb00FFFF);
	const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder2 =
		Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel5));
	const GameValue StringRow4 = Runtime.At(MenuTextEntry, 9);
	Runtime.DrawTextLine(Graphics3,
		Runtime.FinishText(Runtime.AppendText(TextBuilder2,
			Runtime.At(StringRow4, Runtime.At(MenuLayout, Runtime.At(Runtime.At(ActivePageEntry, 0), 0))))),
		LayoutRules::GameCanvasDrawUnlockConditionsTextLineAnchorX,
		LayoutRules::GameCanvasDrawUnlockConditionsTextLineAnchorY,
		20);

	const int MenuItem = int(Runtime.At(MenuLayout, Runtime.At(Runtime.At(ActivePageEntry, 0), 0)));

	if (MenuItem == 4 || MenuItem == 7 || MenuItem == 9 || MenuItem == 15)
	{
		Text = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel9);
	}
	else if (MenuItem == 10 || MenuItem == 11)
	{
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder =
			Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel10));
		Text = Runtime.FinishText(Runtime.AppendNumber(TextBuilder,
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::ProgressDataRewardThresholds),
				0)));
	}
	else
	{
		switch (MenuItem)
		{
			case 1:
			{
				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder =
					Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel6));
				Text = Runtime.FinishText(Runtime.AppendNumber(
					TextBuilder, Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorAttackValues), 1)));
				break;
			}
			case 2:
			{
				const GameValue SessionEntry = GameCanvasLogic::SplitTime(Runtime,
					Self,
					Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
								   FieldId::SessionTablesEquipmentValues),
						8));
				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder =
					Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawUnlockConditionsLabel2));
				const GameValue TextBuilder3 = Runtime.AppendText(
					TextBuilder, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 1)));
				const GameValue TextBuilder4 =
					Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel2));
				Text = Runtime.FinishText(Runtime.AppendText(
					TextBuilder4, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 2))));
				break;
			}
			case 3:
			{
				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder =
					Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel8));
				Text = Runtime.FinishText(Runtime.AppendNumber(
					TextBuilder, Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorEnergy), 1)));
				break;
			}
			case 5:
			{
				const GameValue SessionEntry = GameCanvasLogic::SplitTime(Runtime,
					Self,
					Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
								   FieldId::SessionTablesEquipmentValues),
						7));
				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder =
					Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawUnlockConditionsLabel2));
				const GameValue TextBuilder3 = Runtime.AppendText(
					TextBuilder, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 1)));
				const GameValue TextBuilder4 =
					Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel2));
				Text = Runtime.FinishText(Runtime.AppendText(
					TextBuilder4, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 2))));
				break;
			}
			case 8:
			{
				const GameValue SessionEntry = GameCanvasLogic::SplitTime(Runtime,
					Self,
					Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
								   FieldId::SessionTablesEquipmentValues),
						6));
				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder =
					Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawUnlockConditionsLabel2));
				const GameValue TextBuilder3 = Runtime.AppendText(
					TextBuilder, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 1)));
				const GameValue TextBuilder4 =
					Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel2));
				Text = Runtime.FinishText(Runtime.AppendText(
					TextBuilder4, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 2))));
				break;
			}
			case 13:
			{
				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder =
					Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel11));
				Text = Runtime.FinishText(Runtime.AppendNumber(
					TextBuilder, Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorProgressValues), 0)));
				break;
			}
			case 14:
			{
				const GameValue SessionEntry = GameCanvasLogic::SplitTime(Runtime,
					Self,
					Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
								   FieldId::ProgressDataPlayTimeValues),
						1));
				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder =
					Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawUnlockConditionsLabel2));
				const GameValue TextBuilder3 = Runtime.AppendText(TextBuilder,
					GameCanvasLogic::FormatTimePart(Runtime,
						Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
									   FieldId::ProgressDataPlayTimeValues),
							0)));
				const GameValue TextBuilder4 =
					Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel2));
				const GameValue TextBuilder5 = Runtime.AppendText(
					TextBuilder4, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 1)));
				const GameValue TextBuilder6 =
					Runtime.AppendText(TextBuilder5, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel2));
				Text = Runtime.FinishText(Runtime.AppendText(
					TextBuilder6, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 2))));
				break;
			}
			case 16:
			{
				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder =
					Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel13));
				Text = Runtime.FinishText(Runtime.AppendNumber(
					TextBuilder, Runtime.At(Runtime.Field(HeroStats, FieldId::HeroStatsWallet), 0)));
				break;
			}
			case 17:
			{
				const GameValue SessionEntry = GameCanvasLogic::SplitTime(Runtime,
					Self,
					Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
								   FieldId::SessionTablesEquipmentValues),
						5));
				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder =
					Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawUnlockConditionsLabel2));
				const GameValue TextBuilder3 = Runtime.AppendText(
					TextBuilder, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 1)));
				const GameValue TextBuilder4 =
					Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel2));
				Text = Runtime.FinishText(Runtime.AppendText(
					TextBuilder4, GameCanvasLogic::FormatTimePart(Runtime, Runtime.At(SessionEntry, 2))));
				break;
			}
			default:
			{
				break;
			}
		}
	}

	Runtime.DrawTextLine(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
		Text,
		LayoutRules::GameCanvasDrawUnlockConditionsTextLineAnchorX,
		LayoutRules::GameCanvasDrawUnlockConditionsTextLineAnchorYStep2,
		20);
}

void GameCanvasLogic::DrawWeaponDetails(Engine& Runtime,
	GameValue Self,
	GameValue ImageRows,
	GameValue ActivePageEntry,
	GameValue DialogState,
	GameValue StageData,
	GameValue UpgradeRows,
	GameValue Configuration,
	GameValue EquipmentOrder,
	GameValue SourceActivePageEntry,
	GameValue HeroStats,
	GameValue MenuTextEntry,
	GameValue ModelFrames,
	GameValue ModelFrameGroups)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ImageRow = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 2);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow,
		ModelFrameGroupsEntry,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawWeaponDetailsSpritePartsHeight);
	const GameValue ByteEntry = Runtime.At(EquipmentOrder, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0));
	const GameValue UpgradeRowsEntry = Runtime.At(Runtime.At(UpgradeRows, ByteEntry), 1);
	const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
	const GameValue ShortTables2 = Runtime.At(ModelFrameGroups, 27);
	const GameValue ShortTable = Runtime.At(ShortTables2, IntMath::Add(UpgradeRowsEntry, 35));
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow2,
		ShortTable,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawWeaponDetailsSpritePartsHeight);

	if (ByteEntry == Runtime.Field(HeroStats, FieldId::BattleActorUpgradeCategory))
	{
		const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
		GameSessionLogic::DrawObjectParts(
			Runtime, Session, Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 8), 0, 0);
	}

	const GameValue Session2 = Runtime.Field(Self, FieldId::GameCanvasSession);
	GameSessionLogic::DrawObjectParts(
		Runtime, Session2, Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 1), 0, 0);
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder =
		Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel15));
	const GameValue SessionEntry = Runtime.At(
		Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesEnchantmentValues),
		ByteEntry);
	const GameValue Session4 =
		Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesEquipmentBonuses);
	const GameValue Text = Runtime.FinishText(Runtime.AppendNumber(TextBuilder,
		Runtime.Divide(
			IntMath::Multiply(SessionEntry, Runtime.At(Session4, Runtime.At(Runtime.At(UpgradeRows, ByteEntry), 2))),
			100)));
	GameCanvasLogic::DrawString(Runtime,
		Self,
		Text,
		LayoutRules::GameCanvasDrawWeaponDetailsStringLeft,
		LayoutRules::GameCanvasDrawWeaponDetailsStringTop,
		20,
		RenderColors::RgbFDFFCA,
		Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder2 =
		Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel16));
	const GameValue Text2 =
		Runtime.FinishText(Runtime.AppendNumber(TextBuilder2, Runtime.At(Runtime.At(UpgradeRows, ByteEntry), 2)));
	GameCanvasLogic::DrawString(Runtime,
		Self,
		Text2,
		LayoutRules::GameCanvasDrawWeaponDetailsStringLeftStep2,
		LayoutRules::GameCanvasDrawWeaponDetailsStringTopStep2,
		20,
		RenderColors::RgbFDFFCA,
		Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	const GameValue TextBuffer3 = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder3 =
		Runtime.AppendText(TextBuffer3, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel17));

	GameValue Text3 = 0;

	if (Runtime.At(Runtime.At(UpgradeRows, ByteEntry), 2) < 4)
	{
		const GameValue TextBuffer4 = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder4 = Runtime.AppendNumber(TextBuffer4, Runtime.At(Configuration, ByteEntry));
		const GameValue TextBuilder5 = Runtime.AppendText(TextBuilder4, Runtime.Intern(ResourceNames::Path));
		const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
		const GameValue UpgradeRowsEntry2 = Runtime.At(Runtime.At(UpgradeRows, ByteEntry), 1);
		Text3 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder5,
			GameSessionLogic::ScaleByColor(
				Runtime, Session, UpgradeRowsEntry2, Runtime.At(Runtime.At(UpgradeRows, ByteEntry), 2))));
	}
	else
	{
		Text3 = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel18);
	}

	const GameValue Text4 = Runtime.FinishText(Runtime.AppendText(TextBuilder3, Text3));
	GameCanvasLogic::DrawString(Runtime,
		Self,
		Text4,
		LayoutRules::GameCanvasDrawWeaponDetailsStringLeftStep3,
		LayoutRules::GameCanvasDrawWeaponDetailsStringTopStep2,
		20,
		RenderColors::RgbFDFFCA,
		Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	const GameValue TextBuffer5 = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder6 =
		Runtime.AppendText(TextBuffer5, Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel7));
	const GameValue TextBuilder7 = Runtime.AppendNumber(TextBuilder6,
		Runtime.At(
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesEnchantmentValues),
			ByteEntry));
	const GameValue TextBuilder8 =
		Runtime.AppendText(TextBuilder7, Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel8));
	const GameValue Text5 = Runtime.FinishText(
		Runtime.AppendText(TextBuilder8, Runtime.At(Runtime.At(MenuTextEntry, 3), UpgradeRowsEntry)));
	GameCanvasLogic::Render(Runtime,
		Graphics,
		Text5,
		RenderColors::RgbFDFFCA,
		LayoutRules::GameCanvasDrawWeaponDetailsTop,
		LayoutRules::GameCanvasDrawWeaponDetailsWidth,
		LayoutRules::GameCanvasDrawWeaponDetailsHeight,
		174,
		Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		const GameValue ByteRow = Runtime.At(UpgradeRows, ByteEntry);

		if (Runtime.At(ByteRow, IntMath::Add(3, IntMath::ShiftLeft(Index, 1))) == -1)
		{
			const GameValue ImageRow3 = Runtime.At(ImageRows, 28);
			const GameValue UpgradeRowsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 28), 43);
			const GameValue AdjustedIndex =
				IntMath::Subtract(CanvasSize::Height, IntMath::Add(195, IntMath::Multiply(Index, 26)));
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow3,
				UpgradeRowsEntry2,
				71,
				AdjustedIndex,
				Runtime.At(ModelFrames, 28),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawWeaponDetailsSpritePartsHeight);
			const GameValue Text6 = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel19);
			const GameValue AdjustedIndex2 = IntMath::Add(198, IntMath::Multiply(Index, 26));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text6,
				LayoutRules::GameCanvasDrawWeaponDetailsStringLeftStep4,
				AdjustedIndex2,
				20,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		}
		else
		{
			const GameValue ByteRow2 = Runtime.At(UpgradeRows, ByteEntry);

			if (Runtime.At(ByteRow2, IntMath::Add(3, IntMath::ShiftLeft(Index, 1))) == 0)
			{
				const GameValue ImageRow3 = Runtime.At(ImageRows, 28);
				const GameValue UpgradeRowsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 28), 43);
				const GameValue AdjustedIndex =
					IntMath::Subtract(CanvasSize::Height, IntMath::Add(195, IntMath::Multiply(Index, 26)));
				GameCanvasLogic::DrawSpriteParts(Runtime,
					Self,
					ImageRow3,
					UpgradeRowsEntry2,
					71,
					AdjustedIndex,
					Runtime.At(ModelFrames, 28),
					1,
					0,
					0,
					0,
					0,
					CanvasSize::Width,
					LayoutRules::GameCanvasDrawWeaponDetailsSpritePartsHeight);
				const GameValue Text6 = Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel20);
				const GameValue AdjustedIndex2 = IntMath::Add(198, IntMath::Multiply(Index, 26));
				GameCanvasLogic::DrawString(Runtime,
					Self,
					Text6,
					LayoutRules::GameCanvasDrawWeaponDetailsStringLeftStep4,
					AdjustedIndex2,
					20,
					RenderColors::RgbFDFFCA,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			}
			else
			{
				const GameValue ImageRow3 = Runtime.At(ImageRows, 28);
				const GameValue ShortTables3 = Runtime.At(ModelFrameGroups, 28);
				const GameValue Session5 = Runtime.Field(
					Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::ProgressDataEquipmentLevels);
				const GameValue ByteRow3 = Runtime.At(UpgradeRows, ByteEntry);
				const GameValue ShortTable2 = Runtime.At(ShortTables3,
					Runtime.At(
						Session5, Runtime.At(ByteRow3, IntMath::Add(IntMath::Add(3, IntMath::Multiply(Index, 2)), 1))));
				const GameValue AdjustedIndex =
					IntMath::Subtract(CanvasSize::Height, IntMath::Add(195, IntMath::Multiply(Index, 26)));
				GameCanvasLogic::DrawSpriteParts(Runtime,
					Self,
					ImageRow3,
					ShortTable2,
					71,
					AdjustedIndex,
					Runtime.At(ModelFrames, 28),
					1,
					0,
					0,
					0,
					0,
					CanvasSize::Width,
					LayoutRules::GameCanvasDrawWeaponDetailsSpritePartsHeight);
				const GameValue StringRow = Runtime.At(MenuTextEntry, 0);
				const GameValue ByteRow4 = Runtime.At(UpgradeRows, ByteEntry);
				const GameValue StringRowEntry = Runtime.At(
					StringRow, Runtime.At(ByteRow4, IntMath::Add(IntMath::Add(3, IntMath::ShiftLeft(Index, 1)), 1)));
				const GameValue AdjustedIndex2 = IntMath::Add(198, IntMath::Multiply(Index, 26));
				GameCanvasLogic::DrawString(Runtime,
					Self,
					StringRowEntry,
					LayoutRules::GameCanvasDrawWeaponDetailsStringLeftStep4,
					AdjustedIndex2,
					20,
					RenderColors::RgbFDFFCA,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			}
		}
	}

	const GameValue ImageRow4 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 16);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow4,
		ModelFrameGroupsEntry2,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawWeaponDetailsSpritePartsHeight);
	const GameValue Session3 = Runtime.Field(Self, FieldId::GameCanvasSession);
	GameSessionLogic::DrawObjectParts(Runtime,
		Session3,
		Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 11),
		LayoutRules::GameCanvasDrawWeaponDetailsObjectPartsOffsetX,
		LayoutRules::GameCanvasDrawWeaponDetailsObjectPartsOffsetY);

	if (ActivePageEntry != 3)
	{
		return;
	}

	const GameValue ImageRow5 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry3 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow5,
		ModelFrameGroupsEntry3,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawWeaponDetailsSpritePartsHeight);

	switch (int(DialogState))
	{
		case 0:
		{
			const GameValue ImageRow3 = Runtime.At(ImageRows, 27);
			const GameValue UpgradeRowsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 10);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow3,
				UpgradeRowsEntry2,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawWeaponDetailsSpritePartsHeight);
			const GameValue Text6 = Runtime.Intern(GameMessages::GameCanvasDrawWeaponDetailsLabel);
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text6,
				LayoutRules::GameCanvasDrawWeaponDetailsStringLeftStep5,
				LayoutRules::GameCanvasDrawWeaponDetailsStringTopStep3,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue ImageRow6 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry4 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 16);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow6,
				ModelFrameGroupsEntry4,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawWeaponDetailsSpritePartsHeight);
			return;
		}
		case 1:
		{
			const GameValue ImageRow3 = Runtime.At(ImageRows, 27);
			const GameValue UpgradeRowsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 10);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow3,
				UpgradeRowsEntry2,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawWeaponDetailsSpritePartsHeight);
			const GameValue Text6 = Runtime.Intern(GameMessages::GameCanvasDrawWeaponDetailsLabel2);
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text6,
				LayoutRules::GameCanvasDrawWeaponDetailsStringLeftStep5,
				LayoutRules::GameCanvasDrawWeaponDetailsStringTopStep3,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue ImageRow6 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry4 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 16);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow6,
				ModelFrameGroupsEntry4,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawWeaponDetailsSpritePartsHeight);
			return;
		}
		default:
		{
			return;
		}
	}
}
