#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

void GameSessionLogic::AdvanceObjectAnimation(Engine& Runtime, GameValue Self, GameValue StageData)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ModelIndex = Runtime.Field(StageData, FieldId::StageDataModelIndex);
	const GameValue ActionStateEntry = Runtime.At(Runtime.Field(StageData, FieldId::StageDataActionState), 0);
	const GameValue AnimationTables = Runtime.At(
		Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups), ModelIndex), ActionStateEntry);
	const GameValue FrameIndexEntry =
		Runtime.At(Runtime.At(AnimationTables, Runtime.Field(StageData, FieldId::StageDataFrameIndex)), 1);
	const GameValue AnimationOffsetEntry = Runtime.At(Runtime.Field(StageData, FieldId::StageDataAnimationOffsets), 0);
	const GameValue AnimationOffsets = Runtime.Field(StageData, FieldId::StageDataAnimationOffsets);
	const GameValue PoseBoundEntry = Runtime.At(
		Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryPoseBounds), ModelIndex), FrameIndexEntry),
		3);
	Runtime.SetAt(AnimationOffsets,
		0,
		IntMath::Subtract(PoseBoundEntry,
			Runtime.At(Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryPoseBounds), ModelIndex),
						   FrameIndexEntry),
				1)));

	if (AnimationOffsetEntry != 0)
	{
		Runtime.SetAt(Runtime.Field(StageData, FieldId::StageDataAnimationOffsets), 1, AnimationOffsetEntry);
		return;
	}

	const GameValue AnimationOffsets2 = Runtime.Field(StageData, FieldId::StageDataAnimationOffsets);
	Runtime.SetAt(AnimationOffsets2, 1, Runtime.At(Runtime.Field(StageData, FieldId::StageDataAnimationOffsets), 0));
}

void GameSessionLogic::ConfigureStageObject(Engine& Runtime,
	GameValue Self,
	GameValue StageData,
	GameValue Slot,
	GameValue GroupIndex,
	GameValue OffsetX,
	GameValue OffsetY,
	GameValue Facing,
	GameValue ModelIndex,
	GameValue PlaybackMode,
	GameValue LoopCount,
	GameValue,
	GameValue FrameStep,
	GameValue LastFrameDuration)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups), ModelIndex)) <= 0)
	{
		return;
	}

	GameSessionLogic::UpdateAnimationGroup(Runtime,
		Self,
		Runtime.At(Runtime.Field(StageData, FieldId::StageDataItemRows), Slot),
		GroupIndex,
		OffsetX,
		OffsetY,
		Facing,
		ModelIndex,
		PlaybackMode,
		LoopCount,
		-1,
		FrameStep,
		LastFrameDuration);
}

GameValue GameSessionLogic::CreateStageData(Engine& Runtime,
	GameValue Self,
	GameValue ModelIndex,
	GameValue SpawnX,
	GameValue SpawnY,
	GameValue InitialAction,
	GameValue InitialActionMode,
	GameValue AnimationSlots)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue StageData = Runtime.New(Kind::StageData);
	StageDataLogic::InitializeStageData(Runtime, StageData);

	if (AnimationSlots > 0)
	{
		Runtime.SetField(StageData, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {AnimationSlots, 12}));
	}

	Runtime.SetField(StageData, FieldId::StageDataModelIndex, ModelIndex);
	Runtime.SetField(StageData, FieldId::StageDataLayerVisible, 1);
	Runtime.SetField(StageData, FieldId::StageDataWorldX, SpawnX);
	Runtime.SetField(StageData, FieldId::StageDataWorldY, SpawnY);
	Runtime.SetField(StageData, FieldId::StageDataActorType, Runtime.Field(StageData, FieldId::StageDataModelIndex));
	GameSessionLogic::SetObjectAction(Runtime, Self, StageData, InitialAction, InitialActionMode);
	return StageData;
}

void GameSessionLogic::CreateStageObjects(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Index =
		Runtime.Divide(Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::GameSessionObjectDefinitions), 0)), 3);
	Runtime.SetField(Self, FieldId::GameSessionStageObjects, Runtime.Array(Kind::ArrayOfObject, Index));

	for (GameValue StageObjectIndex = 0;
		StageObjectIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionStageObjects));
		StageObjectIndex = IntMath::Add(StageObjectIndex, 1))
	{
		const GameValue StageObjects = Runtime.Field(Self, FieldId::GameSessionStageObjects);
		const GameValue StageData = Runtime.New(Kind::StageData);
		StageDataLogic::InitializeStageData(Runtime, StageData);
		Runtime.SetAt(StageObjects, StageObjectIndex, StageData);
		const GameValue StageObject =
			Runtime.At(Runtime.Field(Self, FieldId::GameSessionStageObjects), StageObjectIndex);
		const GameValue ObjectDefinitionEntry =
			Runtime.At(Runtime.Field(Self, FieldId::GameSessionObjectDefinitions), 0);
		Runtime.SetField(StageObject,
			FieldId::StageDataWorldX,
			IntMath::Multiply(Runtime.At(ObjectDefinitionEntry, IntMath::Multiply(StageObjectIndex, 3)), 20));
		const GameValue StageObject2 =
			Runtime.At(Runtime.Field(Self, FieldId::GameSessionStageObjects), StageObjectIndex);
		const GameValue ObjectDefinitionEntry2 =
			Runtime.At(Runtime.Field(Self, FieldId::GameSessionObjectDefinitions), 0);
		Runtime.SetField(StageObject2,
			FieldId::StageDataWorldY,
			IntMath::Multiply(
				Runtime.At(ObjectDefinitionEntry2, IntMath::Add(IntMath::Multiply(StageObjectIndex, 3), 1)), 20));
	}
}

void GameSessionLogic::HandleMap(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (GameSessionLogic::IsHeld(Runtime, Self, 50) != 1 && GameSessionLogic::IsHeld(Runtime, Self, -1) != 1)
	{
		if (GameSessionLogic::IsHeld(Runtime, Self, 56) != 1 && GameSessionLogic::IsHeld(Runtime, Self, -2) != 1)
		{
			if (GameSessionLogic::IsHeld(Runtime, Self, 52) != 1 && GameSessionLogic::IsHeld(Runtime, Self, -3) != 1)
			{
				if (GameSessionLogic::IsHeld(Runtime, Self, 54) == 1 ||
					GameSessionLogic::IsHeld(Runtime, Self, -4) == 1)
				{
					const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 17);
					const GameValue MapLocations = Runtime.Field(Self, FieldId::ProgressDataMapLocations);

					if (Counter <
						Runtime.At(
							Runtime.At(MapLocations, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)), 1))
					{
						const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
						Runtime.SetAt(Counters, 17, int16_t(int16_t(IntMath::Add(Runtime.At(Counters, 17), 1))));
					}
				}
			}
			else
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 17) > 0)
				{
					const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
					Runtime.SetAt(Counters, 17, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters, 17), 1))));
				}
			}
		}
		else
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 18) > 0)
			{
				const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
				Runtime.SetAt(Counters, 18, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters, 18), 1))));
			}
		}
	}
	else
	{
		const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 18);
		const GameValue MapLocations = Runtime.Field(Self, FieldId::ProgressDataMapLocations);

		if (Counter < Runtime.At(Runtime.At(MapLocations, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)), 0))
		{
			const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
			Runtime.SetAt(Counters, 18, int16_t(int16_t(IntMath::Add(Runtime.At(Counters, 18), 1))));
		}
	}

	if (GameSessionLogic::IsHeld(Runtime, Self, -7) != 1 && GameSessionLogic::IsHeld(Runtime, Self, 48) != 1 &&
		GameSessionLogic::IsHeld(Runtime, Self, -11) != 1)
	{
		return;
	}

	DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
	DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
	Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
	GameSessionLogic::ClearKeys(Runtime, Self);
}

void GameSessionLogic::MoveStageObject(Engine& Runtime,
	GameValue Self,
	GameValue StageData,
	GameValue DeltaX,
	GameValue DeltaY,
	GameValue Index,
	GameValue Index2)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(StageData, FieldId::StageDataModelVariant) != 0)
	{
		return;
	}

	Runtime.SetField(
		StageData, FieldId::StageDataWorldX, IntMath::Add(Runtime.Field(StageData, FieldId::StageDataWorldX), DeltaX));
	Runtime.SetField(
		StageData, FieldId::StageDataWorldY, IntMath::Add(Runtime.Field(StageData, FieldId::StageDataWorldY), DeltaY));
	const GameValue WorldX = Runtime.Field(StageData, FieldId::StageDataWorldX);

	if (WorldX <= IntMath::Subtract(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0), Index))
	{
		Runtime.SetField(StageData,
			FieldId::StageDataWorldX,
			IntMath::Add(
				IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0), 240), Index));
	}
	else
	{
		const GameValue WorldX2 = Runtime.Field(StageData, FieldId::StageDataWorldX);

		if (WorldX2 >=
			IntMath::Add(
				IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0), 240), Index))
		{
			Runtime.SetField(StageData,
				FieldId::StageDataWorldX,
				IntMath::Subtract(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0), Index));
		}
		else
		{
			const GameValue WorldY = Runtime.Field(StageData, FieldId::StageDataWorldY);

			if (WorldY >=
				IntMath::Add(
					IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1), 260), Index2))
			{
				Runtime.SetField(StageData,
					FieldId::StageDataWorldY,
					IntMath::Subtract(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1), Index2));
			}
			else
			{
				const GameValue WorldY2 = Runtime.Field(StageData, FieldId::StageDataWorldY);

				if (WorldY2 <=
					IntMath::Subtract(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1), Index2))
				{
					Runtime.SetField(StageData,
						FieldId::StageDataWorldY,
						IntMath::Add(
							IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1), 260),
							Index2));
				}
			}
		}
	}

	GameSessionLogic::UpdateStageObject(Runtime, Self, StageData);
}

void GameSessionLogic::PrepareStageObjects(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue PreviousStage = Runtime.Field(Self, FieldId::AnimationLibraryPreviousStage);

	if (PreviousStage != Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))
	{
		Runtime.SetField(Self, FieldId::GameSessionBackgroundObjects, Runtime.Array(Kind::ArrayOfObject, 0));
		Runtime.SetField(Self, FieldId::GameSessionForegroundObjects, Runtime.Array(Kind::ArrayOfObject, 0));
		GameValue Index = 0;

		while (Index < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesStageSetup)))
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesStageSetup), Index) >= 0)
			{
				GameSessionLogic::LoadAnimationTables(
					Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesStageSetup), Index));
				GameSessionLogic::LoadObjectImages(
					Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesStageSetup), Index));
			}

			Index = IntMath::Add(Index, 1);
		}
	}

	const GameValue StageSetup = Runtime.Field(Self, FieldId::SessionTablesStageSetup);

	if (Runtime.At(StageSetup, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup)) < 0)
	{
		return;
	}

	const GameValue StageSetup2 = Runtime.Field(Self, FieldId::SessionTablesStageSetup);
	GameSessionLogic::LoadActorActions(
		Runtime, Self, Runtime.At(StageSetup2, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup)));
	const GameValue StageSetup3 = Runtime.Field(Self, FieldId::SessionTablesStageSetup);
	GameSessionLogic::LoadRoleImages(
		Runtime, Self, Runtime.At(StageSetup3, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup)));

	if (Runtime.Field(Self, FieldId::AnimationLibraryStageVariant) == 1)
	{
		Runtime.SetField(Self, FieldId::GameSessionBackgroundObjects, Runtime.Array(Kind::ArrayOfObject, 30));
		GameValue RowIndex2 = 0;

		while (RowIndex2 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects)))
		{
			const GameValue BackgroundObjects = Runtime.Field(Self, FieldId::GameSessionBackgroundObjects);
			const GameValue StageSetup5 = Runtime.Field(Self, FieldId::SessionTablesStageSetup);
			const GameValue StageGroupEntry =
				Runtime.At(StageSetup5, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup));
			const GameValue PlayerPositionEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
			const GameValue PrepareStageObjectsStep2 = IntMath::Add(PlayerPositionEntry,
				DrawingContextLogic::RandomBelow(Runtime, RandomRules::GameSessionPrepareStageObjectsChoices));
			const GameValue PlayerPositionEntry2 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
			const GameValue PrepareStageObjectsStep3 = IntMath::Add(PlayerPositionEntry2,
				DrawingContextLogic::RandomBelow(Runtime, RandomRules::GameSessionPrepareStageObjectsChoicesStep2));
			const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
			const GameValue StageSetup6 = Runtime.Field(Self, FieldId::SessionTablesStageSetup);
			const GameValue StageData = GameSessionLogic::CreateStageData(Runtime,
				Self,
				StageGroupEntry,
				PrepareStageObjectsStep2,
				PrepareStageObjectsStep3,
				DrawingContextLogic::RandomBelow(Runtime,
					Runtime.Length(Runtime.At(AnimationGroups,
						Runtime.At(StageSetup6, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup))))),
				0,
				0);
			Runtime.SetAt(BackgroundObjects, RowIndex2, StageData);
			const GameValue BackgroundObjectEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects), RowIndex2);
			const GameValue AnimationGroups2 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
			const GameValue StageSetup4 = Runtime.Field(Self, FieldId::SessionTablesStageSetup);
			Runtime.SetField(BackgroundObjectEntry,
				FieldId::StageDataFrameIndex,
				DrawingContextLogic::RandomBelow(Runtime,
					IntMath::Subtract(
						Runtime.Length(Runtime.At(
							Runtime.At(AnimationGroups2,
								Runtime.At(StageSetup4, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup))),
							0)),
						1)));
			const GameValue BackgroundObjectEntry2 =
				Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects), RowIndex2),
					FieldId::StageDataMovementSteps);
			Runtime.SetAt(BackgroundObjectEntry2,
				0,
				IntMath::Add(
					DrawingContextLogic::RandomRemainder(Runtime, RandomRules::GameSessionPrepareStageObjectsVariation),
					10));
			RowIndex2 = IntMath::Add(RowIndex2, 1);
		}

		Runtime.SetField(Self,
			FieldId::GameSessionForegroundObjects,
			Runtime.Array(Kind::ArrayOfObject,
				Runtime.Divide(Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesObjectMovement)), 2)));

		for (GameValue RowIndex = 0;
			RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionForegroundObjects));
			RowIndex = IntMath::Add(RowIndex, 1))
		{
			const GameValue ForegroundObjects = Runtime.Field(Self, FieldId::GameSessionForegroundObjects);
			const GameValue StageSetup5 = Runtime.Field(Self, FieldId::SessionTablesStageSetup);
			const GameValue StageGroupEntry =
				Runtime.At(StageSetup5, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup));
			const GameValue ObjectMovement = Runtime.Field(Self, FieldId::SessionTablesObjectMovement);
			const GameValue PrepareStageObjectsStep5 =
				IntMath::Multiply(Runtime.At(ObjectMovement, IntMath::ShiftLeft(RowIndex, 1)), 20);
			const GameValue PrepareStageObjectsStep6 = IntMath::Add(PrepareStageObjectsStep5,
				DrawingContextLogic::RandomBelow(Runtime, RandomRules::GameSessionPrepareStageObjectsChoicesStep3));
			const GameValue ObjectMovement2 = Runtime.Field(Self, FieldId::SessionTablesObjectMovement);
			Runtime.SetAt(ForegroundObjects,
				RowIndex,
				GameSessionLogic::CreateStageData(Runtime,
					Self,
					StageGroupEntry,
					PrepareStageObjectsStep6,
					IntMath::Multiply(
						Runtime.At(ObjectMovement2, IntMath::Add(IntMath::ShiftLeft(RowIndex, 1), 1)), 20),
					4,
					1,
					0));
			const GameValue ForegroundObjectEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionForegroundObjects), RowIndex);
			const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
			const GameValue StageSetup6 = Runtime.Field(Self, FieldId::SessionTablesStageSetup);
			Runtime.SetField(ForegroundObjectEntry,
				FieldId::StageDataFrameIndex,
				DrawingContextLogic::RandomBelow(Runtime,
					IntMath::Subtract(
						Runtime.Length(Runtime.At(
							Runtime.At(AnimationGroups,
								Runtime.At(StageSetup6, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup))),
							4)),
						1)));
		}

		return;
	}

	if (Runtime.Field(Self, FieldId::AnimationLibraryStageVariant) == 0 ||
		Runtime.Field(Self, FieldId::AnimationLibraryStageVariant) == 3 ||
		Runtime.Field(Self, FieldId::AnimationLibraryStageVariant) == 4)
	{
		GameValue Index = 0;

		switch (int(Runtime.Field(Self, FieldId::AnimationLibraryStageVariant)))
		{
			case 0:
			{
				Index = 6;
				break;
			}
			case 3:
			{
				Index = 15;
				break;
			}
			case 4:
			{
				Index = 15;
				break;
			}
			default:
			{
				break;
			}
		}

		Runtime.SetField(Self, FieldId::GameSessionBackgroundObjects, Runtime.Array(Kind::ArrayOfObject, Index));

		for (GameValue RowIndex2 = 0;
			RowIndex2 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects));
			RowIndex2 = IntMath::Add(RowIndex2, 1))
		{
			const GameValue BackgroundObjects = Runtime.Field(Self, FieldId::GameSessionBackgroundObjects);
			const GameValue StageSetup5 = Runtime.Field(Self, FieldId::SessionTablesStageSetup);
			const GameValue StageGroupEntry =
				Runtime.At(StageSetup5, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup));
			const GameValue PlayerPositionEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
			const GameValue PrepareStageObjectsStep2 = IntMath::Add(PlayerPositionEntry,
				DrawingContextLogic::RandomBelow(Runtime, RandomRules::GameSessionPrepareStageObjectsChoices));
			const GameValue PlayerPositionEntry2 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
			Runtime.SetAt(BackgroundObjects,
				RowIndex2,
				GameSessionLogic::CreateStageData(Runtime,
					Self,
					StageGroupEntry,
					PrepareStageObjectsStep2,
					IntMath::Add(PlayerPositionEntry2,
						DrawingContextLogic::RandomBelow(
							Runtime, RandomRules::GameSessionPrepareStageObjectsChoicesStep2)),
					0,
					0,
					0));
			const GameValue BackgroundObjectEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects), RowIndex2);
			const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
			const GameValue StageSetup6 = Runtime.Field(Self, FieldId::SessionTablesStageSetup);
			Runtime.SetField(BackgroundObjectEntry,
				FieldId::StageDataFrameIndex,
				DrawingContextLogic::RandomBelow(Runtime,
					IntMath::Subtract(
						Runtime.Length(Runtime.At(
							Runtime.At(AnimationGroups,
								Runtime.At(StageSetup6, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup))),
							0)),
						1)));
			const GameValue BackgroundObjectEntry2 =
				Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects), RowIndex2),
					FieldId::StageDataMovementSteps);
			Runtime.SetAt(BackgroundObjectEntry2,
				0,
				DrawingContextLogic::RandomRemainder(Runtime, RandomRules::GameSessionPrepareStageObjectsVariation));
		}

		Runtime.SetField(Self, FieldId::GameSessionForegroundObjects, Runtime.Array(Kind::ArrayOfObject, 0));
		return;
	}

	if (Runtime.Field(Self, FieldId::AnimationLibraryStageVariant) != 2)
	{
		return;
	}

	Runtime.SetField(Self, FieldId::GameSessionBackgroundObjects, Runtime.Array(Kind::ArrayOfObject, 6));

	for (GameValue RowIndex3 = 0;
		RowIndex3 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects));
		RowIndex3 = IntMath::Add(RowIndex3, 1))
	{
		const GameValue BackgroundObjects = Runtime.Field(Self, FieldId::GameSessionBackgroundObjects);
		const GameValue StageSetup5 = Runtime.Field(Self, FieldId::SessionTablesStageSetup);
		const GameValue StageGroupEntry =
			Runtime.At(StageSetup5, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup));
		const GameValue PlayerPositionEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
		const GameValue PrepareStageObjectsStep2 = IntMath::Add(PlayerPositionEntry,
			DrawingContextLogic::RandomBelow(Runtime, RandomRules::GameSessionPrepareStageObjectsChoices));
		const GameValue PlayerPositionEntry2 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
		const GameValue PrepareStageObjectsStep3 = IntMath::Add(PlayerPositionEntry2,
			DrawingContextLogic::RandomBelow(Runtime, RandomRules::GameSessionPrepareStageObjectsChoicesStep2));
		Runtime.SetAt(BackgroundObjects,
			RowIndex3,
			GameSessionLogic::CreateStageData(Runtime,
				Self,
				StageGroupEntry,
				PrepareStageObjectsStep2,
				PrepareStageObjectsStep3,
				DrawingContextLogic::RandomBelow(Runtime, 4),
				0,
				0));
		const GameValue BackgroundObjectEntry =
			Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects), RowIndex3);
		const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
		const GameValue StageSetup6 = Runtime.Field(Self, FieldId::SessionTablesStageSetup);
		Runtime.SetField(BackgroundObjectEntry,
			FieldId::StageDataFrameIndex,
			DrawingContextLogic::RandomBelow(Runtime,
				IntMath::Subtract(
					Runtime.Length(Runtime.At(
						Runtime.At(AnimationGroups,
							Runtime.At(StageSetup6, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup))),
						0)),
					1)));
		const GameValue BackgroundObjectEntry2 =
			Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects), RowIndex3),
				FieldId::StageDataMovementSteps);
		Runtime.SetAt(BackgroundObjectEntry2,
			0,
			DrawingContextLogic::RandomRemainder(Runtime, RandomRules::GameSessionPrepareStageObjectsVariation));
		const GameValue BackgroundObjectEntry3 =
			Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects), RowIndex3),
				FieldId::StageDataMovementSteps);
		Runtime.SetAt(BackgroundObjectEntry3,
			1,
			IntMath::Add(
				DrawingContextLogic::RandomBelow(Runtime, RandomRules::GameSessionPrepareStageObjectsChoicesStep4), 4));
	}

	Runtime.SetField(Self, FieldId::GameSessionForegroundObjects, Runtime.Array(Kind::ArrayOfObject, 4));

	for (GameValue RowIndex4 = 0;
		RowIndex4 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionForegroundObjects));
		RowIndex4 = IntMath::Add(RowIndex4, 1))
	{
		const GameValue ForegroundObjects = Runtime.Field(Self, FieldId::GameSessionForegroundObjects);
		const GameValue StageSetup5 = Runtime.Field(Self, FieldId::SessionTablesStageSetup);
		const GameValue StageGroupEntry =
			Runtime.At(StageSetup5, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup));
		const GameValue PlayerPositionEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
		const GameValue PrepareStageObjectsStep2 = IntMath::Add(PlayerPositionEntry,
			DrawingContextLogic::RandomBelow(Runtime, RandomRules::GameSessionPrepareStageObjectsChoices));
		const GameValue PlayerPositionEntry2 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
		const GameValue PrepareStageObjectsStep3 = IntMath::Add(PlayerPositionEntry2,
			DrawingContextLogic::RandomBelow(Runtime, RandomRules::GameSessionPrepareStageObjectsChoicesStep2));
		Runtime.SetAt(ForegroundObjects,
			RowIndex4,
			GameSessionLogic::CreateStageData(Runtime,
				Self,
				StageGroupEntry,
				PrepareStageObjectsStep2,
				PrepareStageObjectsStep3,
				IntMath::Add(Runtime.Remainder(RowIndex4, 2), 4),
				0,
				0));
		const GameValue ForegroundObjectEntry =
			Runtime.At(Runtime.Field(Self, FieldId::GameSessionForegroundObjects), RowIndex4);
		const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
		const GameValue StageSetup6 = Runtime.Field(Self, FieldId::SessionTablesStageSetup);
		const GameValue AnimationTables = Runtime.At(
			AnimationGroups, Runtime.At(StageSetup6, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup)));
		Runtime.SetField(ForegroundObjectEntry,
			FieldId::StageDataFrameIndex,
			DrawingContextLogic::RandomBelow(Runtime,
				IntMath::Subtract(
					Runtime.Length(Runtime.At(AnimationTables, IntMath::Add(Runtime.Remainder(RowIndex4, 2), 4))), 1)));
		const GameValue BackgroundObjectEntry2 =
			Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionForegroundObjects), RowIndex4),
				FieldId::StageDataMovementSteps);
		Runtime.SetAt(BackgroundObjectEntry2, 0, IntMath::Add(DrawingContextLogic::RandomBelow(Runtime, 2), 1));
	}
}

void GameSessionLogic::SetObjectAction(
	Engine& Runtime, GameValue Self, GameValue StageData, GameValue NextAction, GameValue ActionMode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ActionState = Runtime.Field(StageData, FieldId::StageDataActionState);
	Runtime.SetAt(ActionState, 1, int8_t(Runtime.At(Runtime.Field(StageData, FieldId::StageDataActionState), 0)));
	const GameValue ActionState2 = Runtime.Field(StageData, FieldId::StageDataActionState);
	Runtime.SetAt(ActionState2, 0, int8_t(NextAction));
	const GameValue ActionStateEntry = Runtime.At(Runtime.Field(StageData, FieldId::StageDataActionState), 1);

	if (ActionStateEntry != Runtime.At(Runtime.Field(StageData, FieldId::StageDataActionState), 0) ||
		Runtime.Field(StageData, FieldId::StageDataRestartAction) != 0)
	{
		Runtime.SetField(StageData, FieldId::StageDataAnimationFinished, 0);
		Runtime.SetField(StageData, FieldId::StageDataFrameIndex, 0);
		Runtime.SetField(StageData, FieldId::StageDataFrameTicks, 0);
		Runtime.SetField(StageData, FieldId::StageDataFramePhase, 0);
		Runtime.SetField(StageData, FieldId::StageDataRestartAction, 0);
	}

	const GameValue ModelIndex = Runtime.Field(StageData, FieldId::StageDataModelIndex);
	const GameValue Count = Runtime.Length(
		Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups), ModelIndex), NextAction));

	if (ActionMode >= 0)
	{
		const GameValue AnimationTables = Runtime.At(
			Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups), ModelIndex), NextAction);
		const GameValue AnimationTable = Runtime.At(AnimationTables, IntMath::Subtract(Count, 1));
		Runtime.SetAt(AnimationTable, 0, int16_t(ActionMode));
	}

	const GameValue PoseValues = Runtime.Field(StageData, FieldId::StageDataPoseValues);
	const GameValue AnimationTables2 =
		Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups), ModelIndex);
	const GameValue AnimationTable2 =
		Runtime.At(AnimationTables2, Runtime.At(Runtime.Field(StageData, FieldId::StageDataActionState), 0));
	Runtime.SetAt(PoseValues,
		0,
		int16_t(Runtime.At(Runtime.At(AnimationTable2, Runtime.Field(StageData, FieldId::StageDataFrameIndex)), 1)));
	GameSessionLogic::AdvanceObjectAnimation(Runtime, Self, StageData);

	if (Runtime.Field(StageData, FieldId::StageDataModelIndex) != 0)
	{
		return;
	}

	if (Runtime.At(Runtime.Field(StageData, FieldId::StageDataActionState), 0) == 40)
	{
		const GameValue HeroAttributes = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);

		switch (
			int(Runtime.At(Runtime.At(HeroAttributes, Runtime.Field(StageData, FieldId::StageDataVariantIndex)), 12)))
		{
			case 6:
			{
				const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
				GameSessionLogic::ConfigureStageObject(Runtime,
					Self,
					Hero,
					20,
					43,
					0,
					0,
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing),
					0,
					1,
					1,
					-1,
					1,
					1);
				return;
			}
			case 7:
			{
				const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
				GameSessionLogic::ConfigureStageObject(Runtime,
					Self,
					Hero,
					20,
					46,
					0,
					0,
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing),
					0,
					1,
					1,
					-1,
					1,
					1);
				return;
			}
			case 8:
			{
				const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
				GameSessionLogic::ConfigureStageObject(Runtime,
					Self,
					Hero,
					20,
					49,
					0,
					0,
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing),
					0,
					1,
					1,
					-1,
					1,
					1);
				return;
			}
			default:
			{
				return;
			}
		}
	}

	if (Runtime.At(Runtime.Field(StageData, FieldId::StageDataActionState), 0) != 42)
	{
		if (Runtime.At(Runtime.Field(StageData, FieldId::StageDataActionState), 0) != 41)
		{
			return;
		}

		Runtime.SetField(StageData, FieldId::StageDataActionChanged, 1);
		return;
	}

	const GameValue HeroAttributes2 = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);

	switch (int(Runtime.At(Runtime.At(HeroAttributes2, Runtime.Field(StageData, FieldId::StageDataVariantIndex)), 12)))
	{
		case 6:
		{
			const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
			GameSessionLogic::ConfigureStageObject(Runtime,
				Self,
				Hero,
				20,
				45,
				0,
				0,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing),
				0,
				1,
				1,
				-1,
				1,
				1);
			return;
		}
		case 7:
		{
			const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
			GameSessionLogic::ConfigureStageObject(Runtime,
				Self,
				Hero,
				20,
				48,
				0,
				0,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing),
				0,
				1,
				1,
				-1,
				1,
				1);
			return;
		}
		case 8:
		{
			const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
			GameSessionLogic::ConfigureStageObject(Runtime,
				Self,
				Hero,
				20,
				51,
				0,
				0,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing),
				0,
				1,
				1,
				-1,
				1,
				1);
			return;
		}
		default:
		{
			return;
		}
	}
}

void GameSessionLogic::UpdateMovingObjects(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::GameSessionForegroundObjects) != 0 &&
		Runtime.Length(Runtime.Field(Self, FieldId::GameSessionForegroundObjects)) > 0)
	{
		if (Runtime.Field(Self, FieldId::AnimationLibraryStageVariant) != 1)
		{
			if (Runtime.Field(Self, FieldId::AnimationLibraryStageVariant) == 2)
			{
				GameValue RowIndex = 0;

				while (RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionForegroundObjects)))
				{
					const GameValue ForegroundObjectEntry =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionForegroundObjects), RowIndex);
					GameSessionLogic::MoveStageObject(Runtime,
						Self,
						ForegroundObjectEntry,
						Runtime.At(Runtime.Field(
									   Runtime.At(Runtime.Field(Self, FieldId::GameSessionForegroundObjects), RowIndex),
									   FieldId::StageDataMovementSteps),
							0),
						0,
						40,
						15);
					RowIndex = IntMath::Add(RowIndex, 1);
				}
			}
		}
		else
		{
			for (GameValue RowIndex = 0;
				RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionForegroundObjects));
				RowIndex = IntMath::Add(RowIndex, 1))
			{
				const GameValue WorldX =
					Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionForegroundObjects), RowIndex),
						FieldId::StageDataWorldX);

				if (WorldX >= Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0))
				{
					const GameValue WorldX2 =
						Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionForegroundObjects), RowIndex),
							FieldId::StageDataWorldX);

					if (WorldX2 <=
						IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0), 240))
					{
						GameSessionLogic::UpdateStageObject(Runtime,
							Self,
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionForegroundObjects), RowIndex));

						if (Runtime.Field(
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionForegroundObjects), RowIndex),
								FieldId::StageDataAnimationFinished) != 0)
						{
							const GameValue ForegroundObjectEntry =
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionForegroundObjects), RowIndex);
							const GameValue ObjectMovement = Runtime.Field(Self, FieldId::SessionTablesObjectMovement);
							const GameValue UpdateMovingObjectsStep2 =
								IntMath::Multiply(Runtime.At(ObjectMovement, IntMath::ShiftLeft(RowIndex, 1)), 20);
							Runtime.SetField(ForegroundObjectEntry,
								FieldId::StageDataWorldX,
								IntMath::Add(UpdateMovingObjectsStep2,
									DrawingContextLogic::RandomBelow(
										Runtime, RandomRules::GameSessionUpdateMovingObjectsChoices)));
							Runtime.SetField(
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionForegroundObjects), RowIndex),
								FieldId::StageDataRestartAction,
								1);
							GameSessionLogic::SetObjectAction(Runtime,
								Self,
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionForegroundObjects), RowIndex),
								4,
								1);
						}
					}
				}
			}
		}
	}

	if (Runtime.Field(Self, FieldId::GameSessionBackgroundObjects) == 0)
	{
		return;
	}

	if (Runtime.Length(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects)) <= 0)
	{
		return;
	}

	if (Runtime.Field(Self, FieldId::AnimationLibraryStageVariant) == 0)
	{
		GameValue UpdateMovingObjectsStep3 = 0;

		while (UpdateMovingObjectsStep3 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects)))
		{
			GameSessionLogic::MoveStageObject(Runtime,
				Self,
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects), UpdateMovingObjectsStep3),
				0,
				0,
				10,
				10);
			UpdateMovingObjectsStep3 = IntMath::Add(UpdateMovingObjectsStep3, 1);
		}

		return;
	}

	if (Runtime.Field(Self, FieldId::AnimationLibraryStageVariant) != 1)
	{
		if (Runtime.Field(Self, FieldId::AnimationLibraryStageVariant) != 2 &&
			Runtime.Field(Self, FieldId::AnimationLibraryStageVariant) != 3 &&
			Runtime.Field(Self, FieldId::AnimationLibraryStageVariant) != 4)
		{
			return;
		}

		GameValue UpdateMovingObjectsStep3 = 0;

		GameValue UpdateMovingObjectsSelection = 0;

		while (UpdateMovingObjectsStep3 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects)))
		{
			const GameValue BackgroundObjectEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects), UpdateMovingObjectsStep3);
			const GameValue BackgroundObjectEntry2 = Runtime.At(
				Runtime.Field(
					Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects), UpdateMovingObjectsStep3),
					FieldId::StageDataMovementSteps),
				0);

			if (Runtime.Field(Self, FieldId::AnimationLibraryStageVariant) == 4)
			{
				UpdateMovingObjectsSelection = -2;
			}
			else
			{
				if (Runtime.Field(Self, FieldId::AnimationLibraryStageVariant) == 2)
				{
					UpdateMovingObjectsSelection =
						Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects),
													 UpdateMovingObjectsStep3),
									   FieldId::StageDataMovementSteps),
							1);
				}
				else
				{
					UpdateMovingObjectsSelection = 2;
				}
			}

			GameSessionLogic::MoveStageObject(
				Runtime, Self, BackgroundObjectEntry, BackgroundObjectEntry2, UpdateMovingObjectsSelection, 10, 10);
			UpdateMovingObjectsStep3 = IntMath::Add(UpdateMovingObjectsStep3, 1);
		}

		return;
	}

	GameValue UpdateMovingObjectsStep4 = 0;

	while (UpdateMovingObjectsStep4 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects)))
	{
		const GameValue BackgroundObjectEntry =
			Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects), UpdateMovingObjectsStep4);
		const GameValue BackgroundObjectEntry3 = IntMath::Subtract(0,
			Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects),
										 UpdateMovingObjectsStep4),
						   FieldId::StageDataMovementSteps),
				0));

		if ((Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects),
										  UpdateMovingObjectsStep4),
							FieldId::StageDataActionState),
				 0) != 0) &&
			(Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects),
										  UpdateMovingObjectsStep4),
							FieldId::StageDataActionState),
				 0) != 1))
		{
			const GameValue BackgroundObjectEntry4 = IntMath::ShiftLeft(
				Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects),
											 UpdateMovingObjectsStep4),
							   FieldId::StageDataMovementSteps),
					0),
				1);
			GameSessionLogic::MoveStageObject(
				Runtime, Self, BackgroundObjectEntry, BackgroundObjectEntry3, BackgroundObjectEntry4, 10, 10);
			UpdateMovingObjectsStep4 = IntMath::Add(UpdateMovingObjectsStep4, 1);
			continue;
		}

		const GameValue BackgroundObjectEntry5 = IntMath::Multiply(
			Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionBackgroundObjects),
										 UpdateMovingObjectsStep4),
						   FieldId::StageDataMovementSteps),
				0),
			3);
		GameSessionLogic::MoveStageObject(
			Runtime, Self, BackgroundObjectEntry, BackgroundObjectEntry3, BackgroundObjectEntry5, 10, 10);
		UpdateMovingObjectsStep4 = IntMath::Add(UpdateMovingObjectsStep4, 1);
	}
}

void GameSessionLogic::UpdateObjectSequence(Engine& Runtime, GameValue Self, GameValue Sequence, GameValue StageObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Sequence, 8) <= 0)
	{
		return;
	}

	const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);

	if (Runtime.Length(Runtime.At(AnimationGroups, Runtime.At(Sequence, 0))) <= 0)
	{
		return;
	}

	const GameValue AnimationGroups2 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables = Runtime.At(AnimationGroups2, Runtime.At(Sequence, 0));

	if (Runtime.Length(Runtime.At(AnimationTables, Runtime.At(Sequence, 1))) <= 0)
	{
		return;
	}

	const GameValue AnimationGroups3 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables2 = Runtime.At(AnimationGroups3, Runtime.At(Sequence, 0));
	const GameValue AdjustedAnimationTables =
		IntMath::Subtract(Runtime.Length(Runtime.At(AnimationTables2, Runtime.At(Sequence, 1))), 1);
	const GameValue AdjustedSequence = IntMath::Add(Runtime.At(Sequence, 3), 1);
	Runtime.SetAt(Sequence, 3, AdjustedSequence);
	const GameValue AnimationGroups4 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables3 = Runtime.At(AnimationGroups4, Runtime.At(Sequence, 0));
	const GameValue AnimationTable = Runtime.At(AnimationTables3, Runtime.At(Sequence, 1));

	if (AdjustedSequence >= Runtime.At(Runtime.At(AnimationTable, Runtime.At(Sequence, 2)), 0))
	{
		const GameValue AdjustedSequence2 = IntMath::Add(Runtime.At(Sequence, 2), 1);
		Runtime.SetAt(Sequence, 2, AdjustedSequence2);

		if (AdjustedSequence2 > IntMath::Subtract(AdjustedAnimationTables, 1))
		{
			const GameValue AnimationGroups5 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
			const GameValue AnimationTables4 = Runtime.At(AnimationGroups5, Runtime.At(Sequence, 0));

			if (Runtime.At(
					Runtime.At(Runtime.At(AnimationTables4, Runtime.At(Sequence, 1)), AdjustedAnimationTables), 0) > 0)
			{
				const GameValue AdjustedSequence3 = IntMath::Add(Runtime.At(Sequence, 4), 1);
				Runtime.SetAt(Sequence, 4, AdjustedSequence3);
				const GameValue AnimationGroups6 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
				const GameValue AnimationTables5 = Runtime.At(AnimationGroups6, Runtime.At(Sequence, 0));

				if (AdjustedSequence3 >=
					Runtime.At(
						Runtime.At(Runtime.At(AnimationTables5, Runtime.At(Sequence, 1)), AdjustedAnimationTables), 0))
				{
					Runtime.SetAt(Sequence, 4, 0);
					Runtime.SetAt(Sequence, 8, 0);

					if (Runtime.At(Sequence, 10) >= 0)
					{
						const GameValue SequenceEntry = Runtime.At(Sequence, 10);
						const GameValue SequenceEntry2 = Runtime.At(Sequence, 5);
						const GameValue SequenceEntry3 = Runtime.At(Sequence, 6);
						const GameValue SequenceEntry4 = Runtime.At(Sequence, 7);
						GameSessionLogic::UpdateAnimationGroup(Runtime,
							Self,
							Sequence,
							SequenceEntry,
							SequenceEntry2,
							SequenceEntry3,
							SequenceEntry4,
							Runtime.At(Sequence, 0),
							1,
							1,
							-1,
							0,
							0);
					}
				}
			}
			else
			{
				Runtime.SetAt(Sequence, 2, 0);
			}
		}

		Runtime.SetAt(Sequence, 3, 0);
	}

	const GameValue AnimationGroups7 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables6 = Runtime.At(AnimationGroups7, Runtime.At(Sequence, 0));
	const GameValue AnimationTable2 = Runtime.At(AnimationTables6, Runtime.At(Sequence, 1));

	if (Runtime.At(Runtime.At(AnimationTable2, Runtime.At(Sequence, 2)), 0) == 0)
	{
		if (Runtime.At(Sequence, 0) == 26)
		{
			if (Runtime.At(Sequence, 1) == 65)
			{
				Runtime.Check(StageObject, Kind::EnemyActor);
				Runtime.Check(StageObject, Kind::EnemyActor);
				Runtime.SetField(StageObject, FieldId::BattleActorPoseVisible, 1);
			}
		}
		else
		{
			if (Runtime.At(Sequence, 0) == 27)
			{
				if (Runtime.At(Sequence, 1) == 9)
				{
					Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 47, int16_t(1));
					Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 68, int16_t(5));
					GameSessionLogic::ConfigureStageMarker(Runtime, Self);
				}
			}
			else
			{
				if (Runtime.At(Sequence, 0) == 28)
				{
					if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 0) != 19 &&
						Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 58) == 0 &&
						Runtime.At(Sequence, 1) >= 56 && Runtime.At(Sequence, 1) <= 58)
					{
						GameSessionLogic::UseItem(
							Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 69));
						const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
						Runtime.SetAt(
							Counters, 79, int16_t(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 69)));
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 61, int16_t(0));
						GameSessionLogic::ConfigureStageObject(Runtime,
							Self,
							Runtime.Field(Self, FieldId::GameSessionArrowModel),
							7,
							64,
							0,
							0,
							1,
							26,
							1,
							1,
							-1,
							1,
							1);
					}
					else
					{
						if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 0) != 19 &&
							Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 58) == 0 &&
							Runtime.At(Sequence, 1) >= 63 && Runtime.At(Sequence, 1) <= 64)
						{
							GameSessionLogic::UseItem(
								Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 75));
							const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
							Runtime.SetAt(Counters,
								79,
								int16_t(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 75)));
							Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 76, int16_t(0));
							GameSessionLogic::ConfigureStageObject(Runtime,
								Self,
								Runtime.Field(Self, FieldId::GameSessionArrowModel),
								7,
								64,
								0,
								0,
								1,
								26,
								1,
								1,
								-1,
								1,
								1);
						}
					}
				}
				else
				{
					if (Runtime.At(Sequence, 0) == 39)
					{
						if (Runtime.At(Sequence, 1) == 0 &&
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 0) == 7)
						{
							Runtime.SetField(Self, FieldId::ProgressDataItemEnabled, 0);
							Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
							DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
							DrawingContextLogic::PushByteState(
								Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
							GameSessionLogic::LoadObjectImages(Runtime, Self, 39);
							GameSessionLogic::LoadAnimationTables(Runtime, Self, 39);
							GameSessionLogic::ResetViewCounters(Runtime, Self);
							const GameValue ArrowModel = Runtime.Field(Self, FieldId::GameSessionArrowModel);
							const GameValue Counter =
								Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
							GameSessionLogic::ConfigureStageObject(Runtime,
								Self,
								ArrowModel,
								9,
								0,
								Counter,
								Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
								1,
								39,
								1,
								0,
								-1,
								2,
								0);
						}
					}
					else
					{
						if (Runtime.At(Sequence, 0) == 33)
						{
							const GameValue DialogObject2 = Runtime.Field(Self, FieldId::GameSessionDialogObject);
							const GameValue Counter =
								Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
							GameSessionLogic::ConfigureStageObject(Runtime,
								Self,
								DialogObject2,
								2,
								0,
								Counter,
								Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
								1,
								39,
								1,
								1,
								-1,
								2,
								1);
						}
					}
				}
			}
		}
	}
	else
	{
		const GameValue AnimationGroups5 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
		const GameValue AnimationTables4 = Runtime.At(AnimationGroups5, Runtime.At(Sequence, 0));
		const GameValue AnimationTable3 = Runtime.At(AnimationTables4, Runtime.At(Sequence, 1));

		if (Runtime.At(Runtime.At(AnimationTable3, Runtime.At(Sequence, 2)), 0) == -1 && Runtime.At(Sequence, 0) == 33)
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 73, int16_t(1));
			const GameValue DialogObject2 = Runtime.Field(Self, FieldId::GameSessionDialogObject);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
			GameSessionLogic::ConfigureStageObject(Runtime,
				Self,
				DialogObject2,
				0,
				0,
				Counter,
				Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
				1,
				33,
				1,
				0,
				-1,
				2,
				1);
			const GameValue DialogObject = Runtime.Field(Self, FieldId::GameSessionDialogObject);
			const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
			GameSessionLogic::ConfigureStageObject(Runtime,
				Self,
				DialogObject,
				1,
				1,
				Counter2,
				Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
				1,
				33,
				1,
				1,
				-1,
				2,
				0);
		}
	}

	if (Runtime.At(Sequence, 0) < 44)
	{
		return;
	}

	if (Runtime.At(Sequence, 0) > 49)
	{
		return;
	}

	const GameValue AnimationGroups8 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables7 = Runtime.At(AnimationGroups8, Runtime.At(Sequence, 0));
	const GameValue AnimationTable4 = Runtime.At(AnimationTables7, Runtime.At(Sequence, 1));

	if (Runtime.At(Runtime.At(AnimationTable4, Runtime.At(Sequence, 2)), 0) == 0)
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 1, int16_t(1));
		return;
	}

	const GameValue AnimationGroups9 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables8 = Runtime.At(AnimationGroups9, Runtime.At(Sequence, 0));
	const GameValue AnimationTable5 = Runtime.At(AnimationTables8, Runtime.At(Sequence, 1));

	if (Runtime.At(Runtime.At(AnimationTable5, Runtime.At(Sequence, 2)), 0) == -1)
	{
		if (Runtime.At(Sequence, 0) != 44)
		{
			return;
		}

		const GameValue StageModel = Runtime.Field(Self, FieldId::GameSessionStageModel);
		const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
		const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14);
		GameSessionLogic::ConfigureStageObject(
			Runtime, Self, StageModel, 1, 1, Counter, Counter2, 1, Runtime.At(Sequence, 0), 1, 1, -1, 2, 0);
		return;
	}

	const GameValue AnimationGroups10 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables9 = Runtime.At(AnimationGroups10, Runtime.At(Sequence, 0));
	const GameValue AnimationTable6 = Runtime.At(AnimationTables9, Runtime.At(Sequence, 1));

	if (Runtime.At(Runtime.At(AnimationTable6, Runtime.At(Sequence, 2)), 0) == -2)
	{
		if (Runtime.At(Sequence, 0) != 44)
		{
			return;
		}

		const GameValue StageModel = Runtime.Field(Self, FieldId::GameSessionStageModel);
		const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
		const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14);
		GameSessionLogic::ConfigureStageObject(
			Runtime, Self, StageModel, 1, 2, Counter, Counter2, 1, Runtime.At(Sequence, 0), 1, 1, -1, 2, 0);
		return;
	}

	const GameValue AnimationGroups11 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables10 = Runtime.At(AnimationGroups11, Runtime.At(Sequence, 0));
	const GameValue AnimationTable7 = Runtime.At(AnimationTables10, Runtime.At(Sequence, 1));

	if (Runtime.At(Runtime.At(AnimationTable7, Runtime.At(Sequence, 2)), 0) == -3)
	{
		GameSessionLogic::SetTransition(Runtime, Self, 0, 8, 0);
		return;
	}

	const GameValue AnimationGroups12 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables11 = Runtime.At(AnimationGroups12, Runtime.At(Sequence, 0));
	const GameValue AnimationTable8 = Runtime.At(AnimationTables11, Runtime.At(Sequence, 1));

	if (Runtime.At(Runtime.At(AnimationTable8, Runtime.At(Sequence, 2)), 0) == -4)
	{
		GameSessionLogic::SetTransition(Runtime, Self, 1, 8, 0);
		return;
	}

	const GameValue AnimationGroups13 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables12 = Runtime.At(AnimationGroups13, Runtime.At(Sequence, 0));
	const GameValue AnimationTable9 = Runtime.At(AnimationTables12, Runtime.At(Sequence, 1));

	if (Runtime.At(Runtime.At(AnimationTable9, Runtime.At(Sequence, 2)), 0) == -5)
	{
		GameSessionLogic::SetTransition(Runtime, Self, 3, 4, 0);
		return;
	}

	const GameValue AnimationGroups14 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables13 = Runtime.At(AnimationGroups14, Runtime.At(Sequence, 0));
	const GameValue AnimationTable10 = Runtime.At(AnimationTables13, Runtime.At(Sequence, 1));

	if (Runtime.At(Runtime.At(AnimationTable10, Runtime.At(Sequence, 2)), 0) == -6)
	{
		if (Runtime.At(Sequence, 0) == 44)
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 0, 0);
			const GameValue EquipmentValues = Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
			Runtime.SetAt(EquipmentValues,
				10,
				int16_t(
					DrawingContextLogic::RandomBelow(Runtime, RandomRules::GameSessionUpdateObjectSequenceChoices)));
			DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 32);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
		}
		else
		{
			if (Runtime.At(Sequence, 0) != 46 && Runtime.At(Sequence, 0) != 47 && Runtime.At(Sequence, 0) != 48)
			{
				if (Runtime.At(Sequence, 0) != 45)
				{
					if (Runtime.At(Sequence, 0) == 49)
					{
						GameSessionLogic::BeginScreenTransition(Runtime, Self);
					}
				}
				else
				{
					Runtime.SetField(Self, FieldId::AnimationLibraryStageIndex, 1);
					Runtime.SetField(Self, FieldId::AnimationLibraryLocationIndex, 0);
					Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 0, 0);
					const GameValue EquipmentValues = Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
					Runtime.SetAt(EquipmentValues, 10, IntMath::Add(Runtime.At(EquipmentValues, 10), 1));
					const GameValue EquipmentValues2 = Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
					const GameValue EquipmentValueEntry =
						Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 10);
					const GameValue Matches = EquipmentValueEntry < GameSessionLogic::ProgressThreshold(Runtime, Self);
					const GameValue Index = 10;
					const GameValue EquipmentValueEntry2 =
						Matches == 0 ? 0 : Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 10);
					Runtime.SetAt(EquipmentValues2, Index, EquipmentValueEntry2);
					DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 36);
					Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
				}
			}
			else
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 0, 0);
				const GameValue EquipmentValues = Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
				Runtime.SetAt(EquipmentValues, 10, IntMath::Add(Runtime.At(EquipmentValues, 10), 1));
				const GameValue EquipmentValues2 = Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
				const GameValue EquipmentValueEntry =
					Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 10);
				const GameValue Matches = EquipmentValueEntry < GameSessionLogic::ProgressThreshold(Runtime, Self);
				const GameValue Index = 10;
				const GameValue EquipmentValueEntry2 =
					Matches == 0 ? 0 : Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 10);
				Runtime.SetAt(EquipmentValues2, Index, EquipmentValueEntry2);
				DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 36);
				Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
			}
		}

		Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
		return;
	}

	const GameValue AnimationGroups15 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables14 = Runtime.At(AnimationGroups15, Runtime.At(Sequence, 0));
	const GameValue AnimationTable11 = Runtime.At(AnimationTables14, Runtime.At(Sequence, 1));

	if (Runtime.At(Runtime.At(AnimationTable11, Runtime.At(Sequence, 2)), 0) == -7)
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 99, int16_t(1));

		if (Runtime.At(Sequence, 0) == 46)
		{
			const GameValue StageModel = Runtime.Field(Self, FieldId::GameSessionStageModel);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
			const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14);
			GameSessionLogic::ConfigureStageObject(
				Runtime, Self, StageModel, 1, 2, Counter, Counter2, 1, Runtime.At(Sequence, 0), 1, 1, -1, 2, 0);
			return;
		}

		if (Runtime.At(Sequence, 0) == 47)
		{
			const GameValue StageModel = Runtime.Field(Self, FieldId::GameSessionStageModel);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
			const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14);
			GameSessionLogic::ConfigureStageObject(
				Runtime, Self, StageModel, 1, 2, Counter, Counter2, 1, Runtime.At(Sequence, 0), 1, 1, -1, 2, 0);
			return;
		}

		if (Runtime.At(Sequence, 0) == 48)
		{
			const GameValue StageModel = Runtime.Field(Self, FieldId::GameSessionStageModel);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
			const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14);
			GameSessionLogic::ConfigureStageObject(
				Runtime, Self, StageModel, 1, 1, Counter, Counter2, 1, Runtime.At(Sequence, 0), 1, 1, -1, 2, 0);
			return;
		}

		if (Runtime.At(Sequence, 0) != 49)
		{
			return;
		}

		const GameValue StageModel2 = Runtime.Field(Self, FieldId::GameSessionStageModel);
		const GameValue Counter3 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
		const GameValue Counter4 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14);
		GameSessionLogic::ConfigureStageObject(
			Runtime, Self, StageModel2, 1, 2, Counter3, Counter4, 1, Runtime.At(Sequence, 0), 1, 1, -1, 2, 0);
		return;
	}

	const GameValue AnimationGroups16 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables15 = Runtime.At(AnimationGroups16, Runtime.At(Sequence, 0));
	const GameValue AnimationTable12 = Runtime.At(AnimationTables15, Runtime.At(Sequence, 1));

	if (Runtime.At(Runtime.At(AnimationTable12, Runtime.At(Sequence, 2)), 0) == -8)
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 99, int16_t(2));

		if (Runtime.At(Sequence, 0) == 46)
		{
			const GameValue StageModel = Runtime.Field(Self, FieldId::GameSessionStageModel);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
			const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14);
			GameSessionLogic::ConfigureStageObject(
				Runtime, Self, StageModel, 1, 3, Counter, Counter2, 1, Runtime.At(Sequence, 0), 1, 1, -1, 2, 0);
			return;
		}

		if (Runtime.At(Sequence, 0) == 47)
		{
			const GameValue StageModel = Runtime.Field(Self, FieldId::GameSessionStageModel);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
			const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14);
			GameSessionLogic::ConfigureStageObject(
				Runtime, Self, StageModel, 1, 3, Counter, Counter2, 1, Runtime.At(Sequence, 0), 1, 1, -1, 2, 0);
			return;
		}

		if (Runtime.At(Sequence, 0) == 48)
		{
			const GameValue StageModel = Runtime.Field(Self, FieldId::GameSessionStageModel);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
			const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14);
			GameSessionLogic::ConfigureStageObject(
				Runtime, Self, StageModel, 1, 1, Counter, Counter2, 1, Runtime.At(Sequence, 0), 1, 1, -1, 2, 0);
			return;
		}

		if (Runtime.At(Sequence, 0) != 49)
		{
			return;
		}

		const GameValue StageModel2 = Runtime.Field(Self, FieldId::GameSessionStageModel);
		const GameValue Counter3 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
		const GameValue Counter4 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14);
		GameSessionLogic::ConfigureStageObject(
			Runtime, Self, StageModel2, 1, 3, Counter3, Counter4, 1, Runtime.At(Sequence, 0), 1, 1, -1, 2, 0);
		return;
	}

	const GameValue AnimationGroups17 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables16 = Runtime.At(AnimationGroups17, Runtime.At(Sequence, 0));
	const GameValue AnimationTable13 = Runtime.At(AnimationTables16, Runtime.At(Sequence, 1));

	if (Runtime.At(Runtime.At(AnimationTable13, Runtime.At(Sequence, 2)), 0) == -9)
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 99, int16_t(3));

		if (Runtime.At(Sequence, 0) == 46)
		{
			const GameValue StageModel = Runtime.Field(Self, FieldId::GameSessionStageModel);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
			const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14);
			GameSessionLogic::ConfigureStageObject(
				Runtime, Self, StageModel, 1, 4, Counter, Counter2, 1, Runtime.At(Sequence, 0), 1, 1, -1, 2, 0);
			return;
		}

		if (Runtime.At(Sequence, 0) == 47)
		{
			const GameValue StageModel = Runtime.Field(Self, FieldId::GameSessionStageModel);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
			const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14);
			GameSessionLogic::ConfigureStageObject(
				Runtime, Self, StageModel, 1, 1, Counter, Counter2, 1, Runtime.At(Sequence, 0), 1, 1, -1, 2, 0);
			return;
		}

		if (Runtime.At(Sequence, 0) == 48)
		{
			const GameValue StageModel = Runtime.Field(Self, FieldId::GameSessionStageModel);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
			const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14);
			GameSessionLogic::ConfigureStageObject(
				Runtime, Self, StageModel, 1, 1, Counter, Counter2, 1, Runtime.At(Sequence, 0), 1, 1, -1, 2, 0);
			return;
		}

		if (Runtime.At(Sequence, 0) != 49)
		{
			return;
		}

		const GameValue StageModel2 = Runtime.Field(Self, FieldId::GameSessionStageModel);
		const GameValue Counter3 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
		const GameValue Counter4 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14);
		GameSessionLogic::ConfigureStageObject(
			Runtime, Self, StageModel2, 1, 4, Counter3, Counter4, 1, Runtime.At(Sequence, 0), 1, 1, -1, 2, 0);
		return;
	}

	const GameValue AnimationGroups18 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables17 = Runtime.At(AnimationGroups18, Runtime.At(Sequence, 0));
	const GameValue AnimationTable14 = Runtime.At(AnimationTables17, Runtime.At(Sequence, 1));

	if (Runtime.At(Runtime.At(AnimationTable14, Runtime.At(Sequence, 2)), 0) == -10)
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 99, int16_t(4));

		if (Runtime.At(Sequence, 0) == 46)
		{
			const GameValue StageModel = Runtime.Field(Self, FieldId::GameSessionStageModel);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
			const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14);
			GameSessionLogic::ConfigureStageObject(
				Runtime, Self, StageModel, 1, 1, Counter, Counter2, 1, Runtime.At(Sequence, 0), 1, 1, -1, 2, 0);
			return;
		}

		if (Runtime.At(Sequence, 0) == 48)
		{
			const GameValue StageModel = Runtime.Field(Self, FieldId::GameSessionStageModel);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
			const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14);
			GameSessionLogic::ConfigureStageObject(
				Runtime, Self, StageModel, 1, 1, Counter, Counter2, 1, Runtime.At(Sequence, 0), 1, 1, -1, 2, 0);
			return;
		}

		if (Runtime.At(Sequence, 0) != 49)
		{
			return;
		}

		const GameValue StageModel2 = Runtime.Field(Self, FieldId::GameSessionStageModel);
		const GameValue Counter3 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
		const GameValue Counter4 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14);
		GameSessionLogic::ConfigureStageObject(
			Runtime, Self, StageModel2, 1, 5, Counter3, Counter4, 1, Runtime.At(Sequence, 0), 1, 1, -1, 2, 0);
		return;
	}

	const GameValue AnimationGroups19 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables18 = Runtime.At(AnimationGroups19, Runtime.At(Sequence, 0));
	const GameValue AnimationTable15 = Runtime.At(AnimationTables18, Runtime.At(Sequence, 1));

	if (Runtime.At(Runtime.At(AnimationTable15, Runtime.At(Sequence, 2)), 0) == -11)
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 99, int16_t(0));

		if (Runtime.At(Sequence, 0) != 49)
		{
			return;
		}

		const GameValue StageModel = Runtime.Field(Self, FieldId::GameSessionStageModel);
		const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
		const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14);
		GameSessionLogic::ConfigureStageObject(
			Runtime, Self, StageModel, 1, 1, Counter, Counter2, 1, Runtime.At(Sequence, 0), 1, 1, -1, 2, 0);
		return;
	}

	const GameValue AnimationGroups20 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables19 = Runtime.At(AnimationGroups20, Runtime.At(Sequence, 0));
	const GameValue AnimationTable16 = Runtime.At(AnimationTables19, Runtime.At(Sequence, 1));

	if (Runtime.At(Runtime.At(AnimationTable16, Runtime.At(Sequence, 2)), 0) == -12)
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 99, int16_t(5));

		if (Runtime.At(Sequence, 0) != 49)
		{
			return;
		}

		const GameValue StageModel = Runtime.Field(Self, FieldId::GameSessionStageModel);
		const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
		const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14);
		GameSessionLogic::ConfigureStageObject(
			Runtime, Self, StageModel, 1, 6, Counter, Counter2, 1, Runtime.At(Sequence, 0), 1, 1, -1, 2, 0);
		return;
	}

	const GameValue AnimationGroups21 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables20 = Runtime.At(AnimationGroups21, Runtime.At(Sequence, 0));
	const GameValue AnimationTable17 = Runtime.At(AnimationTables20, Runtime.At(Sequence, 1));

	if (Runtime.At(Runtime.At(AnimationTable17, Runtime.At(Sequence, 2)), 0) == -13)
	{
		const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
		Runtime.SetAt(Counters,
			70,
			int16_t(GameSessionLogic::ClampShort(
				Runtime, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 70), 2, 2, 9)));
		const GameValue AttackBounds = Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
		const GameValue AttackBoundEntry = Runtime.At(AttackBounds, Runtime.At(Sequence, 0));
		const GameValue AnimationGroups5 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
		const GameValue AnimationTables4 = Runtime.At(AnimationGroups5, Runtime.At(Sequence, 0));
		const GameValue AnimationTable3 = Runtime.At(AnimationTables4, Runtime.At(Sequence, 1));
		const GameValue UpdateObjectSequenceStep = IntMath::Add(120,
			Runtime.At(
				Runtime.At(AttackBoundEntry, Runtime.At(Runtime.At(AnimationTable3, Runtime.At(Sequence, 2)), 1)), 0));
		const GameValue AttackBounds2 = Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
		const GameValue AttackBounds2Entry = Runtime.At(AttackBounds2, Runtime.At(Sequence, 0));
		const GameValue AnimationGroups6 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
		const GameValue AnimationTables5 = Runtime.At(AnimationGroups6, Runtime.At(Sequence, 0));
		const GameValue AnimationTable18 = Runtime.At(AnimationTables5, Runtime.At(Sequence, 1));
		const GameValue UpdateObjectSequenceStep2 = IntMath::Subtract(-160,
			Runtime.At(
				Runtime.At(AttackBounds2Entry, Runtime.At(Runtime.At(AnimationTable18, Runtime.At(Sequence, 2)), 1)),
				1));
		GameSessionLogic::ResetViewCounters(Runtime, Self);
		const GameValue StageModel = Runtime.Field(Self, FieldId::GameSessionStageModel);
		const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 70);
		const GameValue Sum = IntMath::Add(66, DrawingContextLogic::RandomBelow(Runtime, 3));
		const GameValue CounterEntry =
			IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13), UpdateObjectSequenceStep);
		GameSessionLogic::ConfigureStageObject(Runtime,
			Self,
			StageModel,
			Counter,
			Sum,
			CounterEntry,
			IntMath::Add(
				Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14), UpdateObjectSequenceStep2),
			1,
			26,
			1,
			1,
			-1,
			0,
			1);
		const GameValue StageModel2 = Runtime.Field(Self, FieldId::GameSessionStageModel);
		const GameValue CounterEntry2 =
			IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 70), 1);
		const GameValue Sum4 = IntMath::Add(
			69, DrawingContextLogic::RandomBelow(Runtime, RandomRules::GameSessionUpdateObjectSequenceChoicesStep2));
		const GameValue CounterEntry3 =
			IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13), UpdateObjectSequenceStep);
		GameSessionLogic::ConfigureStageObject(Runtime,
			Self,
			StageModel2,
			CounterEntry2,
			Sum4,
			CounterEntry3,
			IntMath::Add(
				Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14), UpdateObjectSequenceStep2),
			1,
			26,
			1,
			1,
			-1,
			0,
			1);
		return;
	}

	const GameValue AnimationGroups22 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables21 = Runtime.At(AnimationGroups22, Runtime.At(Sequence, 0));
	const GameValue AnimationTable19 = Runtime.At(AnimationTables21, Runtime.At(Sequence, 1));

	if (Runtime.At(Runtime.At(AnimationTable19, Runtime.At(Sequence, 2)), 0) > -40)
	{
		return;
	}

	Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);

	if (Runtime.At(Sequence, 0) == 44)
	{
		const GameValue AnimationGroups5 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
		const GameValue AnimationTables4 = Runtime.At(AnimationGroups5, Runtime.At(Sequence, 0));
		const GameValue AnimationTable3 = Runtime.At(AnimationTables4, Runtime.At(Sequence, 1));
		GameSessionLogic::TriggerEvent(Runtime,
			Self,
			IntMath::Add(
				132, IntMath::Subtract(-40, Runtime.At(Runtime.At(AnimationTable3, Runtime.At(Sequence, 2)), 0))));
	}
	else
	{
		if (Runtime.At(Sequence, 0) == 45)
		{
			const GameValue AnimationGroups5 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
			const GameValue AnimationTables4 = Runtime.At(AnimationGroups5, Runtime.At(Sequence, 0));
			const GameValue AnimationTable3 = Runtime.At(AnimationTables4, Runtime.At(Sequence, 1));
			GameSessionLogic::TriggerEvent(Runtime,
				Self,
				IntMath::Add(
					139, IntMath::Subtract(-40, Runtime.At(Runtime.At(AnimationTable3, Runtime.At(Sequence, 2)), 0))));
		}
		else
		{
			if (Runtime.At(Sequence, 0) == 46)
			{
				const GameValue AnimationGroups5 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
				const GameValue AnimationTables4 = Runtime.At(AnimationGroups5, Runtime.At(Sequence, 0));
				const GameValue AnimationTable3 = Runtime.At(AnimationTables4, Runtime.At(Sequence, 1));
				GameSessionLogic::TriggerEvent(Runtime,
					Self,
					IntMath::Add(142,
						IntMath::Subtract(-40, Runtime.At(Runtime.At(AnimationTable3, Runtime.At(Sequence, 2)), 0))));
			}
			else
			{
				if (Runtime.At(Sequence, 0) == 47)
				{
					const GameValue AnimationGroups5 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
					const GameValue AnimationTables4 = Runtime.At(AnimationGroups5, Runtime.At(Sequence, 0));
					const GameValue AnimationTable3 = Runtime.At(AnimationTables4, Runtime.At(Sequence, 1));
					GameSessionLogic::TriggerEvent(Runtime,
						Self,
						IntMath::Add(147,
							IntMath::Subtract(
								-40, Runtime.At(Runtime.At(AnimationTable3, Runtime.At(Sequence, 2)), 0))));
				}
				else
				{
					if (Runtime.At(Sequence, 0) == 48)
					{
						const GameValue AnimationGroups5 =
							Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
						const GameValue AnimationTables4 = Runtime.At(AnimationGroups5, Runtime.At(Sequence, 0));
						const GameValue AnimationTable3 = Runtime.At(AnimationTables4, Runtime.At(Sequence, 1));
						GameSessionLogic::TriggerEvent(Runtime,
							Self,
							IntMath::Add(151,
								IntMath::Subtract(
									-40, Runtime.At(Runtime.At(AnimationTable3, Runtime.At(Sequence, 2)), 0))));
					}
				}
			}
		}
	}

	GameSessionLogic::TriggerEvent(Runtime, Self, 159);
}

void GameSessionLogic::UpdateStageObject(Engine& Runtime, GameValue Self, GameValue StageObject)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (StageObject == 0)
	{
		return;
	}

	const GameValue ModelIndex = Runtime.Field(StageObject, FieldId::StageDataModelIndex);
	const GameValue AnimationTables =
		Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups), ModelIndex);
	const GameValue AdjustedAnimationTables = IntMath::Subtract(
		Runtime.Length(
			Runtime.At(AnimationTables, Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0))),
		2);
	const GameValue ObjectStateEntry = Runtime.At(Runtime.Field(StageObject, FieldId::StageDataObjectState), 0);

	if (ObjectStateEntry < Runtime.At(Runtime.Field(StageObject, FieldId::StageDataObjectState), 1))
	{
		const GameValue ObjectState = Runtime.Field(StageObject, FieldId::StageDataObjectState);
		Runtime.SetAt(ObjectState, 0, int8_t(int8_t(IntMath::Add(Runtime.At(ObjectState, 0), 1))));
	}

	const GameValue ObjectStateEntry2 = Runtime.At(Runtime.Field(StageObject, FieldId::StageDataObjectState), 0);

	if (ObjectStateEntry2 >= Runtime.At(Runtime.Field(StageObject, FieldId::StageDataObjectState), 1))
	{
		Runtime.SetAt(Runtime.Field(StageObject, FieldId::StageDataObjectState), 0, int8_t(0));
		const GameValue FramePhase2 = int8_t(IntMath::Add(Runtime.Field(StageObject, FieldId::StageDataFramePhase), 1));

		Runtime.SetField(StageObject, FieldId::StageDataFramePhase, FramePhase2);
		const GameValue AnimationTables2 =
			Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups), ModelIndex);
		const GameValue AnimationTable =
			Runtime.At(AnimationTables2, Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0));

		if (FramePhase2 >=
			Runtime.At(Runtime.At(AnimationTable, Runtime.Field(StageObject, FieldId::StageDataFrameIndex)), 0))
		{
			if (Runtime.Field(StageObject, FieldId::StageDataFrameIndex) < AdjustedAnimationTables)
			{
				Runtime.SetField(StageObject,
					FieldId::StageDataFrameIndex,
					IntMath::Add(Runtime.Field(StageObject, FieldId::StageDataFrameIndex), 1));
				Runtime.SetField(StageObject, FieldId::StageDataFramePhase, 0);
			}

			if (Runtime.Field(StageObject, FieldId::StageDataFrameIndex) >= AdjustedAnimationTables)
			{
				const GameValue FramePhase = Runtime.Field(StageObject, FieldId::StageDataFramePhase);
				const GameValue AnimationTables3 =
					Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups), ModelIndex);
				const GameValue AnimationTable2 = Runtime.At(
					AnimationTables3, Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0));

				if (FramePhase >=
					Runtime.At(
						Runtime.At(AnimationTable2, Runtime.Field(StageObject, FieldId::StageDataFrameIndex)), 0))
				{
					Runtime.SetField(StageObject, FieldId::StageDataFramePhase, 0);
					const GameValue AnimationTables4 =
						Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups), ModelIndex);
					const GameValue AnimationTable3 = Runtime.At(
						AnimationTables4, Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0));

					if (Runtime.At(Runtime.At(AnimationTable3, IntMath::Add(AdjustedAnimationTables, 1)), 0) != 0)
					{
						const GameValue FrameTicks = Runtime.Field(StageObject, FieldId::StageDataFrameTicks);
						const GameValue AnimationTables5 =
							Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups), ModelIndex);
						const GameValue AnimationTable4 = Runtime.At(
							AnimationTables5, Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0));

						if (FrameTicks <
							Runtime.At(Runtime.At(AnimationTable4, IntMath::Add(AdjustedAnimationTables, 1)), 0))
						{
							Runtime.SetField(StageObject,
								FieldId::StageDataFrameTicks,
								IntMath::Add(Runtime.Field(StageObject, FieldId::StageDataFrameTicks), 1));
						}

						const GameValue FrameTicks2 = Runtime.Field(StageObject, FieldId::StageDataFrameTicks);
						const GameValue AnimationTables6 =
							Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups), ModelIndex);
						const GameValue AnimationTable5 = Runtime.At(
							AnimationTables6, Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0));

						if (FrameTicks2 >=
							Runtime.At(Runtime.At(AnimationTable5, IntMath::Add(AdjustedAnimationTables, 1)), 0))
						{
							const GameValue AnimationTables7 =
								Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups), ModelIndex);
							const GameValue AnimationTable6 = Runtime.At(AnimationTables7,
								Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0));
							Runtime.SetField(StageObject,
								FieldId::StageDataFrameTicks,
								Runtime.At(Runtime.At(AnimationTable6, IntMath::Add(AdjustedAnimationTables, 1)), 0));
							Runtime.SetField(StageObject, FieldId::StageDataAnimationFinished, 1);
						}
						else
						{
							Runtime.SetField(StageObject, FieldId::StageDataFrameIndex, 0);
						}
					}
					else
					{
						Runtime.SetField(StageObject, FieldId::StageDataFrameIndex, 0);
					}
				}
			}
		}
	}

	const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables8 =
		Runtime.At(AnimationGroups, Runtime.Field(StageObject, FieldId::StageDataModelIndex));
	const GameValue AnimationTable7 =
		Runtime.At(AnimationTables8, Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0));

	if (Runtime.At(Runtime.At(AnimationTable7, Runtime.Field(StageObject, FieldId::StageDataFrameIndex)), 0) == 0)
	{
		if (Runtime.Field(StageObject, FieldId::StageDataModelIndex) == 0)
		{
			if (Runtime.At(Runtime.Field(StageObject, FieldId::StageDataStateHistory), 0) == 13)
			{
				Runtime.SetField(StageObject, FieldId::StageDataActionChanged, 1);
			}
			else
			{
				if (Runtime.At(Runtime.Field(StageObject, FieldId::StageDataStateHistory), 0) == 22)
				{
					const GameValue Hero3 =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);

					if (Runtime.At(Runtime.At(Runtime.At(Hero3,
												  Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
													  FieldId::StageDataVariantIndex)),
									   0),
							0) == 0)
					{
						Runtime.SetField(StageObject, FieldId::StageDataActionChanged, 1);
					}
					else
					{
						const GameValue Hero4 = Runtime.Field(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);
						Runtime.SetAt(Runtime.At(Runtime.At(Hero4,
													 Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														 FieldId::StageDataVariantIndex)),
										  0),
							0,
							int16_t(0));
						const GameValue Hero5 = Runtime.Field(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorReactionOptions);
						const GameValue Hero6 = Runtime.Field(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex);
						Runtime.SetAt(Hero5, Hero6, int8_t(int8_t(IntMath::Subtract(Runtime.At(Hero5, Hero6), 1))));
					}
				}
			}
		}
		else
		{
			if (Runtime.Field(StageObject, FieldId::StageDataModelIndex) == 7)
			{
				if (Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0) == 2)
				{
					Runtime.SetField(StageObject, FieldId::StageDataActionChanged, 1);
					Runtime.SetField(StageObject, FieldId::StageDataVariantIndex, 0);
				}
			}
			else
			{
				if (Runtime.Field(StageObject, FieldId::StageDataModelIndex) < 12 ||
					Runtime.Field(StageObject, FieldId::StageDataModelIndex) > 19)
				{
					if (Runtime.Field(StageObject, FieldId::StageDataModelIndex) == 37)
					{
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 1, int16_t(1));
					}
					else
					{
						if (Runtime.Field(StageObject, FieldId::StageDataModelIndex) == 29 &&
							Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0) == 1)
						{
							GameSessionLogic::SetObjectAction(Runtime, Self, StageObject, 0, 0);
							Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 35, int16_t(0));
						}
					}
				}
				else
				{
					if (Runtime.At(Runtime.Field(StageObject, FieldId::StageDataStateHistory), 0) == 10)
					{
						if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 55) == 0)
						{
							Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 1, int16_t(1));
							Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 55, int16_t(25));
						}

						GameSessionLogic::SetStageCounter(Runtime, Self, 0, 4);
						Runtime.Check(StageObject, Kind::BattleActor);
						GameSessionLogic::UpdateActorCounters(Runtime, Self, StageObject, 0);
					}
					else
					{
						if (Runtime.Field(StageObject, FieldId::StageDataActorType) == 12)
						{
							if (Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0) != 6 &&
								Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0) != 7)
							{
								if (Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0) == 10)
								{
									Runtime.Check(StageObject, Kind::EnemyActor);
									GameSessionLogic::UpdateEnemyGroup(Runtime, Self, StageObject);
								}
							}
							else
							{
								Runtime.SetField(StageObject, FieldId::StageDataActionChanged, 1);
								Runtime.SetField(StageObject, FieldId::StageDataVariantIndex, 1);
								GameSessionLogic::SetStageCounter(Runtime, Self, 0, 7);
							}
						}
						else
						{
							if (Runtime.Field(StageObject, FieldId::StageDataActorType) == 13)
							{
								if (Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0) == 15)
								{
									Runtime.Check(StageObject, Kind::EnemyActor);
									GameSessionLogic::UpdateEnemyGroup(Runtime, Self, StageObject);
								}
							}
							else
							{
								if (Runtime.Field(StageObject, FieldId::StageDataActorType) != 14)
								{
									if (Runtime.Field(StageObject, FieldId::StageDataActorType) == 15)
									{
										if (Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0) ==
											4)
										{
											Runtime.SetField(StageObject, FieldId::StageDataActionChanged, 1);
											Runtime.SetField(StageObject, FieldId::StageDataVariantIndex, 0);
										}
										else
										{
											if (Runtime.At(
													Runtime.Field(StageObject, FieldId::StageDataActionState), 0) == 8)
											{
												Runtime.Check(StageObject, Kind::EnemyActor);
												GameSessionLogic::UpdateEnemyGroup(Runtime, Self, StageObject);
											}
										}
									}
								}
								else
								{
									if (Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0) == 3)
									{
										Runtime.SetField(StageObject, FieldId::StageDataActionChanged, 1);
										Runtime.SetField(StageObject, FieldId::StageDataVariantIndex, 0);
									}
									else
									{
										if (Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0) ==
											4)
										{
											Runtime.SetField(StageObject, FieldId::StageDataActionChanged, 1);
											Runtime.SetField(StageObject, FieldId::StageDataVariantIndex, 1);
										}
										else
										{
											if (Runtime.At(
													Runtime.Field(StageObject, FieldId::StageDataActionState), 0) == 5)
											{
												Runtime.SetField(StageObject, FieldId::StageDataActionChanged, 1);
												Runtime.SetField(StageObject, FieldId::StageDataVariantIndex, 2);
											}
											else
											{
												if (Runtime.At(
														Runtime.Field(StageObject, FieldId::StageDataActionState), 0) ==
													6)
												{
													Runtime.SetField(StageObject, FieldId::StageDataActionChanged, 1);
													Runtime.SetField(StageObject, FieldId::StageDataVariantIndex, 3);
												}
												else
												{
													if (Runtime.At(
															Runtime.Field(StageObject, FieldId::StageDataActionState),
															0) == 12)
													{
														Runtime.Check(StageObject, Kind::EnemyActor);
														GameSessionLogic::UpdateEnemyGroup(Runtime, Self, StageObject);
													}
													else
													{
														if (Runtime.At(Runtime.Field(
																		   StageObject, FieldId::StageDataActionState),
																0) == 8 &&
															Runtime.At(
																Runtime.Field(Self, FieldId::GameSessionOverlayTimers),
																0) == 0)
														{
															if (Runtime.At(
																	Runtime.Field(Self, FieldId::SessionTablesCounters),
																	90) != 1)
															{
																const GameValue ModelFrameGroups = Runtime.Field(
																	Self, FieldId::AnimationLibraryModelFrameGroups);
																Runtime.SetAt(ModelFrameGroups,
																	0,
																	Runtime.At(
																		Runtime.Field(Self,
																			FieldId::AnimationLibraryModelFrameGroups),
																		25));
																const GameValue PoseBounds = Runtime.Field(
																	Self, FieldId::AnimationLibraryPoseBounds);
																Runtime.SetAt(PoseBounds,
																	0,
																	Runtime.At(Runtime.Field(Self,
																				   FieldId::AnimationLibraryPoseBounds),
																		25));
																const GameValue AnimationGroups2 = Runtime.Field(
																	Self, FieldId::AnimationLibraryAnimationGroups);
																Runtime.SetAt(AnimationGroups2,
																	0,
																	Runtime.At(
																		Runtime.Field(Self,
																			FieldId::AnimationLibraryAnimationGroups),
																		25));
																const GameValue AttackBounds = Runtime.Field(
																	Self, FieldId::AnimationLibraryAttackBounds);
																Runtime.SetAt(AttackBounds,
																	0,
																	Runtime.At(
																		Runtime.Field(Self,
																			FieldId::AnimationLibraryAttackBounds),
																		25));
																Runtime.SetField(Self,
																	FieldId::GameSessionModelPlacement,
																	AnimationLibraryLogic::ReadPoseBounds(
																		Runtime, Self, StageObject));
																const GameValue Hero =
																	Runtime.Field(Self, FieldId::GameSessionHero);
																const GameValue WorldY =
																	Runtime.Field(Hero, FieldId::StageDataWorldY);
																Runtime.SetField(Hero,
																	FieldId::StageDataWorldY,
																	IntMath::Add(WorldY,
																		Runtime.At(
																			Runtime.Field(Self,
																				FieldId::GameSessionModelPlacement),
																			3)));
																Runtime.SetAt(
																	Runtime.Field(Self, FieldId::SessionTablesCounters),
																	90,
																	int16_t(1));
																Runtime.SetAt(
																	Runtime.At(
																		Runtime.Field(Runtime.Field(Self,
																						  FieldId::GameSessionHero),
																			FieldId::StageDataItemRows),
																		19),
																	1,
																	81);
															}
															else
															{
																const GameValue ModelFrameGroups = Runtime.Field(
																	Self, FieldId::AnimationLibraryModelFrameGroups);
																Runtime.SetAt(ModelFrameGroups,
																	0,
																	Runtime.At(
																		Runtime.Field(Self,
																			FieldId::AnimationLibraryModelFrameGroups),
																		24));
																const GameValue PoseBounds = Runtime.Field(
																	Self, FieldId::AnimationLibraryPoseBounds);
																Runtime.SetAt(PoseBounds,
																	0,
																	Runtime.At(Runtime.Field(Self,
																				   FieldId::AnimationLibraryPoseBounds),
																		24));
																const GameValue AnimationGroups2 = Runtime.Field(
																	Self, FieldId::AnimationLibraryAnimationGroups);
																Runtime.SetAt(AnimationGroups2,
																	0,
																	Runtime.At(
																		Runtime.Field(Self,
																			FieldId::AnimationLibraryAnimationGroups),
																		24));
																const GameValue AttackBounds = Runtime.Field(
																	Self, FieldId::AnimationLibraryAttackBounds);
																Runtime.SetAt(AttackBounds,
																	0,
																	Runtime.At(
																		Runtime.Field(Self,
																			FieldId::AnimationLibraryAttackBounds),
																		24));
																Runtime.SetField(Self,
																	FieldId::GameSessionModelPlacement,
																	AnimationLibraryLogic::ReadPoseBounds(
																		Runtime, Self, StageObject));
																const GameValue Hero =
																	Runtime.Field(Self, FieldId::GameSessionHero);
																const GameValue WorldY =
																	Runtime.Field(Hero, FieldId::StageDataWorldY);
																Runtime.SetField(Hero,
																	FieldId::StageDataWorldY,
																	IntMath::Subtract(WorldY,
																		Runtime.At(
																			Runtime.Field(Self,
																				FieldId::GameSessionModelPlacement),
																			3)));

																if (Runtime.Field(Self,
																		FieldId::AnimationLibraryStageVariant) == 2)
																{
																	Runtime.SetAt(Runtime.Field(Self,
																					  FieldId::SessionTablesCounters),
																		90,
																		int16_t(2));
																}
																else
																{
																	Runtime.SetAt(Runtime.Field(Self,
																					  FieldId::SessionTablesCounters),
																		90,
																		int16_t(0));
																}

																Runtime.SetAt(
																	Runtime.At(
																		Runtime.Field(Runtime.Field(Self,
																						  FieldId::GameSessionHero),
																			FieldId::StageDataItemRows),
																		19),
																	1,
																	80);
															}

															if (Runtime.At(Runtime.Field(Runtime.Field(Self,
																							 FieldId::GameSessionHero),
																			   FieldId::BattleActorFlags),
																	5) != 0)
															{
																Runtime.SetAt(
																	Runtime.Field(
																		Runtime.Field(Self, FieldId::GameSessionHero),
																		FieldId::BattleActorFlags),
																	5,
																	int8_t(0));
																Runtime.SetAt(
																	Runtime.Field(
																		Runtime.Field(Self, FieldId::GameSessionHero),
																		FieldId::BattleActorFlags),
																	4,
																	int8_t(1));
															}

															const GameValue Hero3 = Runtime.Field(
																Runtime.Field(Self, FieldId::GameSessionHero),
																FieldId::BattleActorActionValues);

															if (Runtime.At(
																	Runtime.At(
																		Runtime.At(Hero3,
																			Runtime.Field(Runtime.Field(Self,
																							  FieldId::GameSessionHero),
																				FieldId::StageDataVariantIndex)),
																		0),
																	0) == 1)
															{
																const GameValue HeroAttributes = Runtime.Field(
																	Self, FieldId::ProgressDataHeroAttributes);

																if (Runtime.At(
																		Runtime.At(HeroAttributes,
																			Runtime.Field(Runtime.Field(Self,
																							  FieldId::GameSessionHero),
																				FieldId::StageDataVariantIndex)),
																		4) != 2)
																{
																	const GameValue HeroAttributes2 = Runtime.Field(
																		Self, FieldId::ProgressDataHeroAttributes);

																	if (Runtime.At(
																			Runtime.At(HeroAttributes2,
																				Runtime.Field(
																					Runtime.Field(
																						Self, FieldId::GameSessionHero),
																					FieldId::StageDataVariantIndex)),
																			4) == 0)
																	{
																		const GameValue Hero5 =
																			Runtime.Field(Runtime.Field(Self,
																							  FieldId::GameSessionHero),
																				FieldId::BattleActorReactionOptions);
																		const GameValue Hero6 =
																			Runtime.Field(Runtime.Field(Self,
																							  FieldId::GameSessionHero),
																				FieldId::StageDataVariantIndex);
																		Runtime.SetAt(Hero5,
																			Hero6,
																			int8_t(int8_t(IntMath::Subtract(
																				Runtime.At(Hero5, Hero6), 1))));
																		const GameValue Hero4 =
																			Runtime.Field(Runtime.Field(Self,
																							  FieldId::GameSessionHero),
																				FieldId::BattleActorActionValues);
																		Runtime.SetAt(
																			Runtime.At(
																				Runtime.At(Hero4,
																					Runtime.Field(
																						Runtime.Field(Self,
																							FieldId::GameSessionHero),
																						FieldId::
																							StageDataVariantIndex)),
																				0),
																			0,
																			int16_t(0));
																		GameSessionLogic::SetKeyState(
																			Runtime, Self, 55, 0);
																		GameSessionLogic::SetKeyState(
																			Runtime, Self, 57, 0);
																	}
																}
																else
																{
																	const GameValue Hero5 = Runtime.Field(
																		Runtime.Field(Self, FieldId::GameSessionHero),
																		FieldId::BattleActorReactionOptions);
																	const GameValue Hero6 = Runtime.Field(
																		Runtime.Field(Self, FieldId::GameSessionHero),
																		FieldId::StageDataVariantIndex);
																	Runtime.SetAt(Hero5,
																		Hero6,
																		int8_t(int8_t(IntMath::Subtract(
																			Runtime.At(Hero5, Hero6), 1))));
																	const GameValue Hero4 = Runtime.Field(
																		Runtime.Field(Self, FieldId::GameSessionHero),
																		FieldId::BattleActorActionValues);
																	Runtime.SetAt(
																		Runtime.At(
																			Runtime.At(Hero4,
																				Runtime.Field(
																					Runtime.Field(
																						Self, FieldId::GameSessionHero),
																					FieldId::StageDataVariantIndex)),
																			0),
																		0,
																		int16_t(0));
																	GameSessionLogic::SetKeyState(Runtime, Self, 55, 0);
																	GameSessionLogic::SetKeyState(Runtime, Self, 57, 0);
																}
															}

															GameSessionLogic::SetActorState(Runtime,
																Runtime.Field(Self, FieldId::GameSessionHero),
																9,
																0);
															Runtime.SetField(
																Runtime.Field(Self, FieldId::GameSessionHero),
																FieldId::StageDataRestartAction,
																1);
															const GameValue Hero2 =
																Runtime.Field(Self, FieldId::GameSessionHero);
															const GameValue ActorStats =
																Runtime.Field(Self, FieldId::SessionTablesActorStats);
															BattleActorLogic::ReadActorStats(Runtime,
																Hero2,
																ActorStats,
																Runtime.At(
																	Runtime.Field(Self, FieldId::SessionTablesCounters),
																	90),
																1,
																0);

															if (Runtime.At(
																	Runtime.Field(Self, FieldId::SessionTablesCounters),
																	58) == 0)
															{
																GameSessionLogic::SetTransition(Runtime, Self, 3, 5, 0);
															}
														}
													}
												}
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}
	else
	{
		const GameValue AnimationGroups2 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
		const GameValue AnimationTables2 =
			Runtime.At(AnimationGroups2, Runtime.Field(StageObject, FieldId::StageDataModelIndex));
		const GameValue AnimationTable =
			Runtime.At(AnimationTables2, Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0));

		if (Runtime.At(Runtime.At(AnimationTable, Runtime.Field(StageObject, FieldId::StageDataFrameIndex)), 0) == -1)
		{
			if (Runtime.Field(StageObject, FieldId::StageDataModelIndex) != 37)
			{
				if (Runtime.Field(StageObject, FieldId::StageDataModelIndex) >= 12 &&
					Runtime.Field(StageObject, FieldId::StageDataModelIndex) <= 19 &&
					Runtime.At(Runtime.Field(StageObject, FieldId::StageDataStateHistory), 0) == 10)
				{
					if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 54) == 1)
					{
						const GameValue ActorModels3 = Runtime.Field(Self, FieldId::ProgressDataActorModels);
						Runtime.SetAt(
							Runtime.At(
								Runtime.At(ActorModels3, Runtime.Field(StageObject, FieldId::StageDataModelIndex)), 1),
							0,
							int8_t(0));
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 54, int16_t(0));
					}
					else
					{
						const GameValue ActorModels3 = Runtime.Field(Self, FieldId::ProgressDataActorModels);
						const GameValue ModelIndexEntry = Runtime.At(
							Runtime.At(ActorModels3, Runtime.Field(StageObject, FieldId::StageDataModelIndex)), 1);
						Runtime.SetAt(
							ModelIndexEntry, 0, int8_t(int8_t(IntMath::Add(Runtime.At(ModelIndexEntry, 0), 1))));
						const GameValue ActorModels = Runtime.Field(Self, FieldId::ProgressDataActorModels);

						if (Runtime.At(Runtime.At(Runtime.At(ActorModels,
													  Runtime.Field(StageObject, FieldId::StageDataModelIndex)),
										   1),
								0) > 5)
						{
							const GameValue ActorModels2 = Runtime.Field(Self, FieldId::ProgressDataActorModels);
							Runtime.SetAt(Runtime.At(Runtime.At(ActorModels2,
														 Runtime.Field(StageObject, FieldId::StageDataModelIndex)),
											  1),
								0,
								int8_t(5));
						}
					}
				}
			}
			else
			{
				GameSessionLogic::SetObjectAction(Runtime, Self, StageObject, 3, 0);
				const GameValue ProgressFlags = Runtime.Field(Self, FieldId::ProgressDataProgressFlags);
				Runtime.SetAt(Runtime.At(ProgressFlags, Runtime.Field(StageObject, FieldId::StageDataMapObjectType)),
					0,
					int8_t(1));

				if (Runtime.Field(StageObject, FieldId::StageDataMapObjectType) == 2)
				{
					GameSessionLogic::SetStageCounters(Runtime,
						Self,
						1,
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX),
						0,
						2,
						0);
				}
				else
				{
					Runtime.SetField(Self, FieldId::ProgressDataItemEnabled, 0);

					if (Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) == 0)
					{
						GameSessionLogic::OpenStageMenu(Runtime, Self);
					}
					else
					{
						if (Runtime.Field(StageObject, FieldId::StageDataMapObjectType) == 1)
						{
							GameSessionLogic::TriggerEvent(Runtime, Self, 128);
						}
						else
						{
							if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataStageSelection), 0) != 6 &&
								Runtime.At(Runtime.Field(Self, FieldId::ProgressDataStageSelection), 0) != 14 &&
								Runtime.At(Runtime.Field(Self, FieldId::ProgressDataStageSelection), 0) != 19)
							{
								GameSessionLogic::TriggerEvent(Runtime, Self, 129);
							}
							else
							{
								if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataStageSelection), 0) == 6)
								{
									Runtime.SetAt(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
													  FieldId::HeroStatsWallet),
										1,
										RewardRules::StageCoinPickup);
								}
								else
								{
									if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataStageSelection), 0) == 14)
									{
										Runtime.SetAt(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														  FieldId::HeroStatsWallet),
											1,
											10000);
									}
									else
									{
										if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataStageSelection), 0) ==
											19)
										{
											Runtime.SetAt(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
															  FieldId::HeroStatsWallet),
												1,
												30000);
										}
									}
								}

								GameSessionLogic::TriggerEvent(Runtime, Self, 160);
							}
						}
					}
				}
			}
		}
	}

	if (Runtime.Field(StageObject, FieldId::StageDataActorType) == 12)
	{
		if (Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0) == 5)
		{
			Runtime.SetField(StageObject, FieldId::StageDataActionChanged, 1);
			Runtime.SetField(StageObject, FieldId::StageDataVariantIndex, 0);
		}
	}
	else
	{
		if (Runtime.Field(StageObject, FieldId::StageDataActorType) == 13)
		{
			if (Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0) == 8 ||
				Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0) == 9 ||
				Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0) == 10)
			{
				Runtime.SetField(Self,
					FieldId::GameSessionModelPlacement,
					AnimationLibraryLogic::ReadPoseBounds(Runtime, Self, StageObject));
				Runtime.SetField(Self,
					FieldId::GameSessionHitPoint,
					GameSessionLogic::RandomPointInBounds(
						Runtime, Runtime.Field(Self, FieldId::GameSessionModelPlacement)));
				const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
				Runtime.SetAt(Counters,
					89,
					int16_t(GameSessionLogic::ClampShort(
						Runtime, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 89), 1, 22, 28)));
				const GameValue HitObject = Runtime.Field(Self, FieldId::GameSessionHitObject);
				const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 89);
				const GameValue HitPointEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0);
				GameSessionLogic::ConfigureStageObject(Runtime,
					Self,
					HitObject,
					Counter,
					77,
					HitPointEntry,
					Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1),
					1,
					26,
					1,
					1,
					-1,
					0,
					1);
			}
		}
		else
		{
			if (Runtime.Field(StageObject, FieldId::StageDataActorType) == 15 &&
				Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0) == 6)
			{
				Runtime.SetField(StageObject, FieldId::StageDataActionChanged, 1);
				Runtime.SetField(StageObject, FieldId::StageDataVariantIndex, 1);
			}
		}
	}

	if (Runtime.Field(StageObject, FieldId::StageDataModelIndex) >= 1 &&
		Runtime.Field(StageObject, FieldId::StageDataModelIndex) <= 11 &&
		Runtime.Field(StageObject, FieldId::StageDataModelIndex) != 1 &&
		Runtime.Field(StageObject, FieldId::StageDataModelIndex) != 10 &&
		Runtime.Field(StageObject, FieldId::StageDataModelIndex) != 11)
	{
		if (Runtime.At(Runtime.Field(StageObject, FieldId::StageDataStateHistory), 0) == 9 &&
			Runtime.Field(StageObject, FieldId::StageDataMotionVariant) >= 0)
		{
			const GameValue FrameIndex = Runtime.Field(StageObject, FieldId::StageDataFrameIndex);

			if (FrameIndex >= Runtime.Field(StageObject, FieldId::StageDataMotionVariant))
			{
				Runtime.SetField(StageObject, FieldId::StageDataAnimationFinished, 1);
				Runtime.SetField(StageObject, FieldId::StageDataRestartAction, 1);
				Runtime.Check(StageObject, Kind::BattleActor);
				GameSessionLogic::SetActorState(Runtime, StageObject, 10, 0);
				Runtime.SetField(StageObject, FieldId::StageDataScriptDelay, 0);
				Runtime.Check(StageObject, Kind::BattleActor);
				GameSessionLogic::UpdateActorCounters(Runtime, Self, StageObject, 0);
			}
			else
			{
				if (Runtime.At(Runtime.Field(StageObject, FieldId::StageDataStateHistory), 0) == 16)
				{
					Runtime.SetField(StageObject, FieldId::StageDataAnimationFinished, 1);
					Runtime.SetField(StageObject, FieldId::StageDataRestartAction, 1);
					Runtime.Check(StageObject, Kind::BattleActor);
					GameSessionLogic::SetActorState(Runtime, StageObject, 10, 0);
					Runtime.SetField(StageObject, FieldId::StageDataScriptDelay, 0);
					Runtime.Check(StageObject, Kind::BattleActor);
					GameSessionLogic::UpdateActorCounters(Runtime, Self, StageObject, 0);
				}
			}
		}
		else
		{
			if (Runtime.At(Runtime.Field(StageObject, FieldId::StageDataStateHistory), 0) == 16)
			{
				Runtime.SetField(StageObject, FieldId::StageDataAnimationFinished, 1);
				Runtime.SetField(StageObject, FieldId::StageDataRestartAction, 1);
				Runtime.Check(StageObject, Kind::BattleActor);
				GameSessionLogic::SetActorState(Runtime, StageObject, 10, 0);
				Runtime.SetField(StageObject, FieldId::StageDataScriptDelay, 0);
				Runtime.Check(StageObject, Kind::BattleActor);
				GameSessionLogic::UpdateActorCounters(Runtime, Self, StageObject, 0);
			}
		}
	}

	const GameValue PoseValues = Runtime.Field(StageObject, FieldId::StageDataPoseValues);
	const GameValue AnimationTables9 =
		Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups), ModelIndex);
	const GameValue AnimationTable8 =
		Runtime.At(AnimationTables9, Runtime.At(Runtime.Field(StageObject, FieldId::StageDataActionState), 0));
	Runtime.SetAt(PoseValues,
		0,
		int16_t(Runtime.At(Runtime.At(AnimationTable8, Runtime.Field(StageObject, FieldId::StageDataFrameIndex)), 1)));
	GameSessionLogic::AdvanceObjectAnimation(Runtime, Self, StageObject);
}

void GameSessionLogic::UpdateStageObjects(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::GameSessionMapDecorations) == 0)
	{
		return;
	}

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionMapDecorations));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex) != 0 &&
			Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex),
				FieldId::StageDataLayerVisible) != 0)
		{
			if (Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex),
					FieldId::StageDataModelVariant) == 0)
			{
				GameSessionLogic::UpdateStageObject(
					Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex));
			}

			const GameValue ReadPoseBounds = AnimationLibraryLogic::ReadPoseBounds(
				Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex));
			const GameValue Hero2 =
				AnimationLibraryLogic::ReadPoseBounds(Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero));

			if (Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex),
					FieldId::StageDataModelIndex) == 29)
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 35) == 0)
				{
					const GameValue ReadPoseBoundEntry = Runtime.At(ReadPoseBounds, 0);
					const GameValue ReadPoseBoundEntry2 = Runtime.At(ReadPoseBounds, 1);
					const GameValue ReadPoseBoundEntry3 = Runtime.At(ReadPoseBounds, 2);
					const GameValue ReadPoseBoundEntry4 = Runtime.At(ReadPoseBounds, 3);
					const GameValue Hero2Entry = Runtime.At(Hero2, 0);
					const GameValue Hero2Entry2 = Runtime.At(Hero2, 1);
					const GameValue Hero2Entry3 = Runtime.At(Hero2, 2);

					if (AnimationLibraryLogic::ClassifyCollision(Runtime,
							ReadPoseBoundEntry,
							ReadPoseBoundEntry2,
							ReadPoseBoundEntry3,
							ReadPoseBoundEntry4,
							Hero2Entry,
							Hero2Entry2,
							Hero2Entry3,
							Runtime.At(Hero2, 3),
							4) < 3000)
					{
						if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 86) == 0)
						{
							GameSessionLogic::ConfigureStageMarker(Runtime, Self);
							GameSessionLogic::ResetMenus(Runtime, Self);
							GameSessionLogic::ConfigureMapObject(Runtime, Self);
							Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 1);
							Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 35, int16_t(1));
							DrawingContextLogic::PushByteState(
								Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 14);
							Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 86, int16_t(1));
							Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
							Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
						}
					}
					else
					{
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 86, int16_t(0));
					}
				}
			}
			else
			{
				if (Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex),
						FieldId::StageDataModelIndex) != 30)
				{
					if (Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex),
							FieldId::StageDataModelIndex) == 42)
					{
						const GameValue ReadPoseBoundEntry = Runtime.At(ReadPoseBounds, 0);
						const GameValue ReadPoseBoundEntry2 = Runtime.At(ReadPoseBounds, 1);
						const GameValue ReadPoseBoundEntry3 = Runtime.At(ReadPoseBounds, 2);
						const GameValue ReadPoseBoundEntry4 = Runtime.At(ReadPoseBounds, 3);
						const GameValue Hero2Entry = Runtime.At(Hero2, 0);
						const GameValue Hero2Entry2 = Runtime.At(Hero2, 1);
						const GameValue Hero2Entry3 = Runtime.At(Hero2, 2);

						if (AnimationLibraryLogic::ClassifyCollision(Runtime,
								ReadPoseBoundEntry,
								ReadPoseBoundEntry2,
								ReadPoseBoundEntry3,
								ReadPoseBoundEntry4,
								Hero2Entry,
								Hero2Entry2,
								Hero2Entry3,
								Runtime.At(Hero2, 3),
								4) >= 3000)
						{
							Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 27, int16_t(0));
							Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 28, int16_t(0));
							const GameValue MapDecorationEntry =
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex);
							const GameValue WorldX =
								Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
							const GameValue WorldY =
								Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY);
							GameSessionLogic::ConfigureStageObject(Runtime,
								Self,
								MapDecorationEntry,
								0,
								11,
								WorldX,
								IntMath::Add(WorldY, Runtime.Field(Self, FieldId::GameSessionLayerOffset)),
								1,
								32,
								1,
								0,
								-1,
								1,
								0);
						}
						else
						{
							if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 19) == 0)
							{
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 19, 1);
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 27, int16_t(1));
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 28, int16_t(1));
								const GameValue MapDecorationEntry =
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex);
								const GameValue WorldX = Runtime.Field(
									Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
								const GameValue WorldY = Runtime.Field(
									Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY);
								GameSessionLogic::ConfigureStageObject(Runtime,
									Self,
									MapDecorationEntry,
									0,
									11,
									WorldX,
									IntMath::Add(WorldY, Runtime.Field(Self, FieldId::GameSessionLayerOffset)),
									1,
									32,
									1,
									1,
									-1,
									1,
									0);
								GameSessionLogic::TriggerEvent(Runtime, Self, 156);
								const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
								Runtime.SetField(Hero,
									FieldId::StageDataHitState,
									int16_t(IntMath::And(Runtime.Field(Hero, FieldId::StageDataHitState), 3)));
							}
							else
							{
								if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 24) == 0 &&
									Runtime.At(
										Runtime.At(Runtime.At(Runtime.At(Runtime.Field(Self,
																			 FieldId::SessionTablesAttackPatterns),
																  3),
													   0),
											1),
										0) == 1)
								{
									Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 24, 1);
									Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 27, int16_t(1));
									Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 28, int16_t(1));
									const GameValue MapDecorationEntry =
										Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex);
									const GameValue WorldX = Runtime.Field(
										Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
									const GameValue WorldY = Runtime.Field(
										Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY);
									GameSessionLogic::ConfigureStageObject(Runtime,
										Self,
										MapDecorationEntry,
										0,
										11,
										WorldX,
										IntMath::Add(WorldY, Runtime.Field(Self, FieldId::GameSessionLayerOffset)),
										1,
										32,
										1,
										1,
										-1,
										1,
										0);
									GameSessionLogic::TriggerEvent(Runtime, Self, 25);
									const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
									Runtime.SetField(Hero,
										FieldId::StageDataHitState,
										int16_t(IntMath::And(Runtime.Field(Hero, FieldId::StageDataHitState), 3)));
								}
								else
								{
									if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 25) ==
											0 &&
										Runtime.At(
											Runtime.At(Runtime.At(Runtime.At(Runtime.Field(Self,
																				 FieldId::SessionTablesAttackPatterns),
																	  11),
														   0),
												1),
											0) == 1)
									{
										Runtime.SetAt(
											Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 25, 1);
										Runtime.SetAt(
											Runtime.Field(Self, FieldId::SessionTablesCounters), 27, int16_t(1));
										Runtime.SetAt(
											Runtime.Field(Self, FieldId::SessionTablesCounters), 28, int16_t(1));
										const GameValue MapDecorationEntry = Runtime.At(
											Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex);
										const GameValue WorldX = Runtime.Field(
											Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
										const GameValue WorldY = Runtime.Field(
											Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY);
										GameSessionLogic::ConfigureStageObject(Runtime,
											Self,
											MapDecorationEntry,
											0,
											11,
											WorldX,
											IntMath::Add(WorldY, Runtime.Field(Self, FieldId::GameSessionLayerOffset)),
											1,
											32,
											1,
											1,
											-1,
											1,
											0);
										GameSessionLogic::TriggerEvent(Runtime, Self, 26);
										const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
										Runtime.SetField(Hero,
											FieldId::StageDataHitState,
											int16_t(IntMath::And(Runtime.Field(Hero, FieldId::StageDataHitState), 3)));
									}
									else
									{
										if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 27) == 0)
										{
											Runtime.SetAt(
												Runtime.Field(Self, FieldId::SessionTablesCounters), 27, int16_t(1));
											Runtime.SetAt(
												Runtime.Field(Self, FieldId::SessionTablesCounters), 28, int16_t(1));
											const GameValue MapDecorationEntry = Runtime.At(
												Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex);
											const GameValue WorldX =
												Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
													FieldId::StageDataWorldX);
											const GameValue WorldY =
												Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
													FieldId::StageDataWorldY);
											GameSessionLogic::ConfigureStageObject(Runtime,
												Self,
												MapDecorationEntry,
												0,
												11,
												WorldX,
												IntMath::Add(
													WorldY, Runtime.Field(Self, FieldId::GameSessionLayerOffset)),
												1,
												32,
												1,
												1,
												-1,
												1,
												0);
										}
									}
								}
							}
						}
					}
				}
				else
				{
					const GameValue ReadPoseBoundEntry = Runtime.At(ReadPoseBounds, 0);
					const GameValue ReadPoseBoundEntry2 = Runtime.At(ReadPoseBounds, 1);
					const GameValue ReadPoseBoundEntry3 = Runtime.At(ReadPoseBounds, 2);
					const GameValue ReadPoseBoundEntry4 = Runtime.At(ReadPoseBounds, 3);
					const GameValue Hero2Entry = Runtime.At(Hero2, 0);
					const GameValue Hero2Entry2 = Runtime.At(Hero2, 1);
					const GameValue Hero2Entry3 = Runtime.At(Hero2, 2);

					if (AnimationLibraryLogic::ClassifyCollision(Runtime,
							ReadPoseBoundEntry,
							ReadPoseBoundEntry2,
							ReadPoseBoundEntry3,
							ReadPoseBoundEntry4,
							Hero2Entry,
							Hero2Entry2,
							Hero2Entry3,
							Runtime.At(Hero2, 3),
							4) < 3000)
					{
						if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 16) == 0)
						{
							Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 36, int16_t(1));
							Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 37, int16_t(1));
							GameSessionLogic::SetObjectAction(Runtime,
								Self,
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex),
								1,
								0);
							const GameValue MapDecorationEntry =
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex);
							const GameValue WorldX =
								Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
							const GameValue WorldY =
								Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY);
							GameSessionLogic::ConfigureStageObject(Runtime,
								Self,
								MapDecorationEntry,
								0,
								11,
								WorldX,
								IntMath::Add(WorldY, Runtime.Field(Self, FieldId::GameSessionLayerOffset)),
								1,
								32,
								1,
								1,
								-1,
								1,
								0);
							GameSessionLogic::TriggerEvent(Runtime, Self, 24);
						}
						else
						{
							if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 23) == 1)
							{
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 23, 0);
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 36, int16_t(1));
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 37, int16_t(1));
								GameSessionLogic::SetObjectAction(Runtime,
									Self,
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex),
									1,
									0);
								const GameValue MapDecorationEntry =
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex);
								const GameValue WorldX = Runtime.Field(
									Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
								const GameValue WorldY = Runtime.Field(
									Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY);
								GameSessionLogic::ConfigureStageObject(Runtime,
									Self,
									MapDecorationEntry,
									0,
									11,
									WorldX,
									IntMath::Add(WorldY, Runtime.Field(Self, FieldId::GameSessionLayerOffset)),
									1,
									32,
									1,
									1,
									-1,
									1,
									0);
								GameSessionLogic::TriggerEvent(Runtime, Self, 28);
							}
							else
							{
								if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 36) == 0)
								{
									Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 36, int16_t(1));
									Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 37, int16_t(1));
									GameSessionLogic::SetObjectAction(Runtime,
										Self,
										Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex),
										1,
										0);
									const GameValue MapDecorationEntry =
										Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex);
									const GameValue WorldX = Runtime.Field(
										Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
									const GameValue WorldY = Runtime.Field(
										Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY);
									GameSessionLogic::ConfigureStageObject(Runtime,
										Self,
										MapDecorationEntry,
										0,
										11,
										WorldX,
										IntMath::Add(WorldY, Runtime.Field(Self, FieldId::GameSessionLayerOffset)),
										1,
										32,
										1,
										1,
										-1,
										1,
										0);
								}
							}
						}
					}
					else
					{
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 36, int16_t(0));
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 37, int16_t(0));
						GameSessionLogic::SetObjectAction(Runtime,
							Self,
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex),
							0,
							0);
						const GameValue MapDecorationEntry =
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex);
						const GameValue WorldX =
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
						const GameValue WorldY =
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY);
						GameSessionLogic::ConfigureStageObject(Runtime,
							Self,
							MapDecorationEntry,
							0,
							11,
							WorldX,
							IntMath::Add(WorldY, Runtime.Field(Self, FieldId::GameSessionLayerOffset)),
							1,
							32,
							1,
							0,
							-1,
							1,
							0);
					}
				}
			}
		}
	}
}
