#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

// Preserve the reveal clip and the two original random samples. Move only the shadow
// so that the glyphs stay readable over bright parts of the background.
static void DrawChapterTitle(
	Engine& Runtime, GameValue Session, GameValue Graphics, GameValue Title, GameValue X, GameValue Y, bool Revealing)
{
	const GameValue Random = Runtime.Field(Session, FieldId::GameSessionRandom);
	const GameValue Range = Revealing ? 3 : 2;
	const GameValue DX = Runtime.Remainder(IntMath::And(Runtime.NextRandomInt(Random), 2147483647), Range);
	const GameValue DY = Runtime.Remainder(IntMath::And(Runtime.NextRandomInt(Random), 2147483647), Range);
	const GameValue TextColor = Runtime.BrushColor(Graphics);
	Runtime.SetBrushColor(Graphics, RenderColors::Black);
	Runtime.DrawTextLine(Graphics, Title, X + DX, Y + DY, 20);
	Runtime.DrawTextLine(Graphics, Title, X - 1, Y, 20);
	Runtime.DrawTextLine(Graphics, Title, X + 1, Y, 20);
	Runtime.DrawTextLine(Graphics, Title, X, Y - 1, 20);
	Runtime.DrawTextLine(Graphics, Title, X, Y + 1, 20);
	Runtime.SetBrushColor(Graphics, TextColor);
	Runtime.DrawTextLine(Graphics, Title, X, Y, 20);
}

void GameSessionLogic::DrawBattleActor(Engine& Runtime, GameValue Self, GameValue BattleActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(BattleActor, FieldId::BattleActorActionValues) == 0)
	{
		return;
	}

	if (Runtime.Length(Runtime.Field(BattleActor, FieldId::BattleActorActionValues)) <= 0)
	{
		return;
	}

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(BattleActor, FieldId::BattleActorActionValues));
		Index = IntMath::Add(Index, 1))
	{
		for (GameValue Index2 = 0;
			Index2 < Runtime.Length(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorActionValues), Index));
			Index2 = IntMath::Add(Index2, 1))
		{
			const GameValue ActionValueEntry =
				Runtime.At(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorActionValues), Index), Index2);

			if ((Runtime.At(ActionValueEntry, 0) == 1) && (Runtime.At(ActionValueEntry, 0) == 1))
			{
				const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
				const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
				const GameValue EquipmentImageEntry = Runtime.At(EquipmentImages, Runtime.At(ActionValueEntry, 11));
				const GameValue ModelFrameGroups = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
				const GameValue ModelFrameGroupEntry = Runtime.At(ModelFrameGroups, Runtime.At(ActionValueEntry, 11));
				const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
				const GameValue AnimationTables = Runtime.At(AnimationGroups, Runtime.At(ActionValueEntry, 11));
				const GameValue AnimationTable = Runtime.At(AnimationTables, Runtime.At(ActionValueEntry, 7));
				const GameValue AnimationTableEntry = Runtime.At(
					ModelFrameGroupEntry, Runtime.At(Runtime.At(AnimationTable, Runtime.At(ActionValueEntry, 6)), 1));
				const GameValue ActionValueEntry2Entry = Runtime.At(ActionValueEntry, 3);
				const GameValue DrawBattleActorPart = IntMath::Subtract(Runtime.At(ActionValueEntry, 4), 30);
				const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
				const GameValue ModelFrameEntry = Runtime.At(ModelFrames, Runtime.At(ActionValueEntry, 11));
				const GameValue ActionValueEntry2Entry2 = int8_t(Runtime.At(ActionValueEntry, 5));
				const GameValue PlayerPositionEntry =
					Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
				const GameValue CounterEntry = IntMath::Add(
					PlayerPositionEntry, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
				const GameValue PlayerPositionEntry2 =
					Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
				GameCanvasLogic::DrawSpriteParts(Runtime,
					Canvas,
					EquipmentImageEntry,
					AnimationTableEntry,
					ActionValueEntry2Entry,
					DrawBattleActorPart,
					ModelFrameEntry,
					ActionValueEntry2Entry2,
					CounterEntry,
					IntMath::Subtract(IntMath::Add(PlayerPositionEntry2,
										  Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20)),
						30),
					0,
					LayoutRules::GameSessionDrawBattleActorSpritePartsTop,
					CanvasSize::Width,
					LayoutRules::GameSessionDrawBattleActorSpritePartsHeight);
			}
		}
	}
}

void GameSessionLogic::DrawStage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Images = Runtime.Field(Self, FieldId::GameSessionStageImages);

	if (!Runtime.At(Images, 0))
	{
		Runtime.SetAt(
			Images, 0, DrawingContextLogic::LoadImageResource(Runtime, Runtime.Intern(ResourceNames::StudioLogo)));
	}

	const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
	Runtime.SetClip(Graphics, 0, 0, CanvasSize::Width, CanvasSize::Height);
	Runtime.SetBrushColor(Graphics, RenderColors::Black);
	Runtime.FillRectangle(Graphics, 0, 0, CanvasSize::Width, CanvasSize::Height);
	Runtime.DrawImage(Graphics,
		Runtime.At(Images, 0),
		LayoutRules::GameSessionDrawStageImageAnchorX,
		LayoutRules::GameSessionDrawStageImageAnchorY,
		3);
}

void GameSessionLogic::DrawStageLayers(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 1) == 1)
	{
		GameCanvasLogic::FillRectangle(Runtime,
			0,
			LayoutRules::GameSessionDrawStageLayersFillRectangleY,
			LayoutRules::GameSessionDrawStageLayersFillRectangleWidth,
			LayoutRules::GameSessionDrawStageLayersFillRectangleHeight,
			RenderColors::White);
	}
	else
	{
		const GameValue LayerOffsets = Runtime.Field(Self, FieldId::ProgressDataLayerOffsets);
		GameCanvasLogic::FillRectangle(Runtime,
			0,
			0,
			LayoutRules::GameSessionDrawStageLayersFillRectangleWidth,
			LayoutRules::GameSessionDrawStageLayersFillRectangleHeightStep2,
			Runtime.At(LayerOffsets, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup)));
		GameValue Index = 0;

		for (GameValue Index2 = 0; Index2 < 2; Index2 = IntMath::Add(Index2, 1))
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerRows), Index2) != 0)
			{
				const int StageVariant = int(Runtime.Field(Self, FieldId::AnimationLibraryStageVariant));

				if (StageVariant == 0)
				{
					if (Index2 == 0 || Index2 == 1)
					{
						const GameValue Index3 = Runtime.Divide(
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), Index2), 0),
							CanvasSize::Width);
						Index = Runtime.Divide(
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), Index2), 1),
							260);
						const GameValue LayerRowEntry =
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerRows), Index2);
						const GameValue RoleImages = Runtime.Field(Self, FieldId::GameSessionRoleImages);
						const GameValue RoleImage =
							Runtime.At(RoleImages, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup));
						const GameValue LayerIndiceEntry =
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), Index2), 0);
						const GameValue DrawStageLayersPart =
							IntMath::Subtract(LayerIndiceEntry, IntMath::Multiply(Index3, CanvasSize::Width));
						const GameValue CounterEntry = IntMath::Add(
							DrawStageLayersPart, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
						const GameValue LayerIndiceEntry2 =
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), Index2), 1);
						const GameValue DrawStageLayersPart2 =
							IntMath::Subtract(LayerIndiceEntry2, IntMath::Multiply(Index, 260));
						const GameValue CounterEntry2 = IntMath::Add(
							DrawStageLayersPart2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20));
						const GameValue StageFrames3 = Runtime.Field(Self, FieldId::AnimationLibraryStageFrames);
						GameCanvasLogic::DrawTileLayer(Runtime,
							LayerRowEntry,
							RoleImage,
							CounterEntry,
							CounterEntry2,
							Runtime.At(StageFrames3, Runtime.Field(Self, FieldId::AnimationLibraryStageVariant)),
							0,
							0,
							30,
							CanvasSize::Width,
							260);
						const GameValue LayerRowEntry2 =
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerRows), Index2);
						const GameValue RoleImages2 = Runtime.Field(Self, FieldId::GameSessionRoleImages);
						const GameValue RoleImage2 =
							Runtime.At(RoleImages2, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup));
						const GameValue LayerIndiceEntry3 =
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), Index2), 0);
						const GameValue DrawStageLayersPart3 = IntMath::Subtract(
							LayerIndiceEntry3, IntMath::Multiply(IntMath::Add(Index3, 1), CanvasSize::Width));
						const GameValue CounterEntry3 = IntMath::Add(
							DrawStageLayersPart3, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
						const GameValue LayerIndiceEntry4 =
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), Index2), 1);
						const GameValue DrawStageLayersPart4 =
							IntMath::Subtract(LayerIndiceEntry4, IntMath::Multiply(Index, 260));
						const GameValue CounterEntry4 = IntMath::Add(
							DrawStageLayersPart4, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20));
						const GameValue StageFrames4 = Runtime.Field(Self, FieldId::AnimationLibraryStageFrames);
						GameCanvasLogic::DrawTileLayer(Runtime,
							LayerRowEntry2,
							RoleImage2,
							CounterEntry3,
							CounterEntry4,
							Runtime.At(StageFrames4, Runtime.Field(Self, FieldId::AnimationLibraryStageVariant)),
							0,
							0,
							30,
							CanvasSize::Width,
							260);
						const GameValue LayerRowEntry3 =
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerRows), Index2);
						const GameValue RoleImages3 = Runtime.Field(Self, FieldId::GameSessionRoleImages);
						const GameValue RoleImage3 =
							Runtime.At(RoleImages3, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup));
						const GameValue LayerIndiceEntry5 =
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), Index2), 0);
						const GameValue DrawStageLayersPart5 =
							IntMath::Subtract(LayerIndiceEntry5, IntMath::Multiply(Index3, CanvasSize::Width));
						const GameValue CounterEntry5 = IntMath::Add(
							DrawStageLayersPart5, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
						const GameValue LayerIndiceEntry6 =
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), Index2), 1);
						const GameValue DrawStageLayersPart6 =
							IntMath::Subtract(LayerIndiceEntry6, IntMath::Multiply(IntMath::Add(Index, 1), 260));
						const GameValue CounterEntry6 = IntMath::Add(
							DrawStageLayersPart6, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20));
						const GameValue StageFrames = Runtime.Field(Self, FieldId::AnimationLibraryStageFrames);
						GameCanvasLogic::DrawTileLayer(Runtime,
							LayerRowEntry3,
							RoleImage3,
							CounterEntry5,
							CounterEntry6,
							Runtime.At(StageFrames, Runtime.Field(Self, FieldId::AnimationLibraryStageVariant)),
							0,
							0,
							30,
							CanvasSize::Width,
							260);
						const GameValue LayerRowEntry4 =
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerRows), Index2);
						const GameValue RoleImages4 = Runtime.Field(Self, FieldId::GameSessionRoleImages);
						const GameValue RoleImage4 =
							Runtime.At(RoleImages4, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup));
						const GameValue LayerIndiceEntry7 =
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), Index2), 0);
						const GameValue DrawStageLayersPart7 = IntMath::Subtract(
							LayerIndiceEntry7, IntMath::Multiply(IntMath::Add(Index3, 1), CanvasSize::Width));
						const GameValue CounterEntry7 = IntMath::Add(
							DrawStageLayersPart7, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
						const GameValue LayerIndiceEntry8 =
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), Index2), 1);
						const GameValue DrawStageLayersPart8 =
							IntMath::Subtract(LayerIndiceEntry8, IntMath::Multiply(IntMath::Add(Index, 1), 260));
						const GameValue CounterEntry8 = IntMath::Add(
							DrawStageLayersPart8, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20));
						const GameValue StageFrames2 = Runtime.Field(Self, FieldId::AnimationLibraryStageFrames);
						GameCanvasLogic::DrawTileLayer(Runtime,
							LayerRowEntry4,
							RoleImage4,
							CounterEntry7,
							CounterEntry8,
							Runtime.At(StageFrames2, Runtime.Field(Self, FieldId::AnimationLibraryStageVariant)),
							0,
							0,
							30,
							CanvasSize::Width,
							260);
					}
				}
				else if (StageVariant == 1 || StageVariant == 2 || StageVariant == 3 || StageVariant == 4 ||
					StageVariant == 5)
				{
					if (Index2 == 0 || Index2 == 1)
					{
						const GameValue Index3 = Runtime.Divide(
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), Index2), 0),
							CanvasSize::Width);
						const GameValue LayerRowEntry =
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerRows), Index2);
						const GameValue RoleImages = Runtime.Field(Self, FieldId::GameSessionRoleImages);
						const GameValue RoleImage =
							Runtime.At(RoleImages, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup));
						const GameValue LayerIndiceEntry =
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), Index2), 0);
						const GameValue DrawStageLayersPart =
							IntMath::Subtract(LayerIndiceEntry, IntMath::Multiply(Index3, CanvasSize::Width));
						const GameValue CounterEntry = IntMath::Add(
							DrawStageLayersPart, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
						const GameValue LayerIndiceEntry2 =
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), Index2), 1);
						const GameValue DrawStageLayersPart2 =
							IntMath::Subtract(LayerIndiceEntry2, IntMath::Multiply(Index, 260));
						const GameValue CounterEntry2 = IntMath::Add(
							DrawStageLayersPart2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20));
						const GameValue StageFrames3 = Runtime.Field(Self, FieldId::AnimationLibraryStageFrames);
						GameCanvasLogic::DrawTileLayer(Runtime,
							LayerRowEntry,
							RoleImage,
							CounterEntry,
							CounterEntry2,
							Runtime.At(StageFrames3, Runtime.Field(Self, FieldId::AnimationLibraryStageVariant)),
							0,
							0,
							30,
							CanvasSize::Width,
							260);
						const GameValue LayerRowEntry2 =
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerRows), Index2);
						const GameValue RoleImages2 = Runtime.Field(Self, FieldId::GameSessionRoleImages);
						const GameValue RoleImage2 =
							Runtime.At(RoleImages2, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup));
						const GameValue LayerIndiceEntry3 =
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), Index2), 0);
						const GameValue DrawStageLayersPart3 = IntMath::Subtract(
							LayerIndiceEntry3, IntMath::Multiply(IntMath::Add(Index3, 1), CanvasSize::Width));
						const GameValue CounterEntry3 = IntMath::Add(
							DrawStageLayersPart3, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
						const GameValue LayerIndiceEntry4 =
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), Index2), 1);
						const GameValue DrawStageLayersPart4 =
							IntMath::Subtract(LayerIndiceEntry4, IntMath::Multiply(Index, 260));
						const GameValue CounterEntry4 = IntMath::Add(
							DrawStageLayersPart4, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20));
						const GameValue StageFrames4 = Runtime.Field(Self, FieldId::AnimationLibraryStageFrames);
						GameCanvasLogic::DrawTileLayer(Runtime,
							LayerRowEntry2,
							RoleImage2,
							CounterEntry3,
							CounterEntry4,
							Runtime.At(StageFrames4, Runtime.Field(Self, FieldId::AnimationLibraryStageVariant)),
							0,
							0,
							30,
							CanvasSize::Width,
							260);
					}
				}
			}
		}

		for (GameValue Index4 = 0; Index4 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionTileRows));
			Index4 = IntMath::Add(Index4, 1))
		{
			const GameValue TileRowEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionTileRows), Index4);
			const GameValue RoleImages = Runtime.Field(Self, FieldId::GameSessionRoleImages);
			const GameValue RoleImage =
				Runtime.At(RoleImages, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup));
			const GameValue PlayerPositionEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
			const GameValue CounterEntry9 =
				IntMath::Add(PlayerPositionEntry, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
			const GameValue PlayerPositionEntry2 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
			const GameValue CounterEntry10 =
				IntMath::Add(PlayerPositionEntry2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20));
			const GameValue StageFrames3 = Runtime.Field(Self, FieldId::AnimationLibraryStageFrames);
			GameCanvasLogic::DrawTileLayer(Runtime,
				TileRowEntry,
				RoleImage,
				CounterEntry9,
				CounterEntry10,
				Runtime.At(StageFrames3, Runtime.Field(Self, FieldId::AnimationLibraryStageVariant)),
				0,
				0,
				30,
				CanvasSize::Width,
				260);
		}

		if (Runtime.Field(Self, FieldId::GameSessionArrowModel) != 0)
		{
			GameValue Index3 = 0;

			while (Index3 < 5)
			{
				if (Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionArrowModel),
											  FieldId::StageDataItemRows),
								   Index3),
						11) == 0)
				{
					GameSessionLogic::DrawObjectParts(Runtime,
						Self,
						Runtime.At(Runtime.Field(
									   Runtime.Field(Self, FieldId::GameSessionArrowModel), FieldId::StageDataItemRows),
							Index3),
						0,
						0);
				}

				Index3 = IntMath::Add(Index3, 1);
			}
		}

		if (Runtime.Field(Self, FieldId::GameSessionEnemies) != 0)
		{
			GameValue EnemieIndex = 0;

			while (EnemieIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionEnemies)))
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex) != 0 &&
					Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
						FieldId::BattleActorLayerFlag) != 0 &&
					Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
						FieldId::StageDataModelIndex) >= 1 &&
					Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
						FieldId::StageDataModelIndex) <= 11)
				{
					if (Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
							FieldId::BattleActorPoseVisible) != 0)
					{
						const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
						const GameValue Enemie =
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex);
						const GameValue EquipmentImages2 = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
						const GameValue ModelFrames3 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
						const GameValue ModelFrameGroups2 =
							Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
						const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
						const GameValue PlayerPositionEntry =
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
						const GameValue CounterEntry9 = IntMath::Add(
							PlayerPositionEntry, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
						const GameValue PlayerPositionEntry2 =
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
						GameCanvasLogic::DrawActorPose(Runtime,
							Canvas,
							Enemie,
							EquipmentImages2,
							ModelFrames3,
							ModelFrameGroups2,
							AnimationGroups,
							CounterEntry9,
							IntMath::Add(PlayerPositionEntry2,
								Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20)));
					}

					GameSessionLogic::DrawBattleActor(
						Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex));

					if (Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
							FieldId::BattleActorBattleActors) != 0)
					{
						GameValue DrawStageLayersPart9 = 0;

						while (DrawStageLayersPart9 <
							Runtime.Length(
								Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
									FieldId::BattleActorBattleActors)))
						{
							if (Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies),
															 EnemieIndex),
											   FieldId::BattleActorBattleActors),
									DrawStageLayersPart9) != 0)
							{
								GameValue DrawStageLayersPart10 = 0;

								while (DrawStageLayersPart10 <
									Runtime.Length(Runtime.At(
										Runtime.Field(
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
											FieldId::BattleActorBattleActors),
										DrawStageLayersPart9)))
								{
									if (Runtime.At(Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self,
																						   FieldId::GameSessionEnemies),
																				EnemieIndex),
																  FieldId::BattleActorBattleActors),
													   DrawStageLayersPart9),
											DrawStageLayersPart10) != 0)
									{
										const GameValue Enemie = Runtime.At(
											Runtime.Field(
												Runtime.At(Runtime.At(Runtime.Field(
																		  Runtime.At(Runtime.Field(Self,
																						 FieldId::GameSessionEnemies),
																			  EnemieIndex),
																		  FieldId::BattleActorBattleActors),
															   DrawStageLayersPart9),
													DrawStageLayersPart10),
												FieldId::StageDataItemRows),
											0);
										const GameValue WorldX = Runtime.Field(
											Runtime.At(
												Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self,
																						FieldId::GameSessionEnemies),
																			 EnemieIndex),
															   FieldId::BattleActorBattleActors),
													DrawStageLayersPart9),
												DrawStageLayersPart10),
											FieldId::StageDataWorldX);
										GameSessionLogic::DrawObjectParts(Runtime,
											Self,
											Enemie,
											WorldX,
											Runtime.Field(
												Runtime.At(Runtime.At(Runtime.Field(
																		  Runtime.At(Runtime.Field(Self,
																						 FieldId::GameSessionEnemies),
																			  EnemieIndex),
																		  FieldId::BattleActorBattleActors),
															   DrawStageLayersPart9),
													DrawStageLayersPart10),
												FieldId::StageDataWorldY));
										const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
										const GameValue Enemie2 = Runtime.At(
											Runtime.At(Runtime.Field(
														   Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies),
															   EnemieIndex),
														   FieldId::BattleActorBattleActors),
												DrawStageLayersPart9),
											DrawStageLayersPart10);
										const GameValue EquipmentImages2 =
											Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
										const GameValue ModelFrames3 =
											Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
										const GameValue ModelFrameGroups2 =
											Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
										const GameValue AnimationGroups =
											Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
										const GameValue PlayerPositionEntry =
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
										const GameValue CounterEntry9 = IntMath::Add(PlayerPositionEntry,
											Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
										const GameValue PlayerPositionEntry2 =
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
										GameCanvasLogic::DrawActorPose(Runtime,
											Canvas,
											Enemie2,
											EquipmentImages2,
											ModelFrames3,
											ModelFrameGroups2,
											AnimationGroups,
											CounterEntry9,
											IntMath::Add(PlayerPositionEntry2,
												Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20)));
									}

									DrawStageLayersPart10 = IntMath::Add(DrawStageLayersPart10, 1);
								}
							}

							DrawStageLayersPart9 = IntMath::Add(DrawStageLayersPart9, 1);
						}
					}
				}

				EnemieIndex = IntMath::Add(EnemieIndex, 1);
			}
		}

		if (Runtime.Field(Self, FieldId::GameSessionMapActors) != 0)
		{
			for (GameValue DrawStageLayersPart11 = 0;
				DrawStageLayersPart11 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionMapActors));
				DrawStageLayersPart11 = IntMath::Add(DrawStageLayersPart11, 1))
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapActors), DrawStageLayersPart11) != 0)
				{
					const GameValue MapActorEntry = Runtime.At(
						Runtime.Field(
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapActors), DrawStageLayersPart11),
							FieldId::StageDataItemRows),
						0);
					const GameValue WorldX = Runtime.Field(
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapActors), DrawStageLayersPart11),
						FieldId::StageDataWorldX);
					GameSessionLogic::DrawObjectParts(Runtime,
						Self,
						MapActorEntry,
						WorldX,
						Runtime.Field(
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapActors), DrawStageLayersPart11),
							FieldId::StageDataWorldY));
					const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
					const GameValue MapActorEntry2 =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapActors), DrawStageLayersPart11);
					const GameValue EquipmentImages2 = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
					const GameValue ModelFrames3 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
					const GameValue ModelFrameGroups2 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
					const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
					const GameValue PlayerPositionEntry =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
					const GameValue CounterEntry9 = IntMath::Add(
						PlayerPositionEntry, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
					const GameValue PlayerPositionEntry2 =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
					GameCanvasLogic::DrawActorPose(Runtime,
						Canvas,
						MapActorEntry2,
						EquipmentImages2,
						ModelFrames3,
						ModelFrameGroups2,
						AnimationGroups,
						CounterEntry9,
						IntMath::Add(
							PlayerPositionEntry2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20)));
				}
			}
		}

		if (Runtime.Field(Self, FieldId::GameSessionStageActors) != 0)
		{
			for (GameValue DrawStageLayersPart12 = 0;
				DrawStageLayersPart12 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionStageActors));
				DrawStageLayersPart12 = IntMath::Add(DrawStageLayersPart12, 1))
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionStageActors), DrawStageLayersPart12) != 0)
				{
					const GameValue StageActorEntry = Runtime.At(
						Runtime.Field(
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionStageActors), DrawStageLayersPart12),
							FieldId::StageDataItemRows),
						0);
					const GameValue WorldX = Runtime.Field(
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionStageActors), DrawStageLayersPart12),
						FieldId::StageDataWorldX);
					GameSessionLogic::DrawObjectParts(Runtime,
						Self,
						StageActorEntry,
						WorldX,
						Runtime.Field(
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionStageActors), DrawStageLayersPart12),
							FieldId::StageDataWorldY));
					const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
					const GameValue StageActorEntry2 =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionStageActors), DrawStageLayersPart12);
					const GameValue EquipmentImages2 = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
					const GameValue ModelFrames3 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
					const GameValue ModelFrameGroups2 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
					const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
					const GameValue PlayerPositionEntry =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
					const GameValue CounterEntry9 = IntMath::Add(
						PlayerPositionEntry, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
					const GameValue PlayerPositionEntry2 =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
					GameCanvasLogic::DrawActorPose(Runtime,
						Canvas,
						StageActorEntry2,
						EquipmentImages2,
						ModelFrames3,
						ModelFrameGroups2,
						AnimationGroups,
						CounterEntry9,
						IntMath::Add(
							PlayerPositionEntry2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20)));
				}
			}
		}

		if (Runtime.Field(Self, FieldId::GameSessionEnemyActors) != 0)
		{
			for (GameValue DrawStageLayersPart13 = 0;
				DrawStageLayersPart13 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionEnemyActors));
				DrawStageLayersPart13 = IntMath::Add(DrawStageLayersPart13, 1))
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemyActors), DrawStageLayersPart13) != 0)
				{
					const GameValue EnemyActorEntry = Runtime.At(
						Runtime.Field(
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemyActors), DrawStageLayersPart13),
							FieldId::StageDataItemRows),
						0);
					const GameValue WorldX = Runtime.Field(
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemyActors), DrawStageLayersPart13),
						FieldId::StageDataWorldX);
					GameSessionLogic::DrawObjectParts(Runtime,
						Self,
						EnemyActorEntry,
						WorldX,
						Runtime.Field(
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemyActors), DrawStageLayersPart13),
							FieldId::StageDataWorldY));
					const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
					const GameValue EnemyActorEntry2 =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemyActors), DrawStageLayersPart13);
					const GameValue EquipmentImages2 = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
					const GameValue ModelFrames3 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
					const GameValue ModelFrameGroups2 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
					const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
					const GameValue PlayerPositionEntry =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
					const GameValue CounterEntry9 = IntMath::Add(
						PlayerPositionEntry, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
					const GameValue PlayerPositionEntry2 =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
					GameCanvasLogic::DrawActorPose(Runtime,
						Canvas,
						EnemyActorEntry2,
						EquipmentImages2,
						ModelFrames3,
						ModelFrameGroups2,
						AnimationGroups,
						CounterEntry9,
						IntMath::Add(
							PlayerPositionEntry2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20)));
				}
			}
		}

		if (Runtime.Field(Self, FieldId::GameSessionMapDecorations) != 0)
		{
			for (GameValue DrawStageLayersPart14 = 0;
				DrawStageLayersPart14 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionMapDecorations));
				DrawStageLayersPart14 = IntMath::Add(DrawStageLayersPart14, 1))
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), DrawStageLayersPart14) != 0 &&
					Runtime.Field(
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), DrawStageLayersPart14),
						FieldId::StageDataLayerVisible) != 0)
				{
					const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
					const GameValue MapDecorationEntry =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), DrawStageLayersPart14);
					const GameValue EquipmentImages2 = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
					const GameValue ModelFrames3 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
					const GameValue ModelFrameGroups2 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
					const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
					const GameValue PlayerPositionEntry =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
					const GameValue CounterEntry9 = IntMath::Add(
						PlayerPositionEntry, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
					const GameValue PlayerPositionEntry2 =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
					GameCanvasLogic::DrawActorPose(Runtime,
						Canvas,
						MapDecorationEntry,
						EquipmentImages2,
						ModelFrames3,
						ModelFrameGroups2,
						AnimationGroups,
						CounterEntry9,
						IntMath::Add(
							PlayerPositionEntry2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20)));
					GameValue Index3 = 0;

					while (Index3 <
						Runtime.Length(Runtime.Field(
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), DrawStageLayersPart14),
							FieldId::StageDataItemRows)))
					{
						if (Runtime.At(Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self,
																			   FieldId::GameSessionMapDecorations),
																	DrawStageLayersPart14),
													  FieldId::StageDataItemRows),
										   Index3),
								11) == 0)
						{
							GameSessionLogic::DrawObjectParts(Runtime,
								Self,
								Runtime.At(
									Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations),
													  DrawStageLayersPart14),
										FieldId::StageDataItemRows),
									Index3),
								0,
								0);
						}
						else
						{
							if (Index3 == 0)
							{
								if (Runtime.Field(Self, FieldId::GameSessionMenuOpen) == 0)
								{
									const GameValue MapDecorationEntry2 = Runtime.At(
										Runtime.Field(
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations),
												DrawStageLayersPart14),
											FieldId::StageDataItemRows),
										Index3);
									const GameValue WorldX = Runtime.Field(
										Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
									const GameValue WorldY = Runtime.Field(
										Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY);
									GameSessionLogic::DrawObjectParts(Runtime,
										Self,
										MapDecorationEntry2,
										WorldX,
										IntMath::Add(WorldY, Runtime.Field(Self, FieldId::GameSessionLayerOffset)));
								}
							}
							else
							{
								const GameValue MapDecorationEntry2 = Runtime.At(
									Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations),
													  DrawStageLayersPart14),
										FieldId::StageDataItemRows),
									Index3);
								const GameValue MapDecorationEntry3 = Runtime.At(
									Runtime.At(Runtime.Field(
												   Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations),
													   DrawStageLayersPart14),
												   FieldId::StageDataItemRows),
										Index3),
									5);
								GameSessionLogic::DrawObjectParts(Runtime,
									Self,
									MapDecorationEntry2,
									MapDecorationEntry3,
									Runtime.At(
										Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self,
																				FieldId::GameSessionMapDecorations),
																	 DrawStageLayersPart14),
													   FieldId::StageDataItemRows),
											Index3),
										6));
							}
						}

						Index3 = IntMath::Add(Index3, 1);
					}
				}
			}
		}

		if (Runtime.Field(Self, FieldId::GameSessionMapObjects) != 0)
		{
			for (GameValue DrawStageLayersPart15 = 0;
				DrawStageLayersPart15 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionMapObjects));
				DrawStageLayersPart15 = IntMath::Add(DrawStageLayersPart15, 1))
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), DrawStageLayersPart15) != 0)
				{
					const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
					const GameValue MapObjectEntry =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), DrawStageLayersPart15);
					const GameValue EquipmentImages2 = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
					const GameValue ModelFrames3 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
					const GameValue ModelFrameGroups2 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
					const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
					const GameValue PlayerPositionEntry =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
					const GameValue CounterEntry9 = IntMath::Add(
						PlayerPositionEntry, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
					const GameValue PlayerPositionEntry2 =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
					GameCanvasLogic::DrawActorPose(Runtime,
						Canvas,
						MapObjectEntry,
						EquipmentImages2,
						ModelFrames3,
						ModelFrameGroups2,
						AnimationGroups,
						CounterEntry9,
						IntMath::Add(
							PlayerPositionEntry2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20)));

					for (GameValue Index3 = 0; Index3 <
						Runtime.Length(Runtime.Field(
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), DrawStageLayersPart15),
							FieldId::StageDataItemRows));
						Index3 = IntMath::Add(Index3, 1))
					{
						if (Runtime.At(
								Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects),
															 DrawStageLayersPart15),
											   FieldId::StageDataItemRows),
									Index3),
								11) == 0)
						{
							GameSessionLogic::DrawObjectParts(Runtime,
								Self,
								Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects),
															 DrawStageLayersPart15),
											   FieldId::StageDataItemRows),
									Index3),
								0,
								0);
						}
						else
						{
							if (Index3 == 0)
							{
								if (Runtime.Field(Self, FieldId::GameSessionMenuOpen) == 0)
								{
									const GameValue MapObjectEntry2 = Runtime.At(
										Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects),
														  DrawStageLayersPart15),
											FieldId::StageDataItemRows),
										Index3);
									const GameValue WorldX = Runtime.Field(
										Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
									const GameValue WorldY = Runtime.Field(
										Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY);
									GameSessionLogic::DrawObjectParts(Runtime,
										Self,
										MapObjectEntry2,
										WorldX,
										IntMath::Add(WorldY, Runtime.Field(Self, FieldId::GameSessionLayerOffset)));
								}
							}
							else
							{
								const GameValue MapObjectEntry2 = Runtime.At(
									Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects),
													  DrawStageLayersPart15),
										FieldId::StageDataItemRows),
									Index3);
								const GameValue MapObjectEntry3 = Runtime.At(
									Runtime.At(
										Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects),
														  DrawStageLayersPart15),
											FieldId::StageDataItemRows),
										Index3),
									5);
								GameSessionLogic::DrawObjectParts(Runtime,
									Self,
									MapObjectEntry2,
									MapObjectEntry3,
									Runtime.At(Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self,
																					   FieldId::GameSessionMapObjects),
																			DrawStageLayersPart15),
															  FieldId::StageDataItemRows),
												   Index3),
										6));
							}
						}
					}
				}
			}
		}
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 1) == 0 &&
		Runtime.Field(Self, FieldId::GameSessionEnemies) != 0)
	{
		GameValue EnemieIndex = 0;

		while (EnemieIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionEnemies)))
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex) != 0 &&
				Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
					FieldId::BattleActorLayerFlag) != 0 &&
				Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
					FieldId::StageDataModelIndex) >= 12 &&
				Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
					FieldId::StageDataModelIndex) <= 21)
			{
				if (Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
						FieldId::BattleActorPoseVisible) != 0)
				{
					const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
					const GameValue Enemie = Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex);
					const GameValue EquipmentImages2 = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
					const GameValue ModelFrames3 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
					const GameValue ModelFrameGroups2 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
					const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
					const GameValue PlayerPositionEntry =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
					const GameValue CounterEntry9 = IntMath::Add(
						PlayerPositionEntry, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
					const GameValue PlayerPositionEntry2 =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
					GameCanvasLogic::DrawActorPose(Runtime,
						Canvas,
						Enemie,
						EquipmentImages2,
						ModelFrames3,
						ModelFrameGroups2,
						AnimationGroups,
						CounterEntry9,
						IntMath::Add(
							PlayerPositionEntry2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20)));

					if (Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
							FieldId::EnemyActorEnemyActors) != 0)
					{
						GameValue DrawStageLayersPart16 = 0;

						while (DrawStageLayersPart16 <
							Runtime.Length(
								Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
									FieldId::EnemyActorEnemyActors)))
						{
							if (Runtime.Field(
									Runtime.At(
										Runtime.Field(
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
											FieldId::EnemyActorEnemyActors),
										DrawStageLayersPart16),
									FieldId::BattleActorPoseVisible) != 0)
							{
								const GameValue Canvas2 = Runtime.Field(Self, FieldId::GameSessionCanvas);
								const GameValue Enemie2 = Runtime.At(
									Runtime.Field(
										Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
										FieldId::EnemyActorEnemyActors),
									DrawStageLayersPart16);
								const GameValue EquipmentImages3 =
									Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
								const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
								const GameValue ModelFrameGroups =
									Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
								const GameValue AnimationGroups2 =
									Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
								const GameValue PlayerPositionEntry3 =
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
								const GameValue CounterEntry10 = IntMath::Add(PlayerPositionEntry3,
									Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
								const GameValue PlayerPositionEntry4 =
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
								GameCanvasLogic::DrawActorPose(Runtime,
									Canvas2,
									Enemie2,
									EquipmentImages3,
									ModelFrames,
									ModelFrameGroups,
									AnimationGroups2,
									CounterEntry10,
									IntMath::Add(PlayerPositionEntry4,
										Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20)));
							}

							DrawStageLayersPart16 = IntMath::Add(DrawStageLayersPart16, 1);
						}
					}
				}

				GameSessionLogic::DrawBattleActor(
					Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex));

				if (Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
						FieldId::BattleActorBattleActors) != 0)
				{
					for (GameValue DrawStageLayersPart9 = 0; DrawStageLayersPart9 <
						Runtime.Length(
							Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
								FieldId::BattleActorBattleActors));
						DrawStageLayersPart9 = IntMath::Add(DrawStageLayersPart9, 1))
					{
						if (Runtime.At(
								Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
									FieldId::BattleActorBattleActors),
								DrawStageLayersPart9) != 0)
						{
							for (GameValue DrawStageLayersPart10 = 0; DrawStageLayersPart10 <
								Runtime.Length(Runtime.At(
									Runtime.Field(
										Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
										FieldId::BattleActorBattleActors),
									DrawStageLayersPart9));
								DrawStageLayersPart10 = IntMath::Add(DrawStageLayersPart10, 1))
							{
								if (Runtime.At(Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self,
																					   FieldId::GameSessionEnemies),
																			EnemieIndex),
															  FieldId::BattleActorBattleActors),
												   DrawStageLayersPart9),
										DrawStageLayersPart10) != 0)
								{
									const GameValue Enemie = Runtime.At(
										Runtime.Field(
											Runtime.At(
												Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self,
																						FieldId::GameSessionEnemies),
																			 EnemieIndex),
															   FieldId::BattleActorBattleActors),
													DrawStageLayersPart9),
												DrawStageLayersPart10),
											FieldId::StageDataItemRows),
										0);
									const GameValue WorldX = Runtime.Field(
										Runtime.At(Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self,
																						   FieldId::GameSessionEnemies),
																				EnemieIndex),
																  FieldId::BattleActorBattleActors),
													   DrawStageLayersPart9),
											DrawStageLayersPart10),
										FieldId::StageDataWorldX);
									GameSessionLogic::DrawObjectParts(Runtime,
										Self,
										Enemie,
										WorldX,
										Runtime.Field(
											Runtime.At(
												Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self,
																						FieldId::GameSessionEnemies),
																			 EnemieIndex),
															   FieldId::BattleActorBattleActors),
													DrawStageLayersPart9),
												DrawStageLayersPart10),
											FieldId::StageDataWorldY));
									const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
									const GameValue Enemie2 = Runtime.At(
										Runtime.At(
											Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies),
															  EnemieIndex),
												FieldId::BattleActorBattleActors),
											DrawStageLayersPart9),
										DrawStageLayersPart10);
									const GameValue EquipmentImages2 =
										Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
									const GameValue ModelFrames3 =
										Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
									const GameValue ModelFrameGroups2 =
										Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
									const GameValue AnimationGroups =
										Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
									const GameValue PlayerPositionEntry =
										Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
									const GameValue CounterEntry9 = IntMath::Add(PlayerPositionEntry,
										Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
									const GameValue PlayerPositionEntry2 =
										Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
									GameCanvasLogic::DrawActorPose(Runtime,
										Canvas,
										Enemie2,
										EquipmentImages2,
										ModelFrames3,
										ModelFrameGroups2,
										AnimationGroups,
										CounterEntry9,
										IntMath::Add(PlayerPositionEntry2,
											Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20)));
								}
							}
						}
					}
				}
			}

			EnemieIndex = IntMath::Add(EnemieIndex, 1);
		}
	}

	if (Runtime.Field(Self, FieldId::GameSessionHero) != 0)
	{
		const GameValue EquipmentImages2 = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);

		if (Runtime.At(EquipmentImages2,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataModelIndex)) != 0)
		{
			if (Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorLayerFlag) != 0)
			{
				const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
				const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
				const GameValue EquipmentImages3 = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
				const GameValue ModelFrames3 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
				const GameValue ModelFrameGroups2 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
				const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
				const GameValue PlayerPositionEntry =
					Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
				const GameValue CounterEntry9 = IntMath::Add(
					PlayerPositionEntry, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
				const GameValue PlayerPositionEntry2 =
					Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
				GameCanvasLogic::DrawActorPose(Runtime,
					Canvas,
					Hero,
					EquipmentImages3,
					ModelFrames3,
					ModelFrameGroups2,
					AnimationGroups,
					CounterEntry9,
					IntMath::Add(
						PlayerPositionEntry2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20)));
			}

			GameSessionLogic::DrawBattleActor(Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero));
		}
	}

	const GameValue PlayerPositionEntry5 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);

	if (IntMath::Add(PlayerPositionEntry5, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19)) < 20)
	{
		GameSessionLogic::DrawObjectParts(Runtime,
			Self,
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionArrowModel), FieldId::StageDataItemRows), 10),
			0,
			0);
	}

	const GameValue PlayerPositionEntry6 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
	const GameValue CounterEntry11 = IntMath::Add(
		IntMath::Add(PlayerPositionEntry6, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19)),
		CanvasSize::Width);
	const GameValue ViewWidth = Runtime.Field(Self, FieldId::AnimationLibraryViewWidth);
	const GameValue ActorRoles = Runtime.Field(Self, FieldId::ProgressDataActorRoles);

	if (CounterEntry11 >
		IntMath::Subtract(
			IntMath::Multiply(ViewWidth,
				Runtime.At(ActorRoles, IntMath::Multiply(2, Runtime.Field(Self, FieldId::AnimationLibraryMapEntry)))),
			20))
	{
		GameSessionLogic::DrawObjectParts(Runtime,
			Self,
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionArrowModel), FieldId::StageDataItemRows), 11),
			0,
			0);
	}

	if (Runtime.Field(Self, FieldId::GameSessionHero) != 0)
	{
		const GameValue EquipmentImages2 = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);

		if (Runtime.At(EquipmentImages2,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataModelIndex)) != 0)
		{
			GameValue Index = 0;

			while (Index < Runtime.Length(Runtime.Field(
							   Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataItemRows)))
			{
				if (Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
											  FieldId::StageDataItemRows),
								   Index),
						11) == 0)
				{
					GameSessionLogic::DrawObjectParts(Runtime,
						Self,
						Runtime.At(
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataItemRows),
							Index),
						0,
						0);
				}
				else
				{
					const GameValue HeroEntry = Runtime.At(
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataItemRows),
						Index);
					const GameValue WorldX =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
					GameSessionLogic::DrawObjectParts(Runtime,
						Self,
						HeroEntry,
						WorldX,
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY));
				}

				Index = IntMath::Add(Index, 1);
			}
		}
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 1) == 0)
	{
		const GameValue MapRowEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapRows), 0);
		const GameValue RoleImages = Runtime.Field(Self, FieldId::GameSessionRoleImages);
		const GameValue RoleImage = Runtime.At(RoleImages, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup));
		const GameValue PlayerPositionEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
		const GameValue CounterEntry9 =
			IntMath::Add(PlayerPositionEntry, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
		const GameValue PlayerPositionEntry2 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
		const GameValue CounterEntry10 =
			IntMath::Add(PlayerPositionEntry2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20));
		const GameValue StageFrames3 = Runtime.Field(Self, FieldId::AnimationLibraryStageFrames);
		GameCanvasLogic::DrawTileLayer(Runtime,
			MapRowEntry,
			RoleImage,
			CounterEntry9,
			CounterEntry10,
			Runtime.At(StageFrames3, Runtime.Field(Self, FieldId::AnimationLibraryStageVariant)),
			0,
			0,
			30,
			CanvasSize::Width,
			260);

		if (Runtime.Field(Self, FieldId::GameSessionEnemies) != 0)
		{
			for (GameValue EnemieIndex = 0;
				EnemieIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionEnemies));
				EnemieIndex = IntMath::Add(EnemieIndex, 1))
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex) != 0)
				{
					if (Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
							FieldId::StageDataItemRows) != 0)
					{
						GameValue Index = 0;

						while (Index < Runtime.Length(Runtime.Field(
										   Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
										   FieldId::StageDataItemRows)))
						{
							if (Runtime.At(Runtime.At(Runtime.Field(
														  Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies),
															  EnemieIndex),
														  FieldId::StageDataItemRows),
											   Index),
									11) == 0)
							{
								GameSessionLogic::DrawObjectParts(Runtime,
									Self,
									Runtime.At(
										Runtime.Field(
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
											FieldId::StageDataItemRows),
										Index),
									0,
									0);
							}
							else
							{
								const GameValue Enemie = Runtime.At(
									Runtime.Field(
										Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
										FieldId::StageDataItemRows),
									Index);
								const GameValue Enemie2 = Runtime.At(
									Runtime.At(
										Runtime.Field(
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
											FieldId::StageDataItemRows),
										Index),
									5);
								GameSessionLogic::DrawObjectParts(Runtime,
									Self,
									Enemie,
									Enemie2,
									Runtime.At(Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self,
																					   FieldId::GameSessionEnemies),
																			EnemieIndex),
															  FieldId::StageDataItemRows),
												   Index),
										6));
							}

							Index = IntMath::Add(Index, 1);
						}
					}

					if (Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
							FieldId::EnemyActorEnemyActors) != 0)
					{
						for (GameValue DrawStageLayersPart16 = 0; DrawStageLayersPart16 <
							Runtime.Length(
								Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
									FieldId::EnemyActorEnemyActors));
							DrawStageLayersPart16 = IntMath::Add(DrawStageLayersPart16, 1))
						{
							if (Runtime.Field(
									Runtime.At(
										Runtime.Field(
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
											FieldId::EnemyActorEnemyActors),
										DrawStageLayersPart16),
									FieldId::BattleActorPoseVisible) != 0 &&
								Runtime.Field(
									Runtime.At(
										Runtime.Field(
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
											FieldId::EnemyActorEnemyActors),
										DrawStageLayersPart16),
									FieldId::StageDataItemRows) != 0)
							{
								GameSessionLogic::DrawObjectParts(Runtime,
									Self,
									Runtime.At(Runtime.Field(
												   Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self,
																						   FieldId::GameSessionEnemies),
																				EnemieIndex),
																  FieldId::EnemyActorEnemyActors),
													   DrawStageLayersPart16),
												   FieldId::StageDataItemRows),
										0),
									0,
									0);
							}
						}
					}
				}
			}
		}

		if (Runtime.Field(Self, FieldId::GameSessionHitObject) != 0)
		{
			for (GameValue Index = 0;
				Index < Runtime.Length(Runtime.Field(
							Runtime.Field(Self, FieldId::GameSessionHitObject), FieldId::StageDataItemRows));
				Index = IntMath::Add(Index, 1))
			{
				if (Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHitObject),
											  FieldId::StageDataItemRows),
								   Index),
						11) == 0)
				{
					GameSessionLogic::DrawObjectParts(Runtime,
						Self,
						Runtime.At(Runtime.Field(
									   Runtime.Field(Self, FieldId::GameSessionHitObject), FieldId::StageDataItemRows),
							Index),
						0,
						0);
				}
			}
		}

		if (Runtime.Field(Self, FieldId::GameSessionForegroundObjects) != 0 &&
			Runtime.Length(Runtime.Field(Self, FieldId::GameSessionForegroundObjects)) > 0)
		{
			for (GameValue DrawStageLayersPart17 = 0;
				DrawStageLayersPart17 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionForegroundObjects));
				DrawStageLayersPart17 = IntMath::Add(DrawStageLayersPart17, 1))
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionForegroundObjects), DrawStageLayersPart17) !=
						0 &&
					Runtime.Field(
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionForegroundObjects), DrawStageLayersPart17),
						FieldId::StageDataAnimationFinished) == 0)
				{
					const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
					const GameValue ForegroundObjectEntry =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionForegroundObjects), DrawStageLayersPart17);
					const GameValue EquipmentImages2 = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
					const GameValue ModelFrames3 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
					const GameValue ModelFrameGroups2 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
					const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
					const GameValue PlayerPositionEntry3 =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
					const GameValue CounterEntry12 = IntMath::Add(
						PlayerPositionEntry3, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
					const GameValue PlayerPositionEntry4 =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
					GameCanvasLogic::DrawActorPose(Runtime,
						Canvas,
						ForegroundObjectEntry,
						EquipmentImages2,
						ModelFrames3,
						ModelFrameGroups2,
						AnimationGroups,
						CounterEntry12,
						IntMath::Add(
							PlayerPositionEntry4, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20)));
				}
			}
		}

		if (Runtime.Field(Self, FieldId::GameSessionBackgroundObjects) != 0 &&
			Runtime.Length(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects)) > 0)
		{
			for (GameValue DrawStageLayersPart18 = 0;
				DrawStageLayersPart18 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects));
				DrawStageLayersPart18 = IntMath::Add(DrawStageLayersPart18, 1))
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects), DrawStageLayersPart18) !=
						0 &&
					Runtime.Field(
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects), DrawStageLayersPart18),
						FieldId::StageDataAnimationFinished) == 0)
				{
					const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
					const GameValue BackgroundObjectEntry =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects), DrawStageLayersPart18);
					const GameValue EquipmentImages2 = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
					const GameValue ModelFrames3 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
					const GameValue ModelFrameGroups2 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
					const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
					const GameValue PlayerPositionEntry3 =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
					const GameValue CounterEntry12 = IntMath::Add(
						PlayerPositionEntry3, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
					const GameValue PlayerPositionEntry4 =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
					GameCanvasLogic::DrawActorPose(Runtime,
						Canvas,
						BackgroundObjectEntry,
						EquipmentImages2,
						ModelFrames3,
						ModelFrameGroups2,
						AnimationGroups,
						CounterEntry12,
						IntMath::Add(
							PlayerPositionEntry4, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20)));
				}
			}
		}

		if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 0) == 0)
		{
			const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
			const GameValue StageIndex = Runtime.Field(Self, FieldId::AnimationLibraryStageIndex);
			const GameValue MenuTextEntry =
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionResourcesMenuText), 1), 0);

			const GameValue Canvas2 = Canvas;

			if (Runtime.At(
					Runtime.Field(Runtime.Field(Canvas, FieldId::GameCanvasSession), FieldId::SessionTablesCounters),
					87) >= 0 &&
				Runtime.At(
					Runtime.Field(Runtime.Field(Canvas, FieldId::GameCanvasSession), FieldId::SessionTablesCounters),
					87) <= 2)
			{
				GameCanvasLogic::ConfigureFont(
					Runtime, RenderColors::White, Runtime.At(Runtime.Field(Canvas, FieldId::GameCanvasFonts), 0));
				const GameValue DrawStageLayersPart19 =
					IntMath::Add(Runtime.TextLength(Runtime.At(Runtime.At(MenuTextEntry, 11), StageIndex)), 1);
				const GameValue CharacterWidth =
					IntMath::Multiply(DrawStageLayersPart19, Runtime.Field(Canvas2, FieldId::GameCanvasCharacterWidth));
				const GameValue ScaledProduct =
					IntMath::ShiftRight(IntMath::Subtract(CanvasSize::Width, CharacterWidth), 1);
				const GameValue ScaledProduct2 = ScaledProduct;
				const GameValue AdjustedScaledProduct = IntMath::Add(
					ScaledProduct, Runtime.Divide(Runtime.Field(Canvas2, FieldId::GameCanvasCharacterWidth), 2));
				const GameValue AdjustedCanvas =
					IntMath::Add(IntMath::Add(128, Runtime.Field(Canvas2, FieldId::GameCanvasLineHeight)), 3);

				switch (int(Runtime.At(
					Runtime.Field(Runtime.Field(Canvas2, FieldId::GameCanvasSession), FieldId::SessionTablesCounters),
					87)))
				{
					case 0:
					{
						if (Runtime.At(Runtime.Field(Runtime.Field(Canvas2, FieldId::GameCanvasSession),
										   FieldId::SessionTablesCounters),
								88) <= CharacterWidth)
						{
							const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
							Runtime.FillRectangle(Graphics,
								ScaledProduct2,
								AdjustedCanvas,
								Runtime.At(Runtime.Field(Runtime.Field(Canvas2, FieldId::GameCanvasSession),
											   FieldId::SessionTablesCounters),
									88),
								LayoutRules::GameSessionDrawStageLayersFillRectangleBoxHeight);
							const GameValue Counters = Runtime.Field(
								Runtime.Field(Canvas2, FieldId::GameCanvasSession), FieldId::SessionTablesCounters);
							Runtime.SetAt(Counters, 88, int16_t(int16_t(IntMath::Add(Runtime.At(Counters, 88), 15))));

							if (Runtime.At(Runtime.Field(Runtime.Field(Canvas2, FieldId::GameCanvasSession),
											   FieldId::SessionTablesCounters),
									88) > CharacterWidth)
							{
								Runtime.SetAt(Runtime.Field(Runtime.Field(Canvas2, FieldId::GameCanvasSession),
												  FieldId::SessionTablesCounters),
									87,
									int16_t(1));
								Runtime.SetAt(Runtime.Field(Runtime.Field(Canvas2, FieldId::GameCanvasSession),
												  FieldId::SessionTablesCounters),
									88,
									int16_t(0));
							}
						}

						break;
					}
					case 1:
					{
						if (IntMath::Subtract(AdjustedCanvas,
								Runtime.At(Runtime.Field(Runtime.Field(Canvas2, FieldId::GameCanvasSession),
											   FieldId::SessionTablesCounters),
									88)) >= 128)
						{
							Runtime.FillRectangle(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
								ScaledProduct,
								AdjustedCanvas,
								CharacterWidth,
								LayoutRules::GameSessionDrawStageLayersFillRectangleBoxHeight);
							const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
							const GameValue AdjustedCanvas2 = IntMath::Subtract(AdjustedCanvas,
								IntMath::Add(
									Runtime.At(Runtime.Field(Runtime.Field(Canvas2, FieldId::GameCanvasSession),
												   FieldId::SessionTablesCounters),
										88),
									1));
							// Include the one-pixel outline above the moving title, preserving the reveal edge below.
							Runtime.SetClip(Graphics,
								ScaledProduct2,
								AdjustedCanvas2 - 1,
								CharacterWidth,
								AdjustedCanvas - AdjustedCanvas2 + 1);
							DrawChapterTitle(Runtime,
								Self,
								Graphics,
								Runtime.At(Runtime.At(MenuTextEntry, 11), StageIndex),
								AdjustedScaledProduct,
								AdjustedCanvas2,
								true);
							const GameValue Counters = Runtime.Field(
								Runtime.Field(Canvas2, FieldId::GameCanvasSession), FieldId::SessionTablesCounters);
							Runtime.SetAt(Counters, 88, int16_t(int16_t(IntMath::Add(Runtime.At(Counters, 88), 1))));

							if (IntMath::Subtract(AdjustedCanvas,
									Runtime.At(Runtime.Field(Runtime.Field(Canvas2, FieldId::GameCanvasSession),
												   FieldId::SessionTablesCounters),
										88)) < 128)
							{
								Runtime.SetAt(Runtime.Field(Runtime.Field(Canvas2, FieldId::GameCanvasSession),
												  FieldId::SessionTablesCounters),
									87,
									int16_t(2));
								Runtime.SetAt(Runtime.Field(Runtime.Field(Canvas2, FieldId::GameCanvasSession),
												  FieldId::SessionTablesCounters),
									88,
									int16_t(0));
							}
						}

						break;
					}
					case 2:
					{
						if (Runtime.At(Runtime.Field(Runtime.Field(Canvas2, FieldId::GameCanvasSession),
										   FieldId::SessionTablesCounters),
								88) <= 30)
						{
							Runtime.FillRectangle(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
								ScaledProduct,
								AdjustedCanvas,
								CharacterWidth,
								LayoutRules::GameSessionDrawStageLayersFillRectangleBoxHeight);
							const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
							const GameValue ClipTop = LayoutRules::GameSessionDrawStageLayersSetClipOriginY - 1;
							Runtime.SetClip(
								Graphics, ScaledProduct2, ClipTop, CharacterWidth, AdjustedCanvas - ClipTop);
							DrawChapterTitle(Runtime,
								Self,
								Graphics,
								Runtime.At(Runtime.At(MenuTextEntry, 11), StageIndex),
								AdjustedScaledProduct,
								LayoutRules::GameSessionDrawStageLayersTextLineAnchorY,
								false);
							const GameValue Counters = Runtime.Field(
								Runtime.Field(Canvas2, FieldId::GameCanvasSession), FieldId::SessionTablesCounters);
							Runtime.SetAt(Counters, 88, int16_t(int16_t(IntMath::Add(Runtime.At(Counters, 88), 1))));

							if (Runtime.At(Runtime.Field(Runtime.Field(Canvas2, FieldId::GameCanvasSession),
											   FieldId::SessionTablesCounters),
									88) >= 30)
							{
								Runtime.SetAt(Runtime.Field(Runtime.Field(Canvas2, FieldId::GameCanvasSession),
												  FieldId::SessionTablesCounters),
									87,
									int16_t(3));
								Runtime.SetAt(Runtime.Field(Runtime.Field(Canvas2, FieldId::GameCanvasSession),
												  FieldId::SessionTablesCounters),
									88,
									int16_t(0));
							}
						}

						break;
					}
					default:
					{
						break;
					}
				}
			}
		}

		if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 33) > 0)
		{
			const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 33);
			const GameValue MenuTextEntry =
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionResourcesMenuText), 1), 0);
			const GameValue Canvas2 = Canvas;
			GameCanvasLogic::ConfigureFont(
				Runtime, RenderColors::White, Runtime.At(Runtime.Field(Canvas, FieldId::GameCanvasFonts), 0));
			const GameValue DrawStageLayersPart19 =
				IntMath::Add(Runtime.TextLength(Runtime.At(Runtime.At(MenuTextEntry, 11), Counter)), 1);
			const GameValue CharacterWidth =
				IntMath::Multiply(DrawStageLayersPart19, Runtime.Field(Canvas2, FieldId::GameCanvasCharacterWidth));
			const GameValue ScaledProduct =
				IntMath::ShiftRight(IntMath::Subtract(CanvasSize::Width, CharacterWidth), 1);
			const GameValue AdjustedScaledProduct = IntMath::Add(
				ScaledProduct, Runtime.Divide(Runtime.Field(Canvas2, FieldId::GameCanvasCharacterWidth), 2));
			const GameValue AdjustedCanvas =
				IntMath::Add(IntMath::Add(128, Runtime.Field(Canvas2, FieldId::GameCanvasLineHeight)), 3);
			Runtime.FillRectangle(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
				ScaledProduct,
				AdjustedCanvas,
				CharacterWidth,
				LayoutRules::GameSessionDrawStageLayersFillRectangleBoxHeight);
			const GameValue StringGroupsACell = Runtime.At(Runtime.At(MenuTextEntry, 11), Counter);
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			GameCanvasLogic::DrawOutlinedText(Runtime,
				StringGroupsACell,
				AdjustedScaledProduct,
				LayoutRules::GameSessionDrawStageLayersOutlinedTextTop,
				20,
				Graphics,
				Runtime.At(Runtime.Field(Canvas2, FieldId::GameCanvasFonts), 0),
				RenderColors::RgbFDFFCA,
				0);
		}
	}

	const GameValue Canvas3 = Runtime.Field(Self, FieldId::GameSessionCanvas);
	const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
	const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
	const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22);
	const GameValue AttackPatterns = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
	const GameValue StageIndexEntry =
		Runtime.At(AttackPatterns, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
	const GameValue ModelFrames2 = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
	GameCanvasLogic::DrawBattleHud(Runtime,
		Canvas3,
		EquipmentImages,
		Hero2,
		Counter2,
		StageIndexEntry,
		ModelFrames2,
		Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 1) == 0 &&
		Runtime.Field(Self, FieldId::GameSessionArrowModel) != 0)
	{
		const GameValue ArrowModelEntry = Runtime.At(
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionArrowModel), FieldId::StageDataItemRows), 6);
		const GameValue CounterEntry =
			IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0), 28);
		const GameValue AdjustedSum =
			IntMath::Add(CounterEntry, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
		const GameValue CounterEntry2 =
			IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1), 72);
		GameSessionLogic::DrawObjectParts(Runtime,
			Self,
			ArrowModelEntry,
			AdjustedSum,
			IntMath::Subtract(CanvasSize::Height,
				IntMath::Add(CounterEntry2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20))));
		const GameValue ArrowModelEntry2 = Runtime.At(
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionArrowModel), FieldId::StageDataItemRows), 7);
		const GameValue CounterEntry3 =
			IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0), 28);
		const GameValue AdjustedSum2 =
			IntMath::Add(CounterEntry3, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
		const GameValue CounterEntry4 =
			IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1), 72);
		GameSessionLogic::DrawObjectParts(Runtime,
			Self,
			ArrowModelEntry2,
			AdjustedSum2,
			IntMath::Subtract(CanvasSize::Height,
				IntMath::Add(CounterEntry4, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20))));
		const GameValue ArrowModelEntry3 = Runtime.At(
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionArrowModel), FieldId::StageDataItemRows), 8);
		const GameValue CounterEntry5 =
			IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0), 28);
		const GameValue AdjustedSum3 =
			IntMath::Add(CounterEntry5, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
		const GameValue CounterEntry6 =
			IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1), 72);
		GameSessionLogic::DrawObjectParts(Runtime,
			Self,
			ArrowModelEntry3,
			AdjustedSum3,
			IntMath::Subtract(CanvasSize::Height,
				IntMath::Add(CounterEntry6, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20))));

		if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), 39) != 0 &&
			Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), 39), 0) != 0 &&
			Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups), 39)) > 0)
		{
			GameSessionLogic::DrawObjectParts(Runtime,
				Self,
				Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionArrowModel), FieldId::StageDataItemRows), 9),
				LayoutRules::GameSessionDrawStageLayersObjectPartsOffsetX,
				LayoutRules::GameSessionDrawStageLayersObjectPartsOffsetY);
		}
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 1) != 1)
	{
		return;
	}

	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 1, int16_t(0));
}

void GameSessionLogic::DrawTimedOverlay(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 0) <= 0)
	{
		return;
	}

	const GameValue OverlayTimer = Runtime.At(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 1);
	GameCanvasLogic::DrawScreenOverlay(Runtime,
		OverlayTimer,
		Runtime.At(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 3),
		0,
		0,
		CanvasSize::Width,
		CanvasSize::Height,
		0);
}

void GameSessionLogic::Paint(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int SessionMode = int(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 0));

	if (SessionMode == 32 || SessionMode == 33 || SessionMode == 36 || SessionMode == 37 || SessionMode == 38)
	{
		PaintDialogScene(Runtime, Self);
	}
	else
	{
		switch (SessionMode)
		{
			case -1:
			{
				break;
			}
			default:
			{
				break;
			}
			case 4:
			{
				PaintMenuScreen(Runtime, Self);
				break;
			}
			case 7:
			{
				PaintActiveStage(Runtime, Self);
				break;
			}
			case 27:
			{
				PaintTrainingStage(Runtime, Self);
				break;
			}
			case 29:
			{
				PaintAnimationScene(Runtime, Self);
				break;
			}
			case 34:
			{
				PaintStageMap(Runtime, Self);
				break;
			}
			case 35:
			{
				GameCanvasLogic::FillRectangle(Runtime,
					0,
					0,
					LayoutRules::GameSessionPaintFillRectangleWidth,
					LayoutRules::GameSessionPaintFillRectangleHeight,
					RenderColors::White);
				break;
			}
			case 41:
			{
				GameSessionLogic::DrawStage(Runtime, Self);
				break;
			}
			case 42:
			{
				PaintStageMessage(Runtime, Self);
				break;
			}
		}
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 0) == 29)
	{
		return;
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 0) != 27 &&
		Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 0) != 14)
	{
		const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
		const GameValue ArrowModel = Runtime.Field(Self, FieldId::GameSessionArrowModel);
		const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
		const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 47);
		const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 68);
		const GameValue MessageValueEntry = Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0);
		const GameValue MapObjects = Runtime.Field(Self, FieldId::ProgressDataMapObjects);
		const GameValue MenuText = Runtime.Field(Self, FieldId::SessionResourcesMenuText);
		const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
		const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
		GameCanvasLogic::DrawTrainingAreas(Runtime,
			Canvas,
			ArrowModel,
			InventoryObject,
			Counter,
			Counter2,
			MessageValueEntry,
			MapObjects,
			MenuText,
			EquipmentImages,
			ModelFrames,
			Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 0) == 27)
	{
		return;
	}

	GameSessionLogic::DrawTimedOverlay(Runtime, Self);
}

void GameSessionLogic::PaintActiveStage(Engine& Runtime, GameValue Self)
{
	GameSessionLogic::DrawStageLayers(Runtime, Self);

	switch (int(Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 0)))
	{
		case 2:
		{
			const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
			const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
			const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
			const GameValue PauseChoices = Runtime.Field(Self, FieldId::SessionTablesPauseChoices);
			const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
			const GameValue MenuSelection =
				Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage));
			const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
			const GameValue MenuSelectionEntry =
				Runtime.At(MenuSelection, Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage)));
			const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
			GameCanvasLogic::DrawPauseMenu(Runtime,
				Canvas,
				EquipmentImages,
				InventoryObject,
				PauseChoices,
				MenuSelectionEntry,
				ModelFrames,
				Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
			break;
		}
		case 13:
		{
			const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
			const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
			const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
			const GameValue InteractionData = Runtime.Field(Self, FieldId::SessionTablesInteractionData);
			const GameValue PlayerLocations = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
			const GameValue StageIndexEntry =
				Runtime.At(PlayerLocations, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			const GameValue CameraBounds = Runtime.Field(Self, FieldId::ProgressDataCameraBounds);
			const GameValue StageIndexEntry2 =
				Runtime.At(CameraBounds, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			const GameValue StageRecords = Runtime.Field(Self, FieldId::ProgressDataStageRecords);
			const GameValue StageIndexEntry3 =
				Runtime.At(StageRecords, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			const GameValue ActorRoles = Runtime.Field(Self, FieldId::ProgressDataActorRoles);
			const GameValue WorldX =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
			const GameValue PlayerLocations2 = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
			const GameValue StageIndexEntry4 =
				Runtime.At(PlayerLocations2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			const GameValue AdjustedWorldX = IntMath::Add(WorldX,
				IntMath::Multiply(
					Runtime.At(StageIndexEntry4,
						IntMath::Add(
							IntMath::ShiftLeft(Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 2), 1)),
					CanvasSize::Width));
			const GameValue WorldY =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY);
			const GameValue PlayerLocations3 = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
			const GameValue StageIndexEntry5 =
				Runtime.At(PlayerLocations3, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			const GameValue AdjustedWorldY = IntMath::Add(WorldY,
				IntMath::Multiply(
					Runtime.At(StageIndexEntry5,
						IntMath::Add(
							IntMath::ShiftLeft(Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 2), 2)),
					CanvasSize::Height));
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 17);
			const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 18);
			const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
			GameCanvasLogic::DrawExplorationMap(Runtime,
				Canvas,
				EquipmentImages,
				0,
				InventoryObject,
				InteractionData,
				StageIndexEntry,
				StageIndexEntry2,
				StageIndexEntry3,
				ActorRoles,
				AdjustedWorldX,
				AdjustedWorldY,
				Counter,
				Counter2,
				ModelFrames,
				Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
			break;
		}
		case 14:
		{
			const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
			const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
			const GameValue DialogState = Runtime.Field(Self, FieldId::GameSessionDialogState);
			const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
			const GameValue ModelFrameGroups = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
			const GameValue EquipmentImages2 = EquipmentImages;
			const GameValue Canvas2 = Canvas;

			if (DialogState == 0)
			{
				const GameValue EquipmentImageEntry = Runtime.At(EquipmentImages, 27);
				const GameValue ModelFrameGroupEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
				GameCanvasLogic::DrawSpriteParts(Runtime,
					Canvas,
					EquipmentImageEntry,
					ModelFrameGroupEntry,
					0,
					CanvasSize::Height,
					Runtime.At(ModelFrames, 27),
					1,
					0,
					0,
					0,
					0,
					CanvasSize::Width,
					LayoutRules::GameSessionPaintActiveStageSpritePartsHeight);
				const GameValue EquipmentImages2Entry = Runtime.At(EquipmentImages2, 27);
				const GameValue ModelFrameGroupEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 10);
				GameCanvasLogic::DrawSpriteParts(Runtime,
					Canvas,
					EquipmentImages2Entry,
					ModelFrameGroupEntry2,
					0,
					CanvasSize::Height,
					Runtime.At(ModelFrames, 27),
					1,
					0,
					0,
					0,
					0,
					CanvasSize::Width,
					LayoutRules::GameSessionPaintActiveStageSpritePartsHeight);
				const GameValue Text = Runtime.Intern(GameMessages::GameSessionPaintLabel10);
				const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
				GameCanvasLogic::DrawOutlinedText(Runtime,
					Text,
					LayoutRules::GameSessionPaintActiveStageOutlinedTextLeft,
					LayoutRules::GameSessionPaintActiveStageOutlinedTextTop,
					17,
					Graphics,
					Runtime.At(Runtime.Field(Canvas2, FieldId::GameCanvasFonts), 0),
					RenderColors::RgbFDFFCA,
					0);
			}
			else
			{
				if (DialogState == 1)
				{
					const GameValue EquipmentImageEntry = Runtime.At(EquipmentImages, 27);
					const GameValue ModelFrameGroupEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 20);
					GameCanvasLogic::DrawSpriteParts(Runtime,
						Canvas,
						EquipmentImageEntry,
						ModelFrameGroupEntry,
						0,
						CanvasSize::Height,
						Runtime.At(ModelFrames, 27),
						1,
						0,
						0,
						0,
						0,
						CanvasSize::Width,
						LayoutRules::GameSessionPaintActiveStageSpritePartsHeight);
					const GameValue EquipmentImages2Entry = Runtime.At(EquipmentImages2, 27);
					const GameValue ModelFrameGroupEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 10);
					GameCanvasLogic::DrawSpriteParts(Runtime,
						Canvas,
						EquipmentImages2Entry,
						ModelFrameGroupEntry2,
						0,
						CanvasSize::Height,
						Runtime.At(ModelFrames, 27),
						1,
						0,
						0,
						0,
						0,
						CanvasSize::Width,
						LayoutRules::GameSessionPaintActiveStageSpritePartsHeight);
					const GameValue Text = Runtime.Intern(GameMessages::GameSessionPaintLabel11);
					const GameValue AdjustedCanvas = IntMath::Subtract(144,
						Runtime.Divide(IntMath::Add(Runtime.Field(Canvas2, FieldId::GameCanvasLineHeight),
										   LayoutRules::GameSessionPaintActiveStageLineHeightOffset),
							2));
					const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
					GameCanvasLogic::DrawOutlinedText(Runtime,
						Text,
						LayoutRules::GameSessionPaintActiveStageOutlinedTextLeft,
						AdjustedCanvas,
						17,
						Graphics,
						Runtime.At(Runtime.Field(Canvas2, FieldId::GameCanvasFonts), 0),
						RenderColors::RgbFDFFCA,
						0);
					const GameValue Text2 = Runtime.Intern(GameMessages::GameSessionPaintLabel12);
					const GameValue AdjustedCanvas2 = IntMath::Add(144,
						Runtime.Divide(IntMath::Add(Runtime.Field(Canvas2, FieldId::GameCanvasLineHeight),
										   LayoutRules::GameSessionPaintActiveStageLineHeightOffset),
							2));
					const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
					GameCanvasLogic::DrawOutlinedText(Runtime,
						Text2,
						LayoutRules::GameSessionPaintActiveStageOutlinedTextLeft,
						AdjustedCanvas2,
						17,
						Graphics2,
						Runtime.At(Runtime.Field(Canvas2, FieldId::GameCanvasFonts), 0),
						RenderColors::RgbFDFFCA,
						0);
				}
			}

			break;
		}
		case 19:
		{
			const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
			const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
			const GameValue DialogState = Runtime.Field(Self, FieldId::GameSessionDialogState);
			const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
			GameCanvasLogic::DrawGameOver(Runtime,
				Canvas,
				EquipmentImages,
				DialogState,
				ModelFrames,
				Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
			break;
		}
		case 22:
		{
			const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
			const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
			const GameValue EnemyCounter = Runtime.Field(Self, FieldId::GameSessionEnemyCounter);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 63);
			const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
			const GameValue ModelFrameGroups = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);

			const GameValue EquipmentImageEntry = Runtime.At(EquipmentImages, 27);
			const GameValue ModelFrameGroupEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 49);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Canvas,
				EquipmentImageEntry,
				ModelFrameGroupEntry,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameSessionPaintActiveStageSpritePartsHeight);
			const GameValue SplitTime = GameCanvasLogic::SplitTime(Runtime, Canvas, EnemyCounter);

			if (Counter == 0)
			{
				const GameValue Text = Runtime.Intern(GameMessages::GameSessionPaintLabel13);
				GameCanvasLogic::DrawString(Runtime,
					Canvas,
					Text,
					LayoutRules::GameSessionPaintActiveStageStringLeft,
					LayoutRules::GameSessionPaintActiveStageStringTop,
					17,
					RenderColors::RgbFDFFCA,
					Runtime.At(Runtime.Field(Canvas, FieldId::GameCanvasFonts), 0));
				const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

				const GameValue TextBuilder = Runtime.AppendNumber(TextBuffer, Runtime.At(SplitTime, 0));
				const GameValue TextBuilder2 = Runtime.AppendText(
					TextBuilder, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel12));
				const GameValue TextBuilder3 = Runtime.AppendNumber(TextBuilder2, Runtime.At(SplitTime, 1));
				const GameValue TextBuilder4 =
					Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel2));
				const GameValue TextBuilder5 = Runtime.AppendNumber(TextBuilder4, Runtime.At(SplitTime, 2));
				const GameValue Text2 = Runtime.FinishText(
					Runtime.AppendText(TextBuilder5, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel3)));
				GameCanvasLogic::DrawString(Runtime,
					Canvas,
					Text2,
					LayoutRules::GameSessionPaintActiveStageStringLeft,
					LayoutRules::GameSessionPaintActiveStageStringTopStep2,
					17,
					RenderColors::RgbFDFFCA,
					Runtime.At(Runtime.Field(Canvas, FieldId::GameCanvasFonts), 0));
			}
			else
			{
				if (Counter == 1)
				{
					const GameValue Text = Runtime.Intern(GameMessages::GameSessionPaintLabel14);
					GameCanvasLogic::DrawString(Runtime,
						Canvas,
						Text,
						LayoutRules::GameSessionPaintActiveStageStringLeft,
						LayoutRules::GameSessionPaintActiveStageStringTop,
						17,
						RenderColors::RgbFDFFCA,
						Runtime.At(Runtime.Field(Canvas, FieldId::GameCanvasFonts), 0));
					const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

					const GameValue TextBuilder = Runtime.AppendNumber(TextBuffer, Runtime.At(SplitTime, 0));
					const GameValue TextBuilder2 = Runtime.AppendText(
						TextBuilder, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel12));
					const GameValue TextBuilder3 = Runtime.AppendNumber(TextBuilder2, Runtime.At(SplitTime, 1));
					const GameValue TextBuilder4 =
						Runtime.AppendText(TextBuilder3, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel2));
					const GameValue TextBuilder5 = Runtime.AppendNumber(TextBuilder4, Runtime.At(SplitTime, 2));
					const GameValue Text2 = Runtime.FinishText(
						Runtime.AppendText(TextBuilder5, Runtime.Intern(GameMessages::GameCanvasDrawBattleHudLabel3)));
					GameCanvasLogic::DrawString(Runtime,
						Canvas,
						Text2,
						LayoutRules::GameSessionPaintActiveStageStringLeft,
						LayoutRules::GameSessionPaintActiveStageStringTopStep2,
						17,
						RenderColors::RgbFDFFCA,
						Runtime.At(Runtime.Field(Canvas, FieldId::GameCanvasFonts), 0));
				}
			}

			break;
		}
		case 23:
		{
			const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
			const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
			const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
			const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
			const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
			const GameValue ModelFrameGroups = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
			const GameValue InventoryObject2 = InventoryObject;
			const GameValue Canvas2 = Canvas;
			const GameValue EquipmentImageEntry = Runtime.At(EquipmentImages, 27);
			const GameValue ModelFrameGroupEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 12);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Canvas,
				EquipmentImageEntry,
				ModelFrameGroupEntry,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameSessionPaintActiveStageSpritePartsHeight);
			const GameValue Session = Runtime.Field(Canvas, FieldId::GameCanvasSession);
			GameSessionLogic::DrawObjectParts(
				Runtime, Session, Runtime.At(Runtime.Field(InventoryObject2, FieldId::StageDataItemRows), 4), 0, 0);
			const GameValue Text = Runtime.Intern(GameMessages::GameSessionPaintLabel15);
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			GameCanvasLogic::DrawOutlinedText(Runtime,
				Text,
				LayoutRules::GameSessionPaintActiveStageOutlinedTextLeft,
				LayoutRules::GameSessionPaintActiveStageOutlinedTextTopStep2,
				17,
				Graphics,
				Runtime.At(Runtime.Field(Canvas2, FieldId::GameCanvasFonts), 0),
				RenderColors::RgbFDFFCA,
				0);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel16));
			const GameValue TextBuilder2 = Runtime.AppendNumber(
				TextBuilder, Runtime.At(Runtime.Field(Hero, FieldId::BattleActorProgressValues), 2));
			const GameValue TextBuilder3 =
				Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::GameSessionPaintLabel16));
			const GameValue TextBuilder4 = Runtime.AppendNumber(
				TextBuilder3, Runtime.At(Runtime.Field(Hero, FieldId::BattleActorProgressValues), 0));
			const GameValue TextBuilder5 =
				Runtime.AppendText(TextBuilder4, Runtime.Intern(GameMessages::GameSessionPaintLabel17));
			const GameValue TextBuilder6 =
				Runtime.AppendNumber(TextBuilder5, Runtime.At(Runtime.Field(Hero, FieldId::BattleActorHealth), 2));
			const GameValue TextBuilder7 =
				Runtime.AppendText(TextBuilder6, Runtime.Intern(GameMessages::GameSessionPaintLabel16));
			const GameValue TextBuilder8 =
				Runtime.AppendNumber(TextBuilder7, Runtime.At(Runtime.Field(Hero, FieldId::BattleActorHealth), 0));
			const GameValue TextBuilder9 =
				Runtime.AppendText(TextBuilder8, Runtime.Intern(GameMessages::GameSessionPaintLabel18));
			const GameValue TextBuilder10 =
				Runtime.AppendNumber(TextBuilder9, Runtime.At(Runtime.Field(Hero, FieldId::BattleActorEnergy), 2));
			const GameValue TextBuilder11 =
				Runtime.AppendText(TextBuilder10, Runtime.Intern(GameMessages::GameSessionPaintLabel16));
			const GameValue TextBuilder12 =
				Runtime.AppendNumber(TextBuilder11, Runtime.At(Runtime.Field(Hero, FieldId::BattleActorEnergy), 0));
			const GameValue TextBuilder13 =
				Runtime.AppendText(TextBuilder12, Runtime.Intern(GameMessages::GameSessionPaintLabel19));
			const GameValue TextBuilder14 = Runtime.AppendNumber(
				TextBuilder13, Runtime.At(Runtime.Field(Hero, FieldId::BattleActorAttackValues), 2));
			const GameValue TextBuilder15 =
				Runtime.AppendText(TextBuilder14, Runtime.Intern(GameMessages::GameSessionPaintLabel16));
			const GameValue TextBuilder16 = Runtime.AppendNumber(
				TextBuilder15, Runtime.At(Runtime.Field(Hero, FieldId::BattleActorAttackValues), 0));
			const GameValue TextBuilder17 =
				Runtime.AppendText(TextBuilder16, Runtime.Intern(GameMessages::GameSessionPaintLabel20));
			const GameValue TextBuilder18 =
				Runtime.AppendNumber(TextBuilder17, Runtime.At(Runtime.Field(Hero, FieldId::BattleActorHitValues), 2));
			const GameValue TextBuilder19 =
				Runtime.AppendText(TextBuilder18, Runtime.Intern(GameMessages::GameSessionPaintLabel16));
			const GameValue Text2 = Runtime.FinishText(
				Runtime.AppendNumber(TextBuilder19, Runtime.At(Runtime.Field(Hero, FieldId::BattleActorHitValues), 0)));
			const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			GameCanvasLogic::Render(Runtime,
				Graphics2,
				Text2,
				RenderColors::RgbFDFFCA,
				LayoutRules::GameSessionPaintActiveStageTop,
				LayoutRules::GameSessionPaintActiveStageWidth,
				LayoutRules::GameSessionPaintActiveStageHeight,
				340,
				Runtime.At(Runtime.Field(Canvas2, FieldId::GameCanvasFonts), 0));
			break;
		}
		case 24:
		{
			const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
			const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
			const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 23);
			const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
			const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
			const GameValue ModelFrameGroups = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
			const GameValue Hero2 = Hero;
			const GameValue InventoryObject2 = InventoryObject;
			const GameValue Canvas2 = Canvas;
			const GameValue EquipmentImageEntry = Runtime.At(EquipmentImages, 27);
			const GameValue ModelFrameGroupEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 12);
			GameCanvasLogic::DrawSpriteParts(Runtime,
				Canvas,
				EquipmentImageEntry,
				ModelFrameGroupEntry,
				0,
				CanvasSize::Height,
				Runtime.At(ModelFrames, 27),
				1,
				0,
				0,
				0,
				0,
				CanvasSize::Width,
				LayoutRules::GameSessionPaintActiveStageSpritePartsHeight);
			const GameValue Session = Runtime.Field(Canvas, FieldId::GameCanvasSession);
			GameSessionLogic::DrawObjectParts(
				Runtime, Session, Runtime.At(Runtime.Field(InventoryObject2, FieldId::StageDataItemRows), 4), 0, 0);
			const GameValue Text = Runtime.Intern(GameMessages::GameSessionPaintLabel21);
			const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			GameCanvasLogic::DrawOutlinedText(Runtime,
				Text,
				LayoutRules::GameSessionPaintActiveStageOutlinedTextLeft,
				LayoutRules::GameSessionPaintActiveStageOutlinedTextTopStep2,
				17,
				Graphics,
				Runtime.At(Runtime.Field(Canvas2, FieldId::GameCanvasFonts), 0),
				RenderColors::RgbFDFFCA,
				0);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder = Runtime.AppendNumber(
				Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel16)),
				Counter);
			const GameValue TextBuilder2 =
				Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::GameSessionPaintLabel16));
			const GameValue TextBuilder3 =
				Runtime.AppendNumber(TextBuilder2, Runtime.Field(Hero2, FieldId::BattleActorUpgradeIndex));
			const GameValue UpgradeIndex = Runtime.Field(Hero2, FieldId::BattleActorUpgradeIndex) >= 4
				? Runtime.Intern(GameMessages::GameSessionPaintLabel22)
				: Runtime.Intern(GameMessages::SlayerAppInitializeLabel);
			const GameValue TextBuilder4 = Runtime.AppendText(TextBuilder3, UpgradeIndex);
			const GameValue TextBuilder5 =
				Runtime.AppendText(TextBuilder4, Runtime.Intern(GameMessages::GameSessionPaintLabel19));
			const GameValue Session2 = Runtime.Field(
				Runtime.Field(Canvas2, FieldId::GameCanvasSession), FieldId::SessionTablesEnchantmentValues);
			const GameValue UpgradeCategoryEntry =
				Runtime.At(Session2, Runtime.Field(Hero2, FieldId::BattleActorUpgradeCategory));
			const GameValue TextBuilder6 = Runtime.AppendNumber(TextBuilder5,
				Runtime.Divide(IntMath::Multiply(UpgradeCategoryEntry,
								   Runtime.At(Runtime.Field(Runtime.Field(Canvas2, FieldId::GameCanvasSession),
												  FieldId::SessionTablesEquipmentBonuses),
									   Counter)),
					100));
			const GameValue TextBuilder7 =
				Runtime.AppendText(TextBuilder6, Runtime.Intern(GameMessages::GameSessionPaintLabel16));
			const GameValue Session4 = Runtime.Field(
				Runtime.Field(Canvas2, FieldId::GameCanvasSession), FieldId::SessionTablesEnchantmentValues);
			const GameValue UpgradeCategoryEntry2 =
				Runtime.At(Session4, Runtime.Field(Hero2, FieldId::BattleActorUpgradeCategory));
			const GameValue Session3 = Runtime.Field(
				Runtime.Field(Canvas2, FieldId::GameCanvasSession), FieldId::SessionTablesEquipmentBonuses);
			const GameValue Text2 = Runtime.FinishText(Runtime.AppendNumber(TextBuilder7,
				Runtime.Divide(IntMath::Multiply(UpgradeCategoryEntry2,
								   Runtime.At(Session3, Runtime.Field(Hero2, FieldId::BattleActorUpgradeIndex))),
					100)));
			const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			GameCanvasLogic::Render(Runtime,
				Graphics2,
				Text2,
				RenderColors::RgbFDFFCA,
				LayoutRules::GameSessionPaintActiveStageTop,
				LayoutRules::GameSessionPaintActiveStageWidth,
				LayoutRules::GameSessionPaintActiveStageHeight,
				340,
				Runtime.At(Runtime.Field(Canvas2, FieldId::GameCanvasFonts), 0));
			const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
			const GameValue Text3 = Runtime.Intern(GameMessages::GameSessionPaintLabel23);
			GameCanvasLogic::Render(Runtime,
				Graphics3,
				Text3,
				RenderColors::RgbFDFFCA,
				LayoutRules::GameSessionPaintActiveStageTopStep2,
				LayoutRules::GameSessionPaintActiveStageWidthStep2,
				LayoutRules::GameSessionPaintActiveStageHeight,
				165,
				Runtime.At(Runtime.Field(Canvas2, FieldId::GameCanvasFonts), 0));
			break;
		}
		case 25:
		{
			const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
			const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
			const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
			const GameValue AttackPatterns = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
			const GameValue StageIndexEntry6 =
				Runtime.At(AttackPatterns, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			const GameValue Counter = Runtime.At(
				Runtime.At(
					Runtime.At(StageIndexEntry6, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
					1),
				1);
			const GameValue ActorModels = Runtime.Field(Self, FieldId::ProgressDataActorModels);
			const GameValue AttackPatterns2 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
			const GameValue StageIndexEntry7 =
				Runtime.At(AttackPatterns2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			const GameValue CounterEntry = IntMath::Subtract(
				Runtime.At(
					Runtime.At(
						Runtime.At(ActorModels,
							Runtime.At(
								Runtime.At(Runtime.At(StageIndexEntry7,
											   Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
									1),
								1)),
						0),
					0),
				18);
			const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
			GameCanvasLogic::DrawBossRoomGuide(Runtime,
				Canvas,
				EquipmentImages,
				InventoryObject,
				Counter,
				CounterEntry,
				ModelFrames,
				Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
			break;
		}
		default:
		{
			break;
		}
	}
}

void GameSessionLogic::PaintAnimationScene(Engine& Runtime, GameValue Self)
{
	const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
	const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
	const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
	const GameValue ModelFrameGroups = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);

	if (Runtime.At(EquipmentImages, 27) != 0 && Runtime.Length(Runtime.At(EquipmentImages, 27)) > 0 &&
		Runtime.At(Runtime.At(EquipmentImages, 27), 0) != 0)
	{
		const GameValue EquipmentImageEntry = Runtime.At(EquipmentImages, 27);
		const GameValue ModelFrameGroupEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 0);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Canvas,
			EquipmentImageEntry,
			ModelFrameGroupEntry,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameSessionPaintAnimationSceneSpritePartsHeight);
		Runtime.SetClip(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
			0,
			0,
			LayoutRules::GameSessionPaintAnimationSceneSetClipBoxWidth,
			LayoutRules::GameSessionPaintAnimationSceneSetClipBoxHeight);
		const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		Runtime.SetBrushFont(Graphics, Runtime.At(Runtime.Field(Canvas, FieldId::GameCanvasFonts), 0));
		Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::RgbFDFFCA);
		const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		Runtime.DrawTextLine(Graphics2,
			Runtime.Intern(GameMessages::GameSessionPaintLabel24),
			LayoutRules::GameSessionPaintAnimationSceneTextLineAnchorX,
			LayoutRules::GameSessionPaintAnimationSceneTextLineAnchorY,
			17);
		const GameValue EquipmentImages2Entry = Runtime.At(EquipmentImages, 27);
		const GameValue ModelFrameGroupEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 27), 48);
		GameCanvasLogic::DrawSpriteParts(Runtime,
			Canvas,
			EquipmentImages2Entry,
			ModelFrameGroupEntry2,
			0,
			CanvasSize::Height,
			Runtime.At(ModelFrames, 27),
			1,
			0,
			0,
			0,
			0,
			CanvasSize::Width,
			LayoutRules::GameSessionPaintAnimationSceneSpritePartsHeight);
	}
	else
	{
		Runtime.SetClip(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
			0,
			0,
			LayoutRules::GameSessionPaintAnimationSceneSetClipBoxWidth,
			LayoutRules::GameSessionPaintAnimationSceneSetClipBoxHeight);
		const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		Runtime.SetBrushFont(Graphics, Runtime.At(Runtime.Field(Canvas, FieldId::GameCanvasFonts), 0));
		Runtime.SetBrushColor(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::RgbFDFFCA);
		const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		Runtime.DrawTextLine(Graphics2,
			Runtime.Intern(GameMessages::GameSessionPaintLabel24),
			LayoutRules::GameSessionPaintAnimationSceneTextLineAnchorX,
			LayoutRules::GameSessionPaintAnimationSceneTextLineAnchorY,
			17);
		const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawScoreDialogLabel27);
		const GameValue AdjustedCanvas =
			IntMath::Subtract(IntMath::Subtract(CanvasSize::Width,
								  IntMath::ShiftLeft(Runtime.Field(Canvas, FieldId::GameCanvasCharacterWidth), 1)),
				2);
		Runtime.DrawTextLine(Graphics3,
			Text,
			AdjustedCanvas,
			IntMath::Subtract(CanvasSize::Height, Runtime.Field(Canvas, FieldId::GameCanvasLineHeight)),
			20);
	}
}

void GameSessionLogic::PaintDialogScene(Engine& Runtime, GameValue Self)
{
	GameCanvasLogic::FillRectangle(Runtime,
		0,
		0,
		LayoutRules::GameSessionPaintDialogSceneFillRectangleWidth,
		LayoutRules::GameSessionPaintDialogSceneFillRectangleHeight,
		RenderColors::Black);
	const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
	const GameValue DefeatStateEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2);
	GameCanvasLogic::DrawCenteredImage(Runtime,
		EquipmentImages,
		DefeatStateEntry,
		Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3));
	const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
	const GameValue TrainingText = Runtime.Field(Self, FieldId::SessionResourcesTrainingText);
	const GameValue EquipmentValueEntry = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 10);

	if (TrainingText != 0)
	{
		GameCanvasLogic::ConfigureFont(
			Runtime, RenderColors::White, Runtime.At(Runtime.Field(Canvas, FieldId::GameCanvasFonts), 0));
		const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
		const GameValue ModelFrameGroupEntry = Runtime.At(Runtime.At(TrainingText, EquipmentValueEntry), 0);
		const GameValue AdjustedCanvas = IntMath::Add(Runtime.Field(Canvas, FieldId::GameCanvasLineHeight),
			LayoutRules::GameSessionPaintDialogSceneLineHeightOffset);
		GameCanvasLogic::Render(Runtime,
			Graphics,
			ModelFrameGroupEntry,
			RenderColors::White,
			LayoutRules::GameSessionPaintDialogSceneTop,
			LayoutRules::GameSessionPaintDialogSceneWidth,
			AdjustedCanvas,
			210,
			Runtime.At(Runtime.Field(Canvas, FieldId::GameCanvasFonts), 0));
	}
}

void GameSessionLogic::PaintMenuScreen(Engine& Runtime, GameValue Self)
{
	const int ScreenId = int(Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 0));

	if (ScreenId == 33 || ScreenId == 34)
	{
		const int DialogSelection = int(Runtime.At(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 0));

		if (DialogSelection == 40 || DialogSelection == 41 || DialogSelection == 42 || DialogSelection == 43 ||
			DialogSelection == 44 || DialogSelection == 45 || DialogSelection == 46)
		{
			const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
			const GameValue UpgradeCategoryEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 0);
			const GameValue HudValues = Runtime.Field(Self, FieldId::GameSessionConfiguration);
			const GameValue ScoreText = Runtime.Field(Self, FieldId::GameSessionScoreText);
			const GameValue ScoreEditing = Runtime.Field(Self, FieldId::GameSessionScoreEditing);
			const GameValue Font = Runtime.At(Runtime.Static(Kind::DrawingContext, Shared::DrawingContextFonts), 0);
			const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
			const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
			GameCanvasLogic::DrawScoreDialog(Runtime,
				Canvas,
				UpgradeCategoryEntry,
				HudValues,
				ScoreText,
				ScoreEditing,
				Font,
				EquipmentImages,
				ModelFrames,
				Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
		}
	}
	else
	{
		switch (ScreenId)
		{
			case 1:
			{
				const GameValue Selections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
				GameCanvasLogic::DrawOverwritePrompt(Runtime,
					Runtime.Field(Self, FieldId::GameSessionCanvas),
					Runtime.At(Selections, Runtime.Field(Self, FieldId::GameSessionActivePage)),
					Runtime.Field(Self, FieldId::GameSessionDialogState),
					Runtime.Field(Self, FieldId::GameSessionDialogObject),
					Runtime.Field(Self, FieldId::GameSessionEquipmentImages),
					Runtime.Field(Self, FieldId::AnimationLibraryModelFrames),
					Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
				break;
			}
			case 3:
			{
				const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
				const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
				const GameValue Audio = Runtime.Field(Self, FieldId::GameSessionAudio);
				const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
				GameCanvasLogic::DrawAudioOptions(Runtime,
					Canvas,
					EquipmentImages,
					Audio,
					ModelFrames,
					Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
				break;
			}
			case 4:
			{
				const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
				const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
				const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
				const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 66);
				const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 67);
				const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
				GameCanvasLogic::DrawControlHelp(Runtime,
					Canvas,
					EquipmentImages,
					InventoryObject,
					Counter,
					Counter2,
					ModelFrames,
					Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
				break;
			}
			case 5:
			{
				const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
				const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
				const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
				GameCanvasLogic::DrawCredits(Runtime,
					Canvas,
					EquipmentImages,
					ModelFrames,
					Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
				break;
			}
			case 11:
			{
				const GameValue MenuPages = Runtime.Field(Self, FieldId::SessionTablesMenuPages);

				switch (int(Runtime.At(MenuPages, Runtime.Field(Self, FieldId::GameSessionActivePage))))
				{
					case 21:
					{
						const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
						const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
						const GameValue HitModifiers = Runtime.Field(Self, FieldId::ProgressDataHitModifiers);
						const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
						const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
						const GameValue ModelFrameGroups =
							Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
						const GameValue Hero2 = Hero;

						const GameValue EquipmentImages2 = EquipmentImages;
						const GameValue Canvas2 = Canvas;
						const GameValue EquipmentImageEntry = Runtime.At(EquipmentImages, 27);
						const GameValue ModelFrameGroupEntry = Runtime.At(Runtime.At(ModelFrameGroups, 27), 1);
						GameCanvasLogic::DrawSpriteParts(Runtime,
							Canvas,
							EquipmentImageEntry,
							ModelFrameGroupEntry,
							0,
							CanvasSize::Height,
							Runtime.At(ModelFrames, 27),
							1,
							0,
							0,
							0,
							0,
							CanvasSize::Width,
							LayoutRules::GameSessionPaintMenuScreenSpritePartsHeight);
						const GameValue EquipmentImages2Entry = Runtime.At(EquipmentImages2, 31);
						const GameValue ModelFrameGroupEntry2 = Runtime.At(Runtime.At(ModelFrameGroups, 31), 12);
						GameCanvasLogic::DrawSpriteParts(Runtime,
							Canvas,
							EquipmentImages2Entry,
							ModelFrameGroupEntry2,
							0,
							CanvasSize::Height,
							Runtime.At(ModelFrames, 31),
							1,
							0,
							0,
							0,
							0,
							CanvasSize::Width,
							LayoutRules::GameSessionPaintMenuScreenSpritePartsHeight);
						GameCanvasLogic::ConfigureFont(Runtime,
							RenderColors::RgbFDFFCA,
							Runtime.At(Runtime.Field(Canvas, FieldId::GameCanvasFonts), 0));
						const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
						const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

						const GameValue TextBuilder = Runtime.AppendText(
							TextBuffer, Runtime.Intern(GameMessages::GameCanvasDrawEnchantmentPanelLabel16));
						const GameValue TextBuilder2 = Runtime.AppendNumber(
							TextBuilder, Runtime.At(Runtime.Field(Hero, FieldId::BattleActorProgressValues), 0));
						Runtime.DrawTextLine(Graphics,
							Runtime.FinishText(
								Runtime.AppendText(TextBuilder2, Runtime.Intern(GameMessages::GameSessionPaintLabel))),
							LayoutRules::GameSessionPaintMenuScreenTextLineAnchorX,
							LayoutRules::GameSessionPaintMenuScreenTextLineAnchorY,
							20);
						const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
						const GameValue TextBuffer2 = Runtime.New(Kind::StringBuffer);

						const GameValue TextBuilder3 =
							Runtime.AppendText(TextBuffer2, Runtime.Intern(GameMessages::GameSessionPaintLabel2));
						const GameValue TextBuilder4 = Runtime.AppendNumber(
							TextBuilder3, Runtime.At(Runtime.Field(Hero, FieldId::BattleActorHealth), 0));
						const GameValue TextBuilder5 =
							Runtime.AppendText(TextBuilder4, Runtime.Intern(ResourceNames::Path));
						Runtime.DrawTextLine(Graphics2,
							Runtime.FinishText(Runtime.AppendNumber(
								TextBuilder5, Runtime.At(Runtime.Field(Hero, FieldId::BattleActorHealth), 1))),
							LayoutRules::GameSessionPaintMenuScreenTextLineAnchorX,
							LayoutRules::GameSessionPaintMenuScreenTextLineAnchorYStep2,
							20);
						const GameValue Graphics3 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
						const GameValue TextBuffer3 = Runtime.New(Kind::StringBuffer);

						const GameValue TextBuilder6 =
							Runtime.AppendText(TextBuffer3, Runtime.Intern(GameMessages::GameSessionPaintLabel3));
						const GameValue TextBuilder7 = Runtime.AppendNumber(
							TextBuilder6, Runtime.At(Runtime.Field(Hero, FieldId::BattleActorEnergy), 0));
						const GameValue TextBuilder8 =
							Runtime.AppendText(TextBuilder7, Runtime.Intern(ResourceNames::Path));
						Runtime.DrawTextLine(Graphics3,
							Runtime.FinishText(Runtime.AppendNumber(
								TextBuilder8, Runtime.At(Runtime.Field(Hero, FieldId::BattleActorEnergy), 1))),
							LayoutRules::GameSessionPaintMenuScreenTextLineAnchorX,
							LayoutRules::GameSessionPaintMenuScreenTextLineAnchorYStep3,
							20);
						const GameValue Graphics4 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
						const GameValue TextBuffer4 = Runtime.New(Kind::StringBuffer);

						const GameValue TextBuilder9 =
							Runtime.AppendText(TextBuffer4, Runtime.Intern(GameMessages::GameSessionPaintLabel4));
						const GameValue TextBuilder10 = Runtime.AppendNumber(
							TextBuilder9, Runtime.At(Runtime.Field(Hero, FieldId::BattleActorAttackValues), 0));
						const GameValue TextBuilder11 =
							Runtime.AppendText(TextBuilder10, Runtime.Intern(GameMessages::GameSessionPaintLabel5));
						const GameValue Session2 = Runtime.Field(Runtime.Field(Canvas2, FieldId::GameCanvasSession),
							FieldId::SessionTablesEnchantmentValues);
						const GameValue UpgradeCategoryEntry =
							Runtime.At(Session2, Runtime.Field(Hero, FieldId::BattleActorUpgradeCategory));
						const GameValue Session3 = Runtime.Field(
							Runtime.Field(Canvas2, FieldId::GameCanvasSession), FieldId::SessionTablesEquipmentBonuses);
						Runtime.DrawTextLine(Graphics4,
							Runtime.FinishText(Runtime.AppendNumber(TextBuilder11,
								Runtime.Divide(
									IntMath::Multiply(UpgradeCategoryEntry,
										Runtime.At(Session3, Runtime.Field(Hero2, FieldId::BattleActorUpgradeIndex))),
									100))),
							LayoutRules::GameSessionPaintMenuScreenTextLineAnchorXStep2,
							LayoutRules::GameSessionPaintMenuScreenTextLineAnchorYStep4,
							20);
						const GameValue Graphics5 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
						const GameValue TextBuffer5 = Runtime.New(Kind::StringBuffer);

						const GameValue TextBuilder12 =
							Runtime.AppendText(TextBuffer5, Runtime.Intern(GameMessages::GameSessionPaintLabel6));
						const GameValue TextBuilder13 = Runtime.AppendNumber(
							TextBuilder12, Runtime.At(Runtime.Field(Hero2, FieldId::BattleActorHitValues), 0));
						const GameValue TextBuilder14 =
							Runtime.AppendText(TextBuilder13, Runtime.Intern(GameMessages::GameSessionPaintLabel5));
						const GameValue HitValueEntry =
							Runtime.At(Runtime.Field(Hero2, FieldId::BattleActorHitValues), 0);
						Runtime.DrawTextLine(Graphics5,
							Runtime.FinishText(Runtime.AppendNumber(TextBuilder14,
								Runtime.Divide(IntMath::Multiply(HitValueEntry, Runtime.At(HitModifiers, 2)), 100))),
							LayoutRules::GameSessionPaintMenuScreenTextLineAnchorXStep2,
							LayoutRules::GameSessionPaintMenuScreenTextLineAnchorYStep5,
							20);
						const GameValue Graphics6 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
						const GameValue TextBuffer6 = Runtime.New(Kind::StringBuffer);

						const GameValue TextBuilder15 =
							Runtime.AppendText(TextBuffer6, Runtime.Intern(GameMessages::GameSessionPaintLabel7));
						const GameValue TextBuilder16 = Runtime.AppendNumber(
							TextBuilder15, Runtime.At(Runtime.Field(Hero2, FieldId::BattleActorHudValues), 0));
						const GameValue TextBuilder17 =
							Runtime.AppendText(TextBuilder16, Runtime.Intern(ResourceNames::Path));
						Runtime.DrawTextLine(Graphics6,
							Runtime.FinishText(Runtime.AppendNumber(
								TextBuilder17, Runtime.At(Runtime.Field(Hero2, FieldId::BattleActorHudValues), 1))),
							LayoutRules::GameSessionPaintMenuScreenTextLineAnchorXStep2,
							LayoutRules::GameSessionPaintMenuScreenTextLineAnchorYStep6,
							20);
						const GameValue Graphics7 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
						const GameValue TextBuffer7 = Runtime.New(Kind::StringBuffer);

						const GameValue TextBuilder18 =
							Runtime.AppendText(TextBuffer7, Runtime.Intern(GameMessages::GameSessionPaintLabel8));
						const GameValue TextBuilder19 =
							Runtime.AppendNumber(TextBuilder18, IntMath::Add(Runtime.At(HitModifiers, 0), 100));
						Runtime.DrawTextLine(Graphics7,
							Runtime.FinishText(Runtime.AppendText(
								TextBuilder19, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel11))),
							LayoutRules::GameSessionPaintMenuScreenTextLineAnchorXStep2,
							LayoutRules::GameSessionPaintMenuScreenTextLineAnchorYStep7,
							20);
						const GameValue Graphics8 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
						const GameValue TextBuffer8 = Runtime.New(Kind::StringBuffer);

						const GameValue TextBuilder20 =
							Runtime.AppendText(TextBuffer8, Runtime.Intern(GameMessages::GameSessionPaintLabel9));
						const GameValue TextBuilder21 =
							Runtime.AppendNumber(TextBuilder20, IntMath::Add(Runtime.At(HitModifiers, 1), 100));
						Runtime.DrawTextLine(Graphics8,
							Runtime.FinishText(Runtime.AppendText(
								TextBuilder21, Runtime.Intern(GameMessages::GameCanvasDrawPlayTimeRewardsLabel11))),
							LayoutRules::GameSessionPaintMenuScreenTextLineAnchorXStep2,
							LayoutRules::GameSessionPaintMenuScreenTextLineAnchorYStep8,
							20);
						break;
					}
					case 22:
					{
						const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
						const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
						const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
						const GameValue MenuLayer =
							Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage));
						const GameValue DialogState = Runtime.Field(Self, FieldId::GameSessionDialogState);
						const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
						const GameValue UpgradeRows = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
						const GameValue HudValues = Runtime.Field(Self, FieldId::SessionTablesHudValues);
						const GameValue EquipmentOrder = Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder);
						const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
						const GameValue MenuSelection =
							Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage));
						const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
						const GameValue MenuTextEntry =
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionResourcesMenuText), 1), 0);
						const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
						GameCanvasLogic::DrawWeaponDetails(Runtime,
							Canvas,
							EquipmentImages,
							MenuLayer,
							DialogState,
							InventoryObject,
							UpgradeRows,
							HudValues,
							EquipmentOrder,
							MenuSelection,
							Hero,
							MenuTextEntry,
							ModelFrames,
							Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
						break;
					}
					case 23:
					{
						const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
						const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
						const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
						const GameValue MenuLayer =
							Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage));
						const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
						const GameValue ItemOrder = Runtime.Field(Self, FieldId::SessionTablesItemOrder);
						const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
						const GameValue MenuSelection =
							Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage));
						const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
						const GameValue MenuTextEntry =
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionResourcesMenuText), 1), 0);
						const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
						GameCanvasLogic::DrawConsumablePrompt(Runtime,
							Canvas,
							EquipmentImages,
							MenuLayer,
							InventoryObject,
							ItemOrder,
							MenuSelection,
							Inventory,
							MenuTextEntry,
							ModelFrames,
							Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
						break;
					}
					case 24:
					{
						const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
						const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
						const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
						const GameValue MenuLayout = Runtime.Field(Self, FieldId::SessionTablesMenuLayout);
						const GameValue DialogEvents = Runtime.Field(Self, FieldId::ProgressDataDialogEvents);
						const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
						const GameValue MenuSelection =
							Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage));
						const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
						const GameValue MenuTextEntry =
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionResourcesMenuText), 1), 0);
						const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
						GameCanvasLogic::DrawUnlockConditions(Runtime,
							Canvas,
							EquipmentImages,
							InventoryObject,
							MenuLayout,
							DialogEvents,
							MenuSelection,
							Hero,
							MenuTextEntry,
							ModelFrames,
							Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
						break;
					}
					case 25:
					{
						const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
						const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
						const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
						const GameValue MenuSpacing = Runtime.Field(Self, FieldId::SessionTablesMenuSpacing);
						const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
						const GameValue MenuSelection =
							Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage));
						const GameValue MenuTextEntry =
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionResourcesMenuText), 1), 0);
						const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
						GameCanvasLogic::DrawPlayTimeRewards(Runtime,
							Canvas,
							EquipmentImages,
							InventoryObject,
							MenuSpacing,
							MenuSelection,
							MenuTextEntry,
							ModelFrames,
							Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
						break;
					}
					default:
					{
						break;
					}
				}

				break;
			}
			case 12:
			{
				const GameValue InventoryChoices = Runtime.Field(Self, FieldId::SessionTablesInventoryChoices);

				switch (int(Runtime.At(InventoryChoices, Runtime.Field(Self, FieldId::GameSessionActivePage))))
				{
					case 27:
					{
						const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
						const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
						const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
						const GameValue DialogState = Runtime.Field(Self, FieldId::GameSessionDialogState);
						const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
						const GameValue StatChanges = Runtime.Field(Self, FieldId::SessionTablesStatChanges);
						const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
						const GameValue MenuLayer =
							Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage));
						const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
						const GameValue MenuSelection =
							Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage));
						const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
						const GameValue MenuTextEntry =
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionResourcesMenuText), 1), 0);
						const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
						GameCanvasLogic::DrawItemPanel(Runtime,
							Canvas,
							EquipmentImages,
							InventoryObject,
							DialogState,
							Inventory,
							StatChanges,
							MenuLayer,
							MenuSelection,
							Hero,
							MenuTextEntry,
							ModelFrames,
							Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
						break;
					}
					case 28:
					{
						const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
						const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
						const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
						const GameValue DialogState = Runtime.Field(Self, FieldId::GameSessionDialogState);
						const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
						const GameValue ItemChanges = Runtime.Field(Self, FieldId::SessionTablesItemChanges);
						const GameValue EquipmentMenuOrder =
							Runtime.Field(Self, FieldId::SessionTablesEquipmentMenuOrder);
						const GameValue UpgradeRows = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
						const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
						const GameValue MenuLayer =
							Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage));
						const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
						const GameValue MenuSelection =
							Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage));
						const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
						const GameValue MenuTextEntry =
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionResourcesMenuText), 1), 0);
						const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
						GameCanvasLogic::DrawSellDialog(Runtime,
							Canvas,
							EquipmentImages,
							InventoryObject,
							DialogState,
							Inventory,
							ItemChanges,
							EquipmentMenuOrder,
							UpgradeRows,
							MenuLayer,
							MenuSelection,
							Hero,
							MenuTextEntry,
							ModelFrames,
							Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
						break;
					}
					default:
					{
						break;
					}
				}

				break;
			}
			case 21:
			{
				const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
				const GameValue DialogText = Runtime.Field(Self, FieldId::SessionResourcesDialogText);
				const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 42);
				const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 43);
				const GameValue Counter3 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 65);
				const GameValue Counter4 = Counter2;
				const GameValue Canvas2 = Canvas;
				Runtime.SetBrushColor(
					Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics), RenderColors::RgbD0A460);
				const GameValue Graphics = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
				Runtime.SetBrushFont(Graphics, Runtime.At(Runtime.Field(Canvas2, FieldId::GameCanvasFonts), 0));
				Runtime.SetClip(Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics),
					0,
					0,
					LayoutRules::GameSessionPaintMenuScreenSetClipBoxWidth,
					LayoutRules::GameSessionPaintMenuScreenSetClipBoxHeight);
				const GameValue Graphics2 = Runtime.Static(Kind::GameCanvas, Shared::GameCanvasGraphics);
				const GameValue ScaledCounter = IntMath::ShiftRight(IntMath::Subtract(CanvasSize::Width, Counter3), 1);
				GameCanvasLogic::Render(Runtime,
					Graphics2,
					DialogText,
					RenderColors::RgbD0A460,
					ScaledCounter,
					Counter,
					Counter4,
					Counter3,
					Runtime.At(Runtime.Field(Canvas2, FieldId::GameCanvasFonts), 0));
				GameCanvasLogic::FillRectangle(Runtime,
					0,
					LayoutRules::GameSessionPaintMenuScreenFillRectangleY,
					LayoutRules::GameSessionPaintMenuScreenFillRectangleWidth,
					LayoutRules::GameSessionPaintMenuScreenFillRectangleHeight,
					RenderColors::Black);
				const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawEndingLabel7);
				GameCanvasLogic::DrawString(Runtime,
					Canvas2,
					Text,
					LayoutRules::GameSessionPaintMenuScreenStringLeft,
					LayoutRules::GameSessionPaintMenuScreenStringTop,
					17,
					RenderColors::White,
					Runtime.At(Runtime.Field(Canvas2, FieldId::GameCanvasFonts), 0));
				break;
			}
			case 28:
			{
				const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
				const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
				const GameValue UpgradeRows = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
				const GameValue HudValues = Runtime.Field(Self, FieldId::SessionTablesHudValues);
				const GameValue MenuLayout = Runtime.Field(Self, FieldId::SessionTablesMenuLayout);
				const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
				const GameValue DialogEvents = Runtime.Field(Self, FieldId::ProgressDataDialogEvents);
				const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
				const GameValue MenuLayer = Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage));
				const GameValue DialogState = Runtime.Field(Self, FieldId::GameSessionDialogState);
				const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
				const GameValue MenuSelection =
					Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage));
				const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
				const GameValue MenuTextEntry =
					Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionResourcesMenuText), 1), 0);
				const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
				GameCanvasLogic::DrawEnchantmentPanel(Runtime,
					Canvas,
					EquipmentImages,
					UpgradeRows,
					HudValues,
					MenuLayout,
					InventoryObject,
					DialogEvents,
					MenuLayer,
					DialogState,
					MenuSelection,
					Hero,
					MenuTextEntry,
					ModelFrames,
					Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
				break;
			}
			case 30:
			{
				const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
				GameCanvasLogic::DrawEnding(
					Runtime, Canvas, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 39));
				break;
			}
			case 31:
			{
				const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
				const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
				const GameValue RewardIndex = Runtime.Field(Self, FieldId::SessionTablesRewardIndex);
				const GameValue RewardProgress = Runtime.Field(Self, FieldId::SessionTablesRewardProgress);
				const GameValue RewardAmount = Runtime.Field(Self, FieldId::SessionTablesRewardAmount);
				const GameValue MenuLabels = Runtime.Field(Self, FieldId::SessionTablesMenuLabels);
				const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
				GameCanvasLogic::DrawEquipmentOptions(Runtime,
					Canvas,
					EquipmentImages,
					RewardIndex,
					RewardProgress,
					RewardAmount,
					MenuLabels,
					ModelFrames,
					Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
				break;
			}
			case 32:
			{
				const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
				const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
				const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
				const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
				const GameValue MenuLayer = Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage));
				const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
				const GameValue MenuSelection =
					Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage));
				const GameValue HelpText = Runtime.Field(Self, FieldId::SessionTablesHelpText);
				const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 66);
				const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 67);
				const GameValue LinesPerPage = Runtime.Field(Self, FieldId::SessionTablesLinesPerPage);
				const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
				GameCanvasLogic::DrawBossList(Runtime,
					Canvas,
					EquipmentImages,
					InventoryObject,
					MenuLayer,
					MenuSelection,
					HelpText,
					Counter,
					Counter2,
					LinesPerPage,
					ModelFrames,
					Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
				break;
			}
			default:
			{
				break;
			}
		}
	}
}

void GameSessionLogic::PaintStageMap(Engine& Runtime, GameValue Self)
{
	const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
	const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
	const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
	const GameValue InteractionData = Runtime.Field(Self, FieldId::SessionTablesInteractionData);
	const GameValue PlayerLocations = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
	const GameValue StageIndexEntry =
		Runtime.At(PlayerLocations, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
	const GameValue CameraBounds = Runtime.Field(Self, FieldId::ProgressDataCameraBounds);
	const GameValue StageIndexEntry2 =
		Runtime.At(CameraBounds, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
	const GameValue StageRecords = Runtime.Field(Self, FieldId::ProgressDataStageRecords);
	const GameValue StageIndexEntry3 =
		Runtime.At(StageRecords, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
	const GameValue ActorRoles = Runtime.Field(Self, FieldId::ProgressDataActorRoles);
	const GameValue WorldX = Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
	const GameValue PlayerLocations2 = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
	const GameValue StageIndexEntry4 =
		Runtime.At(PlayerLocations2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
	const GameValue AdjustedWorldX = IntMath::Add(WorldX,
		IntMath::Multiply(
			Runtime.At(StageIndexEntry4,
				IntMath::Add(IntMath::ShiftLeft(Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 2), 1)),
			CanvasSize::Width));
	const GameValue WorldY = Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY);
	const GameValue PlayerLocations3 = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
	const GameValue StageIndexEntry5 =
		Runtime.At(PlayerLocations3, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
	const GameValue AdjustedWorldY = IntMath::Add(WorldY,
		IntMath::Multiply(
			Runtime.At(StageIndexEntry5,
				IntMath::Add(IntMath::ShiftLeft(Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 2), 2)),
			CanvasSize::Height));
	const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 17);
	const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 18);
	const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
	GameCanvasLogic::DrawExplorationMap(Runtime,
		Canvas,
		EquipmentImages,
		1,
		InventoryObject,
		InteractionData,
		StageIndexEntry,
		StageIndexEntry2,
		StageIndexEntry3,
		ActorRoles,
		AdjustedWorldX,
		AdjustedWorldY,
		Counter,
		Counter2,
		ModelFrames,
		Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
	const GameValue EquipmentImages2 = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
	const GameValue DefeatStateEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2);
	GameCanvasLogic::DrawCenteredImage(Runtime,
		EquipmentImages2,
		DefeatStateEntry,
		Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3));
}

void GameSessionLogic::PaintStageMessage(Engine& Runtime, GameValue Self)
{
	const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
	const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
	const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
	const GameValue ModelFrameGroups = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);

	const GameValue EquipmentImageEntry = Runtime.At(EquipmentImages, 49);
	const GameValue ModelFrameGroupEntry = Runtime.At(Runtime.At(ModelFrameGroups, 49), 3);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Canvas,
		EquipmentImageEntry,
		ModelFrameGroupEntry,
		0,
		CanvasSize::Height,
		Runtime.At(ModelFrames, 49),
		1,
		0,
		0,
		0,
		0,
		CanvasSize::Width,
		LayoutRules::GameSessionPaintStageMessageSpritePartsHeight);
	const GameValue Text = Runtime.Intern(GameMessages::GameSessionPaintLabel25);
	GameCanvasLogic::DrawString(Runtime,
		Canvas,
		Text,
		LayoutRules::GameSessionPaintStageMessageStringLeft,
		LayoutRules::GameSessionPaintStageMessageStringTop,
		17,
		RenderColors::RgbFDFFCA,
		Runtime.At(Runtime.Field(Canvas, FieldId::GameCanvasFonts), 0));
	const GameValue Text4 = Runtime.Intern(GameMessages::GameSessionPaintLabel26);
	GameCanvasLogic::DrawString(Runtime,
		Canvas,
		Text4,
		LayoutRules::GameSessionPaintStageMessageStringLeft,
		LayoutRules::GameSessionPaintStageMessageStringTopStep2,
		17,
		RenderColors::RgbFDFFCA,
		Runtime.At(Runtime.Field(Canvas, FieldId::GameCanvasFonts), 0));
	GameCanvasLogic::DrawRectangle(Runtime,
		LayoutRules::GameSessionPaintStageMessageRectangleX,
		LayoutRules::GameSessionPaintStageMessageRectangleY,
		LayoutRules::GameSessionPaintStageMessageRectangleWidth,
		LayoutRules::GameSessionPaintStageMessageRectangleHeight,
		RenderColors::RgbFDFFCA);
}

void GameSessionLogic::PaintTrainingStage(Engine& Runtime, GameValue Self)
{
	if (Runtime.Field(Self, FieldId::GameSessionStageModel) != 0)
	{
		const GameValue ScreenLayouts = Runtime.Field(Self, FieldId::SessionResourcesScreenLayouts);
		const GameValue StageModelEntry = Runtime.At(ScreenLayouts,
			IntMath::Subtract(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionStageModel), FieldId::StageDataModelIndex), 44));
		GameCanvasLogic::FillRectangle(Runtime,
			0,
			0,
			LayoutRules::GameSessionPaintTrainingStageFillRectangleWidth,
			LayoutRules::GameSessionPaintTrainingStageFillRectangleHeight,
			Runtime.At(
				Runtime.At(StageModelEntry, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 99)), 0));
		GameSessionLogic::DrawObjectParts(Runtime,
			Self,
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionStageModel), FieldId::StageDataItemRows), 1),
			LayoutRules::GameSessionPaintTrainingStageObjectPartsOffsetX,
			LayoutRules::GameSessionPaintTrainingStageObjectPartsOffsetY);
		GameSessionLogic::DrawObjectParts(Runtime,
			Self,
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionStageModel), FieldId::StageDataItemRows), 0),
			LayoutRules::GameSessionPaintTrainingStageObjectPartsOffsetX,
			LayoutRules::GameSessionPaintTrainingStageObjectPartsOffsetY);

		for (GameValue Index = 2;
			Index < Runtime.Length(
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionStageModel), FieldId::StageDataItemRows));
			Index = IntMath::Add(Index, 1))
		{
			if (Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionStageModel),
										  FieldId::StageDataItemRows),
							   Index),
					11) == 0)
			{
				GameSessionLogic::DrawObjectParts(Runtime,
					Self,
					Runtime.At(
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionStageModel), FieldId::StageDataItemRows),
						Index),
					0,
					0);
			}
		}
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 1) == 1)
	{
		GameCanvasLogic::FillRectangle(Runtime,
			0,
			0,
			LayoutRules::GameSessionPaintTrainingStageFillRectangleWidth,
			LayoutRules::GameSessionPaintTrainingStageFillRectangleHeight,
			RenderColors::White);
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 1, int16_t(0));
	}

	const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 10);

	if (Counter < Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 11))
	{
		const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
		Runtime.SetAt(Counters, 10, int16_t(int16_t(IntMath::Add(Runtime.At(Counters, 10), 2))));
		const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 10);

		if (Counter2 > Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 11))
		{
			const GameValue Counters2 = Runtime.Field(Self, FieldId::SessionTablesCounters);
			Runtime.SetAt(Counters2, 10, int16_t(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 11)));
		}
	}

	const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
	const GameValue ArrowModel = Runtime.Field(Self, FieldId::GameSessionArrowModel);
	const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
	const GameValue Counter3 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 47);
	const GameValue Counter4 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 68);
	const GameValue MessageValueEntry = Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0);
	const GameValue MapObjects = Runtime.Field(Self, FieldId::ProgressDataMapObjects);
	const GameValue MenuText = Runtime.Field(Self, FieldId::SessionResourcesMenuText);
	const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
	const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
	GameCanvasLogic::DrawTrainingAreas(Runtime,
		Canvas,
		ArrowModel,
		InventoryObject,
		Counter3,
		Counter4,
		MessageValueEntry,
		MapObjects,
		MenuText,
		EquipmentImages,
		ModelFrames,
		Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups));
	const GameValue ScreenLayouts2 = Runtime.Field(Self, FieldId::SessionResourcesScreenLayouts);
	const GameValue StageModelEntry2 = Runtime.At(ScreenLayouts2,
		IntMath::Subtract(
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionStageModel), FieldId::StageDataModelIndex), 44));

	if (Runtime.At(
			Runtime.At(StageModelEntry2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 99)), 1) == 1)
	{
		GameCanvasLogic::DrawScreenOverlay(
			Runtime, RenderColors::Rgb000080, RenderColors::RgbCDAE6A, 0, 0, CanvasSize::Width, CanvasSize::Height, 0);
	}

	GameSessionLogic::DrawTimedOverlay(Runtime, Self);
	GameCanvasLogic::FillRectangle(Runtime,
		0,
		0,
		LayoutRules::GameSessionPaintTrainingStageFillRectangleWidth,
		Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 10),
		RenderColors::Black);
	const GameValue CounterEntry2 =
		IntMath::Subtract(CanvasSize::Height, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 10));
	GameCanvasLogic::FillRectangle(Runtime,
		0,
		CounterEntry2,
		LayoutRules::GameSessionPaintTrainingStageFillRectangleWidth,
		Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 10),
		RenderColors::Black);

	if (Runtime.Field(Runtime.Field(Self, FieldId::GameSessionStageModel), FieldId::StageDataModelIndex) == 49 &&
		Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 74) == 0)
	{
		const GameValue Canvas2 = Runtime.Field(Self, FieldId::GameSessionCanvas);
		const GameValue Text = Runtime.Intern(GameMessages::GameCanvasDrawEndingLabel7);
		const GameValue AdjustedCanvas =
			IntMath::Subtract(CanvasSize::Height, Runtime.Field(Canvas2, FieldId::GameCanvasLineHeight));
		GameCanvasLogic::DrawString(Runtime,
			Canvas2,
			Text,
			LayoutRules::GameSessionPaintTrainingStageStringLeft,
			AdjustedCanvas,
			17,
			RenderColors::White,
			Runtime.At(Runtime.Field(Canvas2, FieldId::GameCanvasFonts), 0));
	}
}
