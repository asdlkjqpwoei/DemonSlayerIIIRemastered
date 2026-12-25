#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

void GameCanvasLogic::DrawAdvanceHint(Engine& Runtime, GameValue Self)
{
	const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	const GameValue Font = Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0);
	const GameValue Label =
		Runtime.Intern(Runtime.InStory() ? GameMessages::NarrationHint : GameMessages::DialogueHint);
	Runtime.SetClip(Graphics, 0, 0, CanvasSize::Width, CanvasSize::Height);
	DrawOutlinedText(Runtime,
		Label,
		CanvasSize::CenterX,
		HintLayout::ContinueTop,
		17,
		Graphics,
		Font,
		RenderColors::RgbFDFFCA,
		RenderColors::Black);
}

void GameCanvasLogic::DrawBossList(Engine& Runtime,
	GameValue Self,
	GameValue ImageRows,
	GameValue StageData,
	GameValue ActivePageEntry,
	GameValue SourceActivePageEntry,
	GameValue HelpText,
	GameValue CursorX,
	GameValue CursorY,
	GameValue SelectedIndex,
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
		LayoutRules::GameCanvasDrawBossListSpritePartsHeight);
	GameCanvasLogic::ConfigureFont(
		Runtime, RenderColors::RgbFDFFCA, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));

	if (ActivePageEntry == 0)
	{
		const GameValue DrawBossListRows = Runtime.Array(Kind::ArrayOfObject, 4);
		Runtime.Fill(DrawBossListRows,
			0,
			{Runtime.Intern(GameMessages::GameCanvasDrawBossListLabel),
				Runtime.Intern(GameMessages::GameCanvasDrawBossListLabel2),
				Runtime.Intern(GameMessages::GameCanvasDrawBossListLabel3),
				Runtime.Intern(GameMessages::GameCanvasDrawBossListLabel4)});

		const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		Runtime.DrawTextLine(Graphics,
			Runtime.Intern(GameMessages::GameCanvasDrawBossListLabel5),
			LayoutRules::GameCanvasDrawBossListTextLineAnchorX,
			LayoutRules::GameCanvasDrawBossListTextLineAnchorY,
			17);
		const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawBossListLabel6);
		Runtime.DrawTextLine(Graphics2,
			Text,
			LayoutRules::GameCanvasDrawBossListTextLineAnchorX,
			IntMath::Add(43, IntMath::Multiply(IntMath::Add(Runtime.Length(DrawBossListRows), 3), 20)),
			17);
		const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 21);
		const GameValue AdjustedByteRows = IntMath::Subtract(CanvasSize::Height,
			IntMath::Add(76, IntMath::Multiply(Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0), 20)));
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
			LayoutRules::GameCanvasDrawBossListSpritePartsHeight);

		for (GameValue Index = 0; Index < Runtime.Length(DrawBossListRows); Index = IntMath::Add(Index, 1))
		{
			const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue Row = Runtime.At(DrawBossListRows, Index);
			Runtime.DrawTextLine(Graphics3,
				Row,
				LayoutRules::GameCanvasDrawBossListTextLineAnchorXStep2,
				IntMath::Add(79, IntMath::Multiply(Index, 20)),
				20);
		}

		const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
		GameSessionLogic::DrawObjectParts(
			Runtime, Session, Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 12), 0, 0);
		const GameValue ImageRow3 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry3 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 16);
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
			LayoutRules::GameCanvasDrawBossListSpritePartsHeight);
		const GameValue ImageRow4 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry4 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 47);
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
			LayoutRules::GameCanvasDrawBossListSpritePartsHeight);
		return;
	}

	if (ActivePageEntry != 1)
	{
		return;
	}

	GameValue Amount = IntMath::Multiply(SelectedIndex, CursorX);

	GameValue Amount2 = 0;

	while (true)
	{
		const GameValue Count =
			Runtime.Length(Runtime.At(HelpText, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)));

		if (Count > IntMath::Multiply(SelectedIndex, IntMath::Add(CursorX, 1)))
		{
			Amount2 = IntMath::Multiply(SelectedIndex, IntMath::Add(CursorX, 1));
		}
		else
		{
			Amount2 = Runtime.Length(Runtime.At(HelpText, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)));
		}

		if (Amount < Amount2)
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue ModelFrameGroupsEntry2 =
				Runtime.At(Runtime.At(HelpText, Runtime.At(Runtime.At(SourceActivePageEntry, 0), 0)), Amount);
			Runtime.DrawTextLine(Graphics,
				ModelFrameGroupsEntry2,
				LayoutRules::GameCanvasDrawBossListTextLineAnchorXStep3,
				IntMath::Add(
					37, IntMath::Multiply(IntMath::Subtract(Amount, IntMath::Multiply(SelectedIndex, CursorX)), 19)),
				20);
			Amount = IntMath::Add(Amount, 1);
		}
		else
		{
			break;
		}
	}

	GameCanvasLogic::ConfigureFont(
		Runtime, RenderColors::White, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	const GameValue Graphics4 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder = Runtime.AppendNumber(TextBuffer, IntMath::Add(CursorX, 1));
	const GameValue Text2 = Runtime.FinishText(
		Runtime.AppendNumber(Runtime.AppendText(TextBuilder, Runtime.Intern(ResourceNames::Path)), CursorY));
	Runtime.DrawTextLine(Graphics4,
		Text2,
		LayoutRules::GameCanvasDrawBossListTextLineAnchorX,
		IntMath::Subtract(CanvasSize::Height, Runtime.Field(Self, FieldId::GameCanvasLineHeight)),
		17);
	const GameValue Session2 = Runtime.Field(Self, FieldId::GameCanvasSession);
	const GameValue ItemRowEntry = Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 13);
	GameSessionLogic::DrawObjectParts(Runtime,
		Session2,
		ItemRowEntry,
		0,
		IntMath::Subtract(0,
			IntMath::Add(
				IntMath::Subtract(CanvasSize::Height, Runtime.Field(Self, FieldId::GameCanvasLineHeight)), 2)));
	const GameValue ImageRow5 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry5 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 48);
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
		LayoutRules::GameCanvasDrawBossListSpritePartsHeight);
}

void GameCanvasLogic::DrawBossRoomGuide(Engine& Runtime,
	GameValue Self,
	GameValue ImageRows,
	GameValue StageData,
	GameValue DrawBossRoomGuideCode,
	GameValue Index,
	GameValue ModelFrames,
	GameValue ModelFrameGroups)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ImageRow = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 12);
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
		LayoutRules::GameCanvasDrawBossRoomGuideSpritePartsHeight);
	const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
	GameSessionLogic::DrawObjectParts(
		Runtime, Session, Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 4), 0, 0);
	const GameValue DrawBossRoomGuideRows = Runtime.Array(Kind::ArrayOfObject, 8);
	const GameValue DrawBossRoomGuideRows2 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(DrawBossRoomGuideRows2,
		0,
		{Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel),
			Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel2),
			Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel3)});
	Runtime.SetAt(DrawBossRoomGuideRows, 0, DrawBossRoomGuideRows2);
	const GameValue DrawBossRoomGuideRows3 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(DrawBossRoomGuideRows3,
		0,
		{Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel4),
			Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel5),
			Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel6)});
	Runtime.SetAt(DrawBossRoomGuideRows, 1, DrawBossRoomGuideRows3);
	const GameValue DrawBossRoomGuideRows4 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(DrawBossRoomGuideRows4,
		0,
		{Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel7),
			Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel8),
			Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel9)});
	Runtime.SetAt(DrawBossRoomGuideRows, 2, DrawBossRoomGuideRows4);
	const GameValue DrawBossRoomGuideRows5 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(DrawBossRoomGuideRows5,
		0,
		{Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel10),
			Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel11),
			Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel12)});
	Runtime.SetAt(DrawBossRoomGuideRows, 3, DrawBossRoomGuideRows5);
	const GameValue DrawBossRoomGuideRows6 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(DrawBossRoomGuideRows6,
		0,
		{Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel13),
			Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel14),
			Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel15)});
	Runtime.SetAt(DrawBossRoomGuideRows, 4, DrawBossRoomGuideRows6);
	const GameValue DrawBossRoomGuideRows7 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(DrawBossRoomGuideRows7,
		0,
		{Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel16),
			Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel17),
			Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel18)});
	Runtime.SetAt(DrawBossRoomGuideRows, 5, DrawBossRoomGuideRows7);
	const GameValue DrawBossRoomGuideRows8 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(DrawBossRoomGuideRows8,
		0,
		{Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel19),
			Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel20),
			Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel15)});
	Runtime.SetAt(DrawBossRoomGuideRows, 6, DrawBossRoomGuideRows8);
	const GameValue DrawBossRoomGuideRows9 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(DrawBossRoomGuideRows9,
		0,
		{Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel21),
			Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel22),
			Runtime.Intern(GameMessages::SlayerAppInitializeLabel)});
	Runtime.SetAt(DrawBossRoomGuideRows, 7, DrawBossRoomGuideRows9);

	const GameValue CollectionItem =
		Runtime.At(Runtime.At(DrawBossRoomGuideRows, IntMath::Subtract(DrawBossRoomGuideCode, 12)), 0);
	const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	GameCanvasLogic::DrawOutlinedText(Runtime,
		CollectionItem,
		LayoutRules::GameCanvasDrawBossRoomGuideOutlinedTextLeft,
		LayoutRules::GameCanvasDrawBossRoomGuideOutlinedTextTop,
		17,
		Graphics,
		Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0),
		RenderColors::RgbFDFFCA,
		0);
	GameCanvasLogic::ConfigureFont(
		Runtime, RenderColors::RgbFDFFCA, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	Runtime.DrawTextLine(Graphics2,
		Runtime.At(Runtime.At(DrawBossRoomGuideRows, IntMath::Subtract(DrawBossRoomGuideCode, 12)), 1),
		LayoutRules::GameCanvasDrawBossRoomGuideTextLineAnchorX,
		LayoutRules::GameCanvasDrawBossRoomGuideTextLineAnchorY,
		17);

	if (DrawBossRoomGuideCode < 1)
	{
		return;
	}

	if (DrawBossRoomGuideCode > 18)
	{
		return;
	}

	const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	Runtime.DrawTextLine(Graphics3,
		Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel23),
		LayoutRules::GameCanvasDrawBossRoomGuideTextLineAnchorXStep2,
		LayoutRules::GameCanvasDrawBossRoomGuideTextLineAnchorYStep2,
		20);
	const GameValue SessionEntry =
		Runtime.At(Runtime.At(Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
														FieldId::SessionResourcesMenuText),
											 1),
								  0),
					   1),
			Index);
	const GameValue LookupColor = GameCanvasLogic::LookupColor(Runtime, Index);
	GameCanvasLogic::DrawString(Runtime,
		Self,
		SessionEntry,
		LayoutRules::GameCanvasDrawBossRoomGuideStringLeft,
		LayoutRules::GameCanvasDrawBossRoomGuideStringTop,
		17,
		LookupColor,
		Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	const GameValue CollectionItem2 =
		Runtime.At(Runtime.At(DrawBossRoomGuideRows, IntMath::Subtract(DrawBossRoomGuideCode, 12)), 2);
	GameCanvasLogic::DrawString(Runtime,
		Self,
		CollectionItem2,
		LayoutRules::GameCanvasDrawBossRoomGuideStringLeft,
		LayoutRules::GameCanvasDrawBossRoomGuideStringTopStep2,
		17,
		RenderColors::Red,
		Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder =
		Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawBossRoomGuideLabel24));
	const GameValue SessionEntry2 = Runtime.At(
		Runtime.At(
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionResourcesMenuText), 1),
			0),
		2);
	const GameValue Text = Runtime.FinishText(Runtime.AppendText(TextBuilder,
		Runtime.At(SessionEntry2,
			Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
									  FieldId::ProgressDataHeroAttributes),
						   Index),
				12))));
	GameCanvasLogic::DrawString(Runtime,
		Self,
		Text,
		LayoutRules::GameCanvasDrawBossRoomGuideStringLeft,
		LayoutRules::GameCanvasDrawBossRoomGuideStringTopStep3,
		17,
		RenderColors::Rgb3DB4EB,
		Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
}

void GameCanvasLogic::DrawControlHelp(Engine& Runtime,
	GameValue Self,
	GameValue ImageRows,
	GameValue StageData,
	GameValue PageIndex,
	GameValue OffsetY,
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
		LayoutRules::GameCanvasDrawControlHelpSpritePartsHeight);

	switch (int(PageIndex))
	{
		case 0:
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.SetBrushFont(Graphics, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			Runtime.SetClip(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
				0,
				0,
				LayoutRules::GameCanvasDrawControlHelpSetClipBoxWidth,
				LayoutRules::GameCanvasDrawControlHelpSetClipBoxHeight);
			Runtime.SetBrushColor(
				Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::RgbFDFFCA);
			constexpr const wchar_t* Rows[] = {GameMessages::GameCanvasDrawControlHelpLabel,
				GameMessages::GameCanvasDrawControlHelpLabel2,
				GameMessages::GameCanvasDrawControlHelpLabel3,
				GameMessages::GameCanvasDrawControlHelpLabel4,
				GameMessages::GameCanvasDrawControlHelpLabel5,
				GameMessages::GameCanvasDrawControlHelpLabel6,
				GameMessages::GameCanvasDrawControlHelpLabel7,
				GameMessages::GameCanvasDrawControlHelpLabel8,
				GameMessages::GameCanvasDrawControlHelpLabel9,
				GameMessages::GameCanvasDrawControlHelpLabel10,
				GameMessages::HintHelpMenu,
				GameMessages::HintHelpConfirm,
				GameMessages::HintHelpStory};
			int Y = LayoutRules::GameCanvasDrawControlHelpWidth;

			for (const wchar_t* Row : Rows)
			{
				Runtime.DrawTextRun(Graphics,
					Runtime.ToString(Runtime.Intern(Row)),
					LayoutRules::GameCanvasDrawControlHelpTextLineAnchorX,
					Y,
					20,
					180);
				Y += HintLayout::HelpRowStep;
			}

			break;
		}
		case 1:
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.SetBrushFont(Graphics, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			Runtime.SetClip(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
				0,
				0,
				LayoutRules::GameCanvasDrawControlHelpSetClipBoxWidth,
				LayoutRules::GameCanvasDrawControlHelpSetClipBoxHeight);
			Runtime.SetBrushColor(
				Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::RgbFDFFCA);
			const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawControlHelpLabel11);
			const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue LineHeight = Runtime.Field(Self, FieldId::GameCanvasLineHeight);
			GameCanvasLogic::Render(Runtime,
				Graphics2,
				Text,
				RenderColors::RgbD0A460,
				LayoutRules::GameCanvasDrawControlHelpTop,
				LayoutRules::GameCanvasDrawControlHelpWidth,
				LineHeight,
				185,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	Runtime.SetBrushFont(Graphics3, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	Runtime.SetClip(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
		0,
		0,
		LayoutRules::GameCanvasDrawControlHelpSetClipBoxWidth,
		LayoutRules::GameCanvasDrawControlHelpSetClipBoxHeight);
	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::RgbFDFFCA);
	const GameValue Graphics4 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder = Runtime.AppendNumber(TextBuffer, IntMath::Add(PageIndex, 1));
	const GameValue Text2 = Runtime.FinishText(
		Runtime.AppendNumber(Runtime.AppendText(TextBuilder, Runtime.Intern(ResourceNames::Path)), OffsetY));
	const GameValue FooterY = CanvasSize::Height - Runtime.Field(Self, FieldId::GameCanvasLineHeight) - 5;
	Runtime.DrawTextLine(Graphics4, Text2, LayoutRules::GameCanvasDrawControlHelpTextLineAnchorXStep2, FooterY, 17);
	const GameValue HelpHeight = IntMath::Add(Runtime.Field(Self, FieldId::GameCanvasHelpHeight), 1);
	Runtime.SetField(Self, FieldId::GameCanvasHelpHeight, HelpHeight);
	const GameValue HelpHeight2 = HelpHeight > 3 ? 0 : Runtime.Field(Self, FieldId::GameCanvasHelpHeight);
	Runtime.SetField(Self, FieldId::GameCanvasHelpHeight, HelpHeight2);
	const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
	const GameValue ItemRowEntry = Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 13);
	GameSessionLogic::DrawObjectParts(Runtime, Session, ItemRowEntry, 0, -FooterY - 2);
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
		LayoutRules::GameCanvasDrawControlHelpSpritePartsHeight);
}

void GameCanvasLogic::DrawCredits(
	Engine& Runtime, GameValue Self, GameValue ImageRows, GameValue ModelFrames, GameValue ModelFrameGroups)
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
		LayoutRules::GameCanvasDrawCreditsSpritePartsHeight);
	const GameValue DrawCreditsRows = Runtime.Array(Kind::ArrayOfObject, 10);
	Runtime.Fill(DrawCreditsRows,
		0,
		{Runtime.Intern(GameMessages::WindowTitle),
			Runtime.Intern(GameMessages::GameCanvasDrawCreditsLabel),
			Runtime.Intern(GameMessages::GameCanvasDrawCreditsLabel2),
			Runtime.Intern(GameMessages::GameCanvasDrawCreditsLabel3),
			Runtime.Intern(GameMessages::GameCanvasDrawCreditsLabel4),
			Runtime.Intern(GameMessages::GameCanvasDrawCreditsLabel5),
			Runtime.Intern(GameMessages::GameCanvasDrawCreditsLabel6),
			Runtime.Intern(GameMessages::SlayerAppInitializeLabel),
			Runtime.Intern(GameMessages::GameCanvasDrawCreditsLabel7),
			Runtime.Intern(GameMessages::GameCanvasDrawCreditsLabel8)});

	Runtime.SetClip(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
		0,
		0,
		LayoutRules::GameCanvasDrawCreditsSetClipBoxWidth,
		LayoutRules::GameCanvasDrawCreditsSetClipBoxHeight);
	const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	Runtime.SetBrushFont(Graphics, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::RgbFDFFCA);

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(DrawCreditsRows); RowIndex = IntMath::Add(RowIndex, 1))
	{
		const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		const GameValue Row = Runtime.At(DrawCreditsRows, RowIndex);
		Runtime.DrawTextLine(Graphics2,
			Row,
			LayoutRules::GameCanvasDrawCreditsTextLineAnchorX,
			IntMath::Add(40,
				IntMath::Multiply(IntMath::Add(Runtime.Field(Self, FieldId::GameCanvasLineHeight),
									  LayoutRules::GameCanvasDrawCreditsLineHeightOffset),
					RowIndex)),
			17);
	}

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
		LayoutRules::GameCanvasDrawCreditsSpritePartsHeight);
}

void GameCanvasLogic::DrawEnding(Engine& Runtime, GameValue Self, GameValue PageIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::RgbD0A460);
	const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	Runtime.SetBrushFont(Graphics, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	Runtime.SetClip(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
		0,
		0,
		LayoutRules::GameCanvasDrawEndingSetClipBoxWidth,
		LayoutRules::GameCanvasDrawEndingSetClipBoxHeight);
	const GameValue DrawEndingRows = Runtime.Array(Kind::ArrayOfObject, 6);
	Runtime.Fill(DrawEndingRows,
		0,
		{Runtime.Intern(GameMessages::GameCanvasDrawEndingLabel),
			Runtime.Intern(GameMessages::GameCanvasDrawEndingLabel2),
			Runtime.Intern(GameMessages::GameCanvasDrawEndingLabel3),
			Runtime.Intern(GameMessages::GameCanvasDrawEndingLabel4),
			Runtime.Intern(GameMessages::GameCanvasDrawEndingLabel5),
			Runtime.Intern(GameMessages::GameCanvasDrawEndingLabel6)});

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(DrawEndingRows); RowIndex = IntMath::Add(RowIndex, 1))
	{
		const GameValue Row = Runtime.At(DrawEndingRows, RowIndex);
		const GameValue LineHeight =
			IntMath::Subtract(160, IntMath::ShiftLeft(Runtime.Field(Self, FieldId::GameCanvasLineHeight), 2));
		const GameValue AdjustedDifference =
			IntMath::Add(LineHeight, IntMath::Multiply(Runtime.Field(Self, FieldId::GameCanvasLineHeight), RowIndex));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Row,
			LayoutRules::GameCanvasDrawEndingStringLeft,
			AdjustedDifference,
			17,
			RenderColors::RgbD0A460,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	}

	if (PageIndex != 0)
	{
		return;
	}

	GameCanvasLogic::FillRectangle(Runtime,
		0,
		LayoutRules::GameCanvasDrawEndingFillRectangleY,
		LayoutRules::GameCanvasDrawEndingFillRectangleWidth,
		LayoutRules::GameCanvasDrawEndingFillRectangleHeight,
		RenderColors::Black);
	const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawEndingLabel7);
	GameCanvasLogic::DrawString(Runtime,
		Self,
		Text,
		LayoutRules::GameCanvasDrawEndingStringLeft,
		LayoutRules::GameCanvasDrawEndingStringTop,
		17,
		RenderColors::White,
		Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
}

void GameCanvasLogic::DrawExplorationMap(Engine& Runtime,
	GameValue Self,
	GameValue ImageRows,
	GameValue MapMode,
	GameValue StageData,
	GameValue InteractionData,
	GameValue InDrawExplorationMapData,
	GameValue InDrawExplorationMapData2,
	GameValue InDrawExplorationMapData3,
	GameValue ActorRoles,
	GameValue PositionX,
	GameValue PositionY,
	GameValue Index,
	GameValue Index2,
	GameValue ModelFrames,
	GameValue ModelFrameGroups)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ImageRow = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 18);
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
		LayoutRules::GameCanvasDrawExplorationMapSpritePartsHeight);
	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::RgbD0A460);
	Runtime.SetClip(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
		LayoutRules::GameCanvasDrawExplorationMapSetClipOriginX,
		LayoutRules::GameCanvasDrawExplorationMapSetClipOriginY,
		LayoutRules::GameCanvasDrawExplorationMapSetClipBoxWidth,
		LayoutRules::GameCanvasDrawExplorationMapSetClipBoxHeight);
	GameValue ByteIndex = 0;

	while (ByteIndex < Runtime.Length(InDrawExplorationMapData))
	{
		const GameValue ByteEntry =
			Runtime.At(ActorRoles, IntMath::ShiftLeft(Runtime.At(InDrawExplorationMapData, ByteIndex), 1));
		const GameValue ByteEntry2 = Runtime.At(
			ActorRoles, IntMath::Add(IntMath::ShiftLeft(Runtime.At(InDrawExplorationMapData, ByteIndex), 1), 1));
		Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::White);
		const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		const GameValue MarkerCoordinate = IntMath::Subtract(
			IntMath::Add(113,
				IntMath::ShiftLeft(
					IntMath::Subtract(Runtime.At(InDrawExplorationMapData, IntMath::Add(ByteIndex, 1)), Index), 4)),
			2);
		const GameValue MarkerCoordinate2 = IntMath::Subtract(
			IntMath::Subtract(142,
				IntMath::ShiftLeft(
					IntMath::Add(
						IntMath::Subtract(Runtime.At(InDrawExplorationMapData, IntMath::Add(ByteIndex, 2)), Index2),
						ByteEntry2),
					4)),
			2);
		const GameValue AdjustedByteEntry = IntMath::Add(IntMath::ShiftLeft(ByteEntry, 4), 4);
		Runtime.FillRectangle(Graphics,
			MarkerCoordinate,
			MarkerCoordinate2,
			AdjustedByteEntry,
			IntMath::Add(IntMath::ShiftLeft(ByteEntry2, 4), 4));
		ByteIndex = IntMath::Add(ByteIndex, 4);
	}

	GameValue ByteIndex2 = 0;

	while (ByteIndex2 < Runtime.Length(InDrawExplorationMapData))
	{
		const GameValue ByteEntry =
			Runtime.At(ActorRoles, IntMath::ShiftLeft(Runtime.At(InDrawExplorationMapData, ByteIndex2), 1));
		const GameValue ByteEntry2 = Runtime.At(
			ActorRoles, IntMath::Add(IntMath::ShiftLeft(Runtime.At(InDrawExplorationMapData, ByteIndex2), 1), 1));
		Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::Rgb3F3F3F);

		if (Runtime.At(InDrawExplorationMapData3, Runtime.Divide(ByteIndex2, 4)) == 1)
		{
			Runtime.SetBrushColor(
				Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::Rgb009F3C);
		}

		if (Runtime.At(InDrawExplorationMapData3, Runtime.Divide(ByteIndex2, 4)) == 1)
		{
			const GameValue ByteValue = int8_t(Runtime.Divide(ByteIndex2, 4));
			const GameValue ByteTable = Runtime.At(InteractionData, 0);

			if (DrawingContextLogic::FindByte(Runtime,
					ByteValue,
					Runtime.At(ByteTable,
						Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
							FieldId::AnimationLibraryStageIndex))) >= 0)
			{
				Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::Red);
			}

			const GameValue ByteValue2 = int8_t(Runtime.Divide(ByteIndex2, 4));
			const GameValue ByteTable2 = Runtime.At(InteractionData, 1);

			if (DrawingContextLogic::FindByte(Runtime,
					ByteValue2,
					Runtime.At(ByteTable2,
						Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
							FieldId::AnimationLibraryStageIndex))) >= 0)
			{
				Runtime.SetBrushColor(
					Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::RgbFFB700);
			}

			const GameValue ByteValue3 = int8_t(Runtime.Divide(ByteIndex2, 4));
			const GameValue ByteTable3 = Runtime.At(InteractionData, 2);

			if (DrawingContextLogic::FindByte(Runtime,
					ByteValue3,
					Runtime.At(ByteTable3,
						Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
							FieldId::AnimationLibraryStageIndex))) >= 0)
			{
				Runtime.SetBrushColor(
					Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::Rgb3DB4EB);
			}
		}

		const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		const GameValue MarkerCoordinate = IntMath::Add(113,
			IntMath::ShiftLeft(
				IntMath::Subtract(Runtime.At(InDrawExplorationMapData, IntMath::Add(ByteIndex2, 1)), Index), 4));
		const GameValue MarkerCoordinate2 = IntMath::Subtract(142,
			IntMath::ShiftLeft(
				IntMath::Add(
					IntMath::Subtract(Runtime.At(InDrawExplorationMapData, IntMath::Add(ByteIndex2, 2)), Index2),
					ByteEntry2),
				4));
		const GameValue ScaledByteEntry = IntMath::ShiftLeft(ByteEntry, 4);
		Runtime.FillRectangle(
			Graphics, MarkerCoordinate, MarkerCoordinate2, ScaledByteEntry, IntMath::ShiftLeft(ByteEntry2, 4));

		if (Runtime.At(InDrawExplorationMapData3, Runtime.Divide(ByteIndex2, 4)) == 1)
		{
			Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::White);
			const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue MarkerCoordinate3 = IntMath::Add(113,
				IntMath::ShiftLeft(
					IntMath::Subtract(Runtime.At(InDrawExplorationMapData, IntMath::Add(ByteIndex2, 1)), Index), 4));
			const GameValue MarkerCoordinate4 = IntMath::Subtract(142,
				IntMath::ShiftLeft(
					IntMath::Add(
						IntMath::Subtract(Runtime.At(InDrawExplorationMapData, IntMath::Add(ByteIndex2, 2)), Index2),
						ByteEntry2),
					4));
			const GameValue ScaledByteEntry2 = IntMath::ShiftLeft(ByteEntry, 4);
			Runtime.DrawRectangle(
				Graphics2, MarkerCoordinate3, MarkerCoordinate4, ScaledByteEntry2, IntMath::ShiftLeft(ByteEntry2, 4));
		}

		ByteIndex2 = IntMath::Add(ByteIndex2, 4);
	}

	GameValue Index3 = 0;

	while (Index3 < Runtime.Length(InDrawExplorationMapData))
	{
		GameValue Index4 = 0;

		while (Index4 < Runtime.Length(Runtime.At(InDrawExplorationMapData2, Runtime.Divide(Index3, 4))))
		{
			if (Runtime.At(InDrawExplorationMapData3, Runtime.Divide(Index3, 4)) != 0)
			{
				const GameValue InDrawExplorationMapData2Entry =
					Runtime.At(Runtime.At(InDrawExplorationMapData2, Runtime.Divide(Index3, 4)), Index4);
				const GameValue ByteRow = Runtime.At(InDrawExplorationMapData2, Runtime.Divide(Index3, 4));
				const GameValue ByteRowEntry = Runtime.At(ByteRow, IntMath::Add(Index4, 1));
				const GameValue ByteRow2 = Runtime.At(InDrawExplorationMapData2, Runtime.Divide(Index3, 4));

				if (IntMath::And(Runtime.At(ByteRow2, IntMath::Add(Index4, 2)), 8) == 8)
				{
					const GameValue MarkerCoordinate = IntMath::Add(113,
						IntMath::ShiftLeft(
							IntMath::Subtract(
								IntMath::Add(IntMath::Add(Runtime.At(InDrawExplorationMapData, IntMath::Add(Index3, 1)),
												 InDrawExplorationMapData2Entry),
									1),
								Index),
							4));
					const GameValue MarkerCoordinate2 = MarkerCoordinate;
					const GameValue MarkerCoordinate3 = IntMath::Add(
						IntMath::Subtract(142,
							IntMath::ShiftLeft(
								IntMath::Subtract(IntMath::Add(IntMath::Add(Runtime.At(InDrawExplorationMapData,
																				IntMath::Add(Index3, 2)),
																   ByteRowEntry),
													  1),
									Index2),
								4)),
						3);
					const GameValue MarkerCoordinate4 = IntMath::Subtract(
						IntMath::Subtract(142,
							IntMath::ShiftLeft(IntMath::Subtract(IntMath::Add(Runtime.At(InDrawExplorationMapData,
																				  IntMath::Add(Index3, 2)),
																	 ByteRowEntry),
												   Index2),
								4)),
						3);
					Runtime.SetBrushColor(
						Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::Rgb006086);
					Runtime.DrawLine(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
						MarkerCoordinate,
						MarkerCoordinate3,
						MarkerCoordinate,
						MarkerCoordinate4);
					Runtime.SetBrushColor(
						Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::White);
					const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
					const GameValue MarkerCoordinate5 = IntMath::Subtract(MarkerCoordinate2, 1);
					Runtime.DrawLine(Graphics,
						MarkerCoordinate5,
						MarkerCoordinate3,
						IntMath::Add(MarkerCoordinate2, 1),
						MarkerCoordinate3);
					const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
					const GameValue MarkerCoordinate6 = IntMath::Subtract(MarkerCoordinate2, 1);
					Runtime.DrawLine(Graphics2,
						MarkerCoordinate6,
						MarkerCoordinate4,
						IntMath::Add(MarkerCoordinate2, 1),
						MarkerCoordinate4);
				}

				const GameValue ByteRow3 = Runtime.At(InDrawExplorationMapData2, Runtime.Divide(Index3, 4));

				if (IntMath::And(Runtime.At(ByteRow3, IntMath::Add(Index4, 2)), 4) == 4)
				{
					const GameValue MarkerCoordinate = IntMath::Add(113,
						IntMath::ShiftLeft(IntMath::Subtract(IntMath::Add(Runtime.At(InDrawExplorationMapData,
																			  IntMath::Add(Index3, 1)),
																 InDrawExplorationMapData2Entry),
											   Index),
							4));
					const GameValue MarkerCoordinate2 = MarkerCoordinate;
					const GameValue MarkerCoordinate3 = IntMath::Add(
						IntMath::Subtract(142,
							IntMath::ShiftLeft(
								IntMath::Subtract(IntMath::Add(IntMath::Add(Runtime.At(InDrawExplorationMapData,
																				IntMath::Add(Index3, 2)),
																   ByteRowEntry),
													  1),
									Index2),
								4)),
						3);
					const GameValue MarkerCoordinate4 = IntMath::Subtract(
						IntMath::Subtract(142,
							IntMath::ShiftLeft(IntMath::Subtract(IntMath::Add(Runtime.At(InDrawExplorationMapData,
																				  IntMath::Add(Index3, 2)),
																	 ByteRowEntry),
												   Index2),
								4)),
						3);
					Runtime.SetBrushColor(
						Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::Rgb006086);
					Runtime.DrawLine(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
						MarkerCoordinate,
						MarkerCoordinate3,
						MarkerCoordinate,
						MarkerCoordinate4);
					Runtime.SetBrushColor(
						Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::White);
					const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
					const GameValue MarkerCoordinate5 = IntMath::Subtract(MarkerCoordinate2, 1);
					Runtime.DrawLine(Graphics,
						MarkerCoordinate5,
						MarkerCoordinate3,
						IntMath::Add(MarkerCoordinate2, 1),
						MarkerCoordinate3);
					const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
					const GameValue MarkerCoordinate6 = IntMath::Subtract(MarkerCoordinate2, 1);
					Runtime.DrawLine(Graphics2,
						MarkerCoordinate6,
						MarkerCoordinate4,
						IntMath::Add(MarkerCoordinate2, 1),
						MarkerCoordinate4);
				}

				const GameValue ByteRow4 = Runtime.At(InDrawExplorationMapData2, Runtime.Divide(Index3, 4));

				if (IntMath::And(Runtime.At(ByteRow4, IntMath::Add(Index4, 2)), 1) == 1)
				{
					const GameValue MarkerCoordinate = IntMath::Add(
						IntMath::Add(113,
							IntMath::ShiftLeft(IntMath::Subtract(IntMath::Add(Runtime.At(InDrawExplorationMapData,
																				  IntMath::Add(Index3, 1)),
																	 InDrawExplorationMapData2Entry),
												   Index),
								4)),
						3);
					const GameValue MarkerCoordinate2 = IntMath::Subtract(
						IntMath::Add(113,
							IntMath::ShiftLeft(
								IntMath::Subtract(IntMath::Add(IntMath::Add(Runtime.At(InDrawExplorationMapData,
																				IntMath::Add(Index3, 1)),
																   InDrawExplorationMapData2Entry),
													  1),
									Index),
								4)),
						3);
					const GameValue MarkerCoordinate3 = IntMath::Subtract(142,
						IntMath::ShiftLeft(
							IntMath::Subtract(
								IntMath::Add(IntMath::Add(Runtime.At(InDrawExplorationMapData, IntMath::Add(Index3, 2)),
												 ByteRowEntry),
									1),
								Index2),
							4));
					Runtime.SetBrushColor(
						Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::Rgb006086);
					Runtime.DrawLine(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
						MarkerCoordinate,
						MarkerCoordinate3,
						MarkerCoordinate2,
						MarkerCoordinate3);
					Runtime.SetBrushColor(
						Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::White);
					Runtime.DrawLine(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
						MarkerCoordinate,
						MarkerCoordinate3,
						MarkerCoordinate,
						MarkerCoordinate3);
					Runtime.DrawLine(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
						MarkerCoordinate2,
						MarkerCoordinate3,
						MarkerCoordinate2,
						MarkerCoordinate3);
				}

				const GameValue ByteRow5 = Runtime.At(InDrawExplorationMapData2, Runtime.Divide(Index3, 4));

				if (IntMath::And(Runtime.At(ByteRow5, IntMath::Add(Index4, 2)), 2) == 2)
				{
					const GameValue MarkerCoordinate = IntMath::Add(
						IntMath::Add(113,
							IntMath::ShiftLeft(IntMath::Subtract(IntMath::Add(Runtime.At(InDrawExplorationMapData,
																				  IntMath::Add(Index3, 1)),
																	 InDrawExplorationMapData2Entry),
												   Index),
								4)),
						3);
					const GameValue MarkerCoordinate2 = IntMath::Subtract(
						IntMath::Add(113,
							IntMath::ShiftLeft(
								IntMath::Subtract(IntMath::Add(IntMath::Add(Runtime.At(InDrawExplorationMapData,
																				IntMath::Add(Index3, 1)),
																   InDrawExplorationMapData2Entry),
													  1),
									Index),
								4)),
						3);
					const GameValue MarkerCoordinate3 = IntMath::Subtract(142,
						IntMath::ShiftLeft(IntMath::Subtract(IntMath::Add(Runtime.At(InDrawExplorationMapData,
																			  IntMath::Add(Index3, 2)),
																 ByteRowEntry),
											   Index2),
							4));
					Runtime.SetBrushColor(
						Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::Rgb006086);
					Runtime.DrawLine(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
						MarkerCoordinate,
						MarkerCoordinate3,
						MarkerCoordinate2,
						MarkerCoordinate3);
					Runtime.SetBrushColor(
						Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::White);
					Runtime.DrawLine(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
						MarkerCoordinate,
						MarkerCoordinate3,
						MarkerCoordinate,
						MarkerCoordinate3);
					Runtime.DrawLine(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
						MarkerCoordinate2,
						MarkerCoordinate3,
						MarkerCoordinate2,
						MarkerCoordinate3);
				}
			}

			Index4 = IntMath::Add(Index4, 3);
		}

		Index3 = IntMath::Add(Index3, 4);
	}

	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::Red);
	const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	const GameValue ScaledMapY = Runtime.Divide(IntMath::ShiftLeft(PositionX, 4), CanvasSize::Width);
	const GameValue AdjustedScaledValue =
		IntMath::Add(113, IntMath::Subtract(ScaledMapY, IntMath::ShiftLeft(Index, 4)));
	const GameValue ScaledScale = Runtime.Divide(IntMath::ShiftLeft(PositionY, 4), CanvasSize::Height);
	Runtime.FillRectangle(Graphics3,
		AdjustedScaledValue,
		IntMath::Subtract(
			IntMath::Subtract(CanvasSize::Height, IntMath::Subtract(ScaledScale, IntMath::ShiftLeft(Index2, 4))), 178),
		LayoutRules::GameCanvasDrawExplorationMapFillRectangleBoxWidth,
		LayoutRules::GameCanvasDrawExplorationMapFillRectangleBoxHeight);
	const GameValue ScaledMapY2 = Runtime.Divide(IntMath::ShiftLeft(PositionX, 4), CanvasSize::Width);
	const GameValue AdjustedScaledValue2 =
		IntMath::Add(113, IntMath::Subtract(ScaledMapY2, IntMath::ShiftLeft(Index, 4)));
	const GameValue ScaledScale2 = Runtime.Divide(IntMath::ShiftLeft(PositionY, 4), CanvasSize::Height);
	const GameValue AdjustedScaledValue3 = IntMath::Subtract(
		IntMath::Subtract(CanvasSize::Height, IntMath::Subtract(ScaledScale2, IntMath::ShiftLeft(Index2, 4))), 178);
	const GameValue MapAnimation = Runtime.Field(Self, FieldId::GameCanvasMapAnimation);
	DrawingContextLogic::DrawShape(Runtime,
		AdjustedScaledValue2,
		AdjustedScaledValue3,
		MapAnimation,
		RenderColors::White,
		Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics));
	Runtime.SetField(
		Self, FieldId::GameCanvasMapAnimation, IntMath::Add(Runtime.Field(Self, FieldId::GameCanvasMapAnimation), 2));

	if (Runtime.Field(Self, FieldId::GameCanvasMapAnimation) > 10)
	{
		Runtime.SetField(Self, FieldId::GameCanvasMapAnimation, 2);
	}

	if (MapMode != 0)
	{
		if (MapMode != 1)
		{
			return;
		}

		const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawExplorationMapLabel);
		GameCanvasLogic::DrawString(Runtime,
			Self,
			Text,
			LayoutRules::GameCanvasDrawExplorationMapStringLeft,
			LayoutRules::GameCanvasDrawExplorationMapStringTop,
			17,
			RenderColors::White,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		return;
	}

	GameCanvasLogic::FillRectangle(Runtime,
		0,
		LayoutRules::GameCanvasDrawExplorationMapFillRectangleY,
		LayoutRules::GameCanvasDrawExplorationMapFillRectangleWidth,
		LayoutRules::GameCanvasDrawExplorationMapFillRectangleHeight,
		RenderColors::Black);
	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::Red);
	Runtime.FillRectangle(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
		LayoutRules::GameCanvasDrawExplorationMapFillRectangleOriginX,
		LayoutRules::GameCanvasDrawExplorationMapFillRectangleOriginY,
		LayoutRules::GameCanvasDrawExplorationMapFillRectangleBoxWidthStep2,
		LayoutRules::GameCanvasDrawExplorationMapFillRectangleBoxHeightStep2);
	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::Rgb3DB4EB);
	Runtime.FillRectangle(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
		LayoutRules::GameCanvasDrawExplorationMapFillRectangleOriginXStep2,
		LayoutRules::GameCanvasDrawExplorationMapFillRectangleOriginY,
		LayoutRules::GameCanvasDrawExplorationMapFillRectangleBoxWidthStep2,
		LayoutRules::GameCanvasDrawExplorationMapFillRectangleBoxHeightStep2);
	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::RgbFFB700);
	Runtime.FillRectangle(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
		LayoutRules::GameCanvasDrawExplorationMapFillRectangleOriginXStep3,
		LayoutRules::GameCanvasDrawExplorationMapFillRectangleOriginY,
		LayoutRules::GameCanvasDrawExplorationMapFillRectangleBoxWidthStep2,
		LayoutRules::GameCanvasDrawExplorationMapFillRectangleBoxHeightStep2);
	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::RgbD0A460);
	const GameValue Graphics4 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	Runtime.DrawTextLine(Graphics4,
		Runtime.Intern(GameMessages::GameCanvasDrawExplorationMapLabel2),
		LayoutRules::GameCanvasDrawExplorationMapTextLineAnchorX,
		LayoutRules::GameCanvasDrawExplorationMapTextLineAnchorY,
		20);
	const GameValue Graphics5 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	Runtime.DrawTextLine(Graphics5,
		Runtime.Intern(GameMessages::GameCanvasDrawExplorationMapLabel3),
		LayoutRules::GameCanvasDrawExplorationMapTextLineAnchorXStep2,
		LayoutRules::GameCanvasDrawExplorationMapTextLineAnchorY,
		20);
	const GameValue Graphics6 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	Runtime.DrawTextLine(Graphics6,
		Runtime.Intern(GameMessages::GameCanvasDrawExplorationMapLabel4),
		LayoutRules::GameCanvasDrawExplorationMapTextLineAnchorXStep3,
		LayoutRules::GameCanvasDrawExplorationMapTextLineAnchorY,
		20);
	const GameValue Graphics7 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder =
		Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawExplorationMapLabel5));
	const GameValue Session2 =
		Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::ProgressDataRewardClaims);
	const GameValue TextBuilder2 = Runtime.AppendNumber(TextBuilder,
		Runtime.At(Session2,
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::AnimationLibraryStageIndex)));
	Runtime.DrawTextLine(Graphics7,
		Runtime.FinishText(
			Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel11))),
		LayoutRules::GameCanvasDrawExplorationMapTextLineAnchorXStep4,
		LayoutRules::GameCanvasDrawExplorationMapTextLineAnchorYStep2,
		33);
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
		LayoutRules::GameCanvasDrawExplorationMapSpritePartsHeight);
	const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
	GameSessionLogic::DrawObjectParts(
		Runtime, Session, Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 5), 0, 0);
}

void GameCanvasLogic::DrawGameOver(Engine& Runtime,
	GameValue Self,
	GameValue ImageRows,
	GameValue DialogState,
	GameValue ModelFrames,
	GameValue ModelFrameGroups)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameCanvasLogic::FillRectangle(Runtime,
		0,
		0,
		LayoutRules::GameCanvasDrawGameOverFillRectangleWidth,
		LayoutRules::GameCanvasDrawGameOverFillRectangleHeight,
		RenderColors::Black);
	const GameValue ImageRow = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 10);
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
		LayoutRules::GameCanvasDrawGameOverSpritePartsHeight);
	const GameValue DrawGameOverRows = Runtime.Array(Kind::ArrayOfObject, 2);
	const GameValue DrawGameOverRows2 = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.Fill(DrawGameOverRows2,
		0,
		{Runtime.Intern(GameMessages::GameCanvasDrawGameOverLabel),
			Runtime.Intern(GameMessages::GameCanvasDrawGameOverLabel2)});
	Runtime.SetAt(DrawGameOverRows, 0, DrawGameOverRows2);
	const GameValue DrawGameOverRows3 = Runtime.Array(Kind::ArrayOfObject, 2);
	Runtime.Fill(DrawGameOverRows3,
		0,
		{Runtime.Intern(GameMessages::GameCanvasDrawGameOverLabel3),
			Runtime.Intern(GameMessages::GameCanvasDrawGameOverLabel4)});
	Runtime.SetAt(DrawGameOverRows, 1, DrawGameOverRows3);

	for (GameValue Index = 0; Index < Runtime.Length(DrawGameOverRows); Index = IntMath::Add(Index, 1))
	{
		const GameValue DrawGameOverRowEntry = Runtime.At(Runtime.At(DrawGameOverRows, DialogState), Index);
		const GameValue AdjustedIndex = IntMath::Add(122, IntMath::Multiply(Index, 24));
		GameCanvasLogic::DrawString(Runtime,
			Self,
			DrawGameOverRowEntry,
			LayoutRules::GameCanvasDrawGameOverStringLeft,
			AdjustedIndex,
			17,
			RenderColors::RgbFDFFCA,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
	}

	const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 16);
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
		LayoutRules::GameCanvasDrawGameOverSpritePartsHeight);
	const GameValue ImageRow3 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry3 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 47);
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
		LayoutRules::GameCanvasDrawGameOverSpritePartsHeight);
}

void GameCanvasLogic::DrawOverwritePrompt(Engine& Runtime,
	GameValue Self,
	GameValue ActivePageEntry,
	GameValue SlotIndex,
	GameValue StageData,
	GameValue ImageRows,
	GameValue ModelFrames,
	GameValue ModelFrameGroups)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
	GameSessionLogic::DrawObjectParts(Runtime,
		Session,
		Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 3),
		LayoutRules::GameCanvasDrawOverwritePromptObjectPartsOffsetX,
		LayoutRules::GameCanvasDrawOverwritePromptObjectPartsOffsetY);

	if (Runtime.At(
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesCounters), 73) == 1)
	{
		const GameValue Session2 = Runtime.Field(Self, FieldId::GameCanvasSession);
		GameSessionLogic::DrawObjectParts(Runtime,
			Session2,
			Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 1),
			LayoutRules::GameCanvasDrawOverwritePromptObjectPartsOffsetX,
			LayoutRules::GameCanvasDrawOverwritePromptObjectPartsOffsetY);

		if (Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesCounters), 34) > 0)
		{
			const GameValue ImageRow = Runtime.At(ImageRows, 33);
			const GameValue ShortTables2 = Runtime.At(ModelFrameGroups, 33);
			const GameValue OverwriteLayout = Runtime.Field(Self, FieldId::GameCanvasOverwriteLayout);
			const GameValue ShortTable =
				Runtime.At(ShortTables2, Runtime.At(OverwriteLayout, Runtime.At(Runtime.At(ActivePageEntry, 0), 0)));
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow,
				ShortTable,
				120,
				160,
				Runtime.At(ModelFrames, 33),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawOverwritePromptSpritePartsHeight);
		}
		else
		{
			const GameValue ImageRow = Runtime.At(ImageRows, 33);
			const GameValue ShortTables2 = Runtime.At(ModelFrameGroups, 33);
			const GameValue ConfirmationLayout = Runtime.Field(Self, FieldId::GameCanvasConfirmationLayout);
			const GameValue ShortTable =
				Runtime.At(ShortTables2, Runtime.At(ConfirmationLayout, Runtime.At(Runtime.At(ActivePageEntry, 0), 0)));
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow,
				ShortTable,
				120,
				160,
				Runtime.At(ModelFrames, 33),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawOverwritePromptSpritePartsHeight);
		}

		Runtime.SetClip(
			Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), 0, 0, CanvasSize::Width, CanvasSize::Height);

		if (SlotIndex == 1)
		{
			GameCanvasLogic::FillRectangle(Runtime,
				0,
				LayoutRules::GameCanvasDrawOverwritePromptFillRectangleY,
				LayoutRules::GameCanvasDrawOverwritePromptFillRectangleWidth,
				LayoutRules::GameCanvasDrawOverwritePromptFillRectangleHeight,
				RenderColors::Black);
			GameCanvasLogic::DrawRectangle(Runtime,
				0,
				LayoutRules::GameCanvasDrawOverwritePromptRectangleY,
				LayoutRules::GameCanvasDrawOverwritePromptRectangleWidth,
				LayoutRules::GameCanvasDrawOverwritePromptRectangleHeight,
				RenderColors::RgbFDFFCA);
			const GameValue DrawOverwritePromptRows = Runtime.Array(Kind::ArrayOfObject, 2);
			Runtime.Fill(DrawOverwritePromptRows,
				0,
				{Runtime.Intern(GameMessages::GameCanvasDrawOverwritePromptLabel),
					Runtime.Intern(GameMessages::GameCanvasDrawOverwritePromptLabel2)});

			for (GameValue Index = 0; Index < Runtime.Length(DrawOverwritePromptRows); Index = IntMath::Add(Index, 1))
			{
				const GameValue Row = Runtime.At(DrawOverwritePromptRows, Index);
				const GameValue AdjustedIndex = IntMath::Add(254, IntMath::Multiply(Index, 22));
				GameCanvasLogic::DrawString(Runtime,
					Self,
					Row,
					LayoutRules::GameCanvasDrawOverwritePromptStringLeft,
					AdjustedIndex,
					17,
					RenderColors::RgbFDFFCA,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			}

			const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawOverwritePromptLabel3);
			const GameValue LineHeight =
				IntMath::Subtract(CanvasSize::Height, Runtime.Field(Self, FieldId::GameCanvasLineHeight));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text,
				LayoutRules::GameCanvasDrawOverwritePromptStringLeftStep2,
				LineHeight,
				20,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue Text2 = Runtime.Intern(GameMessages::GameCanvasDrawOverwritePromptLabel4);
			const GameValue CharacterWidth = IntMath::Subtract(
				IntMath::Subtract(CanvasSize::Width, Runtime.Field(Self, FieldId::GameCanvasCharacterWidth)), 5);
			const GameValue LineHeight2 =
				IntMath::Subtract(CanvasSize::Height, Runtime.Field(Self, FieldId::GameCanvasLineHeight));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text2,
				CharacterWidth,
				LineHeight2,
				20,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		}
	}
	else
	{
		const GameValue Session2 = Runtime.Field(Self, FieldId::GameCanvasSession);
		GameSessionLogic::DrawObjectParts(Runtime,
			Session2,
			Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 0),
			LayoutRules::GameCanvasDrawOverwritePromptObjectPartsOffsetX,
			LayoutRules::GameCanvasDrawOverwritePromptObjectPartsOffsetY);
	}

	const GameValue Session3 = Runtime.Field(Self, FieldId::GameCanvasSession);
	GameSessionLogic::DrawObjectParts(Runtime,
		Session3,
		Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 2),
		LayoutRules::GameCanvasDrawOverwritePromptObjectPartsOffsetX,
		LayoutRules::GameCanvasDrawOverwritePromptObjectPartsOffsetY);
}

void GameCanvasLogic::DrawPauseMenu(Engine& Runtime,
	GameValue Self,
	GameValue ImageRows,
	GameValue StageData,
	GameValue PauseChoices,
	GameValue ActivePageEntry,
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
		LayoutRules::GameCanvasDrawPauseMenuSpritePartsHeight);
	const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
	GameSessionLogic::DrawObjectParts(
		Runtime, Session, Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 15), 0, 0);
	const GameValue DrawPauseMenuRows = Runtime.Array(Kind::ArrayOfObject, 7);
	Runtime.Fill(DrawPauseMenuRows,
		0,
		{Runtime.Intern(GameMessages::GameCanvasDrawPauseMenuLabel),
			Runtime.Intern(GameMessages::GameCanvasDrawPauseMenuLabel2),
			Runtime.Intern(GameMessages::GameCanvasDrawPauseMenuLabel3),
			Runtime.Intern(GameMessages::GameCanvasDrawPauseMenuLabel4),
			Runtime.Intern(GameMessages::GameCanvasDrawPauseMenuLabel5),
			Runtime.Intern(GameMessages::GameCanvasDrawPauseMenuLabel6),
			Runtime.Intern(GameMessages::GameCanvasDrawPauseMenuLabel7)});

	const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 21);
	const GameValue MarkerCoordinate =
		IntMath::Subtract(CanvasSize::Height, IntMath::Add(64, IntMath::Multiply(26, Runtime.At(ActivePageEntry, 0))));
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow2,
		ModelFrameGroupsEntry2,
		0,
		MarkerCoordinate,
		Runtime.At(ModelFrames, 27),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameCanvasDrawPauseMenuSpritePartsHeight);

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(PauseChoices); RowIndex = IntMath::Add(RowIndex, 1))
	{
		const GameValue Row = Runtime.At(DrawPauseMenuRows, RowIndex);
		const GameValue AdjustedRowIndex = IntMath::Add(66, IntMath::Multiply(RowIndex, 26));
		const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		GameCanvasLogic::DrawOutlinedText(Runtime,
			Row,
			LayoutRules::GameCanvasDrawPauseMenuOutlinedTextLeft,
			AdjustedRowIndex,
			17,
			Graphics,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0),
			RenderColors::RgbFDFFCA,
			0);
	}

	if (Runtime.At(
			Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesInventory), 0) == 0)
	{
		if (Runtime.At(PauseChoices, Runtime.At(ActivePageEntry, 0)) == 33)
		{
			const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawPauseMenuLabel8);
			const GameValue LineHeight =
				IntMath::Subtract(CanvasSize::Height, Runtime.Field(Self, FieldId::GameCanvasLineHeight));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text,
				LayoutRules::GameCanvasDrawPauseMenuStringLeft,
				LineHeight,
				17,
				RenderColors::White,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		}

		const GameValue Row = Runtime.At(DrawPauseMenuRows, 2);
		const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		GameCanvasLogic::DrawOutlinedText(Runtime,
			Row,
			LayoutRules::GameCanvasDrawPauseMenuOutlinedTextLeft,
			LayoutRules::GameCanvasDrawPauseMenuOutlinedTextTop,
			17,
			Graphics,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0),
			RenderColors::Rgb4F4F3F,
			RenderColors::RgbAFAFAF);
	}

	const GameValue SessionEntry = Runtime.At(
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesRewardRows), 0),
		3);

	if (SessionEntry < Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
												 FieldId::SessionTablesRewardRows),
									  0),
						   2))
	{
		if (Runtime.At(PauseChoices, Runtime.At(ActivePageEntry, 0)) == 31)
		{
			const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawPauseMenuLabel9);
			const GameValue LineHeight =
				IntMath::Subtract(CanvasSize::Height, Runtime.Field(Self, FieldId::GameCanvasLineHeight));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text,
				LayoutRules::GameCanvasDrawPauseMenuStringLeft,
				LineHeight,
				17,
				RenderColors::White,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		}

		const GameValue Row = Runtime.At(DrawPauseMenuRows, 1);
		const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		GameCanvasLogic::DrawOutlinedText(Runtime,
			Row,
			LayoutRules::GameCanvasDrawPauseMenuOutlinedTextLeft,
			LayoutRules::GameCanvasDrawPauseMenuOutlinedTextTopStep2,
			17,
			Graphics,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0),
			RenderColors::Rgb4F4F3F,
			RenderColors::RgbAFAFAF);
	}

	const GameValue ImageRow3 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry3 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 16);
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
		LayoutRules::GameCanvasDrawPauseMenuSpritePartsHeight);
	const GameValue ImageRow4 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry4 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 48);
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
		LayoutRules::GameCanvasDrawPauseMenuSpritePartsHeight);
}

void GameCanvasLogic::DrawScoreDialog(Engine& Runtime,
	GameValue Self,
	GameValue Score,
	GameValue Configuration,
	GameValue Text,
	GameValue Enabled,
	GameValue Font,
	GameValue ImageRows,
	GameValue ModelFrames,
	GameValue ModelFrameGroups)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ImageRow = Runtime.At(ImageRows, 27);
	const GameValue ShortTable = Runtime.At(ModelFrames, 27);

	const GameValue ShortTableEntry = Runtime.At(Runtime.At(ShortTable, 27), 3);
	const GameValue ShortTableEntry2 = Runtime.At(Runtime.At(ShortTable, 27), 4);
	Runtime.SetClip(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
		LayoutRules::GameCanvasDrawScoreDialogSetClipOriginX,
		LayoutRules::GameCanvasDrawScoreDialogSetClipOriginY,
		LayoutRules::GameCanvasDrawScoreDialogSetClipBoxWidth,
		LayoutRules::GameCanvasDrawScoreDialogSetClipBoxHeight);

	for (GameValue Index = 0; Index <= Runtime.Divide(271, ShortTableEntry2); Index = IntMath::Add(Index, 1))
	{
		GameValue Index2 = 0;

		while (Index2 <= Runtime.Divide(214, ShortTableEntry))
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue ImageRowEntry = Runtime.At(ImageRow, Runtime.At(Runtime.At(ShortTable, 27), 0));
			const GameValue AdjustedIndex = IntMath::Add(13, IntMath::Multiply(Index2, ShortTableEntry));
			const GameValue AdjustedIndex2 = IntMath::Add(26, IntMath::Multiply(Index, ShortTableEntry2));
			const GameValue ShortTableEntry3 = Runtime.At(Runtime.At(ShortTable, 27), 1);
			const GameValue ShortTableEntry4 = Runtime.At(Runtime.At(ShortTable, 27), 2);
			const GameValue ShortTableEntry5 = Runtime.At(Runtime.At(ShortTable, 27), 3);
			DrawingContextLogic::Render(Runtime,
				Graphics,
				ImageRowEntry,
				AdjustedIndex,
				AdjustedIndex2,
				20,
				0,
				ShortTableEntry3,
				ShortTableEntry4,
				ShortTableEntry5,
				Runtime.At(Runtime.At(ShortTable, 27), 4));
			Index2 = IntMath::Add(Index2, 1);
		}
	}

	const GameValue ImageRow3 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 0);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow3,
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
		LayoutRules::GameCanvasDrawScoreDialogSpritePartsHeight);
	Runtime.SetClip(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
		0,
		0,
		LayoutRules::GameCanvasDrawScoreDialogSetClipBoxWidthStep2,
		LayoutRules::GameCanvasDrawScoreDialogSetClipBoxHeightStep2);
	Runtime.SetBrushFont(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), Font);
	Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::White);
	const GameValue Bytes = Runtime.LoadTable(GameTables::GameCanvasDrawScoreDialogRow);

	switch (int(Score))
	{
		case 40:
		{
			break;
		}
		case 42:
		{
			break;
		}
		default:
		{
			break;
		}
		case 41:
		{
			const GameValue DrawScoreDialogRows = Runtime.Array(Kind::ArrayOfObject, 4);
			Runtime.Fill(DrawScoreDialogRows,
				0,
				{Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel2),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel3),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel4)});
			const GameValue DrawScoreDialogRows2 = DrawScoreDialogRows;
			Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::White);
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics,
				Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel5),
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorX,
				0,
				17);
			const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel6));
			const GameValue TextBuilder2 = Runtime.AppendNumber(TextBuilder, Runtime.At(Configuration, 1));
			Runtime.DrawTextLine(Graphics2,
				Runtime.FinishText(
					Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel2))),
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorX,
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorY,
				17);
			const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder3 =
				Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel7));
			const GameValue TextBuilder4 = Runtime.AppendNumber(TextBuilder3, Runtime.At(Configuration, 1));
			Runtime.DrawTextLine(Graphics3,
				Runtime.FinishText(
					Runtime.AppendText(TextBuilder4, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel2))),
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorX,
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorYStep2,
				17);
			GameValue Index2 = 0;

			while (Index2 < Runtime.Length(DrawScoreDialogRows2))
			{
				if (Index2 == 0)
				{
					Runtime.SetBrushColor(
						Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::Red);
				}
				else
				{
					Runtime.SetBrushColor(
						Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::White);
				}

				const GameValue Graphics4 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
				const GameValue Row = Runtime.At(DrawScoreDialogRows2, Index2);
				Runtime.DrawTextLine(Graphics4,
					Row,
					LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorXStep2,
					IntMath::Add(80, IntMath::Multiply(Index2, 20)),
					20);
				Index2 = IntMath::Add(Index2, 1);
			}

			const GameValue DrawScoreDialogRows3 = Runtime.Array(Kind::ArrayOfObject, 2);
			Runtime.Fill(DrawScoreDialogRows3,
				0,
				{Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel8),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel9)});
			const GameValue DrawScoreDialogRows32 = DrawScoreDialogRows3;
			Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::White);
			const GameValue Graphics5 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics5,
				Runtime.At(DrawScoreDialogRows32, Runtime.At(Bytes, 0)),
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorXStep3,
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorYStep3,
				36);
			const GameValue Graphics6 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics6,
				Runtime.At(DrawScoreDialogRows32, Runtime.At(Bytes, 1)),
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorXStep4,
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorYStep3,
				40);
			break;
		}
		case 43:
		{
			const GameValue DrawScoreDialogRows = Runtime.Array(Kind::ArrayOfObject, 2);
			Runtime.Fill(DrawScoreDialogRows,
				0,
				{Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel10),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel11)});
			const GameValue DrawScoreDialogRows2 = DrawScoreDialogRows;
			const GameValue DrawScoreDialogRows3 = Runtime.Array(Kind::ArrayOfObject, 2);
			Runtime.Fill(DrawScoreDialogRows3,
				0,
				{Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel12),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel13)});
			const GameValue DrawScoreDialogRows32 = DrawScoreDialogRows3;
			GameValue Index2 = 0;

			while (Index2 < Runtime.Length(DrawScoreDialogRows32))
			{
				const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
				const GameValue Row = Runtime.At(DrawScoreDialogRows32, Index2);
				Runtime.DrawTextLine(Graphics,
					Row,
					LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorXStep5,
					IntMath::Add(40, IntMath::Multiply(Index2, 20)),
					20);
				Index2 = IntMath::Add(Index2, 1);
			}

			Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::White);
			const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics2,
				Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel14),
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorX,
				0,
				17);
			const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics3,
				Runtime.At(DrawScoreDialogRows2, Runtime.At(Bytes, 0)),
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorXStep3,
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorYStep3,
				36);
			const GameValue Graphics4 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics4,
				Runtime.At(DrawScoreDialogRows2, Runtime.At(Bytes, 1)),
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorXStep4,
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorYStep3,
				40);
			break;
		}
		case 44:
		{
			const GameValue DrawScoreDialogRows = Runtime.Array(Kind::ArrayOfObject, 12);
			Runtime.Fill(DrawScoreDialogRows,
				0,
				{Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel15),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel16),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel17),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel18),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel19),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel20),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel21),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel22),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel23),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel24),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel25),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel26)});
			const GameValue DrawScoreDialogRows2 = DrawScoreDialogRows;
			const GameValue DrawScoreDialogRows3 = Runtime.Array(Kind::ArrayOfObject, 2);
			Runtime.Fill(DrawScoreDialogRows3,
				0,
				{Runtime.Intern(GameMessages::SlayerAppInitializeLabel),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel27)});
			const GameValue DrawScoreDialogRows32 = DrawScoreDialogRows3;
			GameValue Index2 = 0;

			while (Index2 < Runtime.Length(DrawScoreDialogRows2))
			{
				const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
				const GameValue Row = Runtime.At(DrawScoreDialogRows2, Index2);
				Runtime.DrawTextLine(Graphics,
					Row,
					LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorXStep6,
					IntMath::Add(IntMath::Add(30, IntMath::Multiply(Index2, 20)), 5),
					20);
				Index2 = IntMath::Add(Index2, 1);
			}

			Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::White);
			const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics2,
				Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel28),
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorX,
				0,
				17);
			const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics3,
				Runtime.At(DrawScoreDialogRows32, Runtime.At(Bytes, 1)),
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorXStep4,
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorYStep3,
				40);
			break;
		}
		case 45:
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics,
				Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel29),
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorX,
				0,
				17);
			const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics2,
				Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel30),
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorXStep2,
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorYStep4,
				20);
			const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics3,
				Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel31),
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorXStep2,
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorYStep5,
				20);
			const GameValue Graphics4 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics4,
				Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel32),
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorXStep2,
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorYStep6,
				20);
			const GameValue Graphics5 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics5,
				Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel33),
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorX,
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorYStep7,
				17);
			const GameValue DrawScoreDialogRows = Runtime.Array(Kind::ArrayOfObject, 2);
			Runtime.Fill(DrawScoreDialogRows,
				0,
				{Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel34),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel11)});
			const GameValue DrawScoreDialogRows2 = DrawScoreDialogRows;
			Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::White);
			const GameValue Graphics6 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics6,
				Runtime.At(DrawScoreDialogRows2, Runtime.At(Bytes, 0)),
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorXStep3,
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorYStep3,
				36);
			const GameValue Graphics7 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics7,
				Runtime.At(DrawScoreDialogRows2, Runtime.At(Bytes, 1)),
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorXStep4,
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorYStep3,
				40);
			Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::White);
			Runtime.FillRectangle(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
				LayoutRules::GameCanvasDrawScoreDialogFillRectangleOriginX,
				LayoutRules::GameCanvasDrawScoreDialogFillRectangleOriginY,
				LayoutRules::GameCanvasDrawScoreDialogFillRectangleBoxWidth,
				LayoutRules::GameCanvasDrawScoreDialogFillRectangleBoxHeight);
			Runtime.SetBrushColor(
				Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::RgbA85B2B);
			Runtime.DrawTextLine(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
				Text,
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorXStep7,
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorYStep8,
				20);
			break;
		}
		case 46:
		{
			const GameValue DrawScoreDialogRows = Runtime.Array(Kind::ArrayOfObject, 2);
			Runtime.Fill(DrawScoreDialogRows,
				0,
				{Runtime.Intern(GameMessages::SlayerAppInitializeLabel),
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel27)});
			const GameValue DrawScoreDialogRows2 = DrawScoreDialogRows;

			if (Enabled != 0)
			{
				const GameValue DrawScoreDialogRows3 = Runtime.Array(Kind::ArrayOfObject, 2);
				Runtime.Fill(DrawScoreDialogRows3,
					0,
					{Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel35),
						Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel36)});
				const GameValue DrawScoreDialogRows32 = DrawScoreDialogRows3;

				for (GameValue Index2 = 0; Index2 < Runtime.Length(DrawScoreDialogRows32);
					Index2 = IntMath::Add(Index2, 1))
				{
					const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
					const GameValue Row = Runtime.At(DrawScoreDialogRows32, Index2);
					Runtime.DrawTextLine(Graphics,
						Row,
						LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorX,
						IntMath::Add(50, IntMath::Multiply(Index2, 25)),
						17);
				}
			}
			else
			{
				const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
				Runtime.DrawTextLine(Graphics,
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel37),
					LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorX,
					LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorYStep9,
					17);
				const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
				Runtime.DrawTextLine(Graphics2,
					Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel38),
					LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorX,
					LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorYStep10,
					17);
			}

			Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::White);
			const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			Runtime.DrawTextLine(Graphics3,
				Runtime.At(DrawScoreDialogRows2, Runtime.At(Bytes, 1)),
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorXStep4,
				LayoutRules::GameCanvasDrawScoreDialogTextLineAnchorYStep3,
				40);
			break;
		}
	}

	if (Score == 46)
	{
		return;
	}

	Runtime.SetField(
		Self, FieldId::GameCanvasScoreCursor, IntMath::Add(Runtime.Field(Self, FieldId::GameCanvasScoreCursor), 1));
	const GameValue ScoreCursor = Runtime.Field(Self, FieldId::GameCanvasScoreCursor) < 8
		? Runtime.Field(Self, FieldId::GameCanvasScoreCursor)
		: 0;
	Runtime.SetField(Self, FieldId::GameCanvasScoreCursor, ScoreCursor);
	const GameValue ScoreCursor2 = Runtime.Field(Self, FieldId::GameCanvasScoreCursor) < 4
		? Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel39)
		: Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel40);
	GameCanvasLogic::DrawOutlinedText(Runtime,
		ScoreCursor2,
		LayoutRules::GameCanvasDrawScoreDialogOutlinedTextLeft,
		LayoutRules::GameCanvasDrawScoreDialogOutlinedTextTop,
		33,
		Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
		Font,
		RenderColors::White,
		0);
}

void GameCanvasLogic::DrawTrainingAreas(Engine& Runtime,
	GameValue Self,
	GameValue StageData,
	GameValue InventoryObject,
	GameValue DrawTrainingAreasCode,
	GameValue DrawTrainingAreasData,
	GameValue Index,
	GameValue MapObjects,
	GameValue MenuText,
	GameValue ImageRows,
	GameValue ModelFrames,
	GameValue ModelFrameGroups)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Index <= 0)
	{
		return;
	}

	const GameValue TrainingText = Runtime.Field(Self, FieldId::GameCanvasTrainingText);
	GameCanvasLogic::DrawString(Runtime,
		Self,
		TrainingText,
		LayoutRules::GameCanvasDrawTrainingAreasStringLeft,
		LayoutRules::GameCanvasDrawTrainingAreasStringTop,
		24,
		RenderColors::Red,
		Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));

	if (Runtime.At(Runtime.At(MapObjects, Index), 1) == 0)
	{
		const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
		const GameValue ItemRowEntry = Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), 5);
		const GameValue WorldX =
			Runtime.Field(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionHero),
				FieldId::StageDataWorldX);
		GameSessionLogic::DrawObjectParts(Runtime,
			Session,
			ItemRowEntry,
			WorldX,
			IntMath::Add(
				Runtime.Field(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionHero),
					FieldId::StageDataWorldY),
				80));
		return;
	}

	if (Runtime.At(Runtime.At(MapObjects, Index), 1) == 8)
	{
		const GameValue MenuTextEntry = Runtime.At(Runtime.At(MenuText, 0), 0);
		const GameValue ElementEntry = Runtime.At(MenuTextEntry, Runtime.At(Runtime.At(MapObjects, Index), 2));
		const GameValue ElementEntry2 = Runtime.At(ElementEntry,
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesCounters), 43));

		if (DrawTrainingAreasCode <= 0)
		{
			return;
		}

		const GameValue ImageRow = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 49);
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
			LayoutRules::GameCanvasDrawTrainingAreasSpritePartsHeight);

		if (DrawTrainingAreasData == 0)
		{
			DrawAdvanceHint(Runtime, Self);
		}

		GameCanvasLogic::ConfigureFont(
			Runtime, RenderColors::RgbFDFFCA, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		GameCanvasLogic::Render(Runtime,
			Graphics,
			ElementEntry2,
			RenderColors::RgbFDFFCA,
			LayoutRules::GameCanvasDrawTrainingAreasTop,
			LayoutRules::GameCanvasDrawTrainingAreasWidth,
			LayoutRules::GameCanvasDrawTrainingAreasHeight,
			225,
			Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0),
			HintLayout::DialogBottom);
		return;
	}

	if (Runtime.At(Runtime.At(MapObjects, Index), 1) != 9)
	{
		if ((Runtime.At(Runtime.At(MapObjects, Index), 1) < 1 || Runtime.At(Runtime.At(MapObjects, Index), 1) > 6) &&
			Runtime.At(Runtime.At(MapObjects, Index), 1) != 16 && Runtime.At(Runtime.At(MapObjects, Index), 1) != 15)
		{
			return;
		}

		GameValue Index2 = 0;

		switch (int(Runtime.At(Runtime.At(MapObjects, Index), 1)))
		{
			case 1:
			{
				Index2 = 2;
				break;
			}
			case 2:
			{
				Index2 = 4;
				break;
			}
			case 3:
			{
				Index2 = 5;
				break;
			}
			case 4:
			{
				Index2 = 6;
				break;
			}
			case 5:
			{
				Index2 = 7;
				break;
			}
			case 6:
			{
				Index2 = 8;
				break;
			}
			case 15:
			{
				Index2 = 3;
				break;
			}
			default:
			{
				break;
			}
		}

		if (DrawTrainingAreasCode == 0)
		{
			const GameValue Session = Runtime.Field(Self, FieldId::GameCanvasSession);
			GameSessionLogic::DrawObjectParts(
				Runtime, Session, Runtime.At(Runtime.Field(InventoryObject, FieldId::StageDataItemRows), 9), 0, 0);
			return;
		}

		const GameValue ImageRow = Runtime.At(ImageRows, 27);
		const GameValue MenuTextEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 49);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow,
			MenuTextEntry,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawTrainingAreasSpritePartsHeight);

		if (DrawTrainingAreasData == 0)
		{
			DrawAdvanceHint(Runtime, Self);
		}

		GameCanvasLogic::ConfigureFont(
			Runtime, RenderColors::RgbFDFFCA, Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));

		if (Runtime.At(Runtime.At(MapObjects, Index), 1) == 16 && Index == 167)
		{
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue Session2 =
				Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionResourcesTrainingText);
			const GameValue SessionEntry =
				Runtime.At(Runtime.At(Session2,
							   Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
											  FieldId::SessionTablesEquipmentValues),
								   10)),
					0);
			GameCanvasLogic::Render(Runtime,
				Graphics,
				SessionEntry,
				RenderColors::RgbFDFFCA,
				LayoutRules::GameCanvasDrawTrainingAreasTop,
				LayoutRules::GameCanvasDrawTrainingAreasWidth,
				LayoutRules::GameCanvasDrawTrainingAreasHeight,
				225,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0),
				HintLayout::DialogBottom);
			return;
		}

		const GameValue StringTables = Runtime.At(MenuText, Index2);
		const GameValue StringTable = Runtime.At(StringTables, Runtime.At(Runtime.At(MapObjects, Index), 2));
		const GameValue ShortParseShort = Runtime.ParseInteger(
			Runtime.At(Runtime.At(StringTable,
						   Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
										  FieldId::SessionTablesCounters),
							   43)),
				0),
			10);

		if (ShortParseShort >= 0)
		{
			const GameValue ImageRow2 = Runtime.At(ImageRows, 31);
			const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 31), ShortParseShort);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow2,
				ModelFrameGroupsEntry,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 31),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawTrainingAreasSpritePartsHeight);
		}

		const GameValue StringTables2 = Runtime.At(MenuText, Index2);
		const GameValue StringTable2 = Runtime.At(StringTables2, Runtime.At(Runtime.At(MapObjects, Index), 2));
		const GameValue Font = Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0);
		const GameValue StageData3 = RenderColors::RgbFDFFCA;
		const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		GameCanvasLogic::Render(Runtime,
			Graphics2,
			Runtime.At(Runtime.At(StringTable2,
						   Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
										  FieldId::SessionTablesCounters),
							   43)),
				1),
			StageData3,
			LayoutRules::GameCanvasDrawTrainingAreasTop,
			LayoutRules::GameCanvasDrawTrainingAreasWidth,
			LayoutRules::GameCanvasDrawTrainingAreasHeight,
			225,
			Font,
			HintLayout::DialogBottom);
		return;
	}

	if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionMode), 0) != 7)
	{
		return;
	}

	const GameValue ImageRow3 = Runtime.At(ImageRows, 27);
	const GameValue ModelFrameGroupsEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Self,
		ImageRow3,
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
		LayoutRules::GameCanvasDrawTrainingAreasSpritePartsHeight);

	if (Index != 128 && Index != 129)
	{
		if (Index == 160)
		{
			const GameValue ImageRow = Runtime.At(ImageRows, 27);
			const GameValue MenuTextEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow,
				MenuTextEntry,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameCanvasDrawTrainingAreasSpritePartsHeight);
			const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
			const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 12);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Self,
				ImageRow2,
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
				LayoutRules::GameCanvasDrawTrainingAreasSpritePartsHeight);
			const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawTrainingAreasLabel);
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text,
				LayoutRules::GameCanvasDrawTrainingAreasStringLeftStep2,
				LayoutRules::GameCanvasDrawTrainingAreasStringTopStep2,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));

			if (Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::ProgressDataStageSelection),
					0) == 6)
			{
				const GameValue Text2 = Runtime.Intern(GameMessages::GameCanvasDrawTrainingAreasLabel2);
				GameCanvasLogic::DrawString(Runtime,
					Self,
					Text2,
					LayoutRules::GameCanvasDrawTrainingAreasStringLeftStep2,
					LayoutRules::GameCanvasDrawTrainingAreasStringTopStep3,
					17,
					RenderColors::RgbFDFFCA,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			}
			else
			{
				if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
								   FieldId::ProgressDataStageSelection),
						0) == 14)
				{
					const GameValue Text2 = Runtime.Intern(GameMessages::GameCanvasDrawTrainingAreasLabel3);
					GameCanvasLogic::DrawString(Runtime,
						Self,
						Text2,
						LayoutRules::GameCanvasDrawTrainingAreasStringLeftStep2,
						LayoutRules::GameCanvasDrawTrainingAreasStringTopStep3,
						17,
						RenderColors::RgbFDFFCA,
						Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
				}
				else
				{
					if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
									   FieldId::ProgressDataStageSelection),
							0) == 19)
					{
						const GameValue Text2 = Runtime.Intern(GameMessages::GameCanvasDrawTrainingAreasLabel4);
						GameCanvasLogic::DrawString(Runtime,
							Self,
							Text2,
							LayoutRules::GameCanvasDrawTrainingAreasStringLeftStep2,
							LayoutRules::GameCanvasDrawTrainingAreasStringTopStep3,
							17,
							RenderColors::RgbFDFFCA,
							Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
					}
				}
			}

			const GameValue Text3 = Runtime.Intern(GameMessages::GameCanvasDrawTrainingAreasLabel5);
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text3,
				LayoutRules::GameCanvasDrawTrainingAreasStringLeftStep2,
				LayoutRules::GameCanvasDrawTrainingAreasStringTopStep4,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue Text4 = Runtime.Intern(GameMessages::GameCanvasDrawTrainingAreasLabel6);
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text4,
				LayoutRules::GameCanvasDrawTrainingAreasStringLeftStep2,
				LayoutRules::GameCanvasDrawTrainingAreasStringTopStep5,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawTrainingAreasLabel7));
			const GameValue Text5 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder,
				Runtime.At(Runtime.Field(
							   Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::GameSessionHero),
							   FieldId::HeroStatsWallet),
					1)));
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text5,
				LayoutRules::GameCanvasDrawTrainingAreasStringLeftStep2,
				LayoutRules::GameCanvasDrawTrainingAreasStringTopStep6,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			const GameValue Text6 = Runtime.Intern(GameMessages::GameCanvasDrawTrainingAreasLabel8);
			GameCanvasLogic::DrawString(Runtime,
				Self,
				Text6,
				LayoutRules::GameCanvasDrawTrainingAreasStringLeftStep2,
				LayoutRules::GameCanvasDrawTrainingAreasStringTopStep7,
				17,
				RenderColors::RgbFDFFCA,
				Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
		}
		else
		{
			if (Index >= 116 && Index <= 125)
			{
				const GameValue ImageRow = Runtime.At(ImageRows, 27);
				const GameValue MenuTextEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 12);
				GameCanvasLogic::DrawSpriteParts(Runtime,
					Self,
					ImageRow,
					MenuTextEntry,
					0,
					CanvasSize::Height,
					Runtime.At(ModelFrames, 27),
					1,
					0,
					0,
					0,
					0,
					CanvasSize::Width,
					LayoutRules::GameCanvasDrawTrainingAreasSpritePartsHeight);
				const GameValue AdjustedIndex = IntMath::Subtract(Index, 116);
				const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawTrainingAreasLabel9);
				GameCanvasLogic::DrawString(Runtime,
					Self,
					Text,
					LayoutRules::GameCanvasDrawTrainingAreasStringLeftStep3,
					LayoutRules::GameCanvasDrawTrainingAreasStringTopStep2,
					20,
					RenderColors::RgbFDFFCA,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
				const GameValue ModelFrameGroupsEntry =
					Runtime.At(Runtime.At(Runtime.At(Runtime.At(MenuText, 1), 0), 1), AdjustedIndex);
				const GameValue LookupColor = GameCanvasLogic::LookupColor(Runtime, AdjustedIndex);
				GameCanvasLogic::DrawString(Runtime,
					Self,
					ModelFrameGroupsEntry,
					LayoutRules::GameCanvasDrawTrainingAreasStringLeftStep2,
					LayoutRules::GameCanvasDrawTrainingAreasStringTopStep3,
					17,
					LookupColor,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
				const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder =
					Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawItemPanelLabel7));
				const GameValue Session3 = Runtime.Field(
					Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesEnchantmentValues);
				const GameValue TextBuilder2 = Runtime.AppendNumber(TextBuilder,
					Runtime.At(Session3,
						Runtime.At(Runtime.Field(
									   Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesCounters),
							12)));
				const GameValue TextBuilder3 =
					Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::GameCanvasDrawTrainingAreasLabel10));
				const GameValue Text2 = Runtime.FinishText(Runtime.AppendText(
					TextBuilder3, Runtime.At(Runtime.At(Runtime.At(Runtime.At(MenuText, 1), 0), 3), AdjustedIndex)));
				GameCanvasLogic::Render(Runtime,
					Graphics,
					Text2,
					RenderColors::RgbFDFFCA,
					LayoutRules::GameCanvasDrawTrainingAreasTopStep2,
					LayoutRules::GameCanvasDrawTrainingAreasWidthStep2,
					LayoutRules::GameCanvasDrawTrainingAreasHeightStep2,
					160,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
				const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder4 =
					Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::GameCanvasDrawTrainingAreasLabel11));
				const GameValue Session4 = Runtime.Field(
					Runtime.Field(Self, FieldId::GameCanvasSession), FieldId::SessionTablesEnchantmentValues);
				const GameValue Text3 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder4,
					IntMath::Multiply(Runtime.At(Session4,
										  Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameCanvasSession),
														 FieldId::SessionTablesCounters),
											  12)),
						3)));
				GameCanvasLogic::DrawString(Runtime,
					Self,
					Text3,
					LayoutRules::GameCanvasDrawTrainingAreasStringLeftStep3,
					LayoutRules::GameCanvasDrawTrainingAreasStringTopStep6,
					20,
					RenderColors::RgbFDFFCA,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
				const GameValue Text4 = Runtime.Intern(GameMessages::GameCanvasDrawTrainingAreasLabel12);
				GameCanvasLogic::DrawString(Runtime,
					Self,
					Text4,
					LayoutRules::GameCanvasDrawTrainingAreasStringLeftStep2,
					LayoutRules::GameCanvasDrawTrainingAreasStringTopStep7,
					17,
					RenderColors::RgbFDFFCA,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
			}
		}
	}
	else
	{
		const GameValue ImageRow = Runtime.At(ImageRows, 27);
		const GameValue MenuTextEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow,
			MenuTextEntry,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameCanvasDrawTrainingAreasSpritePartsHeight);
		const GameValue ImageRow2 = Runtime.At(ImageRows, 27);
		const GameValue ModelFrameGroupsEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 10);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Self,
			ImageRow2,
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
			LayoutRules::GameCanvasDrawTrainingAreasSpritePartsHeight);
		GameValue Index2 = 0;

		while (true)
		{
			const GameValue MenuTextEntry2 = Runtime.At(Runtime.At(MenuText, 0), 1);

			if (Index2 < Runtime.Length(Runtime.At(MenuTextEntry2, Runtime.At(Runtime.At(MapObjects, Index), 2))))
			{
				const GameValue MenuTextEntry3 = Runtime.At(Runtime.At(MenuText, 0), 1);
				const GameValue MenuTextEntry3Entry =
					Runtime.At(Runtime.At(MenuTextEntry3, Runtime.At(Runtime.At(MapObjects, Index), 2)), Index2);
				const GameValue AdjustedIndex = IntMath::Add(126, IntMath::Multiply(Index2, 26));
				GameCanvasLogic::DrawString(Runtime,
					Self,
					MenuTextEntry3Entry,
					LayoutRules::GameCanvasDrawTrainingAreasStringLeftStep2,
					AdjustedIndex,
					17,
					RenderColors::RgbFDFFCA,
					Runtime.At(Runtime.Field(Self, FieldId::GameCanvasFonts), 0));
				Index2 = IntMath::Add(Index2, 1);
			}
			else
			{
				break;
			}
		}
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
		LayoutRules::GameCanvasDrawTrainingAreasSpritePartsHeight);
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
		LayoutRules::GameCanvasDrawTrainingAreasSpritePartsHeight);
}
