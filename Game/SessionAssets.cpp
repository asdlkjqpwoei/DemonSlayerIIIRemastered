#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

void GameSessionLogic::LoadArrowData(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::SessionResourcesArrowFrames) == 0)
	{
		Runtime.SetField(Self,
			FieldId::SessionResourcesArrowFrames,
			DrawingContextLogic::LoadByteGroups(Runtime, Runtime.Intern(ResourceNames::PathDataDataArrowMid)));
	}

	const GameValue LoadArrowDataRow = Runtime.LoadTable(GameTables::GameSessionLoadArrowDataRow);

	for (GameValue Index = 0; Index < 3; Index = IntMath::Add(Index, 1))
	{
		const GameValue ArrowFrames = Runtime.Field(Self, FieldId::SessionResourcesArrowFrames);
		const GameValue StageIndexEntry =
			Runtime.At(ArrowFrames, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

		if (Index <
			Runtime.Length(Runtime.At(StageIndexEntry, Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex))))
		{
			const GameValue ArrowModel = Runtime.Field(Self, FieldId::GameSessionArrowModel);
			const GameValue ArrowFrames2 = Runtime.Field(Self, FieldId::SessionResourcesArrowFrames);
			const GameValue StageIndexEntry2 =
				Runtime.At(ArrowFrames2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			const GameValue LocationIndexEntry = Runtime.At(LoadArrowDataRow,
				Runtime.At(Runtime.At(Runtime.At(StageIndexEntry2,
										  Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex)),
							   Index),
					2));
			const GameValue ArrowFrames3 = Runtime.Field(Self, FieldId::SessionResourcesArrowFrames);
			const GameValue StageIndexEntry3 =
				Runtime.At(ArrowFrames3, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			const GameValue LocationIndexEntry2 = IntMath::Multiply(
				Runtime.At(Runtime.At(Runtime.At(StageIndexEntry3,
										  Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex)),
							   Index),
					0),
				20);
			const GameValue ArrowFrames4 = Runtime.Field(Self, FieldId::SessionResourcesArrowFrames);
			const GameValue StageIndexEntry4 =
				Runtime.At(ArrowFrames4, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			GameSessionLogic::ConfigureStageObject(Runtime,
				Self,
				ArrowModel,
				Index,
				LocationIndexEntry,
				LocationIndexEntry2,
				IntMath::Multiply(
					Runtime.At(Runtime.At(Runtime.At(StageIndexEntry4,
											  Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex)),
								   Index),
						1),
					20),
				1,
				26,
				1,
				1,
				-1,
				0,
				0);
		}
		else
		{
			GameSessionLogic::ConfigureStageObject(Runtime,
				Self,
				Runtime.Field(Self, FieldId::GameSessionArrowModel),
				Index,
				0,
				0,
				0,
				1,
				26,
				1,
				0,
				-1,
				0,
				0);
		}
	}

	Runtime.SetField(Self, FieldId::SessionResourcesArrowFrames, 0);
}

void GameSessionLogic::LoadMap(Engine& Runtime, GameValue Self, GameValue MapIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Bytes = Runtime.Array(Kind::ArrayOfByte, 4);
	GameValue Index = -1;
	GameValue Index2 = -1;
	GameValue Index3 = -1;
	GameValue Index4 = -1;

	try
	{
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder = Runtime.AppendNumber(
			Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathDataMapMap)), MapIndex);
		const GameValue Text =
			Runtime.FinishText(Runtime.AppendText(TextBuilder, Runtime.Intern(ResourceNames::PathMid)));
		const GameValue Stream = Runtime.OpenResource(Runtime.New(Kind::Class), Text);
		const GameValue InputStream = Runtime.New(Kind::DataInputStream);
		Runtime.AttachStream(InputStream, Stream);
		static_cast<void>(Runtime.SkipBytes(InputStream, 6));
		const GameValue DecodedByte = Runtime.ReadByte(InputStream);
		const GameValue Bytes2 = Runtime.Array(Kind::ArrayOfByte, DecodedByte);
		static_cast<void>(Runtime.ReadAvailable(InputStream, Bytes2));
		const GameValue MapChecksum = int8_t(int32_t(DrawingContextLogic::MapChecksum(Runtime, Bytes2)));
		static_cast<void>(Runtime.ReadAvailable(InputStream, Bytes2));
		const GameValue MapChecksum2 = int32_t(DrawingContextLogic::MapChecksum(Runtime, Bytes2));
		static_cast<void>(Runtime.ReadAvailable(InputStream, Bytes2));
		const GameValue MapChecksum3 = int32_t(DrawingContextLogic::MapChecksum(Runtime, Bytes2));
		Runtime.SetField(Self,
			FieldId::AnimationLibraryMapWidth,
			IntMath::Multiply(MapChecksum2, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth)));
		Runtime.SetField(Self,
			FieldId::AnimationLibraryMapHeight,
			IntMath::Multiply(MapChecksum3, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight)));
		Runtime.SetField(Self, FieldId::GameSessionLayerRows, Runtime.Array(Kind::ArrayOfObject, 2));
		Runtime.SetField(Self, FieldId::GameSessionLayerIndices, Runtime.Matrix(Kind::ArrayOfInt, {2, 2}));
		Runtime.SetField(
			Self, FieldId::GameSessionTerrain, Runtime.Matrix(Kind::ArrayOfShort, {1, MapChecksum2, MapChecksum3}));
		Runtime.SetField(Self, FieldId::GameSessionMapRows, Runtime.Array(Kind::ArrayOfObject, 1));
		Runtime.SetField(Self, FieldId::GameSessionTileRows, Runtime.Array(Kind::ArrayOfObject, 3));
		Runtime.SetField(Self, FieldId::GameSessionObjectDefinitions, Runtime.Array(Kind::ArrayOfObject, 1));
		GameSessionLogic::LoadObjectTables(Runtime, Self);
		static_cast<void>(Runtime.ReadAvailable(Stream, Bytes2));
		GameValue Index5 = int16_t(int32_t(DrawingContextLogic::MapChecksum(Runtime, Bytes2)));
		GameValue Index6 = 0;

		GameValue LoadMapSelection = 0;

		while (Index6 < MapChecksum)
		{
			if (Index5 < -1)
			{
				const GameValue DecodedByte2 = Runtime.ReadByte(InputStream);
				GameValue Index7 = 0;
				static_cast<void>(Runtime.ReadAvailable(Stream, Bytes));
				const GameValue MapChecksum4 = int32_t(DrawingContextLogic::MapChecksum(Runtime, Bytes));
				static_cast<void>(Runtime.ReadAvailable(Stream, Bytes2));
				Index5 = int16_t(int32_t(DrawingContextLogic::MapChecksum(Runtime, Bytes2)));

				switch (int(DecodedByte2))
				{
					case 0:
					{
						const GameValue LayerRows = Runtime.Field(Self, FieldId::GameSessionLayerRows);
						const GameValue Index8 = int8_t(IntMath::Add(Index3, 1));
						Index3 = Index8;
						Runtime.SetAt(
							LayerRows, Index8, Runtime.Array(Kind::ArrayOfShort, IntMath::Multiply(MapChecksum4, 3)));
						break;
					}
					case 1:
					{
						const GameValue TileRows = Runtime.Field(Self, FieldId::GameSessionTileRows);
						const GameValue Index8 = int8_t(IntMath::Add(Index2, 1));
						Index2 = Index8;
						Runtime.SetAt(
							TileRows, Index8, Runtime.Array(Kind::ArrayOfShort, IntMath::Multiply(MapChecksum4, 3)));
						break;
					}
					case 2:
					{
						break;
					}
					default:
					{
						break;
					}
					case 3:
					{
						const GameValue MapRows = Runtime.Field(Self, FieldId::GameSessionMapRows);
						const GameValue Index8 = int8_t(IntMath::Add(Index, 1));
						Index = Index8;
						Runtime.SetAt(
							MapRows, Index8, Runtime.Array(Kind::ArrayOfShort, IntMath::Multiply(MapChecksum4, 3)));
						break;
					}
					case 4:
					{
						const GameValue ObjectDefinitions = Runtime.Field(Self, FieldId::GameSessionObjectDefinitions);
						const GameValue Index8 = int8_t(IntMath::Add(Index4, 1));
						Index4 = Index8;
						Runtime.SetAt(ObjectDefinitions,
							Index8,
							Runtime.Array(Kind::ArrayOfShort, IntMath::Multiply(MapChecksum4, 3)));
						break;
					}
					case 5:
					{
						Runtime.SetField(
							Self, FieldId::GameSessionMapActors, Runtime.Array(Kind::ArrayOfObject, MapChecksum4));
						break;
					}
					case 6:
					{
						Runtime.SetField(
							Self, FieldId::GameSessionMapDecorations, Runtime.Array(Kind::ArrayOfObject, MapChecksum4));
						break;
					}
					case 7:
					{
						const GameValue PlayerLocations = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
						const GameValue StageIndexEntry =
							Runtime.At(PlayerLocations, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

						if (Runtime.At(StageIndexEntry,
								IntMath::Add(
									IntMath::ShiftLeft(Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 2),
									3)) == 0)
						{
							Runtime.SetField(
								Self, FieldId::GameSessionEnemies, Runtime.Array(Kind::ArrayOfObject, MapChecksum4));
						}

						break;
					}
					case 8:
					{
						const GameValue PlayerLocations = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
						const GameValue StageIndexEntry =
							Runtime.At(PlayerLocations, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

						if (Runtime.At(StageIndexEntry,
								IntMath::Add(
									IntMath::ShiftLeft(Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 2),
									3)) == 1)
						{
							Runtime.SetField(
								Self, FieldId::GameSessionEnemies, Runtime.Array(Kind::ArrayOfObject, MapChecksum4));
						}

						break;
					}
					case 9:
					{
						const GameValue PlayerLocations = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
						const GameValue StageIndexEntry =
							Runtime.At(PlayerLocations, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

						if (Runtime.At(StageIndexEntry,
								IntMath::Add(
									IntMath::ShiftLeft(Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 2),
									3)) == 2)
						{
							Runtime.SetField(
								Self, FieldId::GameSessionEnemies, Runtime.Array(Kind::ArrayOfObject, MapChecksum4));
						}

						break;
					}
					case 10:
					{
						Runtime.SetField(
							Self, FieldId::GameSessionMapObjects, Runtime.Array(Kind::ArrayOfObject, MapChecksum4));
						break;
					}
				}

				while (Index5 >= 0)
				{
					static_cast<void>(Runtime.ReadAvailable(Stream, Bytes2));
					const GameValue Index8 = int16_t(int32_t(DrawingContextLogic::MapChecksum(Runtime, Bytes2)));

					switch (int(DecodedByte2))
					{
						case 0:
						{
							const GameValue LayerRowEntry =
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerRows), Index3);
							const GameValue Index9 = Index7;
							const GameValue ShortValue = int16_t(IntMath::Add(Index7, 1));
							Runtime.SetAt(LayerRowEntry, Index9, int16_t(Index5));
							const GameValue LayerRowEntry2 =
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerRows), Index3);
							const GameValue ShortValue5 = ShortValue;
							const GameValue ShortValue3 = int16_t(IntMath::Add(ShortValue, 1));
							Runtime.SetAt(LayerRowEntry2, ShortValue5, int16_t(Index8));
							static_cast<void>(Runtime.ReadAvailable(Stream, Bytes));
							const GameValue LayerRowEntry3 =
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerRows), Index3);
							const GameValue ShortValue32 = ShortValue3;
							Index7 = int16_t(IntMath::Add(ShortValue3, 1));
							Runtime.SetAt(LayerRowEntry3,
								ShortValue32,
								int16_t(int16_t(int32_t(DrawingContextLogic::MapChecksum(Runtime, Bytes)))));
							break;
						}
						case 1:
						{
							const GameValue TileRowEntry =
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionTileRows), Index2);
							const GameValue Index9 = Index7;
							const GameValue ShortValue = int16_t(IntMath::Add(Index7, 1));
							Runtime.SetAt(TileRowEntry, Index9, int16_t(Index5));
							const GameValue TileRowEntry2 =
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionTileRows), Index2);
							const GameValue ShortValue5 = ShortValue;
							const GameValue ShortValue3 = int16_t(IntMath::Add(ShortValue, 1));
							Runtime.SetAt(TileRowEntry2, ShortValue5, int16_t(Index8));
							static_cast<void>(Runtime.ReadAvailable(Stream, Bytes));
							const GameValue TileRowEntry3 =
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionTileRows), Index2);
							const GameValue ShortValue32 = ShortValue3;
							Index7 = int16_t(IntMath::Add(ShortValue3, 1));
							Runtime.SetAt(TileRowEntry3,
								ShortValue32,
								int16_t(int16_t(int32_t(DrawingContextLogic::MapChecksum(Runtime, Bytes)))));
							break;
						}
						case 2:
						{
							static_cast<void>(Runtime.ReadAvailable(Stream, Bytes));
							const GameValue TerrainEntry =
								Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionTerrain), 0), Index5);
							Runtime.SetAt(TerrainEntry,
								Index8,
								int16_t(int16_t(int32_t(DrawingContextLogic::MapChecksum(Runtime, Bytes)))));
							break;
						}
						case 3:
						{
							static_cast<void>(Runtime.ReadAvailable(Stream, Bytes));
							const GameValue MapRowEntry =
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapRows), Index);
							const GameValue Index9 = Index7;
							const GameValue ShortValue = int16_t(IntMath::Add(Index7, 1));
							Runtime.SetAt(MapRowEntry, Index9, int16_t(Index5));
							const GameValue MapRowEntry2 =
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapRows), Index);
							const GameValue ShortValue5 = ShortValue;
							const GameValue ShortValue3 = int16_t(IntMath::Add(ShortValue, 1));
							Runtime.SetAt(MapRowEntry2, ShortValue5, int16_t(Index8));
							const GameValue MapRowEntry3 =
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapRows), Index);
							const GameValue ShortValue32 = ShortValue3;
							Index7 = int16_t(IntMath::Add(ShortValue3, 1));
							Runtime.SetAt(MapRowEntry3,
								ShortValue32,
								int16_t(int16_t(int32_t(DrawingContextLogic::MapChecksum(Runtime, Bytes)))));
							break;
						}
						case 4:
						{
							static_cast<void>(Runtime.ReadAvailable(Stream, Bytes));
							const GameValue ObjectDefinitionEntry =
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionObjectDefinitions), Index4);
							const GameValue Index9 = Index7;
							const GameValue ShortValue = int16_t(IntMath::Add(Index7, 1));
							Runtime.SetAt(ObjectDefinitionEntry, Index9, int16_t(Index5));
							const GameValue ObjectDefinitionEntry2 =
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionObjectDefinitions), Index4);
							const GameValue ShortValue5 = ShortValue;
							const GameValue ShortValue3 = int16_t(IntMath::Add(ShortValue, 1));
							Runtime.SetAt(ObjectDefinitionEntry2, ShortValue5, int16_t(Index8));
							const GameValue ObjectDefinitionEntry3 =
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionObjectDefinitions), Index4);
							const GameValue ShortValue32 = ShortValue3;
							Index7 = int16_t(IntMath::Add(ShortValue3, 1));
							Runtime.SetAt(ObjectDefinitionEntry3,
								ShortValue32,
								int16_t(int16_t(int32_t(DrawingContextLogic::MapChecksum(Runtime, Bytes)))));
							break;
						}
						case 5:
						{
							static_cast<void>(Runtime.ReadAvailable(Stream, Bytes));
							const GameValue MapData = Runtime.Field(Self, FieldId::SessionResourcesMapData);
							const GameValue StageIndexEntry2 =
								Runtime.At(MapData, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

							if (Runtime.At(Runtime.At(StageIndexEntry2,
											   Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex)),
									Index7) == 0)
							{
								const GameValue MapActors = Runtime.Field(Self, FieldId::GameSessionMapActors);
								const GameValue BattleActor = Runtime.New(Kind::BattleActor);
								BattleActorLogic::InitializeBattleActor(Runtime, BattleActor);
								Runtime.SetAt(MapActors, Index7, BattleActor);
								const GameValue MapActorEntry =
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapActors), Index7);
								Runtime.SetField(MapActorEntry,
									FieldId::StageDataItemRows,
									Runtime.Matrix(Kind::ArrayOfInt, {1, 12}));
								const GameValue AdjustedBytes = IntMath::Subtract(
									IntMath::ShiftRight(int32_t(DrawingContextLogic::MapChecksum(Runtime, Bytes)), 3),
									9);
								const GameValue MapActorEntry2 =
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapActors), Index7);
								const GameValue MapRecordEntry = Runtime.At(
									Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMapRecords), AdjustedBytes), 0);
								Runtime.SetField(MapActorEntry2,
									FieldId::StageDataModelParameter,
									Runtime.At(MapRecordEntry,
										GameSessionLogic::ChooseWeightedIndex(Runtime,
											Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMapRecords),
														   AdjustedBytes),
												1))));
								Runtime.SetField(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapActors), Index7),
									FieldId::StageDataModelIndex,
									28);
								const GameValue MapActorEntry3 =
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapActors), Index7);
								const GameValue ActorIds = Runtime.Field(Self, FieldId::ProgressDataActorIds);
								GameSessionLogic::SetObjectAction(Runtime,
									Self,
									MapActorEntry3,
									Runtime.At(ActorIds,
										Runtime.Field(
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapActors), Index7),
											FieldId::StageDataModelParameter)),
									0);
								const GameValue MapActorEntry4 =
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapActors), Index7);
								const GameValue ScaledIndex =
									IntMath::Multiply(Index5, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth));
								BattleActorLogic::SetWorldPosition(Runtime,
									MapActorEntry4,
									ScaledIndex,
									IntMath::Multiply(
										Index8, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight)));
								Runtime.SetField(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapActors), Index7),
									FieldId::StageDataModelVariant,
									1);
								const GameValue MapActorEntry5 = Runtime.Field(
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapActors), Index7),
									FieldId::StageDataPoseValues);
								const GameValue AnimationGroups =
									Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
								const GameValue AnimationTables = Runtime.At(AnimationGroups,
									Runtime.Field(
										Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapActors), Index7),
										FieldId::StageDataModelIndex));
								const GameValue AnimationTable = Runtime.At(AnimationTables,
									Runtime.At(
										Runtime.Field(
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapActors), Index7),
											FieldId::StageDataActionState),
										0));
								Runtime.SetAt(MapActorEntry5,
									0,
									int16_t(Runtime.At(
										Runtime.At(AnimationTable,
											Runtime.Field(
												Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapActors), Index7),
												FieldId::StageDataFrameIndex)),
										1)));
								GameSessionLogic::ConfigureStageObject(Runtime,
									Self,
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapActors), Index7),
									0,
									58,
									0,
									0,
									1,
									26,
									0,
									1,
									-1,
									1,
									0);
								const GameValue MapActorEntry6 =
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapActors), Index7);
								BattleActorLogic::ReadActorStats(Runtime,
									MapActorEntry6,
									Runtime.Field(Self, FieldId::SessionTablesActorStats),
									0,
									4,
									0);
							}

							Index7 = int16_t(IntMath::Add(Index7, 1));
							break;
						}
						case 6:
						{
							static_cast<void>(Runtime.ReadAvailable(Stream, Bytes));
							const GameValue Index9 = Index7;
							Index7 = int16_t(IntMath::Add(Index7, 1));
							const GameValue AdjustedBytes = IntMath::Subtract(
								IntMath::ShiftRight(int32_t(DrawingContextLogic::MapChecksum(Runtime, Bytes)), 3), 13);

							if (Runtime.Length(Runtime.Field(Self, FieldId::GameSessionMapDecorations)) > 0)
							{
								const GameValue LoadMapCells = Runtime.LoadTable(GameTables::GameSessionLoadMapCells);

								GameSessionLogic::LoadActorActions(
									Runtime, Self, Runtime.At(LoadMapCells, AdjustedBytes));
								GameSessionLogic::LoadRoleImages(
									Runtime, Self, Runtime.At(LoadMapCells, AdjustedBytes));

								if (Runtime.At(LoadMapCells, AdjustedBytes) == 42 &&
									Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 21) == 1)
								{
									const GameValue MapDecorations =
										Runtime.Field(Self, FieldId::GameSessionMapDecorations);
									const GameValue LoadMapCells2Entry = Runtime.At(LoadMapCells, AdjustedBytes);
									const GameValue ScaledIndex = IntMath::Multiply(
										Index5, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth));
									Runtime.SetAt(MapDecorations,
										Index9,
										GameSessionLogic::CreateStageData(Runtime,
											Self,
											LoadMapCells2Entry,
											ScaledIndex,
											IntMath::Multiply(
												Index8, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight)),
											1,
											0,
											1));
								}
								else
								{
									const GameValue MapDecorations =
										Runtime.Field(Self, FieldId::GameSessionMapDecorations);
									const GameValue LoadMapCells2Entry = Runtime.At(LoadMapCells, AdjustedBytes);
									const GameValue ScaledIndex = IntMath::Multiply(
										Index5, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth));
									Runtime.SetAt(MapDecorations,
										Index9,
										GameSessionLogic::CreateStageData(Runtime,
											Self,
											LoadMapCells2Entry,
											ScaledIndex,
											IntMath::Multiply(
												Index8, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight)),
											0,
											0,
											1));
								}
							}

							break;
						}
						case 7:
						{
							static_cast<void>(Runtime.ReadAvailable(Stream, Bytes));
							const GameValue PlayerLocations = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
							const GameValue StageIndexEntry =
								Runtime.At(PlayerLocations, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

							if (Runtime.At(StageIndexEntry,
									IntMath::Add(IntMath::ShiftLeft(
													 Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 2),
										3)) == 0)
							{
								const GameValue Index9 = Index7;
								Index7 = int16_t(IntMath::Add(Index7, 1));
								GameSessionLogic::SpawnEnemyGroup(Runtime,
									Self,
									Index9,
									Index5,
									Index8,
									IntMath::Add(IntMath::Subtract(
													 IntMath::ShiftRight(
														 int32_t(DrawingContextLogic::MapChecksum(Runtime, Bytes)), 3),
													 18),
										1));
							}

							break;
						}
						case 8:
						{
							static_cast<void>(Runtime.ReadAvailable(Stream, Bytes));
							const GameValue PlayerLocations = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
							const GameValue StageIndexEntry =
								Runtime.At(PlayerLocations, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

							if (Runtime.At(StageIndexEntry,
									IntMath::Add(IntMath::ShiftLeft(
													 Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 2),
										3)) == 1)
							{
								const GameValue Index9 = Index7;
								Index7 = int16_t(IntMath::Add(Index7, 1));
								GameSessionLogic::SpawnEnemyGroup(Runtime,
									Self,
									Index9,
									Index5,
									Index8,
									IntMath::Add(IntMath::Subtract(
													 IntMath::ShiftRight(
														 int32_t(DrawingContextLogic::MapChecksum(Runtime, Bytes)), 3),
													 18),
										1));
							}

							break;
						}
						case 9:
						{
							static_cast<void>(Runtime.ReadAvailable(Stream, Bytes));
							const GameValue PlayerLocations = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
							const GameValue StageIndexEntry =
								Runtime.At(PlayerLocations, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

							if (Runtime.At(StageIndexEntry,
									IntMath::Add(IntMath::ShiftLeft(
													 Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 2),
										3)) == 2)
							{
								const GameValue Index9 = Index7;
								Index7 = int16_t(IntMath::Add(Index7, 1));
								GameSessionLogic::SpawnEnemyGroup(Runtime,
									Self,
									Index9,
									Index5,
									Index8,
									IntMath::Add(IntMath::Subtract(
													 IntMath::ShiftRight(
														 int32_t(DrawingContextLogic::MapChecksum(Runtime, Bytes)), 3),
													 18),
										1));
							}

							break;
						}
						case 10:
						{
							static_cast<void>(Runtime.ReadAvailable(Stream, Bytes));
							const GameValue Index9 = Index7;
							Index7 = int16_t(IntMath::Add(Index7, 1));
							const GameValue AdjustedBytes = IntMath::Add(
								IntMath::Subtract(
									IntMath::ShiftRight(int32_t(DrawingContextLogic::MapChecksum(Runtime, Bytes)), 3),
									29),
								1);

							if (Runtime.Length(Runtime.Field(Self, FieldId::GameSessionMapObjects)) > 0)
							{
								GameSessionLogic::LoadActorActions(Runtime, Self, 37);
								GameSessionLogic::LoadRoleImages(Runtime, Self, 37);

								if (Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataProgressFlags),
												   AdjustedBytes),
										0) == 1)
								{
									LoadMapSelection = 3;
								}
								else
								{
									LoadMapSelection =
										Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataProgressFlags),
													   AdjustedBytes),
											1) == 1;
								}

								const GameValue MapObjects = Runtime.Field(Self, FieldId::GameSessionMapObjects);
								const GameValue ScaledIndex =
									IntMath::Multiply(Index5, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth));
								Runtime.SetAt(MapObjects,
									Index9,
									GameSessionLogic::CreateStageData(Runtime,
										Self,
										37,
										ScaledIndex,
										IntMath::Multiply(
											Index8, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight)),
										LoadMapSelection,
										0,
										1));
								const GameValue MapObjectEntry =
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), Index9);
								Runtime.SetField(
									MapObjectEntry, FieldId::StageDataMapObjectType, int8_t(AdjustedBytes));
							}

							break;
						}
						default:
						{
							static_cast<void>(Runtime.ReadAvailable(Stream, Bytes));
							break;
						}
					}

					static_cast<void>(Runtime.ReadAvailable(Stream, Bytes2));
					Index5 = int16_t(int32_t(DrawingContextLogic::MapChecksum(Runtime, Bytes2)));
				}
			}

			Index6 = IntMath::Add(Index6, 1);
		}

		return;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		return;
	}
}

void GameSessionLogic::LoadRoleImages(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue LoadRoleImagesCells = Runtime.LoadTable(GameTables::GameSessionLoadRoleImagesCells);

	const GameValue RoleImageIndiceEntry =
		Runtime.At(Runtime.Field(Self, FieldId::SessionTablesRoleImageIndices), Index);

	if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), Index) == 0)
	{
		const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
		Runtime.SetAt(
			EquipmentImages, Index, Runtime.Array(Kind::ArrayOfObject, Runtime.At(LoadRoleImagesCells, Index)));
	}

	if (Index >= 44 && Index <= 48)
	{
		if (Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), Index), 0) != 0)
		{
			return;
		}

		if (Runtime.At(LoadRoleImagesCells, Index) <= 0)
		{
			return;
		}

		const GameValue LoadRoleImagesRows = Runtime.Array(Kind::ArrayOfObject, 5);
		const GameValue LoadRoleImagesCells3 = Runtime.LoadTable(GameTables::GameSessionLoadRoleImagesCells2);
		Runtime.SetAt(LoadRoleImagesRows, 0, LoadRoleImagesCells3);
		const GameValue LoadRoleImagesCells4 = Runtime.LoadTable(GameTables::GameSessionLoadRoleImagesCells3);
		Runtime.SetAt(LoadRoleImagesRows, 1, LoadRoleImagesCells4);
		const GameValue LoadRoleImagesCells5 = Runtime.LoadTable(GameTables::GameSessionLoadRoleImagesCells4);
		Runtime.SetAt(LoadRoleImagesRows, 2, LoadRoleImagesCells5);
		const GameValue LoadRoleImagesCells6 = Runtime.LoadTable(GameTables::GameSessionLoadRoleImagesCells5);
		Runtime.SetAt(LoadRoleImagesRows, 3, LoadRoleImagesCells6);
		const GameValue LoadRoleImagesCells7 = Runtime.LoadTable(GameTables::GameSessionLoadRoleImagesCells6);
		Runtime.SetAt(LoadRoleImagesRows, 4, LoadRoleImagesCells7);

		for (GameValue RowIndex = 0;
			RowIndex < Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), Index));
			RowIndex = IntMath::Add(RowIndex, 1))
		{
			const GameValue Row = Runtime.At(LoadRoleImagesRows, IntMath::Subtract(Index, 44));
			const GameValue RowEntry = Runtime.At(Row, IntMath::ShiftLeft(RowIndex, 1));
			const GameValue Row2 = Runtime.At(LoadRoleImagesRows, IntMath::Subtract(Index, 44));
			const GameValue RowEntry2 = Runtime.At(Row2, IntMath::Add(IntMath::ShiftLeft(RowIndex, 1), 1));

			if (RowEntry < 0)
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionRoleImages), RowEntry2) == 0 ||
					Runtime.At(Runtime.Field(Self, FieldId::GameSessionRoleImages), RowEntry2) != 0 &&
						Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionRoleImages), RowEntry2), 0) == 0)
				{
					GameSessionLogic::LoadPackedRoleImages(Runtime, Self, RowEntry2);
				}

				const GameValue EquipmentImageEntry =
					Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), Index);
				Runtime.SetAt(EquipmentImageEntry,
					RowIndex,
					Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionRoleImages), RowEntry2), 0));
			}
			else
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), RowEntry) == 0 ||
					Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), RowEntry) != 0 &&
						Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), RowEntry),
							RowEntry2) == 0)
				{
					GameSessionLogic::LoadRoleImages(Runtime, Self, RowEntry);
				}

				const GameValue EquipmentImageEntry =
					Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), Index);
				Runtime.SetAt(EquipmentImageEntry,
					RowIndex,
					Runtime.At(
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), RowEntry), RowEntry2));
			}
		}

		return;
	}

	if (Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), Index), 0) != 0)
	{
		return;
	}

	if (Runtime.At(LoadRoleImagesCells, Index) <= 0)
	{
		return;
	}

	if (Index != RoleImageIndiceEntry)
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), RoleImageIndiceEntry) == 0 ||
			Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), RoleImageIndiceEntry), 0) ==
				0)
		{
			GameSessionLogic::LoadActorActions(Runtime, Self, RoleImageIndiceEntry);
			GameSessionLogic::LoadRoleImages(Runtime, Self, RoleImageIndiceEntry);
		}

		const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
		Runtime.SetAt(EquipmentImages,
			Index,
			Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), RoleImageIndiceEntry));
		return;
	}

	if (Index == 40 || Index == 43 || Index == 50 || Index == 51 || Index == 52 || Index == 53 || Index == 54 ||
		Index == 55 || Index == 56)
	{
		const GameValue EquipmentImageEntry =
			Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), Index);
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

		const GameValue TextBuilder = Runtime.AppendNumber(
			Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathDataRoleRole)), Index);
		Runtime.SetAt(EquipmentImageEntry,
			0,
			DrawingContextLogic::LoadImageResource(
				Runtime, Runtime.FinishText(Runtime.AppendText(TextBuilder, Runtime.Intern(ResourceNames::Path0Png)))));
		return;
	}

	for (GameValue RowIndex2 = 0;
		RowIndex2 < Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), Index));
		RowIndex2 = IntMath::Add(RowIndex2, 1))
	{
		if (RoleImageIndiceEntry == 14 && RowIndex2 == 1)
		{
			const GameValue EquipmentImageEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), Index);
			Runtime.SetAt(EquipmentImageEntry,
				RowIndex2,
				DrawingContextLogic::LoadPackedImage(
					Runtime, Self, Runtime.Intern(ResourceNames::PathDataRoleRole2612Mid)));
		}
		else
		{
			const GameValue EquipmentImageEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), Index);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder = Runtime.AppendNumber(
				Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathDataRoleRole)), RoleImageIndiceEntry);
			const GameValue TextBuilder2 = Runtime.AppendNumber(
				Runtime.AppendText(TextBuilder, Runtime.Intern(GameMessages::GameSessionLoadRoleImagesLabel)),
				RowIndex2);
			Runtime.SetAt(EquipmentImageEntry,
				RowIndex2,
				DrawingContextLogic::LoadPackedImage(Runtime,
					Self,
					Runtime.FinishText(Runtime.AppendText(TextBuilder2, Runtime.Intern(ResourceNames::PathMid)))));
		}
	}

	if (Index != 27)
	{
		return;
	}

	const GameValue EquipmentImageEntry2 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), Index);
	Runtime.SetAt(EquipmentImageEntry2,
		3,
		DrawingContextLogic::LoadImageResource(Runtime, Runtime.Intern(ResourceNames::PathDataRoleRole273Png)));
}

void GameSessionLogic::LoadStageResources(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue Index = 1; Index <= 21; Index = IntMath::Add(Index, 1))
	{
		GameSessionLogic::LoadAnimationTables(Runtime, Self, Index);
	}

	Runtime.SetField(Self, FieldId::GameSessionEnemies, 0);

	for (GameValue Index2 = 44; Index2 <= 48; Index2 = IntMath::Add(Index2, 1))
	{
		GameSessionLogic::LoadObjectImages(Runtime, Self, Index2);
		GameSessionLogic::LoadAnimationTables(Runtime, Self, Index2);
	}

	GameSessionLogic::LoadAnimationTables(Runtime, Self, 29);
	GameSessionLogic::LoadAnimationTables(Runtime, Self, 30);
	GameSessionLogic::LoadAnimationTables(Runtime, Self, 37);
	GameSessionLogic::LoadAnimationTables(Runtime, Self, 41);
	GameSessionLogic::LoadAnimationTables(Runtime, Self, 42);

	const GameValue PlayerLocations = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
	const GameValue StageIndexEntry =
		Runtime.At(PlayerLocations, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
	Runtime.SetField(Self,
		FieldId::AnimationLibraryMapEntry,
		Runtime.At(
			StageIndexEntry, IntMath::ShiftLeft(Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 2)));
	Runtime.SetField(Self,
		FieldId::AnimationLibraryStageGroup,
		GameSessionLogic::StageGroup(Runtime, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)));
	const GameValue StageFrames = Runtime.Field(Self, FieldId::AnimationLibraryStageFrames);
	Runtime.SetAt(StageFrames, Runtime.Field(Self, FieldId::AnimationLibraryStageVariant), 0);
	Runtime.SetField(Self,
		FieldId::AnimationLibraryStageVariant,
		GameSessionLogic::StageVariant(Runtime, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup)));
	const GameValue StageFrames2 = Runtime.Field(Self, FieldId::AnimationLibraryStageFrames);
	const GameValue StageVariant = Runtime.Field(Self, FieldId::AnimationLibraryStageVariant);
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder = Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathDataDataMapmodule));
	const GameValue TextBuilder2 =
		Runtime.AppendNumber(TextBuilder, Runtime.Field(Self, FieldId::AnimationLibraryStageVariant));
	const GameValue ShortRows = DrawingContextLogic::ReadShortRows(Runtime,
		DrawingContextLogic::OpenResource(
			Runtime, Runtime.FinishText(Runtime.AppendText(TextBuilder2, Runtime.Intern(ResourceNames::PathMid)))));
	Runtime.SetAt(StageFrames2, StageVariant, ShortRows);
	const GameValue StageRecords = Runtime.Field(Self, FieldId::ProgressDataStageRecords);
	const GameValue StageIndexEntry2 =
		Runtime.At(StageRecords, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
	Runtime.SetAt(StageIndexEntry2, Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), int8_t(1));

	if (Runtime.Field(Self, FieldId::AnimationLibraryStageVariant) == 1)
	{
		GameSessionLogic::SetObjectAction(Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero), 15, 0);
	}
	else
	{
		GameSessionLogic::SetObjectAction(Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero), 0, 0);
	}

	if (Runtime.Field(Self, FieldId::AnimationLibraryStageVariant) == 2)
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 90, int16_t(2));
	}
	else
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 90, int16_t(0));
	}

	GameValue Index3 = 0;
	GameValue Index4 = 0;

	while (true)
	{
		const GameValue StageRecords2 = Runtime.Field(Self, FieldId::ProgressDataStageRecords);

		if (Index4 <
			Runtime.Length(Runtime.At(StageRecords2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))))
		{
			const GameValue StageRecords3 = Runtime.Field(Self, FieldId::ProgressDataStageRecords);

			if (Runtime.At(
					Runtime.At(StageRecords3, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)), Index4) == 1)
			{
				Index3 = IntMath::Add(Index3, 1);
			}

			Index4 = IntMath::Add(Index4, 1);
		}
		else
		{
			break;
		}
	}

	const GameValue RewardClaims = Runtime.Field(Self, FieldId::ProgressDataRewardClaims);
	const GameValue StageIndex = Runtime.Field(Self, FieldId::AnimationLibraryStageIndex);
	const GameValue ScaledIndex = IntMath::Multiply(Index3, 100);
	const GameValue StageRecords4 = Runtime.Field(Self, FieldId::ProgressDataStageRecords);
	Runtime.SetAt(RewardClaims,
		StageIndex,
		int8_t(int8_t(Runtime.Divide(ScaledIndex,
			Runtime.Length(Runtime.At(StageRecords4, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)))))));
	const GameValue StageData = Runtime.New(Kind::StageData);
	StageDataLogic::InitializeStageData(Runtime, StageData);
	Runtime.SetField(Self, FieldId::GameSessionArrowModel, StageData);
	const GameValue ArrowModel = Runtime.Field(Self, FieldId::GameSessionArrowModel);
	Runtime.SetField(ArrowModel, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {12, 12}));
	const GameValue StageData2 = Runtime.New(Kind::StageData);
	StageDataLogic::InitializeStageData(Runtime, StageData2);
	Runtime.SetField(Self, FieldId::GameSessionHitObject, StageData2);
	const GameValue HitObject = Runtime.Field(Self, FieldId::GameSessionHitObject);
	Runtime.SetField(HitObject, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {30, 12}));
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 4, int16_t(0));
	GameSessionLogic::LoadMap(Runtime, Self, Runtime.Field(Self, FieldId::AnimationLibraryMapEntry));
	GameSessionLogic::CreateStageObjects(Runtime, Self);
	GameSessionLogic::LoadEnemies(Runtime, Self);
	const GameValue StageGroup =
		GameSessionLogic::StageGroup(Runtime, Runtime.Field(Self, FieldId::AnimationLibraryPreviousStage));

	if (StageGroup != Runtime.Field(Self, FieldId::AnimationLibraryStageGroup))
	{
		GameSessionLogic::ReleaseRoleImages(Runtime,
			Self,
			GameSessionLogic::StageGroup(Runtime, Runtime.Field(Self, FieldId::AnimationLibraryPreviousStage)));
		GameSessionLogic::LoadPackedRoleImages(Runtime, Self, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup));
	}

	const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
	Runtime.SetField(Hero, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {46, 12}));
	const GameValue HeroAttributes = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);

	if (Runtime.At(Runtime.At(HeroAttributes,
					   Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex)),
			4) == 1)
	{
		const GameValue Hero4 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);

		if (Runtime.At(Runtime.At(Runtime.At(Hero4,
									  Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
										  FieldId::StageDataVariantIndex)),
						   0),
				0) != 1)
		{
			const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
			Runtime.SetField(Hero2, FieldId::BattleActorActionValues, Runtime.Array(Kind::ArrayOfObject, 10));
			GameValue Index5 = 0;

			while (Index5 < Runtime.Length(Runtime.Field(
								Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues)))
			{
				const GameValue Hero5 =
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);
				const GameValue AttackTables = Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
				const GameValue HeroEntry = Runtime.At(AttackTables,
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataActorType));
				Runtime.SetAt(Hero5,
					Index5,
					Runtime.Matrix(Kind::ArrayOfShort,
						{Runtime.At(
							 Runtime.At(HeroEntry,
								 Runtime.At(
									 Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHeroAttributes), Index5), 1)),
							 6),
							16}));
				Index5 = IntMath::Add(Index5, 1);
			}

			const GameValue Hero3 = Runtime.Field(Self, FieldId::GameSessionHero);
			Runtime.SetField(Hero3, FieldId::BattleActorReactionOptions, Runtime.Array(Kind::ArrayOfByte, 10));
		}
	}
	else
	{
		const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
		Runtime.SetField(Hero2, FieldId::BattleActorActionValues, Runtime.Array(Kind::ArrayOfObject, 10));
		GameValue Index5 = 0;

		while (Index5 < Runtime.Length(Runtime.Field(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues)))
		{
			const GameValue Hero4 =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);
			const GameValue AttackTables = Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
			const GameValue HeroEntry = Runtime.At(AttackTables,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataActorType));
			Runtime.SetAt(Hero4,
				Index5,
				Runtime.Matrix(Kind::ArrayOfShort,
					{Runtime.At(
						 Runtime.At(HeroEntry,
							 Runtime.At(
								 Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHeroAttributes), Index5), 1)),
						 6),
						16}));
			Index5 = IntMath::Add(Index5, 1);
		}

		const GameValue Hero3 = Runtime.Field(Self, FieldId::GameSessionHero);
		Runtime.SetField(Hero3, FieldId::BattleActorReactionOptions, Runtime.Array(Kind::ArrayOfByte, 10));
	}

	const GameValue MapWidth = Runtime.Field(Self, FieldId::AnimationLibraryMapWidth);
	GameSessionLogic::SetCameraBounds(
		Runtime, Self, 0, MapWidth, Runtime.Field(Self, FieldId::AnimationLibraryMapHeight), 0);

	if (Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) == 1)
	{
		const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
		const GameValue TileWidth = IntMath::ShiftLeft(Runtime.Field(Self, FieldId::AnimationLibraryTileWidth), 1);
		BattleActorLogic::SetWorldPosition(
			Runtime, Hero2, TileWidth, IntMath::Multiply(Runtime.Field(Self, FieldId::AnimationLibraryTileHeight), 3));
	}
	else
	{
		const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
		const GameValue TileWidth2 = IntMath::Multiply(Runtime.Field(Self, FieldId::AnimationLibraryTileWidth), 6);
		BattleActorLogic::SetWorldPosition(
			Runtime, Hero2, TileWidth2, IntMath::Multiply(Runtime.Field(Self, FieldId::AnimationLibraryTileHeight), 5));
	}

	Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing, 1);
	Runtime.SetField(Self,
		FieldId::GameSessionPlayerPosition,
		GameSessionLogic::ClampActorPosition(Runtime, Runtime.Field(Self, FieldId::GameSessionHero)));
	GameSessionLogic::UpdateCameraMode(Runtime, Self);
	GameSessionLogic::LoadArrowData(Runtime, Self);
	GameSessionLogic::PrepareStageObjects(Runtime, Self);
	GameValue Index6 = 0;

	while (true)
	{
		const GameValue MapData = Runtime.Field(Self, FieldId::SessionResourcesMapData);

		if (Index6 < Runtime.Length(Runtime.At(MapData, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))))
		{
			GameValue Index5 = 0;

			while (true)
			{
				const GameValue MapData2 = Runtime.Field(Self, FieldId::SessionResourcesMapData);

				if (Index5 <
					Runtime.Length(Runtime.At(
						Runtime.At(MapData2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)), Index6)))
				{
					const GameValue MapData3 = Runtime.Field(Self, FieldId::SessionResourcesMapData);
					Runtime.SetAt(
						Runtime.At(
							Runtime.At(MapData3, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)), Index6),
						Index5,
						int8_t(0));
					Index5 = IntMath::Add(Index5, 1);
				}
				else
				{
					break;
				}
			}

			Index6 = IntMath::Add(Index6, 1);
		}
		else
		{
			break;
		}
	}

	GameValue Index7 = 0;

	while (true)
	{
		const GameValue StageEnemies = Runtime.Field(Self, FieldId::SessionResourcesStageEnemies);

		if (Index7 < Runtime.Length(Runtime.At(StageEnemies, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))))
		{
			const GameValue StageEnemies2 = Runtime.Field(Self, FieldId::SessionResourcesStageEnemies);
			Runtime.SetAt(
				Runtime.At(StageEnemies2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)), Index7, int8_t(0));
			Index7 = IntMath::Add(Index7, 1);
		}
		else
		{
			break;
		}
	}

	const GameValue LocationIndex = Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex);
	const GameValue StageAssets = Runtime.Field(Self, FieldId::SessionResourcesStageAssets);
	Runtime.SetField(Self,
		FieldId::GameSessionStageActors,
		GameSessionLogic::CreateBattleActor(Runtime,
			Self,
			LocationIndex,
			Runtime.At(StageAssets, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))));
	const GameValue LocationIndex2 = Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex);
	const GameValue EquipmentGroups = Runtime.Field(Self, FieldId::SessionTablesEquipmentGroups);
	Runtime.SetField(Self,
		FieldId::GameSessionEnemyActors,
		GameSessionLogic::CreateBattleActor2(Runtime,
			Self,
			LocationIndex2,
			Runtime.At(EquipmentGroups, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))));
	GameSessionLogic::SetStageCounter(Runtime, Self, 0, 0);
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 35, int16_t(0));
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 86, int16_t(0));
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 1, int16_t(0));
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 55, int16_t(0));
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 24, int16_t(0));
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 49, int16_t(0));
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 33, int16_t(-1));
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 93, int16_t(0));
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 96, int16_t(0));
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 15, int16_t(0));
	const GameValue PreviousStage = Runtime.Field(Self, FieldId::AnimationLibraryPreviousStage);

	if (PreviousStage == Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 87, int16_t(3));
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 88, int16_t(0));
		return;
	}

	Runtime.SetField(
		Self, FieldId::AnimationLibraryPreviousStage, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 87, int16_t(0));
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 88, int16_t(0));
}

void GameSessionLogic::PlayMusic(Engine& Runtime, GameValue Self, GameValue Index, GameValue TrackIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (TrackIndex == 0)
	{
		return;
	}

	GameSessionLogic::StopMusic(Runtime, Self);

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionMusicPlayers));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionMusicPlayers), RowIndex, 0);
	}

	const GameValue MusicPlayers = Runtime.Field(Self, FieldId::GameSessionMusicPlayers);
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder =
		Runtime.AppendNumber(Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathDataMusicMusic)), Index);
	Runtime.SetAt(MusicPlayers,
		Index,
		GameAudioLogic::OpenPlayer(
			Runtime, Runtime.FinishText(Runtime.AppendText(TextBuilder, Runtime.Intern(ResourceNames::PathMid))), 1));
	const GameValue MusicTrack = Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicTracks), 1);
	Runtime.SetAt(MusicTrack, 0, Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicTracks), 0), 0));
	const GameValue MusicTrack2 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicTracks), 1);
	Runtime.SetAt(MusicTrack2, 1, Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicTracks), 0), 1));
	const GameValue MusicTrack3 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicTracks), 1);
	Runtime.SetAt(MusicTrack3, 2, Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicTracks), 0), 2));
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicTracks), 0), 0, Index);
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicTracks), 0), 1, TrackIndex);
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicTracks), 0), 2, 1);
	GameAudioLogic::StartPlayer(
		Runtime, Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicPlayers), Index), 1, 1, TrackIndex, 1);

	if (TrackIndex != -1)
	{
		return;
	}

	Runtime.SetField(Self, FieldId::GameSessionCurrentTrack, Index);
}

void GameSessionLogic::ReleaseMusicPlayers(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionMusicPlayers));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		if (Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicTracks), 0), 0) == RowIndex)
		{
			GameAudioLogic::ClosePlayer(
				Runtime, Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicPlayers), RowIndex), 1);
			const GameValue MusicTrack = Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicTracks), 1);
			Runtime.SetAt(
				MusicTrack, 2, Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicTracks), 0), 2));
			Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicTracks), 0), 2, 0);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionMusicPlayers), RowIndex, 0);
		}
	}
}

void GameSessionLogic::ResumeMusic(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue ResumeMusicSelection = 0;

	switch (int(Runtime.Field(Self, FieldId::AnimationLibraryStageVariant)))
	{
		case 0:
		{
			ResumeMusicSelection = 0;
			break;
		}
		case 1:
		{
			ResumeMusicSelection = 1;
			break;
		}
		case 2:
		{
			ResumeMusicSelection = 2;
			break;
		}
		case 3:
		{
			ResumeMusicSelection = 3;
			break;
		}
		case 4:
		{
			ResumeMusicSelection = 4;
			break;
		}
		case 5:
		{
			ResumeMusicSelection = 4;
			break;
		}
		default:
		{
			break;
		}
	}

	GameSessionLogic::PlayMusic(Runtime, Self, ResumeMusicSelection, -1);
}

void GameSessionLogic::StopMusic(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::GameSessionCurrentTrack, -1);
	GameSessionLogic::ReleaseMusicPlayers(Runtime, Self);
}
