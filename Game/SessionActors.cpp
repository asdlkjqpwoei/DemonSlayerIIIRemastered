#include "Logic.h"
#include "Controls.h"
#include "Symbols.h"
#include "IntegerMath.h"

void GameSessionLogic::BindActorModel(
	Engine& Runtime, GameValue Self, GameValue Index, GameValue BattleActor, GameValue Index2, GameValue ModelIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(BattleActor, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {1, 12}));
	Runtime.SetField(BattleActor, FieldId::StageDataModelIndex, 28);

	if (ModelIndex == 0)
	{
		Runtime.SetField(BattleActor,
			FieldId::StageDataModelParameter,
			Runtime.At(
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataActorModels), Index), 0), Index2));
	}
	else
	{
		if (ModelIndex == 1)
		{
			Runtime.SetField(BattleActor, FieldId::StageDataModelParameter, Index2);
		}
	}

	const GameValue ActorIds = Runtime.Field(Self, FieldId::ProgressDataActorIds);
	GameSessionLogic::SetObjectAction(Runtime,
		Self,
		BattleActor,
		Runtime.At(ActorIds, Runtime.Field(BattleActor, FieldId::StageDataModelParameter)),
		0);
	const GameValue ModelPlacementEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
	const GameValue ModelPlacementEntry2 = IntMath::Add(ModelPlacementEntry,
		IntMath::ShiftRight(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2), 1));
	const GameValue ModelPlacementEntry3 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1);
	BattleActorLogic::SetWorldPosition(Runtime,
		BattleActor,
		ModelPlacementEntry2,
		IntMath::Subtract(ModelPlacementEntry3,
			IntMath::ShiftRight(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3), 1)));
	const GameValue PoseValues = Runtime.Field(BattleActor, FieldId::StageDataPoseValues);
	const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables =
		Runtime.At(AnimationGroups, Runtime.Field(BattleActor, FieldId::StageDataModelIndex));
	const GameValue AnimationTable =
		Runtime.At(AnimationTables, Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataActionState), 0));
	Runtime.SetAt(PoseValues,
		0,
		int16_t(Runtime.At(Runtime.At(AnimationTable, Runtime.Field(BattleActor, FieldId::StageDataFrameIndex)), 1)));
	Runtime.SetField(BattleActor, FieldId::StageDataModelVariant, 1);
	const GameValue ActorStats = Runtime.Field(Self, FieldId::SessionTablesActorStats);
	BattleActorLogic::ReadActorStats(Runtime,
		BattleActor,
		ActorStats,
		3,
		DrawingContextLogic::RandomBelow(
			Runtime, Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesActorStats), 3))),
		0);
	const GameValue MovementSteps = Runtime.Field(BattleActor, FieldId::StageDataMovementSteps);
	Runtime.SetAt(MovementSteps,
		0,
		DrawingContextLogic::RandomRemainder(Runtime, RandomRules::GameSessionBindActorModelVariation));
	Runtime.SetField(BattleActor,
		FieldId::StageDataHitState,
		int16_t(IntMath::And(Runtime.Field(BattleActor, FieldId::StageDataHitState), 3)));
	Runtime.SetField(BattleActor,
		FieldId::StageDataHitState,
		int16_t(IntMath::Or(Runtime.Field(BattleActor, FieldId::StageDataHitState), 8)));
	Runtime.SetAt(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 4, int8_t(1));
	Runtime.SetField(BattleActor,
		FieldId::StageDataHitState,
		int16_t(IntMath::And(Runtime.Field(BattleActor, FieldId::StageDataHitState), 12)));
	Runtime.SetField(BattleActor,
		FieldId::StageDataHitState,
		int16_t(IntMath::Or(Runtime.Field(BattleActor, FieldId::StageDataHitState), 1)));
	Runtime.SetAt(Runtime.Field(BattleActor, FieldId::BattleActorActorModelValues), 0, 10);
	const GameValue ActorModelValues = Runtime.Field(BattleActor, FieldId::BattleActorActorModelValues);
	const GameValue ViewWidth = Runtime.Field(Self, FieldId::AnimationLibraryViewWidth);
	const GameValue ActorRoles = Runtime.Field(Self, FieldId::ProgressDataActorRoles);
	const GameValue PlayerLocations = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
	const GameValue StageIndexEntry =
		Runtime.At(PlayerLocations, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
	Runtime.SetAt(ActorModelValues,
		2,
		IntMath::Subtract(
			IntMath::Multiply(ViewWidth,
				Runtime.At(ActorRoles,
					IntMath::ShiftLeft(
						Runtime.At(StageIndexEntry,
							IntMath::ShiftLeft(Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 2)),
						1))),
			20));
	GameSessionLogic::ConfigureStageObject(Runtime, Self, BattleActor, 0, 58, 0, 0, 1, 26, 0, 1, -1, 1, 0);
}

bool GameSessionLogic::CheckActorMovement(
	Engine& Runtime, GameValue Self, GameValue BattleActor, GameValue DeltaX, GameValue DeltaY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Matches = 0;
	GameValue Matches2 = 0;
	GameValue CheckActorMovementStep = 0;

	GameValue Amount = 0;

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 96) == 0)
	{
		if (BattleActor != 0)
		{
			Amount = IntMath::Subtract(Runtime.Field(BattleActor, FieldId::StageDataWorldY), 80);

			switch (int(Runtime.Field(BattleActor, FieldId::StageDataFacing)))
			{
				case 1:
				{
					CheckActorMovementStep =
						IntMath::Subtract(Runtime.Field(BattleActor, FieldId::StageDataWorldX), 96);
					break;
				}
				case 2:
				{
					CheckActorMovementStep =
						IntMath::Subtract(Runtime.Field(BattleActor, FieldId::StageDataWorldX), 144);
					break;
				}
				default:
				{
					break;
				}
			}
		}
		else
		{
			Amount = DeltaY;
			CheckActorMovementStep = DeltaX;
		}
	}
	else
	{
		Amount = DeltaY;
		CheckActorMovementStep = DeltaX;
	}

	const GameValue Pace = GameSessionLogic::HeroMotionValue(Runtime, Self);
	// Keep the camera ahead of accelerated running without speeding up scripted pans.
	const GameValue Quotient = BattleActor && !Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 93)
		? std::max(Pace * 3 / 2, (Pace * Runtime.Combat().Movement + 99) / 100)
		: Pace * 3 / 2;
	GameValue Index = 0;

	if (BattleActor != 0)
	{
		const GameValue VerticalVelocity =
			Runtime.Field(BattleActor, FieldId::BattleActorVerticalVelocity) > 0 ? 13 : 40;
		Index = VerticalVelocity;
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1) > Amount)
	{
		Index = 40;
	}
	else
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1) < Amount)
		{
			Index = 10;
		}
	}

	if (Amount < 0)
	{
		Amount = 0;
	}

	if (CheckActorMovementStep < Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 0))
	{
		CheckActorMovementStep = Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 0);
	}
	else
	{
		if (CheckActorMovementStep >
			IntMath::Subtract(Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 1), 240))
		{
			CheckActorMovementStep = IntMath::Subtract(
				Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 1), 240);
		}
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0) < CheckActorMovementStep)
	{
		const GameValue PlayerPositionEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);

		if (PlayerPositionEntry <
			IntMath::Subtract(Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 1), 240))
		{
			const GameValue PlayerPosition = Runtime.Field(Self, FieldId::GameSessionPlayerPosition);
			Runtime.SetAt(PlayerPosition, 0, IntMath::Add(Runtime.At(PlayerPosition, 0), Quotient));
			Matches = 1;

			if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0) >= CheckActorMovementStep)
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0, CheckActorMovementStep);
			}

			GameSessionLogic::UpdateCameraMode(Runtime, Self);
		}
	}
	else
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0) > CheckActorMovementStep)
		{
			const GameValue PlayerPositionEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);

			if (PlayerPositionEntry >
				Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 0))
			{
				const GameValue PlayerPosition = Runtime.Field(Self, FieldId::GameSessionPlayerPosition);
				Runtime.SetAt(PlayerPosition, 0, IntMath::Subtract(Runtime.At(PlayerPosition, 0), Quotient));
				Matches = 1;

				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0) <= CheckActorMovementStep)
				{
					Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0, CheckActorMovementStep);
				}

				GameSessionLogic::UpdateCameraMode(Runtime, Self);
			}
		}
	}

	const GameValue PlayerPositionEntry2 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);

	if (PlayerPositionEntry2 <= Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 0))
	{
		const GameValue MovementLimitEntry =
			Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 0);

		if (IntMath::Subtract(
				MovementLimitEntry, Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0)) < Quotient)
		{
			const GameValue PlayerPosition = Runtime.Field(Self, FieldId::GameSessionPlayerPosition);
			Runtime.SetAt(
				PlayerPosition, 0, Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 0));
		}

		const GameValue PlayerPositionEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);

		if (PlayerPositionEntry == Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 0))
		{
			Matches = 0;
		}
	}
	else
	{
		const GameValue PlayerPositionEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);

		if (PlayerPositionEntry >=
			IntMath::Subtract(Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 1), 240))
		{
			const GameValue PlayerPositionEntry3 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);

			if (IntMath::Subtract(PlayerPositionEntry3,
					IntMath::Subtract(
						Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 1), 240)) <
				Quotient)
			{
				const GameValue PlayerPosition = Runtime.Field(Self, FieldId::GameSessionPlayerPosition);
				Runtime.SetAt(PlayerPosition,
					0,
					IntMath::Subtract(
						Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 1), 240));
			}

			const GameValue PlayerPositionEntry4 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);

			if (PlayerPositionEntry4 ==
				IntMath::Subtract(
					Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 1), 240))
			{
				Matches = 0;
			}
		}
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1) > Amount)
	{
		const GameValue PlayerPositionEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);

		if (PlayerPositionEntry > Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 3))
		{
			const GameValue PlayerPosition = Runtime.Field(Self, FieldId::GameSessionPlayerPosition);
			Runtime.SetAt(PlayerPosition, 1, IntMath::Subtract(Runtime.At(PlayerPosition, 1), Index));
			Matches2 = 1;

			if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1) <= Amount)
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1, Amount);
			}

			GameSessionLogic::UpdateCameraMode(Runtime, Self);
		}
	}
	else
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1) < Amount)
		{
			const GameValue PlayerPositionEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);

			if (PlayerPositionEntry <
				IntMath::Subtract(
					Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 2), 260))
			{
				const GameValue PlayerPosition = Runtime.Field(Self, FieldId::GameSessionPlayerPosition);
				Runtime.SetAt(PlayerPosition, 1, IntMath::Add(Runtime.At(PlayerPosition, 1), Index));
				Matches2 = 1;

				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1) >= Amount)
				{
					Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1, Amount);
				}

				GameSessionLogic::UpdateCameraMode(Runtime, Self);
			}
		}
	}

	const GameValue PlayerPositionEntry5 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);

	if (PlayerPositionEntry5 >=
		IntMath::Subtract(Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 2), 260))
	{
		const GameValue PlayerPositionEntry6 =
			IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1), 260);

		if (IntMath::Subtract(PlayerPositionEntry6,
				Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 2)) < Index)
		{
			const GameValue PlayerPosition = Runtime.Field(Self, FieldId::GameSessionPlayerPosition);
			Runtime.SetAt(PlayerPosition,
				1,
				IntMath::Subtract(
					Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 2), 260));
		}

		const GameValue PlayerPositionEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);

		if (PlayerPositionEntry ==
			IntMath::Subtract(Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 2), 260))
		{
			Matches2 = 0;
		}
	}
	else
	{
		const GameValue PlayerPositionEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);

		if (PlayerPositionEntry <= Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 3))
		{
			const GameValue MovementLimitEntry =
				Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 3);

			if (IntMath::Subtract(
					MovementLimitEntry, Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1)) < Index)
			{
				const GameValue PlayerPosition = Runtime.Field(Self, FieldId::GameSessionPlayerPosition);
				Runtime.SetAt(PlayerPosition,
					1,
					Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 3));
			}

			const GameValue PlayerPositionEntry3 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);

			if (PlayerPositionEntry3 ==
				Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 3))
			{
				Matches2 = 0;
			}
		}
	}

	return IntMath::Or(Matches, Matches2);
}

GameValue GameSessionLogic::ClampActorPosition(Engine& Runtime, GameValue BattleActor)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	const GameValue ClampActorPositionCells = Runtime.Array(Kind::ArrayOfInt, 2);
	const GameValue AdjustedBattleActor = IntMath::Subtract(Runtime.Field(BattleActor, FieldId::StageDataWorldY), 80);
	GameValue AdjustedBattleActor2 = AdjustedBattleActor;

	if (AdjustedBattleActor < 0)
	{
		AdjustedBattleActor2 = 0;
	}

	switch (int(Runtime.Field(BattleActor, FieldId::StageDataFacing)))
	{
		case 1:
		{
			Runtime.SetAt(ClampActorPositionCells,
				0,
				IntMath::Subtract(Runtime.Field(BattleActor, FieldId::StageDataWorldX), 96));
			break;
		}
		case 2:
		{
			Runtime.SetAt(ClampActorPositionCells,
				0,
				IntMath::Subtract(Runtime.Field(BattleActor, FieldId::StageDataWorldX), 144));
			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue ClampActorPositionCellEntry = Runtime.At(ClampActorPositionCells, 0);

	if (ClampActorPositionCellEntry <
		Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 0))
	{
		Runtime.SetAt(ClampActorPositionCells,
			0,
			Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 0));
	}
	else
	{
		const GameValue ClampActorPositionCellEntry2 = Runtime.At(ClampActorPositionCells, 0);

		if (ClampActorPositionCellEntry2 >
			IntMath::Subtract(Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 1), 240))
		{
			Runtime.SetAt(ClampActorPositionCells,
				0,
				IntMath::Subtract(
					Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 1), 240));
		}
	}

	Runtime.SetAt(ClampActorPositionCells, 1, AdjustedBattleActor2);
	const GameValue ClampActorPositionCellEntry3 = Runtime.At(ClampActorPositionCells, 1);

	if (ClampActorPositionCellEntry3 >
		IntMath::Subtract(Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 2), 260))
	{
		Runtime.SetAt(ClampActorPositionCells,
			1,
			IntMath::Subtract(
				Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 2), 260));
	}
	else
	{
		const GameValue ClampActorPositionCellEntry2 = Runtime.At(ClampActorPositionCells, 1);

		if (ClampActorPositionCellEntry2 <
			Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 3))
		{
			Runtime.SetAt(ClampActorPositionCells,
				1,
				Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 3));
		}
	}

	return ClampActorPositionCells;
}

GameValue GameSessionLogic::CreateBattleActor(
	Engine& Runtime, GameValue Self, GameValue ActorIndex, GameValue BattleActorData)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue CreateBattleActorResult = 0;

	if (BattleActorData != 0 && Runtime.Length(BattleActorData) > 0)
	{
		GameValue ByteTableIndex = 0;

		while (true)
		{
			if (ByteTableIndex >= Runtime.Length(BattleActorData))
			{
				return CreateBattleActorResult;
			}
			else
			{
				if (Runtime.At(Runtime.At(Runtime.At(BattleActorData, ByteTableIndex), 0), 0) != ActorIndex)
				{
					ByteTableIndex = IntMath::Add(ByteTableIndex, 1);
				}
				else
				{
					break;
				}
			}
		}

		CreateBattleActorResult = Runtime.Array(
			Kind::ArrayOfObject, IntMath::Subtract(Runtime.Length(Runtime.At(BattleActorData, ByteTableIndex)), 1));
		GameValue Index = 1;
		GameValue RowIndex = 0;

		while (Index < Runtime.Length(Runtime.At(BattleActorData, ByteTableIndex)))
		{
			const GameValue BattleActor = Runtime.New(Kind::BattleActor);
			BattleActorLogic::InitializeBattleActor(Runtime, BattleActor);
			Runtime.SetAt(CreateBattleActorResult, RowIndex, BattleActor);
			const GameValue CreateBattleActorResultEntry = Runtime.At(CreateBattleActorResult, RowIndex);
			Runtime.SetField(
				CreateBattleActorResultEntry, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {1, 12}));
			const GameValue CreateBattleActorResultEntry2 = Runtime.At(CreateBattleActorResult, RowIndex);
			Runtime.SetField(CreateBattleActorResultEntry2,
				FieldId::StageDataModelParameter,
				Runtime.At(Runtime.At(Runtime.At(BattleActorData, ByteTableIndex), Index), 2));
			Runtime.SetField(Runtime.At(CreateBattleActorResult, RowIndex), FieldId::StageDataModelIndex, 28);
			const GameValue CreateBattleActorResultEntry3 = Runtime.At(CreateBattleActorResult, RowIndex);
			const GameValue ActorIds = Runtime.Field(Self, FieldId::ProgressDataActorIds);
			GameSessionLogic::SetObjectAction(Runtime,
				Self,
				CreateBattleActorResultEntry3,
				Runtime.At(ActorIds,
					Runtime.Field(Runtime.At(CreateBattleActorResult, RowIndex), FieldId::StageDataModelParameter)),
				0);
			const GameValue CreateBattleActorResultEntry4 = Runtime.At(CreateBattleActorResult, RowIndex);
			const GameValue BattleActorDataEntry =
				Runtime.At(Runtime.At(Runtime.At(BattleActorData, ByteTableIndex), Index), 0);
			const GameValue ScaledElement =
				IntMath::Multiply(BattleActorDataEntry, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth));
			const GameValue BattleActorDataEntry2 =
				Runtime.At(Runtime.At(Runtime.At(BattleActorData, ByteTableIndex), Index), 1);
			BattleActorLogic::SetWorldPosition(Runtime,
				CreateBattleActorResultEntry4,
				ScaledElement,
				IntMath::Multiply(BattleActorDataEntry2, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight)));
			Runtime.SetField(Runtime.At(CreateBattleActorResult, RowIndex), FieldId::StageDataModelVariant, 1);
			const GameValue PoseValueEntry =
				Runtime.Field(Runtime.At(CreateBattleActorResult, RowIndex), FieldId::StageDataPoseValues);
			const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
			const GameValue AnimationTables = Runtime.At(AnimationGroups,
				Runtime.Field(Runtime.At(CreateBattleActorResult, RowIndex), FieldId::StageDataModelIndex));
			const GameValue AnimationTable = Runtime.At(AnimationTables,
				Runtime.At(
					Runtime.Field(Runtime.At(CreateBattleActorResult, RowIndex), FieldId::StageDataActionState), 0));
			Runtime.SetAt(PoseValueEntry,
				0,
				int16_t(Runtime.At(
					Runtime.At(AnimationTable,
						Runtime.Field(Runtime.At(CreateBattleActorResult, RowIndex), FieldId::StageDataFrameIndex)),
					1)));
			GameSessionLogic::ConfigureStageObject(
				Runtime, Self, Runtime.At(CreateBattleActorResult, RowIndex), 0, 58, 0, 0, 1, 26, 0, 1, -1, 1, 0);
			const GameValue CreateBattleActorResultEntry5 = Runtime.At(CreateBattleActorResult, RowIndex);
			BattleActorLogic::ReadActorStats(
				Runtime, CreateBattleActorResultEntry5, Runtime.Field(Self, FieldId::SessionTablesActorStats), 0, 4, 0);
			RowIndex = IntMath::Add(RowIndex, 1);
			Index = IntMath::Add(Index, 1);
		}
	}

	return CreateBattleActorResult;
}

GameValue GameSessionLogic::CreateBattleActor2(
	Engine& Runtime, GameValue Self, GameValue ActorIndex, GameValue BattleActor2Data)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Matches = 1;
	GameValue CreateBattleActor2Result = 0;

	if (Runtime.Length(BattleActor2Data) > 0)
	{
		for (GameValue ByteTableIndex = 0; ByteTableIndex < Runtime.Length(BattleActor2Data);
			ByteTableIndex = IntMath::Add(ByteTableIndex, 1))
		{
			if (Matches != 0 &&
				Runtime.At(Runtime.At(Runtime.At(BattleActor2Data, ByteTableIndex), 0), 0) == ActorIndex)
			{
				const GameValue RewardRowEntry =
					Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesRewardRows), 0), 3);

				if (RewardRowEntry >=
						Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesRewardRows), 0), 2) &&
					(Runtime.At(Runtime.At(Runtime.At(BattleActor2Data, ByteTableIndex), 1), 4) != 5 ||
						Runtime.At(
							Runtime.At(
								Runtime.At(
									Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentGroups), 1), 0),
								1),
							3) != 1 &&
							Runtime.At(
								Runtime.At(
									Runtime.At(
										Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentGroups), 16), 0),
									1),
								3) != 1 &&
							Runtime.At(
								Runtime.At(
									Runtime.At(
										Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentGroups), 18), 0),
									1),
								3) != 1))
				{
					CreateBattleActor2Result = Runtime.Array(Kind::ArrayOfObject,
						IntMath::Subtract(Runtime.Length(Runtime.At(BattleActor2Data, ByteTableIndex)), 1));
					GameValue Index = 1;
					GameValue RowIndex = 0;

					while (Index < Runtime.Length(Runtime.At(BattleActor2Data, ByteTableIndex)))
					{
						if (Runtime.At(Runtime.At(Runtime.At(BattleActor2Data, ByteTableIndex), Index), 3) == 0)
						{
							Matches = 0;
							const GameValue BattleActor = Runtime.New(Kind::BattleActor);
							BattleActorLogic::InitializeBattleActor(Runtime, BattleActor);
							Runtime.SetAt(CreateBattleActor2Result, RowIndex, BattleActor);
							const GameValue CreateBattleActor2ResultEntry =
								Runtime.At(CreateBattleActor2Result, RowIndex);
							Runtime.SetField(CreateBattleActor2ResultEntry,
								FieldId::StageDataItemRows,
								Runtime.Matrix(Kind::ArrayOfInt, {1, 12}));
							const GameValue CreateBattleActor2ResultEntry2 =
								Runtime.At(CreateBattleActor2Result, RowIndex);
							Runtime.SetField(CreateBattleActor2ResultEntry2,
								FieldId::StageDataModelParameter,
								Runtime.At(Runtime.At(Runtime.At(BattleActor2Data, ByteTableIndex), Index), 2));
							Runtime.SetField(
								Runtime.At(CreateBattleActor2Result, RowIndex), FieldId::StageDataModelIndex, 28);
							const GameValue CreateBattleActor2ResultEntry3 =
								Runtime.At(CreateBattleActor2Result, RowIndex);
							GameSessionLogic::SetObjectAction(Runtime,
								Self,
								CreateBattleActor2ResultEntry3,
								Runtime.At(Runtime.At(Runtime.At(BattleActor2Data, ByteTableIndex), Index), 5),
								0);
							const GameValue CreateBattleActor2ResultEntry4 =
								Runtime.At(CreateBattleActor2Result, RowIndex);
							const GameValue BattleActor2DataEntry =
								Runtime.At(Runtime.At(Runtime.At(BattleActor2Data, ByteTableIndex), Index), 0);
							const GameValue ScaledElement = IntMath::Multiply(
								BattleActor2DataEntry, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth));
							const GameValue BattleActor2DataEntry2 =
								Runtime.At(Runtime.At(Runtime.At(BattleActor2Data, ByteTableIndex), Index), 1);
							BattleActorLogic::SetWorldPosition(Runtime,
								CreateBattleActor2ResultEntry4,
								ScaledElement,
								IntMath::Multiply(
									BattleActor2DataEntry2, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight)));
							Runtime.SetField(
								Runtime.At(CreateBattleActor2Result, RowIndex), FieldId::StageDataModelVariant, 1);
							const GameValue CreateBattleActor2ResultEntry5 =
								Runtime.At(CreateBattleActor2Result, RowIndex);
							BattleActorLogic::ReadActorStats(Runtime,
								CreateBattleActor2ResultEntry5,
								Runtime.Field(Self, FieldId::SessionTablesActorStats),
								0,
								4,
								0);

							if (Runtime.At(Runtime.At(Runtime.At(BattleActor2Data, ByteTableIndex), Index), 5) == 65)
							{
								GameSessionLogic::ConfigureStageObject(Runtime,
									Self,
									Runtime.At(CreateBattleActor2Result, RowIndex),
									0,
									79,
									0,
									0,
									1,
									26,
									0,
									1,
									-1,
									1,
									0);
							}
							else
							{
								GameSessionLogic::ConfigureStageObject(Runtime,
									Self,
									Runtime.At(CreateBattleActor2Result, RowIndex),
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
							}
						}

						Index = IntMath::Add(Index, 1);
						RowIndex = IntMath::Add(RowIndex, 1);
					}
				}
			}
		}
	}

	if (Matches != 0)
	{
		CreateBattleActor2Result = Runtime.Array(Kind::ArrayOfObject, 0);
	}

	return CreateBattleActor2Result;
}

GameValue GameSessionLogic::CreateStageActor(Engine& Runtime,
	GameValue Self,
	GameValue ActorIndex,
	GameValue StageActorCode,
	GameValue SpawnX,
	GameValue SpawnY,
	GameValue,
	GameValue,
	GameValue,
	GameValue,
	GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue CreateStageActorResult = 0;

	const int ActorId = int(ActorIndex);

	if (ActorId == 0)
	{
		const GameValue HeroStats = Runtime.New(Kind::HeroStats);
		HeroStatsLogic::InitializeHeroStats(Runtime, HeroStats);
		Runtime.SetField(HeroStats, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {30, 12}));
		Runtime.SetField(HeroStats, FieldId::StageDataModelIndex, 0);
		Runtime.SetField(
			HeroStats, FieldId::StageDataActorType, Runtime.Field(HeroStats, FieldId::StageDataModelIndex));
		BattleActorLogic::SaveState(Runtime, HeroStats, 0);
		Runtime.SetField(HeroStats, FieldId::StageDataFacing, StageActorCode);
		Runtime.SetField(HeroStats, FieldId::StageDataFrameIndex, 0);
		Runtime.SetField(HeroStats, FieldId::StageDataHitState, 0);
		Runtime.SetField(HeroStats, FieldId::BattleActorVerticalVelocity, 0);
		Runtime.SetAt(Runtime.Field(HeroStats, FieldId::StageDataObjectState), 1, int8_t(0));
		Runtime.SetAt(Runtime.Field(HeroStats, FieldId::BattleActorFlags), 6, int8_t(0));
		Runtime.SetAt(Runtime.Field(HeroStats, FieldId::BattleActorFlags), 5, int8_t(0));
		Runtime.SetAt(Runtime.Field(HeroStats, FieldId::BattleActorFlags), 4, int8_t(0));
		Runtime.SetAt(Runtime.Field(HeroStats, FieldId::BattleActorFlags), 5, int8_t(1));
		Runtime.SetAt(Runtime.Field(HeroStats, FieldId::BattleActorFlags), 10, int8_t(0));
		const GameValue AttackTables3 = Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);

		if (Runtime.Length(Runtime.At(AttackTables3, Runtime.Field(HeroStats, FieldId::StageDataActorType))) > 0)
		{
			Runtime.SetField(HeroStats, FieldId::BattleActorActionValues, Runtime.Array(Kind::ArrayOfObject, 10));
			GameValue Index = 0;

			while (Index < Runtime.Length(Runtime.Field(HeroStats, FieldId::BattleActorActionValues)))
			{
				const GameValue ActionValues = Runtime.Field(HeroStats, FieldId::BattleActorActionValues);
				const GameValue AttackTables4 = Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
				const GameValue ActorTypeEntry =
					Runtime.At(AttackTables4, Runtime.Field(HeroStats, FieldId::StageDataActorType));
				Runtime.SetAt(ActionValues,
					Index,
					Runtime.Matrix(Kind::ArrayOfShort,
						{Runtime.At(
							 Runtime.At(ActorTypeEntry,
								 Runtime.At(
									 Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHeroAttributes), Index), 1)),
							 6),
							16}));
				Index = IntMath::Add(Index, 1);
			}
		}

		Runtime.SetField(HeroStats, FieldId::BattleActorReactionOptions, Runtime.Array(Kind::ArrayOfByte, 10));
		Runtime.SetAt(Runtime.Field(HeroStats, FieldId::BattleActorCombatValues), 1, int16_t(6));
		Runtime.SetField(HeroStats, FieldId::BattleActorReactionFlag, 1);
		Runtime.SetAt(Runtime.Field(HeroStats, FieldId::BattleActorFlags), 11, int8_t(1));
		CreateStageActorResult = HeroStats;
		BattleActorLogic::SetWorldPosition(Runtime, HeroStats, SpawnX, SpawnY);
	}
	else if (ActorId == 1 || ActorId == 2 || ActorId == 3 || ActorId == 4 || ActorId == 5 || ActorId == 6 ||
		ActorId == 7 || ActorId == 8 || ActorId == 9 || ActorId == 10 || ActorId == 11)
	{
		const GameValue EnemyActor = Runtime.New(Kind::EnemyActor);
		EnemyActorLogic::InitializeEnemyActor(Runtime, EnemyActor);
		GameSessionLogic::ConfigureEnemy(Runtime, Self, EnemyActor, ActorIndex, SpawnX, SpawnY);

		if (ActorIndex == 11)
		{
			BattleActorLogic::PushAction(Runtime, EnemyActor, 2);
		}
		else
		{
			BattleActorLogic::PushAction(Runtime, EnemyActor, 0);
		}

		CreateStageActorResult = EnemyActor;
	}
	else if (ActorId == 12 || ActorId == 13 || ActorId == 14 || ActorId == 15 || ActorId == 16 || ActorId == 17 ||
		ActorId == 18 || ActorId == 19 || ActorId == 20 || ActorId == 21)
	{
		const GameValue EnemyActor = Runtime.New(Kind::EnemyActor);
		EnemyActorLogic::InitializeEnemyActor(Runtime, EnemyActor);
		Runtime.SetField(EnemyActor, FieldId::BattleActorPoseVisible, 1);
		BattleActorLogic::SetCoordinatePairs(
			Runtime, Runtime.Field(EnemyActor, FieldId::BattleActorEnemySetup), -2000, 2000, 4000, 4000);
		BattleActorLogic::PushAction(Runtime, EnemyActor, 0);
		CreateStageActorResult = EnemyActor;
		Runtime.SetField(Self,
			FieldId::GameSessionModelPlacement,
			GameSessionLogic::BuildAttackStats(
				Runtime, Self, Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex)));
		Runtime.Check(EnemyActor, Kind::EnemyActor);
		const GameValue ActorModelValues = Runtime.Field(EnemyActor, FieldId::BattleActorActorModelValues);
		const GameValue ModelPlacementEntry =
			IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0), 20);
		const GameValue ModelPlacementEntry2 =
			IntMath::Subtract(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1), 100);
		const GameValue ModelPlacementEntry3 =
			IntMath::Subtract(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2), 40);
		BattleActorLogic::SetCoordinatePairs(Runtime,
			ActorModelValues,
			ModelPlacementEntry,
			ModelPlacementEntry2,
			ModelPlacementEntry3,
			IntMath::Subtract(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3), 140));
		BattleActorLogic::SetWorldPosition(Runtime, EnemyActor, IntMath::Add(SpawnX, 20), SpawnY);
	}

	if (ActorIndex >= 1 && ActorIndex <= 21)
	{
		Runtime.SetField(CreateStageActorResult, FieldId::StageDataModelIndex, ActorIndex);
		Runtime.SetField(CreateStageActorResult, FieldId::BattleActorActive, 1);
		Runtime.SetField(CreateStageActorResult, FieldId::StageDataFrameIndex, 0);
		Runtime.SetField(CreateStageActorResult, FieldId::StageDataHitState, 0);
		Runtime.SetField(CreateStageActorResult, FieldId::BattleActorScriptCondition, -1);
		const GameValue ActorActions = Runtime.Field(Self, FieldId::SessionTablesActorActions);
		Runtime.SetField(CreateStageActorResult,
			FieldId::StageDataActorType,
			Runtime.At(ActorActions, Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex)));
		const GameValue AttackTables3 = Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);

		if (Runtime.Length(
				Runtime.At(AttackTables3, Runtime.Field(CreateStageActorResult, FieldId::StageDataActorType))) > 0)
		{
			const GameValue AttackTables4 = Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
			Runtime.SetField(CreateStageActorResult,
				FieldId::BattleActorActionValues,
				Runtime.Array(Kind::ArrayOfObject,
					Runtime.Length(Runtime.At(
						AttackTables4, Runtime.Field(CreateStageActorResult, FieldId::StageDataActorType)))));

			for (GameValue Index = 0;
				Index < Runtime.Length(Runtime.Field(CreateStageActorResult, FieldId::BattleActorActionValues));
				Index = IntMath::Add(Index, 1))
			{
				const GameValue ActionValues = Runtime.Field(CreateStageActorResult, FieldId::BattleActorActionValues);
				const GameValue AttackTables = Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
				Runtime.SetAt(ActionValues,
					Index,
					Runtime.Matrix(Kind::ArrayOfShort,
						{Runtime.At(Runtime.At(Runtime.At(AttackTables,
												   Runtime.Field(CreateStageActorResult, FieldId::StageDataActorType)),
										Index),
							 6),
							16}));
			}
		}

		const GameValue AttackTables2 = Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
		Runtime.SetField(CreateStageActorResult,
			FieldId::BattleActorReactionOptions,
			Runtime.Array(Kind::ArrayOfByte,
				Runtime.Length(
					Runtime.At(AttackTables2, Runtime.Field(CreateStageActorResult, FieldId::StageDataActorType)))));
		Runtime.SetField(CreateStageActorResult, FieldId::StageDataVariantIndex, 0);

		if (ActorIndex >= 12 && ActorIndex <= 21)
		{
			const GameValue ProgressValues = Runtime.Field(CreateStageActorResult, FieldId::BattleActorProgressValues);
			const GameValue AttackPatterns = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
			const GameValue StageIndexEntry =
				Runtime.At(AttackPatterns, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			Runtime.SetAt(ProgressValues,
				0,
				Runtime.At(Runtime.At(Runtime.At(StageIndexEntry,
										  Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
							   1),
					15));
			const GameValue AttackValues = Runtime.Field(CreateStageActorResult, FieldId::BattleActorAttackValues);
			const GameValue ActorCreationRows7 = Runtime.Field(Self, FieldId::SessionTablesActorCreationRows);
			const GameValue HitValues7 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
			const GameValue ModelIndexEntry = Runtime.At(
				Runtime.At(ActorCreationRows7,
					Runtime.At(
						Runtime.At(HitValues7, Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex)),
						0)),
				3);
			const GameValue ActorCreationRows8 = Runtime.Field(Self, FieldId::SessionTablesActorCreationRows);
			const GameValue HitValues8 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
			const GameValue ModelIndexEntry2 = Runtime.At(
				Runtime.At(ActorCreationRows8,
					Runtime.At(
						Runtime.At(HitValues8, Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex)),
						0)),
				4);
			const GameValue ActorCreationRows9 = Runtime.Field(Self, FieldId::SessionTablesActorCreationRows);
			const GameValue HitValues9 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
			const GameValue ModelIndexEntry3 = Runtime.At(
				Runtime.At(ActorCreationRows9,
					Runtime.At(
						Runtime.At(HitValues9, Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex)),
						0)),
				5);
			Runtime.SetAt(AttackValues,
				0,
				GameSessionLogic::CalculateLevelGrowth(Runtime,
					ModelIndexEntry,
					ModelIndexEntry2,
					ModelIndexEntry3,
					Runtime.At(Runtime.Field(CreateStageActorResult, FieldId::BattleActorProgressValues), 0)));
			const GameValue AttackValues2 = Runtime.Field(CreateStageActorResult, FieldId::BattleActorAttackValues);
			Runtime.SetAt(AttackValues2,
				1,
				Runtime.At(Runtime.Field(CreateStageActorResult, FieldId::BattleActorAttackValues), 0));
			const GameValue HitValues10 = Runtime.Field(CreateStageActorResult, FieldId::BattleActorHitValues);
			const GameValue ActorCreationRows10 = Runtime.Field(Self, FieldId::SessionTablesActorCreationRows);
			const GameValue HitValues11 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
			const GameValue ModelIndexEntry4 = Runtime.At(
				Runtime.At(ActorCreationRows10,
					Runtime.At(
						Runtime.At(HitValues11, Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex)),
						0)),
				6);
			const GameValue ActorCreationRows11 = Runtime.Field(Self, FieldId::SessionTablesActorCreationRows);
			const GameValue HitValues12 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
			const GameValue ModelIndexEntry5 = Runtime.At(
				Runtime.At(ActorCreationRows11,
					Runtime.At(
						Runtime.At(HitValues12, Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex)),
						0)),
				7);
			const GameValue ActorCreationRows12 = Runtime.Field(Self, FieldId::SessionTablesActorCreationRows);
			const GameValue HitValues13 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
			const GameValue ModelIndexEntry6 = Runtime.At(
				Runtime.At(ActorCreationRows12,
					Runtime.At(
						Runtime.At(HitValues13, Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex)),
						0)),
				8);
			Runtime.SetAt(HitValues10,
				1,
				GameSessionLogic::CalculateLevelGrowth(Runtime,
					ModelIndexEntry4,
					ModelIndexEntry5,
					ModelIndexEntry6,
					Runtime.At(Runtime.Field(CreateStageActorResult, FieldId::BattleActorProgressValues), 0)));
			const GameValue Health = Runtime.Field(CreateStageActorResult, FieldId::BattleActorHealth);
			const GameValue ActorSetupValues = Runtime.Field(Self, FieldId::SessionTablesActorSetupValues);
			Runtime.SetAt(Health,
				1,
				Runtime.At(ActorSetupValues,
					IntMath::Subtract(Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex), 12)));
			const GameValue Health2 = Runtime.Field(CreateStageActorResult, FieldId::BattleActorHealth);
			Runtime.SetAt(Health2, 0, Runtime.At(Runtime.Field(CreateStageActorResult, FieldId::BattleActorHealth), 1));
			const GameValue HudValues = Runtime.Field(CreateStageActorResult, FieldId::BattleActorHudValues);
			const GameValue ProgressValueEntry = IntMath::Add(10,
				IntMath::Multiply(
					Runtime.At(Runtime.Field(CreateStageActorResult, FieldId::BattleActorProgressValues), 0), 10));
			const GameValue ProgressValueEntry2 =
				Runtime.At(Runtime.Field(CreateStageActorResult, FieldId::BattleActorProgressValues), 0);
			Runtime.SetAt(HudValues,
				1,
				IntMath::Add(ProgressValueEntry,
					IntMath::Multiply(
						IntMath::Multiply(ProgressValueEntry2,
							Runtime.At(Runtime.Field(CreateStageActorResult, FieldId::BattleActorProgressValues), 0)),
						10)));
			Runtime.SetField(
				CreateStageActorResult, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {4, 12}));
			Runtime.SetField(
				CreateStageActorResult, FieldId::BattleActorBattleActors, Runtime.Array(Kind::ArrayOfObject, 10));
		}
		else
		{
			const GameValue CreateStageActorCells = Runtime.LoadTable(GameTables::GameSessionCreateStageActorCells);

			const GameValue ProgressValues = Runtime.Field(CreateStageActorResult, FieldId::BattleActorProgressValues);
			Runtime.SetAt(ProgressValues,
				0,
				Runtime.At(CreateStageActorCells, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)));
			const GameValue Health = Runtime.Field(CreateStageActorResult, FieldId::BattleActorHealth);
			const GameValue ActorCreationRows7 = Runtime.Field(Self, FieldId::SessionTablesActorCreationRows);
			const GameValue HitValues7 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
			const GameValue ModelIndexEntry = Runtime.At(
				Runtime.At(ActorCreationRows7,
					Runtime.At(
						Runtime.At(HitValues7, Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex)),
						0)),
				0);
			const GameValue ActorCreationRows8 = Runtime.Field(Self, FieldId::SessionTablesActorCreationRows);
			const GameValue HitValues8 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
			const GameValue ModelIndexEntry2 = Runtime.At(
				Runtime.At(ActorCreationRows8,
					Runtime.At(
						Runtime.At(HitValues8, Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex)),
						0)),
				1);
			const GameValue ActorCreationRows9 = Runtime.Field(Self, FieldId::SessionTablesActorCreationRows);
			const GameValue HitValues9 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
			const GameValue ModelIndexEntry3 = Runtime.At(
				Runtime.At(ActorCreationRows9,
					Runtime.At(
						Runtime.At(HitValues9, Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex)),
						0)),
				2);
			Runtime.SetAt(Health,
				1,
				GameSessionLogic::CalculateLevelGrowth(Runtime,
					ModelIndexEntry,
					ModelIndexEntry2,
					ModelIndexEntry3,
					Runtime.At(Runtime.Field(CreateStageActorResult, FieldId::BattleActorProgressValues), 0)));
			const GameValue Health2 = Runtime.Field(CreateStageActorResult, FieldId::BattleActorHealth);
			Runtime.SetAt(Health2, 0, Runtime.At(Runtime.Field(CreateStageActorResult, FieldId::BattleActorHealth), 1));
			const GameValue AttackValues = Runtime.Field(CreateStageActorResult, FieldId::BattleActorAttackValues);
			const GameValue ActorCreationRows10 = Runtime.Field(Self, FieldId::SessionTablesActorCreationRows);
			const GameValue HitValues11 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
			const GameValue ModelIndexEntry4 = Runtime.At(
				Runtime.At(ActorCreationRows10,
					Runtime.At(
						Runtime.At(HitValues11, Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex)),
						0)),
				3);
			const GameValue ActorCreationRows11 = Runtime.Field(Self, FieldId::SessionTablesActorCreationRows);
			const GameValue HitValues12 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
			const GameValue ModelIndexEntry5 = Runtime.At(
				Runtime.At(ActorCreationRows11,
					Runtime.At(
						Runtime.At(HitValues12, Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex)),
						0)),
				4);
			const GameValue ActorCreationRows12 = Runtime.Field(Self, FieldId::SessionTablesActorCreationRows);
			const GameValue HitValues13 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
			const GameValue ModelIndexEntry6 = Runtime.At(
				Runtime.At(ActorCreationRows12,
					Runtime.At(
						Runtime.At(HitValues13, Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex)),
						0)),
				5);
			Runtime.SetAt(AttackValues,
				0,
				GameSessionLogic::CalculateLevelGrowth(Runtime,
					ModelIndexEntry4,
					ModelIndexEntry5,
					ModelIndexEntry6,
					Runtime.At(Runtime.Field(CreateStageActorResult, FieldId::BattleActorProgressValues), 0)));
			const GameValue AttackValues2 = Runtime.Field(CreateStageActorResult, FieldId::BattleActorAttackValues);
			Runtime.SetAt(AttackValues2,
				1,
				Runtime.At(Runtime.Field(CreateStageActorResult, FieldId::BattleActorAttackValues), 0));
			const GameValue HitValues10 = Runtime.Field(CreateStageActorResult, FieldId::BattleActorHitValues);
			const GameValue ActorCreationRows = Runtime.Field(Self, FieldId::SessionTablesActorCreationRows);
			const GameValue HitValues = Runtime.Field(Self, FieldId::SessionTablesHitValues);
			const GameValue ModelIndexEntry7 = Runtime.At(
				Runtime.At(ActorCreationRows,
					Runtime.At(
						Runtime.At(HitValues, Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex)), 0)),
				6);
			const GameValue ActorCreationRows2 = Runtime.Field(Self, FieldId::SessionTablesActorCreationRows);
			const GameValue HitValues2 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
			const GameValue ModelIndexEntry8 = Runtime.At(
				Runtime.At(ActorCreationRows2,
					Runtime.At(
						Runtime.At(HitValues2, Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex)),
						0)),
				7);
			const GameValue ActorCreationRows3 = Runtime.Field(Self, FieldId::SessionTablesActorCreationRows);
			const GameValue HitValues3 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
			const GameValue ModelIndexEntry9 = Runtime.At(
				Runtime.At(ActorCreationRows3,
					Runtime.At(
						Runtime.At(HitValues3, Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex)),
						0)),
				8);
			Runtime.SetAt(HitValues10,
				1,
				GameSessionLogic::CalculateLevelGrowth(Runtime,
					ModelIndexEntry7,
					ModelIndexEntry8,
					ModelIndexEntry9,
					Runtime.At(Runtime.Field(CreateStageActorResult, FieldId::BattleActorProgressValues), 0)));
			const GameValue HudValues = Runtime.Field(CreateStageActorResult, FieldId::BattleActorHudValues);
			const GameValue ActorCreationRows4 = Runtime.Field(Self, FieldId::SessionTablesActorCreationRows);
			const GameValue HitValues4 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
			const GameValue ModelIndexEntry10 = Runtime.At(
				Runtime.At(ActorCreationRows4,
					Runtime.At(
						Runtime.At(HitValues4, Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex)),
						0)),
				9);
			const GameValue ActorCreationRows5 = Runtime.Field(Self, FieldId::SessionTablesActorCreationRows);
			const GameValue HitValues5 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
			const GameValue ModelIndexEntry11 = Runtime.At(
				Runtime.At(ActorCreationRows5,
					Runtime.At(
						Runtime.At(HitValues5, Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex)),
						0)),
				10);
			const GameValue ActorCreationRows6 = Runtime.Field(Self, FieldId::SessionTablesActorCreationRows);
			const GameValue HitValues6 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
			const GameValue ModelIndexEntry12 = Runtime.At(
				Runtime.At(ActorCreationRows6,
					Runtime.At(
						Runtime.At(HitValues6, Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex)),
						0)),
				11);
			Runtime.SetAt(HudValues,
				1,
				GameSessionLogic::CalculateLevelGrowth(Runtime,
					ModelIndexEntry10,
					ModelIndexEntry11,
					ModelIndexEntry12,
					Runtime.At(Runtime.Field(CreateStageActorResult, FieldId::BattleActorProgressValues), 0)));
			Runtime.SetField(
				CreateStageActorResult, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {1, 12}));
			Runtime.SetField(
				CreateStageActorResult, FieldId::BattleActorBattleActors, Runtime.Array(Kind::ArrayOfObject, 1));

			if (ActorIndex == 1)
			{
				Runtime.SetAt(Runtime.Field(CreateStageActorResult, FieldId::BattleActorHealth), 1, 1);
				const GameValue Health3 = Runtime.Field(CreateStageActorResult, FieldId::BattleActorHealth);
				Runtime.SetAt(
					Health3, 0, Runtime.At(Runtime.Field(CreateStageActorResult, FieldId::BattleActorHealth), 1));
			}
		}
	}

	Runtime.SetField(CreateStageActorResult, FieldId::StageDataFacing, StageActorCode);

	if (Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex) >= 1 &&
		Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex) <= 11)
	{
		Runtime.Check(CreateStageActorResult, Kind::EnemyActor);
		BattleActorLogic::SetCoordinatePairs(
			Runtime, Runtime.Field(CreateStageActorResult, FieldId::BattleActorEnemyDecisions), -200, 200, 400, 450);
	}
	else
	{
		if (Runtime.Field(CreateStageActorResult, FieldId::StageDataActorType) == 12)
		{
			Runtime.Check(CreateStageActorResult, Kind::EnemyActor);
			const GameValue EnemyDecisions = Runtime.Field(CreateStageActorResult, FieldId::BattleActorEnemyDecisions);
			const GameValue PassThrough = DrawingContextLogic::PassThrough(Runtime, -200);
			const GameValue PassThrough2 = DrawingContextLogic::PassThrough(Runtime, 200);
			const GameValue PassThrough3 = DrawingContextLogic::PassThrough(Runtime, 400);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				EnemyDecisions,
				PassThrough,
				PassThrough2,
				PassThrough3,
				DrawingContextLogic::PassThrough(Runtime, 300));
		}
		else
		{
			if (Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex) >= 12 &&
				Runtime.Field(CreateStageActorResult, FieldId::StageDataModelIndex) <= 21)
			{
				Runtime.Check(CreateStageActorResult, Kind::EnemyActor);
				const GameValue EnemyDecisions =
					Runtime.Field(CreateStageActorResult, FieldId::BattleActorEnemyDecisions);
				const GameValue PassThrough = DrawingContextLogic::PassThrough(Runtime, -100);
				const GameValue PassThrough2 = DrawingContextLogic::PassThrough(Runtime, 100);
				const GameValue PassThrough3 = DrawingContextLogic::PassThrough(Runtime, 200);
				BattleActorLogic::SetCoordinatePairs(Runtime,
					EnemyDecisions,
					PassThrough,
					PassThrough2,
					PassThrough3,
					DrawingContextLogic::PassThrough(Runtime, 200));
			}
		}
	}

	return CreateStageActorResult;
}

void GameSessionLogic::MoveBattleActor(Engine& Runtime, GameValue BattleActor, GameValue DeltaX, GameValue DeltaY)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	Runtime.SetField(BattleActor, FieldId::StageDataMotionStartX, Runtime.Field(BattleActor, FieldId::StageDataWorldX));

	const GameValue Direction = Runtime.Field(BattleActor, FieldId::StageDataHitState) & 12;

	if (Direction == 4 || Direction == 8)
	{
		GameValue Step = Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataMovementSteps), 0);

		if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) == 0 && Runtime.Combat().Movement != 100)
		{
			const GameValue State = Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0);
			Step = Runtime.MovementDistance(BattleActor, State, Step);
		}

		const GameValue Origin = Runtime.Field(BattleActor, FieldId::StageDataMotionStartX);
		Runtime.SetField(BattleActor,
			FieldId::StageDataMotionStartX,
			Direction == 4 ? IntMath::Subtract(Origin, Step) : IntMath::Add(Origin, Step));
	}

	if (Runtime.Field(BattleActor, FieldId::StageDataMotionStartX) <= DeltaX)
	{
		Runtime.SetField(BattleActor, FieldId::StageDataMotionStartX, DeltaX);
	}

	if (Runtime.Field(BattleActor, FieldId::StageDataMotionStartX) < DeltaY)
	{
		return;
	}

	Runtime.SetField(BattleActor, FieldId::StageDataMotionStartX, DeltaY);
}

GameValue GameSessionLogic::ProbeTerrain(
	Engine& Runtime, GameValue Self, GameValue BattleActor, GameValue Direction, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Direction > 0)
	{
		const GameValue ReadPoseBounds = AnimationLibraryLogic::ReadPoseBounds(Runtime, Self, BattleActor);
		const GameValue ReadPoseBoundEntry = Runtime.At(ReadPoseBounds, 0);
		const GameValue ReadPoseBoundEntry2 = Runtime.At(ReadPoseBounds, 1);
		const GameValue ReadPoseBoundEntry3 = Runtime.At(ReadPoseBounds, 2);
		const GameValue ReadPoseBoundEntry4 = Runtime.At(ReadPoseBounds, 3);
		const GameValue ProbeStageCollision = AnimationLibraryLogic::ProbeStageCollision(Runtime,
			Self,
			BattleActor,
			ReadPoseBoundEntry,
			ReadPoseBoundEntry2,
			ReadPoseBoundEntry3,
			ReadPoseBoundEntry4,
			Runtime.At(Runtime.Field(Self, FieldId::GameSessionTerrain), 0),
			Direction,
			1);

		if (ProbeStageCollision < 1000)
		{
			return 3000;
		}

		if (ProbeStageCollision >= 2000)
		{
			return 3000;
		}

		return ProbeStageCollision;
	}

	return 3000;
}

GameValue GameSessionLogic::ResolveAttackContact(Engine& Runtime,
	GameValue Self,
	GameValue Target,
	GameValue AttackX,
	GameValue AttackY,
	GameValue AttackWidth,
	GameValue AttackHeight,
	GameValue AttackPower,
	GameValue Reaction,
	GameValue SkillPercent,
	GameValue SourceModel)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	constexpr GameValue NoContact = 3000;
	constexpr GameValue DirectHit = 1000;
	const GameValue Model = Runtime.Field(Target, FieldId::StageDataModelIndex);
	const GameValue Health = Runtime.At(Runtime.Field(Target, FieldId::BattleActorHealth), 0);

	if (Health == 0 || (Runtime.Combat().Invincible && Target == Runtime.Field(Self, FieldId::GameSessionHero)))
	{
		return NoContact;
	}

	GameValue CombatState = 0;

	if (Model >= 0)
	{
		Runtime.Check(Target, Model == 0 ? Kind::HeroStats : Kind::EnemyActor);
		CombatState = Runtime.Field(Target, FieldId::BattleActorCombatValues);
	}

	if (Runtime.At(CombatState, 0) < Runtime.At(CombatState, 1) || Health < 0 ||
		!Runtime.Field(Target, FieldId::BattleActorReactionFlag))
	{
		return NoContact;
	}

	const GameValue Bounds = AnimationLibraryLogic::ReadPoseBounds(Runtime, Self, Target);
	Runtime.SetField(Self, FieldId::GameSessionModelPlacement, Bounds);
	const GameValue Contact = int16_t(AnimationLibraryLogic::ClassifyCollision(Runtime,
		AttackX,
		AttackY,
		AttackWidth,
		AttackHeight,
		Runtime.At(Bounds, 0),
		Runtime.At(Bounds, 1),
		Runtime.At(Bounds, 2),
		Runtime.At(Bounds, 3),
		4));

	if (Contact == DirectHit && Runtime.Field(Target, FieldId::BattleActorReactionFlag))
	{
		const GameValue HitRange = IntersectionBounds(Runtime,
			AttackX,
			AttackY,
			AttackWidth,
			AttackHeight,
			Runtime.At(Bounds, 0),
			Runtime.At(Bounds, 1),
			Runtime.At(Bounds, 2),
			Runtime.At(Bounds, 3));
		Runtime.SetField(Self, FieldId::GameSessionHitRange, HitRange);
		ApplyContactDamage(Runtime, Self, Target, AttackPower, Reaction, SkillPercent, SourceModel);
	}

	return Contact;
}

GameValue GameSessionLogic::ResolveHorizontalMotion(Engine& Runtime, GameValue Self, GameValue BattleActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) > 0)
	{
		GameSessionLogic::MoveBattleActor(
			Runtime, BattleActor, 6, IntMath::Subtract(Runtime.Field(Self, FieldId::AnimationLibraryMapWidth), 6));
	}
	else
	{
		const GameValue MovementLimitEntry =
			IntMath::Add(Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 0), 6);
		GameSessionLogic::MoveBattleActor(Runtime,
			BattleActor,
			MovementLimitEntry,
			IntMath::Subtract(Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 1), 6));
	}

	GameValue ResolveHorizontalMotionResult = 3000;

	while (ResolveHorizontalMotionResult == 3000)
	{
		const GameValue WorldX = Runtime.Field(BattleActor, FieldId::StageDataWorldX);

		if (WorldX == Runtime.Field(BattleActor, FieldId::StageDataMotionStartX))
		{
			break;
		}
		else
		{
			const GameValue WorldX2 = Runtime.Field(BattleActor, FieldId::StageDataWorldX);

			if (WorldX2 < Runtime.Field(BattleActor, FieldId::StageDataMotionStartX))
			{
				Runtime.SetField(BattleActor,
					FieldId::StageDataWorldX,
					IntMath::Add(Runtime.Field(BattleActor, FieldId::StageDataWorldX), 10));
				const GameValue WorldX3 = Runtime.Field(BattleActor, FieldId::StageDataWorldX);

				if (WorldX3 > Runtime.Field(BattleActor, FieldId::StageDataMotionStartX))
				{
					Runtime.SetField(BattleActor,
						FieldId::StageDataWorldX,
						Runtime.Field(BattleActor, FieldId::StageDataMotionStartX));
				}
			}
			else
			{
				const GameValue WorldX3 = Runtime.Field(BattleActor, FieldId::StageDataWorldX);

				if (WorldX3 > Runtime.Field(BattleActor, FieldId::StageDataMotionStartX))
				{
					Runtime.SetField(BattleActor,
						FieldId::StageDataWorldX,
						IntMath::Subtract(Runtime.Field(BattleActor, FieldId::StageDataWorldX), 10));
					const GameValue WorldX4 = Runtime.Field(BattleActor, FieldId::StageDataWorldX);

					if (WorldX4 < Runtime.Field(BattleActor, FieldId::StageDataMotionStartX))
					{
						Runtime.SetField(BattleActor,
							FieldId::StageDataWorldX,
							Runtime.Field(BattleActor, FieldId::StageDataMotionStartX));
					}
				}
			}

			ResolveHorizontalMotionResult = GameSessionLogic::ProbeTerrain(Runtime,
				Self,
				BattleActor,
				IntMath::And(Runtime.Field(BattleActor, FieldId::StageDataHitState), 12),
				1);
		}
	}

	Runtime.SetField(BattleActor, FieldId::StageDataMotionStartX, Runtime.Field(BattleActor, FieldId::StageDataWorldX));
	Runtime.SetField(BattleActor, FieldId::StageDataMotionStartX, Runtime.Field(BattleActor, FieldId::StageDataWorldX));
	return ResolveHorizontalMotionResult;
}

GameValue GameSessionLogic::ResolveVerticalMotion(Engine& Runtime, GameValue Self, GameValue BattleActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(BattleActor, FieldId::StageDataMotionStartY, Runtime.Field(BattleActor, FieldId::StageDataWorldY));
	const GameValue ActorStats = Runtime.Field(Self, FieldId::SessionTablesActorStats);
	const GameValue MotionGroupEntry =
		Runtime.At(ActorStats, Runtime.Field(BattleActor, FieldId::BattleActorMotionGroup));
	const GameValue MotionIndexEntry =
		Runtime.At(MotionGroupEntry, Runtime.Field(BattleActor, FieldId::BattleActorMotionIndex));
	Runtime.SetField(BattleActor,
		FieldId::BattleActorVerticalVelocity,
		Runtime.At(MotionIndexEntry, Runtime.Field(BattleActor, FieldId::BattleActorMotionTicks)));
	const GameValue MotionStartY = Runtime.Field(BattleActor, FieldId::StageDataMotionStartY);
	Runtime.SetField(BattleActor,
		FieldId::StageDataMotionStartY,
		IntMath::Add(MotionStartY, Runtime.Field(BattleActor, FieldId::BattleActorVerticalVelocity)));

	if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) == 0 &&
		Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 9) != 0)
	{
		const GameValue MotionTicks = Runtime.Field(BattleActor, FieldId::BattleActorMotionTicks);
		const GameValue ActorStats5 = Runtime.Field(Self, FieldId::SessionTablesActorStats);
		const GameValue CounterEntry =
			Runtime.At(ActorStats5, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90));

		if (MotionTicks ==
			IntMath::Subtract(
				Runtime.Length(Runtime.At(CounterEntry, Runtime.Field(BattleActor, FieldId::BattleActorMotionIndex))),
				1))
		{
			Runtime.SetAt(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 9, int8_t(0));
		}
	}

	const GameValue MotionTicks2 = Runtime.Field(BattleActor, FieldId::BattleActorMotionTicks);
	const GameValue ActorStats2 = Runtime.Field(Self, FieldId::SessionTablesActorStats);
	const GameValue MotionGroupEntry2 =
		Runtime.At(ActorStats2, Runtime.Field(BattleActor, FieldId::BattleActorMotionGroup));

	if (MotionTicks2 < IntMath::Subtract(Runtime.Length(Runtime.At(MotionGroupEntry2,
											 Runtime.Field(BattleActor, FieldId::BattleActorMotionIndex))),
						   1))
	{
		Runtime.SetField(BattleActor,
			FieldId::BattleActorMotionTicks,
			IntMath::Add(Runtime.Field(BattleActor, FieldId::BattleActorMotionTicks), 1));
	}

	GameValue ResolveVerticalMotionResult = 3000;

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90) != 1)
	{
		if (Runtime.Field(BattleActor, FieldId::BattleActorVerticalVelocity) > 0)
		{
			if (Runtime.Field(BattleActor, FieldId::BattleActorVerticalVelocity) > 0)
			{
				while (ResolveVerticalMotionResult == 3000)
				{
					const GameValue WorldY = Runtime.Field(BattleActor, FieldId::StageDataWorldY);

					if (WorldY >= Runtime.Field(BattleActor, FieldId::StageDataMotionStartY))
					{
						break;
					}
					else
					{
						Runtime.SetField(BattleActor,
							FieldId::StageDataWorldY,
							IntMath::Add(Runtime.Field(BattleActor, FieldId::StageDataWorldY), 2));
						ResolveVerticalMotionResult = GameSessionLogic::ProbeTerrain(Runtime, Self, BattleActor, 1, 1);
						Runtime.SetField(BattleActor,
							FieldId::StageDataHitState,
							int16_t(IntMath::And(Runtime.Field(BattleActor, FieldId::StageDataHitState), 12)));
					}
				}
			}
		}
		else
		{
			while (ResolveVerticalMotionResult == 3000)
			{
				const GameValue WorldY = Runtime.Field(BattleActor, FieldId::StageDataWorldY);

				if (WorldY <= IntMath::Subtract(Runtime.Field(BattleActor, FieldId::StageDataMotionStartY), 20))
				{
					break;
				}
				else
				{
					Runtime.SetField(BattleActor,
						FieldId::StageDataWorldY,
						IntMath::Subtract(Runtime.Field(BattleActor, FieldId::StageDataWorldY), 2));
					ResolveVerticalMotionResult = GameSessionLogic::ProbeTerrain(Runtime, Self, BattleActor, 2, 1);
					Runtime.SetField(BattleActor,
						FieldId::StageDataHitState,
						int16_t(IntMath::And(Runtime.Field(BattleActor, FieldId::StageDataHitState), 12)));
				}
			}
		}
	}
	else
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90) == 1)
		{
			if (Runtime.Field(BattleActor, FieldId::BattleActorVerticalVelocity) < 0)
			{
				if (Runtime.Field(BattleActor, FieldId::BattleActorVerticalVelocity) < 0)
				{
					while (ResolveVerticalMotionResult == 3000)
					{
						const GameValue WorldY = Runtime.Field(BattleActor, FieldId::StageDataWorldY);

						if (WorldY > Runtime.Field(BattleActor, FieldId::StageDataMotionStartY))
						{
							Runtime.SetField(BattleActor,
								FieldId::StageDataWorldY,
								IntMath::Subtract(Runtime.Field(BattleActor, FieldId::StageDataWorldY), 2));
							ResolveVerticalMotionResult =
								GameSessionLogic::ProbeTerrain(Runtime, Self, BattleActor, 2, 1);
							Runtime.SetField(BattleActor,
								FieldId::StageDataHitState,
								int16_t(IntMath::And(Runtime.Field(BattleActor, FieldId::StageDataHitState), 12)));
						}
						else
						{
							break;
						}
					}
				}
			}
			else
			{
				while (ResolveVerticalMotionResult == 3000)
				{
					const GameValue WorldY = Runtime.Field(BattleActor, FieldId::StageDataWorldY);

					if (WorldY >= IntMath::Add(Runtime.Field(BattleActor, FieldId::StageDataMotionStartY), 10))
					{
						break;
					}
					else
					{
						Runtime.SetField(BattleActor,
							FieldId::StageDataWorldY,
							IntMath::Add(Runtime.Field(BattleActor, FieldId::StageDataWorldY), 2));
						ResolveVerticalMotionResult = GameSessionLogic::ProbeTerrain(Runtime, Self, BattleActor, 1, 1);
						Runtime.SetField(BattleActor,
							FieldId::StageDataHitState,
							int16_t(IntMath::And(Runtime.Field(BattleActor, FieldId::StageDataHitState), 12)));
					}
				}
			}
		}
	}

	if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) == 0)
	{
		if (ResolveVerticalMotionResult >= 1000 && ResolveVerticalMotionResult < 3000)
		{
			if (Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 4) != 0 &&
					Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90) != 1 &&
					Runtime.Field(BattleActor, FieldId::BattleActorVerticalVelocity) <= 0 ||
				Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90) == 1 &&
					Runtime.Field(BattleActor, FieldId::BattleActorVerticalVelocity) >= 0)
			{
				Runtime.SetAt(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 4, int8_t(0));
				Runtime.SetAt(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 6, int8_t(0));
				Runtime.SetAt(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 14, int8_t(0));
				Runtime.SetAt(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 5, int8_t(1));
				Runtime.SetField(BattleActor,
					FieldId::StageDataHitState,
					int16_t(IntMath::And(Runtime.Field(BattleActor, FieldId::StageDataHitState), 12)));

				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90) != 1)
				{
					const GameValue Hero3 = IntMath::Subtract(0,
						Runtime.Field(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorVerticalVelocity));
					const GameValue ActorStats5 = Runtime.Field(Self, FieldId::SessionTablesActorStats);

					if (Hero3 >=
						Runtime.Divide(
							IntMath::Multiply(
								Runtime.At(
									Runtime.At(Runtime.At(ActorStats5,
												   Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90)),
										0),
									0),
								10),
							7))
					{
						Runtime.SetAt(
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags),
							15,
							int8_t(1));
						Runtime.SetField(BattleActor,
							FieldId::StageDataHitState,
							int16_t(IntMath::And(Runtime.Field(BattleActor, FieldId::StageDataHitState), 3)));
						Runtime.SetField(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);
						GameSessionLogic::SetActorState(Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 10, 0);
						const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
						const GameValue ActorStats3 = Runtime.Field(Self, FieldId::SessionTablesActorStats);
						BattleActorLogic::ReadActorStats(Runtime,
							Hero,
							ActorStats3,
							Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90),
							2,
							0);

						if (Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 9) != 0)
						{
							Runtime.SetAt(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 9, int8_t(0));
						}

						Runtime.SetField(BattleActor,
							FieldId::StageDataMotionStartY,
							Runtime.Field(BattleActor, FieldId::StageDataWorldY));
						return ResolveVerticalMotionResult;
					}
				}

				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90) == 1)
				{
					const GameValue Hero3 = IntMath::Subtract(0,
						Runtime.Field(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorVerticalVelocity));
					const GameValue ActorStats5 = Runtime.Field(Self, FieldId::SessionTablesActorStats);

					if (Hero3 <=
						Runtime.Divide(
							IntMath::Multiply(
								Runtime.At(
									Runtime.At(Runtime.At(ActorStats5,
												   Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90)),
										0),
									0),
								10),
							7))
					{
						Runtime.SetAt(
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags),
							15,
							int8_t(1));
						Runtime.SetField(BattleActor,
							FieldId::StageDataHitState,
							int16_t(IntMath::And(Runtime.Field(BattleActor, FieldId::StageDataHitState), 3)));
						Runtime.SetField(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);
						GameSessionLogic::SetActorState(Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 10, 0);
					}
					else
					{
						if (Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) != 4)
						{
							if (Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) == 16)
							{
								Runtime.SetField(
									Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);
								GameSessionLogic::SetActorState(
									Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 3, 0);
							}
							else
							{
								if (Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) == 9)
								{
									Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero),
										FieldId::StageDataRestartAction,
										1);

									if (IntMath::And(Runtime.Field(BattleActor, FieldId::StageDataHitState), 12) == 0)
									{
										GameSessionLogic::SetActorState(
											Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 3, 0);
									}
									else
									{
										GameSessionLogic::SetActorState(
											Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 2, 0);
									}
								}
							}
						}
						else
						{
							Runtime.SetAt(
								Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags),
								15,
								int8_t(1));
							Runtime.SetField(BattleActor,
								FieldId::StageDataHitState,
								int16_t(IntMath::And(Runtime.Field(BattleActor, FieldId::StageDataHitState), 3)));
							Runtime.SetField(
								Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);
							GameSessionLogic::SetActorState(
								Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 10, 0);
						}
					}
				}
				else
				{
					if (Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) != 4)
					{
						if (Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) == 16)
						{
							Runtime.SetField(
								Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);
							GameSessionLogic::SetActorState(
								Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 3, 0);
						}
						else
						{
							if (Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) == 9)
							{
								Runtime.SetField(
									Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);

								if (IntMath::And(Runtime.Field(BattleActor, FieldId::StageDataHitState), 12) == 0)
								{
									GameSessionLogic::SetActorState(
										Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 3, 0);
								}
								else
								{
									GameSessionLogic::SetActorState(
										Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 2, 0);
								}
							}
						}
					}
					else
					{
						Runtime.SetAt(
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags),
							15,
							int8_t(1));
						Runtime.SetField(BattleActor,
							FieldId::StageDataHitState,
							int16_t(IntMath::And(Runtime.Field(BattleActor, FieldId::StageDataHitState), 3)));
						Runtime.SetField(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);
						GameSessionLogic::SetActorState(Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 10, 0);
					}
				}

				const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
				const GameValue ActorStats4 = Runtime.Field(Self, FieldId::SessionTablesActorStats);
				BattleActorLogic::ReadActorStats(Runtime,
					Hero2,
					ActorStats4,
					Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90),
					2,
					0);
			}
			else
			{
				if (Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 4) != 0)
				{
					Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);
					GameSessionLogic::SetActorState(Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 9, 0);
					const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
					const GameValue ActorStats5 = Runtime.Field(Self, FieldId::SessionTablesActorStats);
					BattleActorLogic::ReadActorStats(Runtime,
						Hero,
						ActorStats5,
						Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90),
						1,
						0);
				}
				else
				{
					const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
					const GameValue ActorStats5 = Runtime.Field(Self, FieldId::SessionTablesActorStats);
					BattleActorLogic::ReadActorStats(Runtime,
						Hero,
						ActorStats5,
						Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90),
						2,
						0);
				}
			}

			if (Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 9) != 0)
			{
				Runtime.SetAt(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 9, int8_t(0));
			}

			Runtime.SetField(
				BattleActor, FieldId::StageDataMotionStartY, Runtime.Field(BattleActor, FieldId::StageDataWorldY));
		}
		else
		{
			Runtime.SetField(
				BattleActor, FieldId::StageDataWorldY, Runtime.Field(BattleActor, FieldId::StageDataMotionStartY));

			if (Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 5) != 0)
			{
				Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);
				GameSessionLogic::SetActorState(Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 9, 0);
				const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
				const GameValue ActorStats5 = Runtime.Field(Self, FieldId::SessionTablesActorStats);
				BattleActorLogic::ReadActorStats(Runtime,
					Hero,
					ActorStats5,
					Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90),
					1,
					0);
				const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
				Runtime.SetField(Hero2,
					FieldId::StageDataHitState,
					int16_t(IntMath::Or(Runtime.Field(Hero2, FieldId::StageDataHitState), 2)));
				Runtime.SetAt(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 5, int8_t(0));
				Runtime.SetAt(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 4, int8_t(1));
				const GameValue HeroAttributes = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);

				if (Runtime.At(Runtime.At(HeroAttributes,
								   Runtime.Field(
									   Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex)),
						4) == 2)
				{
					const GameValue Hero4 =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);

					if (Runtime.At(Runtime.At(Runtime.At(Hero4,
												  Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
													  FieldId::StageDataVariantIndex)),
									   0),
							0) > 0)
					{
						const GameValue Hero5 = Runtime.Field(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorReactionOptions);
						const GameValue Hero7 = Runtime.Field(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex);
						Runtime.SetAt(Hero5, Hero7, int8_t(int8_t(IntMath::Subtract(Runtime.At(Hero5, Hero7), 1))));
						const GameValue Hero6 = Runtime.Field(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);
						Runtime.SetAt(Runtime.At(Runtime.At(Hero6,
													 Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														 FieldId::StageDataVariantIndex)),
										  0),
							0,
							int16_t(0));
						GameSessionLogic::SetKeyState(Runtime, Self, ActionCode::Magic, 0);
					}
				}
			}
		}
	}
	else
	{
		if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) == 28 && ResolveVerticalMotionResult >= 1000 &&
			ResolveVerticalMotionResult < 3000)
		{
			if (Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 4) != 0 &&
				(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90) != 1 &&
						Runtime.Field(BattleActor, FieldId::BattleActorVerticalVelocity) < 0 ||
					Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90) == 1 &&
						Runtime.Field(BattleActor, FieldId::BattleActorVerticalVelocity) > 0))
			{
				Runtime.SetAt(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 4, int8_t(0));
				Runtime.SetAt(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 6, int8_t(0));
				Runtime.SetAt(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 14, int8_t(0));
				Runtime.SetAt(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 5, int8_t(1));
				Runtime.SetField(BattleActor,
					FieldId::StageDataHitState,
					int16_t(IntMath::And(Runtime.Field(BattleActor, FieldId::StageDataHitState), 12)));

				if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) == 28)
				{
					Runtime.SetField(BattleActor, FieldId::StageDataModelVariant, 0);
				}
			}

			if (IntMath::And(Runtime.Field(BattleActor, FieldId::StageDataHitState), 3) == 0 &&
				Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 4) == 0)
			{
				Runtime.SetAt(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 5, int8_t(1));
				Runtime.SetAt(Runtime.Field(BattleActor, FieldId::BattleActorFlags), 4, int8_t(0));
				Runtime.SetField(BattleActor, FieldId::BattleActorVerticalVelocity, 0);
				Runtime.SetAt(Runtime.Field(BattleActor, FieldId::StageDataMovementSteps), 0, 0);

				if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) == 28 &&
					Runtime.Field(BattleActor, FieldId::StageDataModelVariant) == 1)
				{
					Runtime.SetField(BattleActor, FieldId::StageDataModelVariant, 0);
				}
			}
		}
	}

	return ResolveVerticalMotionResult;
}

void GameSessionLogic::SetActorState(Engine& Runtime, GameValue Actor, GameValue ActionIndex, GameValue ScriptOffset)
{
	GameValue* Live[] = {&Actor};
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__, Live);

	if (Actor)
	{
		GameValue States = Runtime.Field(Actor, FieldId::StageDataStateHistory);
		Runtime.SetAt(States, 1, int8_t(Runtime.At(States, 0)));
		Runtime.SetAt(States, 0, int8_t(ActionIndex));
		Runtime.SetField(Actor, FieldId::StageDataScriptOffset, ScriptOffset);
	}
}

void GameSessionLogic::SpawnActorEffect(Engine& Runtime,
	GameValue Self,
	GameValue BattleActor,
	GameValue EffectIndex,
	GameValue OffsetX,
	GameValue OffsetY,
	GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue CombatValues = Runtime.Field(BattleActor, FieldId::BattleActorCombatValues);
	Runtime.SetAt(CombatValues,
		6,
		int16_t(GameSessionLogic::ClampShort(
			Runtime, Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorCombatValues), 6), 5, 4, 18)));
	GameValue SpawnActorEffectSelection = 0;

	if (EffectIndex == 0)
	{
		SpawnActorEffectSelection = 20;
	}
	else
	{
		if (EffectIndex == 1)
		{
			SpawnActorEffectSelection = 31;
		}
	}

	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		BattleActor,
		Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorCombatValues), 6),
		SpawnActorEffectSelection,
		OffsetY,
		Direction,
		1,
		26,
		1,
		0,
		-1,
		0,
		1);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		BattleActor,
		IntMath::Add(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorCombatValues), 6), 1),
		SpawnActorEffectSelection,
		OffsetY,
		Direction,
		1,
		26,
		1,
		0,
		-1,
		0,
		1);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		BattleActor,
		IntMath::Add(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorCombatValues), 6), 2),
		SpawnActorEffectSelection,
		OffsetY,
		Direction,
		1,
		26,
		1,
		0,
		-1,
		0,
		1);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		BattleActor,
		IntMath::Add(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorCombatValues), 6), 3),
		SpawnActorEffectSelection,
		OffsetY,
		Direction,
		1,
		26,
		1,
		0,
		-1,
		0,
		1);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		BattleActor,
		IntMath::Add(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorCombatValues), 6), 4),
		SpawnActorEffectSelection,
		OffsetY,
		Direction,
		1,
		26,
		1,
		0,
		-1,
		0,
		1);

	if (OffsetX < 0)
	{
		GameSessionLogic::ConfigureStageObject(Runtime,
			Self,
			BattleActor,
			IntMath::Add(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorCombatValues), 6), 4),
			78,
			OffsetY,
			Direction,
			1,
			26,
			1,
			1,
			-1,
			0,
			1);
		return;
	}

	const GameValue DigitCount = DrawingContextLogic::DigitCount(Runtime, OffsetX);
	const GameValue AdjustedOffsetY =
		IntMath::Subtract(OffsetY, IntMath::ShiftRight(IntMath::ShiftLeft(DigitCount, 3), 1));
	const GameValue AdjustedAdjustedOffsetY = IntMath::Add(AdjustedOffsetY, 20);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		BattleActor,
		IntMath::Add(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorCombatValues), 6), 4),
		SpawnActorEffectSelection,
		AdjustedOffsetY,
		Direction,
		1,
		26,
		1,
		1,
		-1,
		0,
		1);

	for (GameValue Index = 0; Index < DigitCount; Index = IntMath::Add(Index, 1))
	{
		const GameValue Remainder = Runtime.Remainder(
			OffsetX, DrawingContextLogic::DecimalPlace(Runtime, IntMath::Subtract(IntMath::Add(DigitCount, 1), Index)));
		const GameValue ScaledRemainder =
			Runtime.Divide(Remainder, DrawingContextLogic::DecimalPlace(Runtime, IntMath::Subtract(DigitCount, Index)));
		const GameValue AdjustedBattleActor =
			IntMath::Add(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorCombatValues), 6), Index);
		const GameValue AdjustedSelectedValue =
			IntMath::Add(IntMath::Add(SpawnActorEffectSelection, 1), ScaledRemainder);
		GameSessionLogic::ConfigureStageObject(Runtime,
			Self,
			BattleActor,
			AdjustedBattleActor,
			AdjustedSelectedValue,
			IntMath::Add(AdjustedAdjustedOffsetY, IntMath::ShiftLeft(Index, 3)),
			Direction,
			1,
			26,
			1,
			1,
			-1,
			0,
			1);
	}
}

void GameSessionLogic::SpawnActorTrail(
	Engine& Runtime, GameValue Self, GameValue BattleActor, GameValue Index, GameValue OffsetX, GameValue OffsetY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Bytes = Runtime.LoadTable(GameTables::GameSessionSpawnActorTrailRow);

	if (Runtime.At(Bytes, Index) <= 0)
	{
		return;
	}

	const GameValue CombatValues = Runtime.Field(BattleActor, FieldId::BattleActorCombatValues);
	Runtime.SetAt(CombatValues,
		6,
		int16_t(GameSessionLogic::ClampShort(
			Runtime, Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorCombatValues), 6), 5, 4, 18)));
	const GameValue CombatValueEntry = Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorCombatValues), 6);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		BattleActor,
		CombatValueEntry,
		Runtime.At(Bytes, Index),
		OffsetX,
		OffsetY,
		1,
		26,
		1,
		0,
		-1,
		0,
		1);
	const GameValue AdjustedBattleActor =
		IntMath::Add(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorCombatValues), 6), 1);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		BattleActor,
		AdjustedBattleActor,
		Runtime.At(Bytes, Index),
		OffsetX,
		OffsetY,
		1,
		26,
		1,
		0,
		-1,
		0,
		1);
	const GameValue AdjustedBattleActor2 =
		IntMath::Add(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorCombatValues), 6), 2);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		BattleActor,
		AdjustedBattleActor2,
		Runtime.At(Bytes, Index),
		OffsetX,
		OffsetY,
		1,
		26,
		1,
		0,
		-1,
		0,
		1);
	const GameValue AdjustedBattleActor3 =
		IntMath::Add(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorCombatValues), 6), 3);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		BattleActor,
		AdjustedBattleActor3,
		Runtime.At(Bytes, Index),
		OffsetX,
		OffsetY,
		1,
		26,
		1,
		0,
		-1,
		0,
		1);
	const GameValue AdjustedBattleActor4 =
		IntMath::Add(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorCombatValues), 6), 4);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		BattleActor,
		AdjustedBattleActor4,
		Runtime.At(Bytes, Index),
		OffsetX,
		OffsetY,
		1,
		26,
		1,
		0,
		-1,
		0,
		1);
	const GameValue CombatValueEntry2 = Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorCombatValues), 6);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		BattleActor,
		CombatValueEntry2,
		Runtime.At(Bytes, Index),
		OffsetX,
		OffsetY,
		1,
		26,
		1,
		1,
		-1,
		0,
		1);
}

void GameSessionLogic::UpdateActorAnimation(Engine& Runtime, GameValue Self, GameValue Actor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Actor == 0)
	{
		return;
	}

	const GameValue UpdateActorAnimationCells = Runtime.Array(Kind::ArrayOfInt, 4);
	const GameValue ModelIndex = Runtime.Field(Actor, FieldId::StageDataModelIndex);
	GameValue Index = 0;
	const GameValue UpdateActorAnimationRows = Runtime.Array(Kind::ArrayOfObject, 4);
	const GameValue UpdateActorAnimationRows2 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(UpdateActorAnimationRows2,
		0,
		{Runtime.Array(Kind::ArrayOfShort, 0),
			Runtime.LoadTable(GameTables::GameSessionUpdateActorAnimationRow),
			Runtime.LoadTable(GameTables::GameSessionUpdateActorAnimationRow2)});
	Runtime.SetAt(UpdateActorAnimationRows, 0, UpdateActorAnimationRows2);
	const GameValue UpdateActorAnimationRows3 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(UpdateActorAnimationRows3,
		0,
		{Runtime.Array(Kind::ArrayOfShort, 0),
			Runtime.LoadTable(GameTables::GameSessionUpdateActorAnimationRow3),
			Runtime.LoadTable(GameTables::GameSessionUpdateActorAnimationRow4)});
	Runtime.SetAt(UpdateActorAnimationRows, 1, UpdateActorAnimationRows3);
	const GameValue UpdateActorAnimationRows4 = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.Fill(UpdateActorAnimationRows4,
		0,
		{Runtime.Array(Kind::ArrayOfShort, 0),
			Runtime.LoadTable(GameTables::GameSessionUpdateActorAnimationRow5),
			Runtime.LoadTable(GameTables::GameSessionUpdateActorAnimationRow6)});
	Runtime.SetAt(UpdateActorAnimationRows, 2, UpdateActorAnimationRows4);
	Runtime.SetAt(UpdateActorAnimationRows, 3, Runtime.Array(Kind::ArrayOfObject, 0));

	if (Runtime.Field(Actor, FieldId::StageDataActionChanged) == 0)
	{
		return;
	}

	if (Runtime.Field(Actor, FieldId::StageDataModelIndex) == 0)
	{
		const GameValue VariantIndex = Runtime.Field(Actor, FieldId::StageDataVariantIndex);
		const GameValue ReactionOptionEntry =
			Runtime.At(Runtime.Field(Actor, FieldId::BattleActorReactionOptions), VariantIndex);
		const GameValue AttackTables3 = Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
		const GameValue ActorTypeEntry = Runtime.At(AttackTables3, Runtime.Field(Actor, FieldId::StageDataActorType));

		if (ReactionOptionEntry <
				Runtime.At(
					Runtime.At(ActorTypeEntry,
						Runtime.At(
							Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHeroAttributes), VariantIndex), 1)),
					6) &&
			Runtime.At(Runtime.Field(Actor, FieldId::BattleActorActionValues), VariantIndex) != 0)
		{
			GameValue Index2 = 0;

			while (Index2 <
				Runtime.Length(Runtime.At(Runtime.Field(Actor, FieldId::BattleActorActionValues), VariantIndex)))
			{
				const GameValue ActionValueEntry = Runtime.At(
					Runtime.At(Runtime.Field(Actor, FieldId::BattleActorActionValues), VariantIndex), Index2);
				const GameValue ActionValueEntry2 = ActionValueEntry;

				if (Runtime.At(ActionValueEntry, 0) == 0)
				{
					const GameValue AttackTables4 = Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
					const GameValue ActorTypeEntry2 =
						Runtime.At(AttackTables4, Runtime.Field(Actor, FieldId::StageDataActorType));

					if (Index <
						Runtime.At(Runtime.At(ActorTypeEntry2,
									   Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHeroAttributes),
													  VariantIndex),
										   1)),
							0))
					{
						Index = IntMath::Add(Index, 1);
						const GameValue ReactionOptions = Runtime.Field(Actor, FieldId::BattleActorReactionOptions);
						Runtime.SetAt(ReactionOptions,
							VariantIndex,
							int8_t(int8_t(IntMath::Add(Runtime.At(ReactionOptions, VariantIndex), 1))));
						Runtime.SetAt(ActionValueEntry2, 0, int16_t(1));
						Runtime.SetAt(ActionValueEntry2,
							5,
							int16_t(int16_t(Runtime.Field(
								Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing))));
						Runtime.SetAt(ActionValueEntry2, 6, int16_t(0));
						Runtime.SetAt(ActionValueEntry2, 11, int16_t(0));
						Runtime.SetAt(ActionValueEntry2, 10, int16_t(0));
						const GameValue HeroAttributes = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);
						Runtime.SetAt(ActionValueEntry2,
							7,
							int16_t(int16_t(Runtime.At(
								Runtime.At(HeroAttributes, Runtime.Field(Actor, FieldId::StageDataVariantIndex)), 2))));
						const GameValue AttackTables5 =
							Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
						const GameValue ActorTypeEntry3 =
							Runtime.At(AttackTables5, Runtime.Field(Actor, FieldId::StageDataActorType));
						const GameValue HeroAttributes2 = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);
						Runtime.SetAt(ActionValueEntry2,
							12,
							int16_t(Runtime.At(Runtime.At(ActorTypeEntry3,
												   Runtime.At(Runtime.At(HeroAttributes2,
																  Runtime.Field(Actor, FieldId::StageDataVariantIndex)),
													   1)),
								8)));
						const GameValue AttackTables =
							Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
						const GameValue ActorTypeEntry4 =
							Runtime.At(AttackTables, Runtime.Field(Actor, FieldId::StageDataActorType));
						const GameValue HeroAttributes3 = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);
						Runtime.SetAt(ActionValueEntry2,
							13,
							int16_t(Runtime.At(Runtime.At(ActorTypeEntry4,
												   Runtime.At(Runtime.At(HeroAttributes3,
																  Runtime.Field(Actor, FieldId::StageDataVariantIndex)),
													   1)),
								9)));
						const GameValue AttackTables2 =
							Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
						const GameValue ActorTypeEntry5 =
							Runtime.At(AttackTables2, Runtime.Field(Actor, FieldId::StageDataActorType));
						const GameValue HeroAttributes4 = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);
						Runtime.SetAt(ActionValueEntry2,
							14,
							int16_t(Runtime.At(Runtime.At(ActorTypeEntry5,
												   Runtime.At(Runtime.At(HeroAttributes4,
																  Runtime.Field(Actor, FieldId::StageDataVariantIndex)),
													   1)),
								10)));
						Runtime.SetAt(ActionValueEntry2, 15, int16_t(0));
						const GameValue HeroAttributes5 = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);

						const int AttributeType = int(Runtime.At(
							Runtime.At(HeroAttributes5, Runtime.Field(Actor, FieldId::StageDataVariantIndex)), 1));

						if (AttributeType == 0 || AttributeType == 1 || AttributeType == 2)
						{
							if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90) != 1)
							{
								if (Runtime.At(ActionValueEntry2, 5) == 1)
								{
									Runtime.SetAt(ActionValueEntry2, 9, int16_t(3));
								}
								else
								{
									if (Runtime.At(ActionValueEntry2, 5) == 2)
									{
										Runtime.SetAt(ActionValueEntry2, 9, int16_t(9));
									}
								}
							}
							else
							{
								if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90) == 1)
								{
									if (Runtime.At(ActionValueEntry2, 5) == 1)
									{
										Runtime.SetAt(ActionValueEntry2, 9, int16_t(21));
									}
									else
									{
										if (Runtime.At(ActionValueEntry2, 5) == 2)
										{
											Runtime.SetAt(ActionValueEntry2, 9, int16_t(15));
										}
									}
								}
							}

							Runtime.SetField(Self,
								FieldId::GameSessionModelPlacement,
								AnimationLibraryLogic::ReadPoseBounds(
									Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero)));
							const GameValue ModelPlacementEntry =
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
							Runtime.SetAt(UpdateActorAnimationCells,
								0,
								IntMath::Subtract(
									IntMath::Add(ModelPlacementEntry,
										IntMath::ShiftRight(
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2), 1)),
									30));
							const GameValue ModelPlacementEntry2 =
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1);
							Runtime.SetAt(UpdateActorAnimationCells,
								1,
								IntMath::Add(
									IntMath::Subtract(ModelPlacementEntry2,
										IntMath::ShiftRight(
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3), 1)),
									30));
							Runtime.Fill(UpdateActorAnimationCells, 2, {60, 60});
							Runtime.SetField(Self,
								FieldId::GameSessionHitPoint,
								GameSessionLogic::RandomPointInBounds(Runtime, UpdateActorAnimationCells));
							Runtime.SetAt(ActionValueEntry2,
								1,
								int16_t(int16_t(Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0))));
							Runtime.SetAt(ActionValueEntry2,
								2,
								int16_t(int16_t(Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1))));
							const GameValue AnimationGroups =
								Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
							const GameValue AnimationTables =
								Runtime.At(AnimationGroups, Runtime.At(ActionValueEntry2, 11));
							const GameValue AnimationTable =
								Runtime.At(AnimationTables, Runtime.At(ActionValueEntry2, 7));
							const GameValue AnimationGroups2 =
								Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
							const GameValue AnimationTables2 =
								Runtime.At(AnimationGroups2, Runtime.At(ActionValueEntry2, 11));
							Runtime.SetAt(Runtime.At(AnimationTable,
											  IntMath::Subtract(Runtime.Length(Runtime.At(AnimationTables2,
																	Runtime.At(ActionValueEntry2, 7))),
												  1)),
								0,
								int16_t(1));
						}
						else if (AttributeType == 3 || AttributeType == 4 || AttributeType == 5)
						{
							Runtime.SetAt(
								ActionValueEntry2, 1, int16_t(int16_t(Runtime.Field(Actor, FieldId::StageDataWorldX))));
							Runtime.SetAt(
								ActionValueEntry2, 2, int16_t(int16_t(Runtime.Field(Actor, FieldId::StageDataWorldY))));
							const GameValue AnimationGroups =
								Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
							const GameValue AnimationTables =
								Runtime.At(AnimationGroups, Runtime.At(ActionValueEntry2, 11));
							const GameValue AnimationTable =
								Runtime.At(AnimationTables, Runtime.At(ActionValueEntry2, 7));
							const GameValue AnimationGroups2 =
								Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
							const GameValue AnimationTables2 =
								Runtime.At(AnimationGroups2, Runtime.At(ActionValueEntry2, 11));
							Runtime.SetAt(Runtime.At(AnimationTable,
											  IntMath::Subtract(Runtime.Length(Runtime.At(AnimationTables2,
																	Runtime.At(ActionValueEntry2, 7))),
												  1)),
								0,
								int16_t(0));
						}
						else if (AttributeType == 6 || AttributeType == 7 || AttributeType == 8)
						{
							Runtime.SetAt(
								ActionValueEntry2, 1, int16_t(int16_t(Runtime.Field(Actor, FieldId::StageDataWorldX))));
							Runtime.SetAt(
								ActionValueEntry2, 2, int16_t(int16_t(Runtime.Field(Actor, FieldId::StageDataWorldY))));
							const GameValue AnimationGroups =
								Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
							const GameValue AnimationTables =
								Runtime.At(AnimationGroups, Runtime.At(ActionValueEntry2, 11));
							const GameValue AnimationTable =
								Runtime.At(AnimationTables, Runtime.At(ActionValueEntry2, 7));
							const GameValue AnimationGroups2 =
								Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
							const GameValue AnimationTables2 =
								Runtime.At(AnimationGroups2, Runtime.At(ActionValueEntry2, 11));
							Runtime.SetAt(Runtime.At(AnimationTable,
											  IntMath::Subtract(Runtime.Length(Runtime.At(AnimationTables2,
																	Runtime.At(ActionValueEntry2, 7))),
												  1)),
								0,
								int16_t(0));
						}

						Runtime.SetAt(ActionValueEntry2, 3, int16_t(Runtime.At(ActionValueEntry2, 1)));
						Runtime.SetAt(ActionValueEntry2, 4, int16_t(Runtime.At(ActionValueEntry2, 2)));
					}
				}

				Index2 = IntMath::Add(Index2, 1);
			}
		}
	}
	else
	{
		if (ModelIndex >= 1 && ModelIndex <= 21)
		{
			const GameValue AttackTables3 = Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);

			if (Runtime.Length(Runtime.At(AttackTables3, Runtime.Field(Actor, FieldId::StageDataActorType))) > 0)
			{
				const GameValue VariantIndex = Runtime.Field(Actor, FieldId::StageDataVariantIndex);
				const GameValue ReactionOptionEntry =
					Runtime.At(Runtime.Field(Actor, FieldId::BattleActorReactionOptions), VariantIndex);
				const GameValue AttackTables4 = Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);

				if (ReactionOptionEntry < Runtime.At(Runtime.At(Runtime.At(AttackTables4,
																	Runtime.Field(Actor, FieldId::StageDataActorType)),
														 VariantIndex),
											  6) &&
					Runtime.At(Runtime.Field(Actor, FieldId::BattleActorActionValues), VariantIndex) != 0)
				{
					for (GameValue Index2 = 0;
						Index2 < Runtime.Length(
									 Runtime.At(Runtime.Field(Actor, FieldId::BattleActorActionValues), VariantIndex));
						Index2 = IntMath::Add(Index2, 1))
					{
						const GameValue ActionValueEntry = Runtime.At(
							Runtime.At(Runtime.Field(Actor, FieldId::BattleActorActionValues), VariantIndex), Index2);
						const GameValue ActionValueEntry2 = ActionValueEntry;

						if (Runtime.At(ActionValueEntry, 0) == 0)
						{
							const GameValue AttackTables5 =
								Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);

							if (Index < Runtime.At(Runtime.At(Runtime.At(AttackTables5,
																  Runtime.Field(Actor, FieldId::StageDataActorType)),
													   VariantIndex),
											0))
							{
								Index = IntMath::Add(Index, 1);
								const GameValue ReactionOptions =
									Runtime.Field(Actor, FieldId::BattleActorReactionOptions);
								Runtime.SetAt(ReactionOptions,
									VariantIndex,
									int8_t(int8_t(IntMath::Add(Runtime.At(ReactionOptions, VariantIndex), 1))));

								switch (int(Runtime.Field(Actor, FieldId::StageDataActorType)))
								{
									case 7:
									{
										Runtime.SetAt(ActionValueEntry2, 0, int16_t(1));
										Runtime.SetAt(ActionValueEntry2,
											5,
											int16_t(int16_t(Runtime.Field(Actor, FieldId::StageDataFacing))));
										Runtime.SetAt(ActionValueEntry2, 6, int16_t(0));
										Runtime.SetAt(ActionValueEntry2, 12, int16_t(-1));

										switch (int(VariantIndex))
										{
											case 0:
											{
												const GameValue WorldX = Runtime.Field(Actor, FieldId::StageDataWorldX);
												const GameValue AttackBounds =
													Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
												const GameValue ModelIndexEntry = Runtime.At(
													AttackBounds, Runtime.Field(Actor, FieldId::StageDataModelIndex));
												const GameValue PoseValueEntry = Runtime.At(
													Runtime.At(ModelIndexEntry,
														Runtime.At(
															Runtime.Field(Actor, FieldId::StageDataPoseValues), 0)),
													0);
												const GameValue DirectionSigns = Runtime.Static(
													Kind::DrawingContext, Shared::DrawingContextDirectionSigns);
												Runtime.SetAt(ActionValueEntry2,
													1,
													int16_t(int16_t(IntMath::Add(WorldX,
														IntMath::Multiply(PoseValueEntry,
															Runtime.At(DirectionSigns,
																Runtime.Field(Actor, FieldId::StageDataFacing)))))));
												const GameValue WorldY = Runtime.Field(Actor, FieldId::StageDataWorldY);
												const GameValue AttackBounds2 =
													Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
												const GameValue ModelIndexEntry2 = Runtime.At(
													AttackBounds2, Runtime.Field(Actor, FieldId::StageDataModelIndex));
												Runtime.SetAt(ActionValueEntry2,
													2,
													int16_t(int16_t(IntMath::Subtract(WorldY,
														Runtime.At(Runtime.At(ModelIndexEntry2,
																	   Runtime.At(Runtime.Field(Actor,
																					  FieldId::StageDataPoseValues),
																		   0)),
															1)))));
												Runtime.SetAt(ActionValueEntry2,
													11,
													int16_t(
														int16_t(Runtime.Field(Actor, FieldId::StageDataModelIndex))));
												Runtime.SetAt(ActionValueEntry2, 7, int16_t(9));
												Runtime.SetAt(ActionValueEntry2, 10, int16_t(0));

												if (Runtime.At(ActionValueEntry2, 5) == 1)
												{
													Runtime.SetAt(ActionValueEntry2, 9, int16_t(21));
												}
												else
												{
													if (Runtime.At(ActionValueEntry2, 5) == 2)
													{
														Runtime.SetAt(ActionValueEntry2, 9, int16_t(15));
													}
												}

												const GameValue AnimationGroups =
													Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
												const GameValue AnimationTables =
													Runtime.At(AnimationGroups, Runtime.At(ActionValueEntry2, 11));
												const GameValue AnimationTable =
													Runtime.At(AnimationTables, Runtime.At(ActionValueEntry2, 7));
												const GameValue AnimationGroups2 =
													Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
												const GameValue AnimationTables2 =
													Runtime.At(AnimationGroups2, Runtime.At(ActionValueEntry2, 11));
												Runtime.SetAt(
													Runtime.At(AnimationTable,
														IntMath::Subtract(Runtime.Length(Runtime.At(AnimationTables2,
																			  Runtime.At(ActionValueEntry2, 7))),
															1)),
													0,
													int16_t(1));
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
										Runtime.SetAt(ActionValueEntry2, 0, int16_t(1));
										Runtime.SetAt(ActionValueEntry2,
											5,
											int16_t(int16_t(Runtime.Field(Actor, FieldId::StageDataFacing))));
										Runtime.SetAt(ActionValueEntry2, 6, int16_t(0));
										Runtime.SetAt(ActionValueEntry2, 12, int16_t(-1));

										switch (int(VariantIndex))
										{
											case 0:
											{
												const GameValue WorldX = Runtime.Field(Actor, FieldId::StageDataWorldX);
												const GameValue AttackBounds =
													Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
												const GameValue ModelIndexEntry = Runtime.At(
													AttackBounds, Runtime.Field(Actor, FieldId::StageDataModelIndex));
												const GameValue PoseValueEntry = Runtime.At(
													Runtime.At(ModelIndexEntry,
														Runtime.At(
															Runtime.Field(Actor, FieldId::StageDataPoseValues), 0)),
													0);
												const GameValue DirectionSigns = Runtime.Static(
													Kind::DrawingContext, Shared::DrawingContextDirectionSigns);
												const GameValue AdjustedWorldX = IntMath::Add(WorldX,
													IntMath::Multiply(PoseValueEntry,
														Runtime.At(DirectionSigns,
															Runtime.Field(Actor, FieldId::StageDataFacing))));
												Runtime.SetAt(ActionValueEntry2,
													1,
													int16_t(int16_t(IntMath::Subtract(AdjustedWorldX,
														DrawingContextLogic::RandomBelow(Runtime,
															RandomRules::GameSessionUpdateActorAnimationChoices)))));
												const GameValue WorldY = Runtime.Field(Actor, FieldId::StageDataWorldY);
												const GameValue AttackBounds2 =
													Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
												const GameValue ModelIndexEntry2 = Runtime.At(
													AttackBounds2, Runtime.Field(Actor, FieldId::StageDataModelIndex));
												const GameValue AdjustedWorldY = IntMath::Subtract(WorldY,
													Runtime.At(
														Runtime.At(ModelIndexEntry2,
															Runtime.At(
																Runtime.Field(Actor, FieldId::StageDataPoseValues), 0)),
														1));
												Runtime.SetAt(ActionValueEntry2,
													2,
													int16_t(int16_t(IntMath::Add(AdjustedWorldY,
														DrawingContextLogic::RandomRemainder(Runtime,
															RandomRules::GameSessionUpdateActorAnimationVariation)))));
												Runtime.SetAt(ActionValueEntry2,
													11,
													int16_t(
														int16_t(Runtime.Field(Actor, FieldId::StageDataModelIndex))));
												Runtime.SetAt(ActionValueEntry2, 7, int16_t(9));
												const GameValue Row = Runtime.At(UpdateActorAnimationRows, 0);
												const GameValue RowEntry =
													Runtime.At(Row, Runtime.At(ActionValueEntry2, 5));
												Runtime.SetAt(ActionValueEntry2,
													9,
													int16_t(Runtime.At(
														RowEntry, DrawingContextLogic::RandomBelow(Runtime, 3))));
												const GameValue AnimationGroups =
													Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
												const GameValue AnimationTables =
													Runtime.At(AnimationGroups, Runtime.At(ActionValueEntry2, 11));
												const GameValue AnimationTable =
													Runtime.At(AnimationTables, Runtime.At(ActionValueEntry2, 7));
												const GameValue AnimationGroups2 =
													Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
												const GameValue AnimationTables2 =
													Runtime.At(AnimationGroups2, Runtime.At(ActionValueEntry2, 11));
												Runtime.SetAt(
													Runtime.At(AnimationTable,
														IntMath::Subtract(Runtime.Length(Runtime.At(AnimationTables2,
																			  Runtime.At(ActionValueEntry2, 7))),
															1)),
													0,
													int16_t(0));
												break;
											}
											case 1:
											{
												Runtime.SetAt(ActionValueEntry2,
													5,
													int16_t(int16_t(Runtime.Field(Actor, FieldId::StageDataFacing))));
												const GameValue WorldX = Runtime.Field(Actor, FieldId::StageDataWorldX);
												const GameValue AttackBounds =
													Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
												const GameValue ModelIndexEntry = Runtime.At(
													AttackBounds, Runtime.Field(Actor, FieldId::StageDataModelIndex));
												const GameValue PoseValueEntry = Runtime.At(
													Runtime.At(ModelIndexEntry,
														Runtime.At(
															Runtime.Field(Actor, FieldId::StageDataPoseValues), 0)),
													0);
												const GameValue DirectionSigns = Runtime.Static(
													Kind::DrawingContext, Shared::DrawingContextDirectionSigns);
												const GameValue AdjustedWorldX = IntMath::Add(WorldX,
													IntMath::Multiply(PoseValueEntry,
														Runtime.At(DirectionSigns,
															Runtime.Field(Actor, FieldId::StageDataFacing))));
												Runtime.SetAt(ActionValueEntry2,
													1,
													int16_t(int16_t(IntMath::Add(AdjustedWorldX,
														DrawingContextLogic::RandomRemainder(Runtime,
															RandomRules::
																GameSessionUpdateActorAnimationVariationStep2)))));
												const GameValue WorldY = Runtime.Field(Actor, FieldId::StageDataWorldY);
												const GameValue AttackBounds2 =
													Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
												const GameValue ModelIndexEntry2 = Runtime.At(
													AttackBounds2, Runtime.Field(Actor, FieldId::StageDataModelIndex));
												Runtime.SetAt(ActionValueEntry2,
													2,
													int16_t(int16_t(IntMath::Subtract(WorldY,
														Runtime.At(Runtime.At(ModelIndexEntry2,
																	   Runtime.At(Runtime.Field(Actor,
																					  FieldId::StageDataPoseValues),
																		   0)),
															1)))));
												Runtime.SetAt(ActionValueEntry2,
													11,
													int16_t(
														int16_t(Runtime.Field(Actor, FieldId::StageDataModelIndex))));
												Runtime.SetAt(ActionValueEntry2, 7, int16_t(8));
												const GameValue AnimationGroups =
													Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
												const GameValue AnimationTables =
													Runtime.At(AnimationGroups, Runtime.At(ActionValueEntry2, 11));
												const GameValue AnimationTable =
													Runtime.At(AnimationTables, Runtime.At(ActionValueEntry2, 7));
												const GameValue AnimationGroups2 =
													Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
												const GameValue AnimationTables2 =
													Runtime.At(AnimationGroups2, Runtime.At(ActionValueEntry2, 11));
												Runtime.SetAt(
													Runtime.At(AnimationTable,
														IntMath::Subtract(Runtime.Length(Runtime.At(AnimationTables2,
																			  Runtime.At(ActionValueEntry2, 7))),
															1)),
													0,
													int16_t(1));
												break;
											}
											default:
											{
												break;
											}
										}

										break;
									}
									case 13:
									{
										break;
									}
									default:
									{
										break;
									}
									case 14:
									{
										Runtime.SetAt(ActionValueEntry2, 0, int16_t(1));
										Runtime.SetAt(ActionValueEntry2,
											5,
											int16_t(int16_t(Runtime.Field(Actor, FieldId::StageDataFacing))));
										Runtime.SetAt(ActionValueEntry2, 6, int16_t(0));
										Runtime.SetAt(ActionValueEntry2, 12, int16_t(-1));

										switch (int(VariantIndex))
										{
											case 0:
											{
												Runtime.SetAt(ActionValueEntry2, 7, int16_t(9));
												const GameValue WorldX = Runtime.Field(Actor, FieldId::StageDataWorldX);
												const GameValue AttackBounds =
													Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
												const GameValue ModelIndexEntry = Runtime.At(
													AttackBounds, Runtime.Field(Actor, FieldId::StageDataModelIndex));
												const GameValue PoseValueEntry = Runtime.At(
													Runtime.At(ModelIndexEntry,
														Runtime.At(
															Runtime.Field(Actor, FieldId::StageDataPoseValues), 0)),
													0);
												const GameValue DirectionSigns = Runtime.Static(
													Kind::DrawingContext, Shared::DrawingContextDirectionSigns);
												Runtime.SetAt(ActionValueEntry2,
													1,
													int16_t(int16_t(IntMath::Add(WorldX,
														IntMath::Multiply(PoseValueEntry,
															Runtime.At(DirectionSigns,
																Runtime.Field(Actor, FieldId::StageDataFacing)))))));
												const GameValue WorldY = Runtime.Field(Actor, FieldId::StageDataWorldY);
												const GameValue AttackBounds2 =
													Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
												const GameValue ModelIndexEntry2 = Runtime.At(
													AttackBounds2, Runtime.Field(Actor, FieldId::StageDataModelIndex));
												Runtime.SetAt(ActionValueEntry2,
													2,
													int16_t(int16_t(IntMath::Subtract(WorldY,
														Runtime.At(Runtime.At(ModelIndexEntry2,
																	   Runtime.At(Runtime.Field(Actor,
																					  FieldId::StageDataPoseValues),
																		   0)),
															1)))));
												Runtime.SetAt(ActionValueEntry2,
													11,
													int16_t(
														int16_t(Runtime.Field(Actor, FieldId::StageDataModelIndex))));
												const GameValue AnimationGroups =
													Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
												const GameValue AnimationTables =
													Runtime.At(AnimationGroups, Runtime.At(ActionValueEntry2, 11));
												const GameValue AnimationTable =
													Runtime.At(AnimationTables, Runtime.At(ActionValueEntry2, 7));
												const GameValue AnimationGroups2 =
													Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
												const GameValue AnimationTables2 =
													Runtime.At(AnimationGroups2, Runtime.At(ActionValueEntry2, 11));
												Runtime.SetAt(
													Runtime.At(AnimationTable,
														IntMath::Subtract(Runtime.Length(Runtime.At(AnimationTables2,
																			  Runtime.At(ActionValueEntry2, 7))),
															1)),
													0,
													int16_t(0));
												Runtime.SetAt(ActionValueEntry2, 10, int16_t(0));
												const GameValue ActionValueEntry2Entry =
													Runtime.At(ActionValueEntry2, 1);
												const GameValue ActionValueEntry2Entry2 =
													Runtime.At(ActionValueEntry2, 2);
												const GameValue WorldX2 =
													Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														FieldId::StageDataWorldX);
												const GameValue WorldY2 =
													Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														FieldId::StageDataWorldY);
												Runtime.SetAt(ActionValueEntry2,
													9,
													int16_t(int16_t(GameSessionLogic::FindIntersection(Runtime,
														ActionValueEntry2Entry,
														ActionValueEntry2Entry2,
														WorldX2,
														IntMath::Add(
															WorldY2, DrawingContextLogic::PassThrough(Runtime, 30))))));
												Runtime.SetAt(ActionValueEntry2, 12, int16_t(-1));
												break;
											}
											case 1:
											{
												Runtime.SetAt(ActionValueEntry2, 7, int16_t(9));
												const GameValue WorldX = Runtime.Field(Actor, FieldId::StageDataWorldX);
												const GameValue AttackBounds =
													Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
												const GameValue ModelIndexEntry = Runtime.At(
													AttackBounds, Runtime.Field(Actor, FieldId::StageDataModelIndex));
												const GameValue PoseValueEntry = Runtime.At(
													Runtime.At(ModelIndexEntry,
														Runtime.At(
															Runtime.Field(Actor, FieldId::StageDataPoseValues), 0)),
													0);
												const GameValue DirectionSigns = Runtime.Static(
													Kind::DrawingContext, Shared::DrawingContextDirectionSigns);
												Runtime.SetAt(ActionValueEntry2,
													1,
													int16_t(int16_t(IntMath::Add(WorldX,
														IntMath::Multiply(PoseValueEntry,
															Runtime.At(DirectionSigns,
																Runtime.Field(Actor, FieldId::StageDataFacing)))))));
												const GameValue WorldY = Runtime.Field(Actor, FieldId::StageDataWorldY);
												const GameValue AttackBounds2 =
													Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
												const GameValue ModelIndexEntry2 = Runtime.At(
													AttackBounds2, Runtime.Field(Actor, FieldId::StageDataModelIndex));
												Runtime.SetAt(ActionValueEntry2,
													2,
													int16_t(int16_t(IntMath::Subtract(WorldY,
														Runtime.At(Runtime.At(ModelIndexEntry2,
																	   Runtime.At(Runtime.Field(Actor,
																					  FieldId::StageDataPoseValues),
																		   0)),
															1)))));
												Runtime.SetAt(ActionValueEntry2,
													11,
													int16_t(
														int16_t(Runtime.Field(Actor, FieldId::StageDataModelIndex))));
												const GameValue AnimationGroups =
													Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
												const GameValue AnimationTables =
													Runtime.At(AnimationGroups, Runtime.At(ActionValueEntry2, 11));
												const GameValue AnimationTable =
													Runtime.At(AnimationTables, Runtime.At(ActionValueEntry2, 7));
												const GameValue AnimationGroups2 =
													Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
												const GameValue AnimationTables2 =
													Runtime.At(AnimationGroups2, Runtime.At(ActionValueEntry2, 11));
												Runtime.SetAt(
													Runtime.At(AnimationTable,
														IntMath::Subtract(Runtime.Length(Runtime.At(AnimationTables2,
																			  Runtime.At(ActionValueEntry2, 7))),
															1)),
													0,
													int16_t(0));
												Runtime.SetAt(ActionValueEntry2, 10, int16_t(0));
												const GameValue ActionValueEntry2Entry =
													Runtime.At(ActionValueEntry2, 1);
												const GameValue ActionValueEntry2Entry2 =
													Runtime.At(ActionValueEntry2, 2);
												const GameValue WorldX2 =
													Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														FieldId::StageDataWorldX);
												const GameValue WorldY2 =
													Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														FieldId::StageDataWorldY);
												const GameValue Intersection =
													GameSessionLogic::FindIntersection(Runtime,
														ActionValueEntry2Entry,
														ActionValueEntry2Entry2,
														WorldX2,
														IntMath::Add(
															WorldY2, DrawingContextLogic::PassThrough(Runtime, 30)));
												Runtime.SetAt(ActionValueEntry2,
													9,
													int16_t(int16_t(IntMath::Add(Intersection,
														IntMath::ShiftLeft(IntMath::Subtract(Index, 2), 1)))));
												Runtime.SetAt(ActionValueEntry2, 12, int16_t(-1));
												break;
											}
											case 2:
											{
												Runtime.SetAt(ActionValueEntry2, 7, int16_t(9));
												const GameValue WorldX = Runtime.Field(Actor, FieldId::StageDataWorldX);
												const GameValue AttackBounds =
													Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
												const GameValue ModelIndexEntry = Runtime.At(
													AttackBounds, Runtime.Field(Actor, FieldId::StageDataModelIndex));
												const GameValue PoseValueEntry = Runtime.At(
													Runtime.At(ModelIndexEntry,
														Runtime.At(
															Runtime.Field(Actor, FieldId::StageDataPoseValues), 0)),
													0);
												const GameValue DirectionSigns = Runtime.Static(
													Kind::DrawingContext, Shared::DrawingContextDirectionSigns);
												Runtime.SetAt(ActionValueEntry2,
													1,
													int16_t(int16_t(IntMath::Add(WorldX,
														IntMath::Multiply(PoseValueEntry,
															Runtime.At(DirectionSigns,
																Runtime.Field(Actor, FieldId::StageDataFacing)))))));
												const GameValue WorldY = Runtime.Field(Actor, FieldId::StageDataWorldY);
												const GameValue AttackBounds2 =
													Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
												const GameValue ModelIndexEntry2 = Runtime.At(
													AttackBounds2, Runtime.Field(Actor, FieldId::StageDataModelIndex));
												Runtime.SetAt(ActionValueEntry2,
													2,
													int16_t(int16_t(IntMath::Subtract(WorldY,
														Runtime.At(Runtime.At(ModelIndexEntry2,
																	   Runtime.At(Runtime.Field(Actor,
																					  FieldId::StageDataPoseValues),
																		   0)),
															1)))));
												Runtime.SetAt(ActionValueEntry2,
													11,
													int16_t(
														int16_t(Runtime.Field(Actor, FieldId::StageDataModelIndex))));
												const GameValue AnimationGroups =
													Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
												const GameValue AnimationTables =
													Runtime.At(AnimationGroups, Runtime.At(ActionValueEntry2, 11));
												const GameValue AnimationTable =
													Runtime.At(AnimationTables, Runtime.At(ActionValueEntry2, 7));
												const GameValue AnimationGroups2 =
													Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
												const GameValue AnimationTables2 =
													Runtime.At(AnimationGroups2, Runtime.At(ActionValueEntry2, 11));
												Runtime.SetAt(
													Runtime.At(AnimationTable,
														IntMath::Subtract(Runtime.Length(Runtime.At(AnimationTables2,
																			  Runtime.At(ActionValueEntry2, 7))),
															1)),
													0,
													int16_t(0));
												Runtime.SetAt(ActionValueEntry2, 10, int16_t(0));
												const GameValue ActionValueEntry2Entry =
													Runtime.At(ActionValueEntry2, 1);
												const GameValue ActionValueEntry2Entry2 =
													Runtime.At(ActionValueEntry2, 2);
												const GameValue WorldX2 =
													Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														FieldId::StageDataWorldX);
												const GameValue WorldY2 =
													Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														FieldId::StageDataWorldY);
												const GameValue Intersection =
													GameSessionLogic::FindIntersection(Runtime,
														ActionValueEntry2Entry,
														ActionValueEntry2Entry2,
														WorldX2,
														IntMath::Add(
															WorldY2, DrawingContextLogic::PassThrough(Runtime, 30)));
												Runtime.SetAt(ActionValueEntry2,
													9,
													int16_t(int16_t(IntMath::Add(Intersection,
														IntMath::ShiftLeft(IntMath::Subtract(Index, 3), 1)))));
												Runtime.SetAt(ActionValueEntry2, 12, int16_t(-1));
												break;
											}
											case 3:
											{
												Runtime.SetAt(ActionValueEntry2, 7, int16_t(10));
												const GameValue WorldX = Runtime.Field(Actor, FieldId::StageDataWorldX);
												const GameValue AttackBounds =
													Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
												const GameValue ModelIndexEntry = Runtime.At(
													AttackBounds, Runtime.Field(Actor, FieldId::StageDataModelIndex));
												const GameValue PoseValueEntry = Runtime.At(
													Runtime.At(ModelIndexEntry,
														Runtime.At(
															Runtime.Field(Actor, FieldId::StageDataPoseValues), 0)),
													0);
												const GameValue DirectionSigns = Runtime.Static(
													Kind::DrawingContext, Shared::DrawingContextDirectionSigns);
												Runtime.SetAt(ActionValueEntry2,
													1,
													int16_t(int16_t(IntMath::Add(WorldX,
														IntMath::Multiply(PoseValueEntry,
															Runtime.At(DirectionSigns,
																Runtime.Field(Actor, FieldId::StageDataFacing)))))));
												const GameValue WorldY = Runtime.Field(Actor, FieldId::StageDataWorldY);
												const GameValue AttackBounds2 =
													Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
												const GameValue ModelIndexEntry2 = Runtime.At(
													AttackBounds2, Runtime.Field(Actor, FieldId::StageDataModelIndex));
												Runtime.SetAt(ActionValueEntry2,
													2,
													int16_t(int16_t(IntMath::Subtract(WorldY,
														Runtime.At(Runtime.At(ModelIndexEntry2,
																	   Runtime.At(Runtime.Field(Actor,
																					  FieldId::StageDataPoseValues),
																		   0)),
															1)))));
												Runtime.SetAt(ActionValueEntry2,
													11,
													int16_t(
														int16_t(Runtime.Field(Actor, FieldId::StageDataModelIndex))));
												const GameValue AnimationGroups =
													Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
												const GameValue AnimationTables =
													Runtime.At(AnimationGroups, Runtime.At(ActionValueEntry2, 11));
												const GameValue AnimationTable =
													Runtime.At(AnimationTables, Runtime.At(ActionValueEntry2, 7));
												const GameValue AnimationGroups2 =
													Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
												const GameValue AnimationTables2 =
													Runtime.At(AnimationGroups2, Runtime.At(ActionValueEntry2, 11));
												Runtime.SetAt(
													Runtime.At(AnimationTable,
														IntMath::Subtract(Runtime.Length(Runtime.At(AnimationTables2,
																			  Runtime.At(ActionValueEntry2, 7))),
															1)),
													0,
													int16_t(0));
												Runtime.SetAt(ActionValueEntry2, 10, int16_t(0));
												const GameValue ActionValueEntry2Entry =
													Runtime.At(ActionValueEntry2, 1);
												const GameValue ActionValueEntry2Entry2 =
													Runtime.At(ActionValueEntry2, 2);
												const GameValue WorldX2 =
													Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														FieldId::StageDataWorldX);
												const GameValue WorldY2 =
													Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														FieldId::StageDataWorldY);
												Runtime.SetAt(ActionValueEntry2,
													9,
													int16_t(int16_t(GameSessionLogic::FindIntersection(Runtime,
														ActionValueEntry2Entry,
														ActionValueEntry2Entry2,
														WorldX2,
														IntMath::Add(
															WorldY2, DrawingContextLogic::PassThrough(Runtime, 30))))));
												Runtime.SetAt(ActionValueEntry2, 12, int16_t(-1));
												break;
											}
											default:
											{
												break;
											}
										}

										if (Runtime.At(ActionValueEntry2, 9) < 0)
										{
											const GameValue ActionValueEntry2Entry = Runtime.At(ActionValueEntry2, 9);
											Runtime.SetAt(ActionValueEntry2,
												9,
												int16_t(int16_t(IntMath::Add(ActionValueEntry2Entry,
													Runtime.Length(Runtime.Static(
														Kind::DrawingContext, Shared::DrawingContextMotionTable))))));
										}

										const GameValue ActionValueEntry2Entry3 = Runtime.At(ActionValueEntry2, 9);

										if (ActionValueEntry2Entry3 >=
											Runtime.Length(Runtime.Static(
												Kind::DrawingContext, Shared::DrawingContextMotionTable)))
										{
											const GameValue ActionValueEntry2Entry = Runtime.At(ActionValueEntry2, 9);
											Runtime.SetAt(ActionValueEntry2,
												9,
												int16_t(int16_t(IntMath::Subtract(ActionValueEntry2Entry,
													Runtime.Length(Runtime.Static(
														Kind::DrawingContext, Shared::DrawingContextMotionTable))))));
										}

										break;
									}
									case 15:
									{
										Runtime.SetAt(ActionValueEntry2, 0, int16_t(1));
										Runtime.SetAt(ActionValueEntry2,
											5,
											int16_t(int16_t(Runtime.Field(Actor, FieldId::StageDataFacing))));
										Runtime.SetAt(ActionValueEntry2, 6, int16_t(0));
										Runtime.SetAt(ActionValueEntry2, 12, int16_t(-1));

										switch (int(VariantIndex))
										{
											case 0:
											{
												const GameValue WorldX = Runtime.Field(Actor, FieldId::StageDataWorldX);
												const GameValue AttackBounds =
													Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
												const GameValue ModelIndexEntry = Runtime.At(
													AttackBounds, Runtime.Field(Actor, FieldId::StageDataModelIndex));
												const GameValue PoseValueEntry = Runtime.At(
													Runtime.At(ModelIndexEntry,
														Runtime.At(
															Runtime.Field(Actor, FieldId::StageDataPoseValues), 0)),
													0);
												const GameValue DirectionSigns = Runtime.Static(
													Kind::DrawingContext, Shared::DrawingContextDirectionSigns);
												Runtime.SetAt(ActionValueEntry2,
													1,
													int16_t(int16_t(IntMath::Add(WorldX,
														IntMath::Multiply(PoseValueEntry,
															Runtime.At(DirectionSigns,
																Runtime.Field(Actor, FieldId::StageDataFacing)))))));
												const GameValue WorldY = Runtime.Field(Actor, FieldId::StageDataWorldY);
												const GameValue AttackBounds2 =
													Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
												const GameValue ModelIndexEntry2 = Runtime.At(
													AttackBounds2, Runtime.Field(Actor, FieldId::StageDataModelIndex));
												Runtime.SetAt(ActionValueEntry2,
													2,
													int16_t(int16_t(IntMath::Subtract(WorldY,
														Runtime.At(Runtime.At(ModelIndexEntry2,
																	   Runtime.At(Runtime.Field(Actor,
																					  FieldId::StageDataPoseValues),
																		   0)),
															1)))));
												Runtime.SetAt(ActionValueEntry2,
													11,
													int16_t(
														int16_t(Runtime.Field(Actor, FieldId::StageDataModelIndex))));
												Runtime.SetAt(ActionValueEntry2, 7, int16_t(9));
												const GameValue Row = Runtime.At(UpdateActorAnimationRows, 1);
												const GameValue RowEntry =
													Runtime.At(Row, Runtime.At(ActionValueEntry2, 5));
												Runtime.SetAt(ActionValueEntry2,
													9,
													int16_t(Runtime.At(RowEntry, IntMath::Subtract(Index, 1))));
												const GameValue AnimationGroups =
													Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
												const GameValue AnimationTables =
													Runtime.At(AnimationGroups, Runtime.At(ActionValueEntry2, 11));
												const GameValue AnimationTable =
													Runtime.At(AnimationTables, Runtime.At(ActionValueEntry2, 7));
												const GameValue AnimationGroups2 =
													Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
												const GameValue AnimationTables2 =
													Runtime.At(AnimationGroups2, Runtime.At(ActionValueEntry2, 11));
												Runtime.SetAt(
													Runtime.At(AnimationTable,
														IntMath::Subtract(Runtime.Length(Runtime.At(AnimationTables2,
																			  Runtime.At(ActionValueEntry2, 7))),
															1)),
													0,
													int16_t(0));
												break;
											}
											case 1:
											{
												const GameValue WorldX = Runtime.Field(Actor, FieldId::StageDataWorldX);
												const GameValue AttackBounds =
													Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
												const GameValue ModelIndexEntry = Runtime.At(
													AttackBounds, Runtime.Field(Actor, FieldId::StageDataModelIndex));
												const GameValue PoseValueEntry = Runtime.At(
													Runtime.At(ModelIndexEntry,
														Runtime.At(
															Runtime.Field(Actor, FieldId::StageDataPoseValues), 0)),
													0);
												const GameValue DirectionSigns = Runtime.Static(
													Kind::DrawingContext, Shared::DrawingContextDirectionSigns);
												const GameValue AdjustedWorldX = IntMath::Add(WorldX,
													IntMath::Multiply(PoseValueEntry,
														Runtime.At(DirectionSigns,
															Runtime.Field(Actor, FieldId::StageDataFacing))));
												Runtime.SetAt(ActionValueEntry2,
													1,
													int16_t(int16_t(IntMath::Add(AdjustedWorldX,
														DrawingContextLogic::RandomRemainder(Runtime,
															RandomRules::GameSessionUpdateActorAnimationVariation)))));
												const GameValue WorldY = Runtime.Field(Actor, FieldId::StageDataWorldY);
												const GameValue AttackBounds2 =
													Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
												const GameValue ModelIndexEntry2 = Runtime.At(
													AttackBounds2, Runtime.Field(Actor, FieldId::StageDataModelIndex));
												const GameValue AdjustedWorldY = IntMath::Subtract(WorldY,
													Runtime.At(
														Runtime.At(ModelIndexEntry2,
															Runtime.At(
																Runtime.Field(Actor, FieldId::StageDataPoseValues), 0)),
														1));
												Runtime.SetAt(ActionValueEntry2,
													2,
													int16_t(int16_t(IntMath::Add(AdjustedWorldY,
														DrawingContextLogic::RandomRemainder(Runtime,
															RandomRules::GameSessionUpdateActorAnimationVariation)))));
												Runtime.SetAt(ActionValueEntry2,
													11,
													int16_t(
														int16_t(Runtime.Field(Actor, FieldId::StageDataModelIndex))));
												Runtime.SetAt(ActionValueEntry2, 7, int16_t(9));
												const GameValue Row = Runtime.At(UpdateActorAnimationRows, 2);
												const GameValue RowEntry =
													Runtime.At(Row, Runtime.At(ActionValueEntry2, 5));
												Runtime.SetAt(ActionValueEntry2,
													9,
													int16_t(Runtime.At(
														RowEntry, DrawingContextLogic::RandomBelow(Runtime, 3))));
												const GameValue AnimationGroups =
													Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
												const GameValue AnimationTables =
													Runtime.At(AnimationGroups, Runtime.At(ActionValueEntry2, 11));
												const GameValue AnimationTable =
													Runtime.At(AnimationTables, Runtime.At(ActionValueEntry2, 7));
												const GameValue AnimationGroups2 =
													Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
												const GameValue AnimationTables2 =
													Runtime.At(AnimationGroups2, Runtime.At(ActionValueEntry2, 11));
												Runtime.SetAt(
													Runtime.At(AnimationTable,
														IntMath::Subtract(Runtime.Length(Runtime.At(AnimationTables2,
																			  Runtime.At(ActionValueEntry2, 7))),
															1)),
													0,
													int16_t(0));
												break;
											}
											default:
											{
												break;
											}
										}

										break;
									}
								}

								Runtime.SetAt(ActionValueEntry2, 3, int16_t(Runtime.At(ActionValueEntry2, 1)));
								Runtime.SetAt(ActionValueEntry2, 4, int16_t(Runtime.At(ActionValueEntry2, 2)));
								Runtime.SetAt(ActionValueEntry2, 15, int16_t(0));
							}
						}
					}
				}
			}
		}
	}

	Runtime.SetField(Actor, FieldId::StageDataActionChanged, 0);
}

void GameSessionLogic::UpdateActorCounters(
	Engine& Runtime, GameValue Self, GameValue BattleActor, GameValue ElapsedTicks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(
		Self, FieldId::GameSessionModelPlacement, AnimationLibraryLogic::ReadPoseBounds(Runtime, Self, BattleActor));

	if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) >= 1 &&
		Runtime.Field(BattleActor, FieldId::StageDataModelIndex) <= 11)
	{
		if (ElapsedTicks != 0)
		{
			return;
		}

		const GameValue Bytes = Runtime.LoadTable(GameTables::GameSessionUpdateActorCountersRow);

		const GameValue ActorModels8 = Runtime.Field(Self, FieldId::ProgressDataActorModels);
		const GameValue Matches =
			Runtime.At(
				Runtime.At(Runtime.At(ActorModels8, Runtime.Field(BattleActor, FieldId::StageDataModelIndex)), 1), 0) !=
			0;
		const GameValue Index = 0;

		GameValue ModelIndexEntry = 0;

		if (Matches == 0)
		{
			const GameValue ActorModels9 = Runtime.Field(Self, FieldId::ProgressDataActorModels);
			ModelIndexEntry = Runtime.At(
				Runtime.At(Runtime.At(ActorModels9, Runtime.Field(BattleActor, FieldId::StageDataModelIndex)), 2), 0);
		}
		else
		{
			const GameValue ActorModels9 = Runtime.Field(Self, FieldId::ProgressDataActorModels);
			const GameValue ModelIndexEntry2 = Runtime.At(
				Runtime.At(Runtime.At(ActorModels9, Runtime.Field(BattleActor, FieldId::StageDataModelIndex)), 2), 0);
			const GameValue ActorModels = Runtime.Field(Self, FieldId::ProgressDataActorModels);
			const GameValue ModelIndexEntry3 = Runtime.At(
				Runtime.At(Runtime.At(ActorModels, Runtime.Field(BattleActor, FieldId::StageDataModelIndex)), 2), 1);
			ModelIndexEntry = int8_t(IntMath::Add(ModelIndexEntry2,
				IntMath::Multiply(ModelIndexEntry3, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))));
		}

		Runtime.SetAt(Bytes, Index, int8_t(ModelIndexEntry));
		const GameValue ActorModels2 = Runtime.Field(Self, FieldId::ProgressDataActorModels);
		const GameValue Matches2 =
			Runtime.At(
				Runtime.At(Runtime.At(ActorModels2, Runtime.Field(BattleActor, FieldId::StageDataModelIndex)), 1), 1) !=
			0;
		const GameValue Index2 = 1;

		GameValue ModelIndexEntry4 = 0;

		if (Matches2 == 0)
		{
			const GameValue ActorModels9 = Runtime.Field(Self, FieldId::ProgressDataActorModels);
			ModelIndexEntry4 = Runtime.At(
				Runtime.At(Runtime.At(ActorModels9, Runtime.Field(BattleActor, FieldId::StageDataModelIndex)), 2), 2);
		}
		else
		{
			const GameValue ActorModels9 = Runtime.Field(Self, FieldId::ProgressDataActorModels);
			const GameValue ModelIndexEntry2 = Runtime.At(
				Runtime.At(Runtime.At(ActorModels9, Runtime.Field(BattleActor, FieldId::StageDataModelIndex)), 2), 2);
			ModelIndexEntry4 =
				int8_t(IntMath::Multiply(ModelIndexEntry2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)));
		}

		Runtime.SetAt(Bytes, Index2, int8_t(ModelIndexEntry4));
		const GameValue ByteEntry = Runtime.At(Bytes, 0);
		Runtime.SetAt(Bytes, 2, int8_t(int8_t(IntMath::Subtract(100, IntMath::Add(ByteEntry, Runtime.At(Bytes, 1))))));
		GameValue RowIndex3 = 0;

		while (RowIndex3 < Runtime.Length(Runtime.Field(BattleActor, FieldId::BattleActorBattleActors)))
		{
			const GameValue BattleActors = Runtime.Field(BattleActor, FieldId::BattleActorBattleActors);
			const GameValue HitModifierEntry = IntMath::Add(
				1, Runtime.Divide(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHitModifiers), 5), 100));
			const GameValue Remainder =
				Runtime.Remainder(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHitModifiers), 5), 100) == 0
				? 0
				: DrawingContextLogic::RandomBelow(Runtime, 2) != 0;
			Runtime.SetAt(
				BattleActors, RowIndex3, Runtime.Array(Kind::ArrayOfObject, IntMath::Add(HitModifierEntry, Remainder)));

			for (GameValue RowIndex = 0; RowIndex <
				Runtime.Length(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorBattleActors), RowIndex3));
				RowIndex = IntMath::Add(RowIndex, 1))
			{
				const GameValue BattleActorEntry =
					Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorBattleActors), RowIndex3);
				const GameValue BattleActor2 = Runtime.New(Kind::BattleActor);
				BattleActorLogic::InitializeBattleActor(Runtime, BattleActor2);
				Runtime.SetAt(BattleActorEntry, RowIndex, BattleActor2);
				const GameValue ChooseWeightedIndex = GameSessionLogic::ChooseWeightedIndex(Runtime, Bytes);

				if (ChooseWeightedIndex >= 0 && ChooseWeightedIndex <= 1)
				{
					const GameValue ModelIndex = Runtime.Field(BattleActor, FieldId::StageDataModelIndex);
					GameSessionLogic::BindActorModel(Runtime,
						Self,
						ModelIndex,
						Runtime.At(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorBattleActors), RowIndex3),
							RowIndex),
						ChooseWeightedIndex,
						ElapsedTicks);
				}
				else
				{
					Runtime.SetAt(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorBattleActors), RowIndex3),
						RowIndex,
						0);
				}
			}

			RowIndex3 = IntMath::Add(RowIndex3, 1);
		}

		Runtime.SetField(BattleActor, FieldId::BattleActorReactionFlag, 0);
		const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
		Runtime.SetAt(Counters,
			89,
			int16_t(GameSessionLogic::ClampShort(
				Runtime, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 89), 2, 22, 28)));
		const GameValue HitObject = Runtime.Field(Self, FieldId::GameSessionHitObject);
		const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 89);
		const GameValue Sum2 = IntMath::Add(66, DrawingContextLogic::RandomBelow(Runtime, 3));
		const GameValue ModelPlacementEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
		const GameValue ModelPlacementEntry2 = IntMath::Add(ModelPlacementEntry,
			IntMath::ShiftRight(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2), 1));
		const GameValue ModelPlacementEntry3 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1);
		GameSessionLogic::ConfigureStageObject(Runtime,
			Self,
			HitObject,
			Counter,
			Sum2,
			ModelPlacementEntry2,
			IntMath::Subtract(ModelPlacementEntry3,
				IntMath::ShiftRight(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3), 1)),
			1,
			26,
			1,
			1,
			-1,
			0,
			1);
		const GameValue HitObject2 = Runtime.Field(Self, FieldId::GameSessionHitObject);
		const GameValue CounterEntry =
			IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 89), 1);
		const GameValue Sum4 = IntMath::Add(
			69, DrawingContextLogic::RandomBelow(Runtime, RandomRules::GameSessionUpdateActorCountersChoices));
		const GameValue ModelPlacementEntry4 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
		const GameValue ModelPlacementEntry5 = IntMath::Add(ModelPlacementEntry4,
			IntMath::ShiftRight(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2), 1));
		const GameValue ModelPlacementEntry6 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1);
		GameSessionLogic::ConfigureStageObject(Runtime,
			Self,
			HitObject2,
			CounterEntry,
			Sum4,
			ModelPlacementEntry5,
			IntMath::Subtract(ModelPlacementEntry6,
				IntMath::ShiftRight(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3), 1)),
			1,
			26,
			1,
			1,
			-1,
			0,
			1);
		return;
	}

	if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) < 12)
	{
		return;
	}

	if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) > 19)
	{
		return;
	}

	if (ElapsedTicks != 0)
	{
		if (ElapsedTicks != 1)
		{
			return;
		}

		const GameValue BattleActors = Runtime.Field(BattleActor, FieldId::BattleActorBattleActors);
		Runtime.SetAt(BattleActors, 0, Runtime.Array(Kind::ArrayOfObject, 10));
		GameValue RowIndex3 = 0;

		while (RowIndex3 < Runtime.Length(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorBattleActors), 0)))
		{
			const GameValue BattleActorEntry =
				Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorBattleActors), 0);
			const GameValue BattleActor2 = Runtime.New(Kind::BattleActor);
			BattleActorLogic::InitializeBattleActor(Runtime, BattleActor2);
			Runtime.SetAt(BattleActorEntry, RowIndex3, BattleActor2);
			const GameValue HitModifierEntry = IntMath::Add(DrawingContextLogic::RandomBelow(Runtime, 3), 9);
			const GameValue ModelIndex = Runtime.Field(BattleActor, FieldId::StageDataModelIndex);
			GameSessionLogic::BindActorModel(Runtime,
				Self,
				ModelIndex,
				Runtime.At(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorBattleActors), 0), RowIndex3),
				HitModifierEntry,
				ElapsedTicks);
			RowIndex3 = IntMath::Add(RowIndex3, 1);
		}

		return;
	}

	const GameValue Bytes3 = Runtime.LoadTable(GameTables::GameSessionUpdateActorCountersRow2);

	const GameValue ActorModels3 = Runtime.Field(Self, FieldId::ProgressDataActorModels);
	const GameValue ModelIndexEntry5 = Runtime.At(
		Runtime.At(Runtime.At(ActorModels3, Runtime.Field(BattleActor, FieldId::StageDataModelIndex)), 2), 0);
	const GameValue ActorModels4 = Runtime.Field(Self, FieldId::ProgressDataActorModels);
	Runtime.SetAt(Bytes3,
		0,
		int8_t(int8_t(IntMath::Add(ModelIndexEntry5,
			IntMath::Multiply(
				Runtime.At(
					Runtime.At(Runtime.At(ActorModels4, Runtime.Field(BattleActor, FieldId::StageDataModelIndex)), 1),
					0),
				3)))));
	Runtime.SetAt(Bytes3, 1, int8_t(int8_t(IntMath::Subtract(60, Runtime.At(Bytes3, 0)))));
	const GameValue ActorModels5 = Runtime.Field(Self, FieldId::ProgressDataActorModels);
	Runtime.SetAt(Bytes3,
		2,
		int8_t(Runtime.At(
			Runtime.At(Runtime.At(ActorModels5, Runtime.Field(BattleActor, FieldId::StageDataModelIndex)), 2), 2)));
	const GameValue ActorModels6 = Runtime.Field(Self, FieldId::ProgressDataActorModels);
	Runtime.SetAt(Bytes3,
		3,
		int8_t(Runtime.At(
			Runtime.At(Runtime.At(ActorModels6, Runtime.Field(BattleActor, FieldId::StageDataModelIndex)), 2), 3)));
	const GameValue ActorModels7 = Runtime.Field(Self, FieldId::ProgressDataActorModels);
	Runtime.SetAt(Bytes3,
		4,
		int8_t(Runtime.At(
			Runtime.At(Runtime.At(ActorModels7, Runtime.Field(BattleActor, FieldId::StageDataModelIndex)), 2), 4)));

	for (GameValue RowIndex2 = 0;
		RowIndex2 < Runtime.Length(Runtime.Field(BattleActor, FieldId::BattleActorBattleActors));
		RowIndex2 = IntMath::Add(RowIndex2, 1))
	{
		if (RowIndex2 == Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 45))
		{
			const GameValue BattleActors = Runtime.Field(BattleActor, FieldId::BattleActorBattleActors);
			const GameValue HitModifierEntry = IntMath::Add(
				1, Runtime.Divide(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHitModifiers), 5), 100));
			const GameValue Remainder =
				Runtime.Remainder(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHitModifiers), 5), 100) == 0
				? 0
				: DrawingContextLogic::RandomBelow(Runtime, 2) != 0;
			Runtime.SetAt(
				BattleActors, RowIndex2, Runtime.Array(Kind::ArrayOfObject, IntMath::Add(HitModifierEntry, Remainder)));

			for (GameValue RowIndex3 = 0; RowIndex3 <
				Runtime.Length(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorBattleActors), RowIndex2));
				RowIndex3 = IntMath::Add(RowIndex3, 1))
			{
				const GameValue BattleActorEntry =
					Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorBattleActors), RowIndex2);
				const GameValue BattleActor2 = Runtime.New(Kind::BattleActor);
				BattleActorLogic::InitializeBattleActor(Runtime, BattleActor2);
				Runtime.SetAt(BattleActorEntry, RowIndex3, BattleActor2);
				GameValue ChooseWeightedIndex = GameSessionLogic::ChooseWeightedIndex(Runtime, Bytes3);
				const GameValue ActorModels8 = Runtime.Field(Self, FieldId::ProgressDataActorModels);

				if (Runtime.At(
						Runtime.At(
							Runtime.At(ActorModels8, Runtime.Field(BattleActor, FieldId::StageDataModelIndex)), 0),
						ChooseWeightedIndex) >= 18)
				{
					const GameValue ActorModels9 = Runtime.Field(Self, FieldId::ProgressDataActorModels);

					if (Runtime.At(
							Runtime.At(
								Runtime.At(ActorModels9, Runtime.Field(BattleActor, FieldId::StageDataModelIndex)), 0),
							ChooseWeightedIndex) <= 27)
					{
						if (Runtime.Field(Self, FieldId::GameSessionEnemiesLoaded) != 0)
						{
							ChooseWeightedIndex = 1;
						}
						else
						{
							Runtime.SetField(Self, FieldId::GameSessionEnemiesLoaded, 1);
						}
					}
				}

				const GameValue ModelIndex = Runtime.Field(BattleActor, FieldId::StageDataModelIndex);
				GameSessionLogic::BindActorModel(Runtime,
					Self,
					ModelIndex,
					Runtime.At(
						Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorBattleActors), RowIndex2), RowIndex3),
					ChooseWeightedIndex,
					ElapsedTicks);

				if (Runtime.Field(
						Runtime.At(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorBattleActors), RowIndex2),
							RowIndex3),
						FieldId::StageDataModelParameter) >= 18 &&
					Runtime.Field(
						Runtime.At(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorBattleActors), RowIndex2),
							RowIndex3),
						FieldId::StageDataModelParameter) <= 27)
				{
					Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 54, int16_t(1));
				}
			}
		}
	}

	const GameValue Counters2 = Runtime.Field(Self, FieldId::SessionTablesCounters);
	Runtime.SetAt(Counters2, 45, int16_t(int16_t(IntMath::Add(Runtime.At(Counters2, 45), 1))));
	const GameValue Counters3 = Runtime.Field(Self, FieldId::SessionTablesCounters);
	Runtime.SetAt(Counters3,
		89,
		int16_t(GameSessionLogic::ClampShort(
			Runtime, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 89), 2, 22, 28)));
	const GameValue HitObject3 = Runtime.Field(Self, FieldId::GameSessionHitObject);
	const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 89);
	const GameValue Sum5 = IntMath::Add(66, DrawingContextLogic::RandomBelow(Runtime, 3));
	const GameValue ModelPlacementEntry7 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
	const GameValue ModelPlacementEntry8 = IntMath::Add(ModelPlacementEntry7,
		IntMath::ShiftRight(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2), 1));
	const GameValue ModelPlacementEntry9 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		HitObject3,
		Counter2,
		Sum5,
		ModelPlacementEntry8,
		IntMath::Subtract(ModelPlacementEntry9,
			IntMath::ShiftRight(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3), 1)),
		1,
		26,
		1,
		1,
		-1,
		0,
		1);
	const GameValue HitObject4 = Runtime.Field(Self, FieldId::GameSessionHitObject);
	const GameValue CounterEntry2 =
		IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 89), 1);
	const GameValue Sum7 =
		IntMath::Add(69, DrawingContextLogic::RandomBelow(Runtime, RandomRules::GameSessionUpdateActorCountersChoices));
	const GameValue ModelPlacementEntry10 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
	const GameValue ModelPlacementEntry11 = IntMath::Add(ModelPlacementEntry10,
		IntMath::ShiftRight(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2), 1));
	const GameValue ModelPlacementEntry12 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		HitObject4,
		CounterEntry2,
		Sum7,
		ModelPlacementEntry11,
		IntMath::Subtract(ModelPlacementEntry12,
			IntMath::ShiftRight(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3), 1)),
		1,
		26,
		1,
		1,
		-1,
		0,
		1);
}

void GameSessionLogic::UpdateActorList(Engine& Runtime, GameValue Self, GameValue BattleActorList)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (BattleActorList == 0)
	{
		return;
	}

	for (GameValue BattleActorIndex = 0; BattleActorIndex < Runtime.Length(BattleActorList);
		BattleActorIndex = IntMath::Add(BattleActorIndex, 1))
	{
		if (Runtime.At(BattleActorList, BattleActorIndex) != 0)
		{
			if (Runtime.Field(Runtime.At(BattleActorList, BattleActorIndex), FieldId::StageDataModelVariant) == 0)
			{
				GameSessionLogic::UpdateStageObject(Runtime, Self, Runtime.At(BattleActorList, BattleActorIndex));
			}

			const GameValue ItemRowEntry =
				Runtime.At(Runtime.Field(Runtime.At(BattleActorList, BattleActorIndex), FieldId::StageDataItemRows), 0);
			GameSessionLogic::UpdateObjectSequence(
				Runtime, Self, ItemRowEntry, Runtime.At(BattleActorList, BattleActorIndex));

			if (Runtime.Field(Self, FieldId::GameSessionMenuOpen) == 0)
			{
				static_cast<void>(GameSessionLogic::ResolveVerticalMotion(
					Runtime, Self, Runtime.At(BattleActorList, BattleActorIndex)));
			}
		}
	}
}

void GameSessionLogic::UpdateBattleActor(Engine& Runtime, GameValue Self, GameValue BattleActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) != 0 &&
		Runtime.Field(BattleActor, FieldId::BattleActorActionValues) != 0 &&
		Runtime.Field(BattleActor, FieldId::BattleActorActive) != 0)
	{
		GameSessionLogic::ResolveActorAttack(
			Runtime, Self, 4, Runtime.Field(Self, FieldId::GameSessionHero), BattleActor);
		GameSessionLogic::ResolveActorAttack(
			Runtime, Self, 3, Runtime.Field(Self, FieldId::GameSessionHero), BattleActor);
	}

	if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) == 0)
	{
		ResolveHeroAttacks(Runtime, Self, BattleActor, true);
		return;
	}

	if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) != 1 ||
		Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) != 9)
	{
		if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) < 1)
		{
			return;
		}

		if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) > 21)
		{
			return;
		}

		if (Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0) == 15)
		{
			return;
		}

		if (Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0) == 24)
		{
			return;
		}

		if (Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0) == 25)
		{
			return;
		}

		if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) < 1 ||
			Runtime.Field(BattleActor, FieldId::StageDataModelIndex) > 11 ||
			Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) == 9)
		{
			if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) < 12)
			{
				return;
			}

			if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) > 21)
			{
				return;
			}

			if (Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) == 10)
			{
				return;
			}

			if (Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) == 11)
			{
				return;
			}
		}

		if (Runtime.Field(BattleActor, FieldId::BattleActorActionValues) != 0)
		{
			GameSessionLogic::ResolveActorAttack(
				Runtime, Self, 2, BattleActor, Runtime.Field(Self, FieldId::GameSessionHero));
		}

		GameSessionLogic::ResolveActorAttack(
			Runtime, Self, 1, BattleActor, Runtime.Field(Self, FieldId::GameSessionHero));

		if (Runtime.Field(BattleActor, FieldId::StageDataActorType) != 12)
		{
			return;
		}

		GameSessionLogic::ResolveActorAttack(
			Runtime, Self, 0, BattleActor, Runtime.Field(Self, FieldId::GameSessionHero));
		return;
	}

	if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0) !=
			15 &&
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0) !=
			24 &&
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0) !=
			25)
	{
		GameSessionLogic::ResolveActorAttack(
			Runtime, Self, 5, BattleActor, Runtime.Field(Self, FieldId::GameSessionHero));
	}

	if (Runtime.Field(Self, FieldId::GameSessionEnemies) == 0)
	{
		return;
	}

	for (GameValue EnemieIndex2 = 0; EnemieIndex2 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionEnemies));
		EnemieIndex2 = IntMath::Add(EnemieIndex2, 1))
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex2) != 0 &&
			(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex2),
				 FieldId::StageDataModelIndex) >= 1 &&
					Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex2),
						FieldId::StageDataModelIndex) <= 11 &&
					Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex2),
								   FieldId::StageDataStateHistory),
						0) != 9 ||
				Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex2),
					FieldId::StageDataModelIndex) >= 12 &&
					Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex2),
						FieldId::StageDataModelIndex) <= 21 &&
					Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex2),
								   FieldId::StageDataStateHistory),
						0) != 10 &&
					Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex2),
								   FieldId::StageDataStateHistory),
						0) != 11))
		{
			GameSessionLogic::ResolveActorAttack(Runtime,
				Self,
				5,
				BattleActor,
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex2));
		}
	}
}

void GameSessionLogic::UpdateBattleMotion(Engine& Runtime, GameValue Self, GameValue BattleActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Matches = 0;

	if (Runtime.Field(BattleActor, FieldId::BattleActorActionValues) == 0)
	{
		return;
	}

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(BattleActor, FieldId::BattleActorActionValues));
		Index = IntMath::Add(Index, 1))
	{
		if (Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorActionValues), Index) != 0)
		{
			for (GameValue Index2 = 0; Index2 <
				Runtime.Length(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorActionValues), Index));
				Index2 = IntMath::Add(Index2, 1))
			{
				const GameValue ActionValueEntry =
					Runtime.At(Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorActionValues), Index), Index2);

				if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) == 0)
				{
					if (Runtime.At(ActionValueEntry, 0) > 0)
					{
						if (Runtime.At(
								Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHeroAttributes), Index), 4) == 0)
						{
							const GameValue ActionValueCell = Runtime.At(ActionValueEntry, 3);
							const GameValue Square = DrawingContextLogic::Square(
								Runtime, IntMath::Subtract(ActionValueCell, Runtime.At(ActionValueEntry, 1)));
							const GameValue ActionValueCell2 = Runtime.At(ActionValueEntry, 4);
							const GameValue AdjustedSquare = IntMath::Add(Square,
								DrawingContextLogic::Square(
									Runtime, IntMath::Subtract(ActionValueCell2, Runtime.At(ActionValueEntry, 2))));
							const GameValue AttackTables2 =
								Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
							const GameValue ActorTypeEntry =
								Runtime.At(AttackTables2, Runtime.Field(BattleActor, FieldId::StageDataActorType));

							if (AdjustedSquare >
								DrawingContextLogic::Square(Runtime,
									Runtime.At(Runtime.At(ActorTypeEntry,
												   Runtime.At(Runtime.At(Runtime.Field(
																			 Self, FieldId::ProgressDataHeroAttributes),
																  Index),
													   1)),
										4)))
							{
								if (Runtime.At(ActionValueEntry, 7) == 33 && Runtime.At(ActionValueEntry, 12) > -1)
								{
									Runtime.SetAt(ActionValueEntry, 6, int16_t(0));
									Runtime.SetAt(ActionValueEntry, 7, int16_t(Runtime.At(ActionValueEntry, 13)));
									const GameValue AnimationGroups =
										Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
									const GameValue AnimationTables =
										Runtime.At(AnimationGroups, Runtime.At(ActionValueEntry, 11));
									const GameValue AnimationTable =
										Runtime.At(AnimationTables, Runtime.At(ActionValueEntry, 7));
									const GameValue AnimationGroups2 =
										Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
									const GameValue AnimationTables2 =
										Runtime.At(AnimationGroups2, Runtime.At(ActionValueEntry, 11));
									const GameValue AnimationTableEntry = Runtime.At(AnimationTable,
										IntMath::Subtract(Runtime.Length(Runtime.At(
															  AnimationTables2, Runtime.At(ActionValueEntry, 7))),
											1));
									Runtime.SetAt(AnimationTableEntry, 0, int16_t(Runtime.At(ActionValueEntry, 14)));
									const GameValue AttackTables3 =
										Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
									const GameValue ActorTypeEntry2 = Runtime.At(
										AttackTables3, Runtime.Field(BattleActor, FieldId::StageDataActorType));
									Runtime.SetAt(ActionValueEntry,
										13,
										int16_t(Runtime.At(
											Runtime.At(ActorTypeEntry2, Runtime.At(ActionValueEntry, 12)), 9)));
									const GameValue AttackTables4 =
										Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
									const GameValue ActorTypeEntry3 = Runtime.At(
										AttackTables4, Runtime.Field(BattleActor, FieldId::StageDataActorType));
									Runtime.SetAt(ActionValueEntry,
										14,
										int16_t(Runtime.At(
											Runtime.At(ActorTypeEntry3, Runtime.At(ActionValueEntry, 12)), 10)));
									const GameValue AttackTables =
										Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
									const GameValue ActorTypeEntry4 = Runtime.At(
										AttackTables, Runtime.Field(BattleActor, FieldId::StageDataActorType));
									Runtime.SetAt(ActionValueEntry,
										12,
										int16_t(Runtime.At(
											Runtime.At(ActorTypeEntry4, Runtime.At(ActionValueEntry, 12)), 8)));
								}
								else
								{
									Runtime.SetAt(ActionValueEntry, 0, int16_t(0));
									const GameValue ReactionOptions =
										Runtime.Field(BattleActor, FieldId::BattleActorReactionOptions);
									Runtime.SetAt(ReactionOptions,
										Index,
										int8_t(int8_t(IntMath::Subtract(Runtime.At(ReactionOptions, Index), 1))));
								}
							}
						}
						else
						{
							if (Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHeroAttributes), Index),
									4) == 2 &&
								GameSessionLogic::IsHeld(Runtime, Self, ActionCode::Magic) != 1)
							{
								const GameValue Hero3 = Runtime.Field(
									Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);

								if (Runtime.At(
										Runtime.At(Runtime.At(Hero3,
													   Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														   FieldId::StageDataVariantIndex)),
											0),
										0) > 0)
								{
									const GameValue ReactionOptions =
										Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
											FieldId::BattleActorReactionOptions);
									const GameValue Hero5 = Runtime.Field(
										Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex);
									Runtime.SetAt(ReactionOptions,
										Hero5,
										int8_t(int8_t(IntMath::Subtract(Runtime.At(ReactionOptions, Hero5), 1))));
									const GameValue Hero4 = Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
										FieldId::BattleActorActionValues);
									Runtime.SetAt(
										Runtime.At(Runtime.At(Hero4,
													   Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														   FieldId::StageDataVariantIndex)),
											0),
										0,
										int16_t(0));
									const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
									const GameValue ActionValueCell =
										Runtime.At(Runtime.Field(Self, FieldId::SessionTablesActionScripts), 0);
									const GameValue ActionValueCell2 = Runtime.At(ActionValueCell,
										Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
													   FieldId::StageDataStateHistory),
											0));
									const GameValue HeroEntry = Runtime.At(ActionValueCell2,
										IntMath::Add(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														 FieldId::StageDataScriptOffset),
											1));
									const GameValue ActionScriptEntry =
										Runtime.At(Runtime.Field(Self, FieldId::SessionTablesActionScripts), 0);
									const GameValue HeroEntry2 = Runtime.At(ActionScriptEntry,
										Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
													   FieldId::StageDataStateHistory),
											0));
									GameSessionLogic::SetObjectAction(Runtime,
										Self,
										Hero,
										HeroEntry,
										Runtime.At(HeroEntry2,
											IntMath::Add(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
															 FieldId::StageDataScriptOffset),
												2)));
									const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
									Runtime.SetField(Hero2,
										FieldId::StageDataScriptOffset,
										IntMath::Add(Runtime.Field(Hero2, FieldId::StageDataScriptOffset), 3));
								}
							}
						}
					}
				}
				else
				{
					if (Runtime.Field(BattleActor, FieldId::StageDataActorType) == 13)
					{
						if (Runtime.At(ActionValueEntry, 0) > 0)
						{
							const GameValue ActionValueCell = Runtime.At(ActionValueEntry, 4);
							const GameValue Square = DrawingContextLogic::Square(
								Runtime, IntMath::Subtract(ActionValueCell, Runtime.At(ActionValueEntry, 2)));

							if (Square > DrawingContextLogic::Square(Runtime, 160))
							{
								Runtime.SetAt(ActionValueEntry, 0, int16_t(0));
								const GameValue ReactionOptions =
									Runtime.Field(BattleActor, FieldId::BattleActorReactionOptions);
								Runtime.SetAt(ReactionOptions,
									Index,
									int8_t(int8_t(IntMath::Subtract(Runtime.At(ReactionOptions, Index), 1))));
							}
						}
					}
					else
					{
						if (Runtime.Field(BattleActor, FieldId::StageDataModelIndex) >= 1 &&
							Runtime.Field(BattleActor, FieldId::StageDataModelIndex) <= 19 &&
							Runtime.At(ActionValueEntry, 0) > 0)
						{
							const GameValue ActionValueCell = Runtime.At(ActionValueEntry, 3);
							const GameValue Square = DrawingContextLogic::Square(
								Runtime, IntMath::Subtract(ActionValueCell, Runtime.At(ActionValueEntry, 1)));
							const GameValue ActionValueCell2 = Runtime.At(ActionValueEntry, 4);
							const GameValue AdjustedSquare = IntMath::Add(Square,
								DrawingContextLogic::Square(
									Runtime, IntMath::Subtract(ActionValueCell2, Runtime.At(ActionValueEntry, 2))));
							const GameValue AttackTables2 =
								Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);

							if (AdjustedSquare >
								DrawingContextLogic::Square(Runtime,
									Runtime.At(Runtime.At(Runtime.At(AttackTables2,
															  Runtime.Field(BattleActor, FieldId::StageDataActorType)),
												   Index),
										4)))
							{
								Runtime.SetAt(ActionValueEntry, 0, int16_t(0));
								const GameValue ReactionOptions =
									Runtime.Field(BattleActor, FieldId::BattleActorReactionOptions);
								Runtime.SetAt(ReactionOptions,
									Index,
									int8_t(int8_t(IntMath::Subtract(Runtime.At(ReactionOptions, Index), 1))));
							}
						}
					}
				}

				if (Runtime.At(ActionValueEntry, 0) == 1)
				{
					switch (int(Runtime.Field(BattleActor, FieldId::StageDataActorType)))
					{
						case 0:
						{
							Matches = 1;

							const int AttributeType = int(Runtime.At(
								Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHeroAttributes), Index), 1));

							if (AttributeType == 0 || AttributeType == 1 || AttributeType == 2)
							{
								if (Runtime.At(ActionValueEntry, 7) == 34)
								{
									const GameValue ActionValueCell = Runtime.At(
										Runtime.At(
											Runtime.At(
												Runtime.Field(BattleActor, FieldId::BattleActorActionValues), Index),
											Index2),
										9);
									const GameValue ActionValueCell2 = Runtime.At(ActionValueEntry, 3);
									const GameValue AttackTables2 =
										Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
									const GameValue ActorTypeEntry5 = Runtime.At(
										Runtime.At(Runtime.At(AttackTables2,
													   Runtime.Field(BattleActor, FieldId::StageDataActorType)),
											Index),
										1);
									const GameValue AdjustedActorTypeEntry5 =
										IntMath::Add(ActorTypeEntry5, Runtime.At(ActionValueEntry, 10));
									Runtime.SetAt(ActionValueEntry,
										3,
										int16_t(int16_t(IntMath::Add(ActionValueCell2,
											IntMath::ShiftRight(
												IntMath::Multiply(AdjustedActorTypeEntry5,
													Runtime.At(Runtime.At(Runtime.Static(Kind::DrawingContext,
																			  Shared::DrawingContextMotionTable),
																   ActionValueCell),
														0)),
												16)))));
									const GameValue HeroEntry = Runtime.At(ActionValueEntry, 4);
									const GameValue AttackTables3 =
										Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
									const GameValue ActorTypeEntry6 = Runtime.At(
										Runtime.At(Runtime.At(AttackTables3,
													   Runtime.Field(BattleActor, FieldId::StageDataActorType)),
											Index),
										2);
									const GameValue AdjustedActorTypeEntry6 =
										IntMath::Add(ActorTypeEntry6, Runtime.At(ActionValueEntry, 10));
									Runtime.SetAt(ActionValueEntry,
										4,
										int16_t(int16_t(IntMath::Add(HeroEntry,
											IntMath::ShiftRight(
												IntMath::Multiply(AdjustedActorTypeEntry6,
													Runtime.At(Runtime.At(Runtime.Static(Kind::DrawingContext,
																			  Shared::DrawingContextMotionTable),
																   ActionValueCell),
														1)),
												16)))));
									Runtime.SetAt(ActionValueEntry,
										10,
										int16_t(int16_t(IntMath::Add(Runtime.At(ActionValueEntry, 10), 6))));
								}
							}
							else if (AttributeType == 3 || AttributeType == 4 || AttributeType == 5)
							{
								Runtime.SetAt(ActionValueEntry,
									3,
									int16_t(int16_t(Runtime.Field(BattleActor, FieldId::StageDataWorldX))));
								Runtime.SetAt(ActionValueEntry,
									4,
									int16_t(int16_t(Runtime.Field(BattleActor, FieldId::StageDataWorldY))));
							}
							else if (AttributeType == 6 || AttributeType == 7 || AttributeType == 8)
							{
								Runtime.SetAt(ActionValueEntry,
									3,
									int16_t(int16_t(Runtime.Field(BattleActor, FieldId::StageDataWorldX))));
								Runtime.SetAt(ActionValueEntry,
									4,
									int16_t(int16_t(Runtime.Field(BattleActor, FieldId::StageDataWorldY))));
							}

							break;
						}
						case 7:
						{
							Matches = 1;

							switch (int(Index))
							{
								case 0:
								{
									if (Runtime.At(ActionValueEntry, 7) == 9)
									{
										const GameValue ActionValueCell = Runtime.At(
											Runtime.At(
												Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorActionValues),
													Index),
												Index2),
											9);
										const GameValue ActionValueCell2 = Runtime.At(ActionValueEntry, 3);
										const GameValue AttackTables2 =
											Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
										const GameValue ActorTypeEntry5 = Runtime.At(
											Runtime.At(Runtime.At(AttackTables2,
														   Runtime.Field(BattleActor, FieldId::StageDataActorType)),
												Index),
											1);
										const GameValue AdjustedActorTypeEntry5 =
											IntMath::Add(ActorTypeEntry5, Runtime.At(ActionValueEntry, 10));
										Runtime.SetAt(ActionValueEntry,
											3,
											int16_t(int16_t(IntMath::Add(ActionValueCell2,
												IntMath::ShiftRight(
													IntMath::Multiply(AdjustedActorTypeEntry5,
														Runtime.At(Runtime.At(Runtime.Static(Kind::DrawingContext,
																				  Shared::DrawingContextMotionTable),
																	   ActionValueCell),
															0)),
													16)))));
										const GameValue HeroEntry = Runtime.At(ActionValueEntry, 4);
										const GameValue AttackTables3 =
											Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
										const GameValue ActorTypeEntry6 = Runtime.At(
											Runtime.At(Runtime.At(AttackTables3,
														   Runtime.Field(BattleActor, FieldId::StageDataActorType)),
												Index),
											2);
										const GameValue AdjustedActorTypeEntry6 =
											IntMath::Add(ActorTypeEntry6, Runtime.At(ActionValueEntry, 10));
										Runtime.SetAt(ActionValueEntry,
											4,
											int16_t(int16_t(IntMath::Add(HeroEntry,
												IntMath::ShiftRight(
													IntMath::Multiply(AdjustedActorTypeEntry6,
														Runtime.At(Runtime.At(Runtime.Static(Kind::DrawingContext,
																				  Shared::DrawingContextMotionTable),
																	   ActionValueCell),
															1)),
													16)))));
										Runtime.SetAt(ActionValueEntry,
											10,
											int16_t(int16_t(IntMath::Add(Runtime.At(ActionValueEntry, 10), 6))));
									}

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
							Matches = 1;

							switch (int(Index))
							{
								case 0:
								{
									const GameValue ActionValueCell = Runtime.At(
										Runtime.At(
											Runtime.At(
												Runtime.Field(BattleActor, FieldId::BattleActorActionValues), Index),
											Index2),
										9);
									const GameValue ActionValueCell2 = Runtime.At(ActionValueEntry, 3);
									const GameValue AttackTables2 =
										Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
									const GameValue ActorTypeEntry5 = Runtime.At(
										Runtime.At(Runtime.At(AttackTables2,
													   Runtime.Field(BattleActor, FieldId::StageDataActorType)),
											Index),
										1);
									Runtime.SetAt(ActionValueEntry,
										3,
										int16_t(int16_t(IntMath::Add(ActionValueCell2,
											IntMath::ShiftRight(
												IntMath::Multiply(ActorTypeEntry5,
													Runtime.At(Runtime.At(Runtime.Static(Kind::DrawingContext,
																			  Shared::DrawingContextMotionTable),
																   ActionValueCell),
														0)),
												16)))));
									const GameValue HeroEntry = Runtime.At(ActionValueEntry, 4);
									const GameValue AttackTables3 =
										Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
									const GameValue ActorTypeEntry6 = Runtime.At(
										Runtime.At(Runtime.At(AttackTables3,
													   Runtime.Field(BattleActor, FieldId::StageDataActorType)),
											Index),
										2);
									Runtime.SetAt(ActionValueEntry,
										4,
										int16_t(int16_t(IntMath::Add(HeroEntry,
											IntMath::ShiftRight(
												IntMath::Multiply(ActorTypeEntry6,
													Runtime.At(Runtime.At(Runtime.Static(Kind::DrawingContext,
																			  Shared::DrawingContextMotionTable),
																   ActionValueCell),
														1)),
												16)))));
									break;
								}
								default:
								{
									break;
								}
							}

							break;
						}
						case 13:
						{
							Matches = 1;
							const GameValue ActionValueCell = Runtime.At(
								Runtime.At(
									Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorActionValues), Index),
									Index2),
								9);
							const GameValue ActionValueCell2 = Runtime.At(ActionValueEntry, 3);
							const GameValue AttackTables2 =
								Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
							const GameValue ActorTypeEntry5 = Runtime.At(
								Runtime.At(
									Runtime.At(AttackTables2, Runtime.Field(BattleActor, FieldId::StageDataActorType)),
									Index),
								1);
							Runtime.SetAt(ActionValueEntry,
								3,
								int16_t(int16_t(IntMath::Add(ActionValueCell2,
									IntMath::ShiftRight(
										IntMath::Multiply(ActorTypeEntry5,
											Runtime.At(Runtime.At(Runtime.Static(Kind::DrawingContext,
																	  Shared::DrawingContextMotionTable),
														   ActionValueCell),
												0)),
										16)))));
							const GameValue HeroEntry = Runtime.At(ActionValueEntry, 4);
							const GameValue AttackTables3 =
								Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
							const GameValue ActorTypeEntry6 = Runtime.At(
								Runtime.At(
									Runtime.At(AttackTables3, Runtime.Field(BattleActor, FieldId::StageDataActorType)),
									Index),
								2);
							Runtime.SetAt(ActionValueEntry,
								4,
								int16_t(int16_t(IntMath::Add(HeroEntry,
									IntMath::ShiftRight(
										IntMath::Multiply(ActorTypeEntry6,
											Runtime.At(Runtime.At(Runtime.Static(Kind::DrawingContext,
																	  Shared::DrawingContextMotionTable),
														   ActionValueCell),
												1)),
										16)))));
							break;
						}
						case 14:
						{
							Matches = 1;

							const int SelectedIndex = int(Index);

							if (SelectedIndex == 0 || SelectedIndex == 1 || SelectedIndex == 2 || SelectedIndex == 3)
							{
								const GameValue ActionValueCell = Runtime.At(
									Runtime.At(
										Runtime.At(Runtime.Field(BattleActor, FieldId::BattleActorActionValues), Index),
										Index2),
									9);
								const GameValue ActionValueCell2 = Runtime.At(ActionValueEntry, 3);
								const GameValue AttackTables2 =
									Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
								const GameValue ActorTypeEntry5 =
									Runtime.At(Runtime.At(Runtime.At(AttackTables2,
															  Runtime.Field(BattleActor, FieldId::StageDataActorType)),
												   Index),
										1);
								const GameValue AdjustedActorTypeEntry5 =
									IntMath::Add(ActorTypeEntry5, Runtime.At(ActionValueEntry, 10));
								Runtime.SetAt(ActionValueEntry,
									3,
									int16_t(int16_t(IntMath::Add(ActionValueCell2,
										IntMath::ShiftRight(
											IntMath::Multiply(AdjustedActorTypeEntry5,
												Runtime.At(Runtime.At(Runtime.Static(Kind::DrawingContext,
																		  Shared::DrawingContextMotionTable),
															   ActionValueCell),
													0)),
											16)))));
								const GameValue HeroEntry = Runtime.At(ActionValueEntry, 4);
								const GameValue AttackTables3 =
									Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
								const GameValue ActorTypeEntry6 =
									Runtime.At(Runtime.At(Runtime.At(AttackTables3,
															  Runtime.Field(BattleActor, FieldId::StageDataActorType)),
												   Index),
										2);
								const GameValue AdjustedActorTypeEntry6 =
									IntMath::Add(ActorTypeEntry6, Runtime.At(ActionValueEntry, 10));
								Runtime.SetAt(ActionValueEntry,
									4,
									int16_t(int16_t(IntMath::Add(HeroEntry,
										IntMath::ShiftRight(
											IntMath::Multiply(AdjustedActorTypeEntry6,
												Runtime.At(Runtime.At(Runtime.Static(Kind::DrawingContext,
																		  Shared::DrawingContextMotionTable),
															   ActionValueCell),
													1)),
											16)))));
								Runtime.SetAt(ActionValueEntry, 10, int16_t(int16_t(Runtime.At(ActionValueEntry, 10))));
							}

							break;
						}
						case 15:
						{
							Matches = 1;

							switch (int(Index))
							{
								case 0:
								{
									const GameValue ActionValueCell = Runtime.At(
										Runtime.At(
											Runtime.At(
												Runtime.Field(BattleActor, FieldId::BattleActorActionValues), Index),
											Index2),
										9);
									const GameValue ActionValueCell2 = Runtime.At(ActionValueEntry, 3);
									const GameValue AttackTables2 =
										Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
									const GameValue ActorTypeEntry5 = Runtime.At(
										Runtime.At(Runtime.At(AttackTables2,
													   Runtime.Field(BattleActor, FieldId::StageDataActorType)),
											Index),
										1);
									Runtime.SetAt(ActionValueEntry,
										3,
										int16_t(int16_t(IntMath::Add(ActionValueCell2,
											IntMath::ShiftRight(
												IntMath::Multiply(ActorTypeEntry5,
													Runtime.At(Runtime.At(Runtime.Static(Kind::DrawingContext,
																			  Shared::DrawingContextMotionTable),
																   ActionValueCell),
														0)),
												16)))));
									const GameValue HeroEntry = Runtime.At(ActionValueEntry, 4);
									const GameValue AttackTables3 =
										Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
									const GameValue ActorTypeEntry6 = Runtime.At(
										Runtime.At(Runtime.At(AttackTables3,
													   Runtime.Field(BattleActor, FieldId::StageDataActorType)),
											Index),
										2);
									Runtime.SetAt(ActionValueEntry,
										4,
										int16_t(int16_t(IntMath::Add(HeroEntry,
											IntMath::ShiftRight(
												IntMath::Multiply(ActorTypeEntry6,
													Runtime.At(Runtime.At(Runtime.Static(Kind::DrawingContext,
																			  Shared::DrawingContextMotionTable),
																   ActionValueCell),
														1)),
												16)))));
									break;
								}
								case 1:
								{
									const GameValue ActionValueCell = Runtime.At(
										Runtime.At(
											Runtime.At(
												Runtime.Field(BattleActor, FieldId::BattleActorActionValues), Index),
											Index2),
										9);
									const GameValue ActionValueCell2 = Runtime.At(ActionValueEntry, 3);
									const GameValue AttackTables2 =
										Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
									const GameValue ActorTypeEntry5 = Runtime.At(
										Runtime.At(Runtime.At(AttackTables2,
													   Runtime.Field(BattleActor, FieldId::StageDataActorType)),
											Index),
										1);
									Runtime.SetAt(ActionValueEntry,
										3,
										int16_t(int16_t(IntMath::Add(ActionValueCell2,
											IntMath::ShiftRight(
												IntMath::Multiply(ActorTypeEntry5,
													Runtime.At(Runtime.At(Runtime.Static(Kind::DrawingContext,
																			  Shared::DrawingContextMotionTable),
																   ActionValueCell),
														0)),
												16)))));
									const GameValue HeroEntry = Runtime.At(ActionValueEntry, 4);
									const GameValue AttackTables3 =
										Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
									const GameValue ActorTypeEntry6 = Runtime.At(
										Runtime.At(Runtime.At(AttackTables3,
													   Runtime.Field(BattleActor, FieldId::StageDataActorType)),
											Index),
										2);
									Runtime.SetAt(ActionValueEntry,
										4,
										int16_t(int16_t(IntMath::Add(HeroEntry,
											IntMath::ShiftRight(
												IntMath::Multiply(ActorTypeEntry6,
													Runtime.At(Runtime.At(Runtime.Static(Kind::DrawingContext,
																			  Shared::DrawingContextMotionTable),
																   ActionValueCell),
														1)),
												16)))));
									break;
								}
								default:
								{
									break;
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

				if (Matches == 1 && Runtime.At(ActionValueEntry, 0) == 1)
				{
					const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
					const GameValue AnimationTables = Runtime.At(AnimationGroups, Runtime.At(ActionValueEntry, 11));
					const GameValue AdjustedAnimationTables = IntMath::Subtract(
						Runtime.Length(Runtime.At(AnimationTables, Runtime.At(ActionValueEntry, 7))), 2);
					const GameValue ActionValueCell = Runtime.At(ActionValueEntry, 8);
					const GameValue AnimationGroups2 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
					const GameValue AnimationTables2 = Runtime.At(AnimationGroups2, Runtime.At(ActionValueEntry, 11));
					const GameValue AnimationTable = Runtime.At(AnimationTables2, Runtime.At(ActionValueEntry, 7));

					if (ActionValueCell <
						IntMath::Subtract(
							Runtime.At(Runtime.At(AnimationTable, Runtime.At(ActionValueEntry, 6)), 0), 1))
					{
						Runtime.SetAt(
							ActionValueEntry, 8, int16_t(int16_t(IntMath::Add(Runtime.At(ActionValueEntry, 8), 1))));
					}
					else
					{
						Runtime.SetAt(ActionValueEntry, 8, int16_t(0));

						if (Runtime.At(ActionValueEntry, 6) < AdjustedAnimationTables)
						{
							Runtime.SetAt(ActionValueEntry,
								6,
								int16_t(int16_t(IntMath::Add(Runtime.At(ActionValueEntry, 6), 1))));
						}
						else
						{
							const GameValue AnimationGroups3 =
								Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
							const GameValue AnimationTables3 =
								Runtime.At(AnimationGroups3, Runtime.At(ActionValueEntry, 11));
							const GameValue AnimationTable2 =
								Runtime.At(AnimationTables3, Runtime.At(ActionValueEntry, 7));

							if (Runtime.At(Runtime.At(AnimationTable2, IntMath::Add(AdjustedAnimationTables, 1)), 0) ==
								0)
							{
								Runtime.SetAt(ActionValueEntry, 6, int16_t(0));
							}
							else
							{
								if (Runtime.At(ActionValueEntry, 12) > -1)
								{
									Runtime.SetAt(ActionValueEntry, 6, int16_t(0));
									Runtime.SetAt(ActionValueEntry, 7, int16_t(Runtime.At(ActionValueEntry, 13)));
									const GameValue AnimationGroups4 =
										Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
									const GameValue AnimationTables4 =
										Runtime.At(AnimationGroups4, Runtime.At(ActionValueEntry, 11));
									const GameValue AnimationTable3 =
										Runtime.At(AnimationTables4, Runtime.At(ActionValueEntry, 7));
									const GameValue AnimationGroups5 =
										Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
									const GameValue AnimationTables5 =
										Runtime.At(AnimationGroups5, Runtime.At(ActionValueEntry, 11));
									const GameValue AnimationTableEntry = Runtime.At(AnimationTable3,
										IntMath::Subtract(Runtime.Length(Runtime.At(
															  AnimationTables5, Runtime.At(ActionValueEntry, 7))),
											1));
									Runtime.SetAt(AnimationTableEntry, 0, int16_t(Runtime.At(ActionValueEntry, 14)));
									const GameValue AttackTables2 =
										Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
									const GameValue ActorTypeEntry = Runtime.At(
										AttackTables2, Runtime.Field(BattleActor, FieldId::StageDataActorType));
									Runtime.SetAt(ActionValueEntry,
										13,
										int16_t(Runtime.At(
											Runtime.At(ActorTypeEntry, Runtime.At(ActionValueEntry, 12)), 9)));
									const GameValue AttackTables3 =
										Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
									const GameValue ActorTypeEntry2 = Runtime.At(
										AttackTables3, Runtime.Field(BattleActor, FieldId::StageDataActorType));
									Runtime.SetAt(ActionValueEntry,
										14,
										int16_t(Runtime.At(
											Runtime.At(ActorTypeEntry2, Runtime.At(ActionValueEntry, 12)), 10)));
									const GameValue AttackTables4 =
										Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
									const GameValue ActorTypeEntry3 = Runtime.At(
										AttackTables4, Runtime.Field(BattleActor, FieldId::StageDataActorType));
									Runtime.SetAt(ActionValueEntry,
										12,
										int16_t(Runtime.At(
											Runtime.At(ActorTypeEntry3, Runtime.At(ActionValueEntry, 12)), 8)));
								}
								else
								{
									Runtime.SetAt(ActionValueEntry, 0, int16_t(0));
									const GameValue ReactionOptions =
										Runtime.Field(BattleActor, FieldId::BattleActorReactionOptions);
									Runtime.SetAt(ReactionOptions,
										Index,
										int8_t(int8_t(IntMath::Subtract(Runtime.At(ReactionOptions, Index), 1))));
								}
							}
						}
					}
				}
			}
		}
	}
}

void GameSessionLogic::ApplyContactDamage(Engine& Runtime,
	GameValue Self,
	GameValue Target,
	GameValue AttackPower,
	GameValue Reaction,
	GameValue SkillPercent,
	GameValue SourceModel)
{
	GameValue CombatState = 0;
	const GameValue TargetModel = Runtime.Field(Target, FieldId::StageDataModelIndex);

	if (TargetModel == 0)
	{
		Runtime.Check(Target, Kind::HeroStats);
		CombatState = Runtime.Field(Target, FieldId::BattleActorCombatValues);
	}
	else
	{
		if (TargetModel >= 1)
		{
			Runtime.Check(Target, Kind::EnemyActor);
			CombatState = Runtime.Field(Target, FieldId::BattleActorCombatValues);
		}
	}

	GameValue Damage = 0;
	Runtime.SetAt(Runtime.Field(Target, FieldId::BattleActorFlags), 12, int8_t(0));
	Runtime.SetField(Self,
		FieldId::GameSessionHitPoint,
		GameSessionLogic::RandomPointInBounds(Runtime, Runtime.Field(Self, FieldId::GameSessionHitRange)));
	const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
	Runtime.SetAt(Counters,
		80,
		int16_t(GameSessionLogic::ClampShort(
			Runtime, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 80), 1, 0, 1)));

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 5) == 0)
	{
		if (Runtime.Field(Target, FieldId::StageDataModelIndex) == 0)
		{
			const GameValue WeightedAttack = IntMath::Multiply(AttackPower, CombatRules::AttackWeight);
			GameValue IncomingDamage = IntMath::Subtract(
				Runtime.Divide(WeightedAttack, Runtime.At(Runtime.Field(Target, FieldId::BattleActorHitValues), 1)),
				50);

			if (Reaction == 0)
			{
				Runtime.SetAt(Runtime.Field(Target, FieldId::BattleActorCombatValues), 7, int16_t(0));
				IncomingDamage =
					Runtime.Divide(LongMath::Multiply(IncomingDamage, CombatRules::ReducedDamageTenths), 10, true);
			}
			else
			{
				if (Reaction == 3)
				{
					Runtime.SetAt(Runtime.Field(Target, FieldId::BattleActorCombatValues), 7, int16_t(2));
				}
				else
				{
					if (Reaction == 2)
					{
						Runtime.SetAt(Runtime.Field(Target, FieldId::BattleActorCombatValues), 7, int16_t(1));
					}
					else
					{
						Runtime.SetAt(Runtime.Field(Target, FieldId::BattleActorCombatValues), 7, int16_t(0));
					}

					if (SourceModel >= 12 && SourceModel <= 21)
					{
						IncomingDamage = Runtime.Divide(LongMath::Multiply(IncomingDamage, SkillPercent), 100, true);
					}
				}
			}

			const GameValue Hero2 =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);

			if (Runtime.At(Runtime.At(Runtime.At(Hero2,
										  Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
											  FieldId::StageDataVariantIndex)),
							   0),
					0) == 1)
			{
				const GameValue HeroAttributes2 = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);

				if (Runtime.At(Runtime.At(HeroAttributes2,
								   Runtime.Field(
									   Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex)),
						4) == 1)
				{
					IncomingDamage = Runtime.Divide(IncomingDamage, 2, true);
				}
			}

			Damage = Runtime.Divide(LongMath::Multiply(IncomingDamage,
										IntMath::Add(100,
											DrawingContextLogic::RandomRemainder(
												Runtime, RandomRules::GameSessionCalculateHitScoreVariation))),
				100,
				true);

			if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22) >= 0)
			{
				for (GameValue CounterIndex = 0;
					CounterIndex < Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 24);
					CounterIndex = IntMath::Add(CounterIndex, 1))
				{
					Damage = Runtime.Divide(LongMath::Multiply(Damage, CombatRules::DamageStackPercent), 100, true);
				}
			}

			if (LongMath::Compare(Damage, 1) < 0)
			{
				Damage = 1;
			}

			if (LongMath::Compare(Damage, CombatRules::DamageLimit) > 0)
			{
				Damage = CombatRules::DamageLimit;
			}

			const GameValue ScaledDamage = IntMath::Multiply(int32_t(Damage), 100);
			const GameValue HealthEntry2 =
				Runtime.Divide(ScaledDamage, Runtime.At(Runtime.Field(Target, FieldId::BattleActorHealth), 0));

			if (HealthEntry2 < 1)
			{
				const GameValue HitObject = Runtime.Field(Self, FieldId::GameSessionHitObject);
				const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 80);
				const GameValue HitPointEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0);
				const GameValue HitPointEntry2 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1);
				GameSessionLogic::ConfigureStageObject(Runtime,
					Self,
					HitObject,
					Counter,
					57,
					HitPointEntry,
					HitPointEntry2,
					Runtime.Field(Target, FieldId::StageDataFacing),
					26,
					1,
					1,
					-1,
					0,
					1);
			}
			else
			{
				if (HealthEntry2 >= 1)
				{
					const GameValue HitObject = Runtime.Field(Self, FieldId::GameSessionHitObject);
					const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 80);
					const GameValue HitPointEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0);
					const GameValue HitPointEntry2 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1);
					GameSessionLogic::ConfigureStageObject(Runtime,
						Self,
						HitObject,
						Counter,
						55,
						HitPointEntry,
						HitPointEntry2,
						Runtime.Field(Target, FieldId::StageDataFacing),
						26,
						1,
						1,
						-1,
						0,
						1);
				}
			}
		}
		else
		{
			if (Runtime.Field(Target, FieldId::StageDataModelIndex) >= 1 &&
				Runtime.Field(Target, FieldId::StageDataModelIndex) <= 21 &&
				Runtime.Field(Target, FieldId::BattleActorReactionFlag) != 0)
			{
				const GameValue RandomBelow = DrawingContextLogic::RandomBelow(Runtime, 100);
				const GameValue WeightedAttack = IntMath::Multiply(AttackPower, CombatRules::AttackWeight);
				const GameValue HitValueEntry = IntMath::Subtract(
					Runtime.Divide(WeightedAttack, Runtime.At(Runtime.Field(Target, FieldId::BattleActorHitValues), 1)),
					50);

				GameValue OutgoingDamage = 0;

				if (Reaction == 2)
				{
					Runtime.SetAt(Runtime.Field(Target, FieldId::BattleActorCombatValues), 7, int16_t(1));
					const GameValue EquipmentRows = Runtime.Field(Self, FieldId::SessionTablesEquipmentRows);

					GameValue Amount2 = 0;

					if (RandomBelow < Runtime.At(Runtime.At(EquipmentRows,
													 Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														 FieldId::StageDataVariantIndex)),
										  1))
					{
						const GameValue EquipmentRows2 = Runtime.Field(Self, FieldId::SessionTablesEquipmentRows);
						const GameValue HeroEntry4 = LongMath::Multiply(HitValueEntry,
							Runtime.At(Runtime.At(EquipmentRows2,
										   Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
											   FieldId::StageDataVariantIndex)),
								2));
						const GameValue DamageParameters = Runtime.Field(Self, FieldId::SessionTablesDamageParameters);
						const GameValue HeroAttributes2 = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);
						const GameValue HeroEntry5 = LongMath::Multiply(HeroEntry4,
							Runtime.At(DamageParameters,
								Runtime.At(Runtime.At(HeroAttributes2,
											   Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
												   FieldId::StageDataVariantIndex)),
									12)));
						Amount2 = Runtime.Divide(
							LongMath::Multiply(HeroEntry5,
								IntMath::Add(
									100, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHitModifiers), 1))),
							1000000,
							true);
						Runtime.SetAt(Runtime.Field(Target, FieldId::BattleActorFlags), 12, int8_t(1));

						if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 55) == 0)
						{
							Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 1, int16_t(1));
							Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters),
								55,
								int16_t(CombatRules::HitDisplayTicks));
						}
					}
					else
					{
						const GameValue DamageParameters = Runtime.Field(Self, FieldId::SessionTablesDamageParameters);
						const GameValue HeroAttributes2 = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);
						const GameValue HeroEntry4 = LongMath::Multiply(HitValueEntry,
							Runtime.At(DamageParameters,
								Runtime.At(Runtime.At(HeroAttributes2,
											   Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
												   FieldId::StageDataVariantIndex)),
									12)));
						Amount2 = Runtime.Divide(
							LongMath::Multiply(HeroEntry4,
								IntMath::Add(
									100, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHitModifiers), 1))),
							10000,
							true);
					}

					const GameValue HitValues = Runtime.Field(Self, FieldId::SessionTablesHitValues);
					const GameValue ModelIndexEntry =
						Runtime.At(HitValues, Runtime.Field(Target, FieldId::StageDataModelIndex));
					const GameValue HeroAttributes = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);
					OutgoingDamage = Runtime.Divide(
						LongMath::Multiply(Amount2,
							Runtime.At(ModelIndexEntry,
								IntMath::Add(2,
									Runtime.At(Runtime.At(HeroAttributes,
												   Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
													   FieldId::StageDataVariantIndex)),
										4)))),
						100,
						true);

					if (Runtime.Field(Target, FieldId::StageDataModelIndex) >= 1 &&
						Runtime.Field(Target, FieldId::StageDataModelIndex) <= 11)
					{
						if (Runtime.At(Runtime.Field(Target, FieldId::StageDataStateHistory), 0) == 14)
						{
							const GameValue HitValues2 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
							OutgoingDamage = Runtime.Divide(
								LongMath::Multiply(OutgoingDamage,
									Runtime.At(
										Runtime.At(HitValues2, Runtime.Field(Target, FieldId::StageDataModelIndex)),
										5)),
								100,
								true);
						}
					}
					else
					{
						if (Runtime.Field(Target, FieldId::StageDataActorType) == 15 &&
							Runtime.At(Runtime.Field(Target, FieldId::StageDataActionState), 0) == 2)
						{
							OutgoingDamage = LongMath::ShiftLeft(OutgoingDamage, 2);
						}
						else
						{
							const GameValue HitValues2 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
							OutgoingDamage = Runtime.Divide(
								LongMath::Multiply(OutgoingDamage,
									Runtime.At(
										Runtime.At(HitValues2, Runtime.Field(Target, FieldId::StageDataModelIndex)),
										5)),
								100,
								true);
						}
					}

					if (Runtime.Field(Target, FieldId::StageDataModelIndex) == SourceModel)
					{
						OutgoingDamage = LongMath::Multiply(OutgoingDamage, CombatRules::MatchingModelMultiplier);
					}
				}
				else
				{
					if (Reaction == 3)
					{
						Runtime.SetAt(Runtime.Field(Target, FieldId::BattleActorCombatValues), 7, int16_t(2));
						OutgoingDamage = Runtime.Field(Target, FieldId::StageDataModelIndex) >= 1 &&
								Runtime.Field(Target, FieldId::StageDataModelIndex) <= 11
							? LongMath::Multiply(HitValueEntry, 15)
							: LongMath::ShiftLeft(HitValueEntry, 1);
					}
					else
					{
						Runtime.SetAt(Runtime.Field(Target, FieldId::BattleActorCombatValues), 7, int16_t(0));
						const GameValue EquipmentRows = Runtime.Field(Self, FieldId::SessionTablesEquipmentRows);

						GameValue Amount4 = 0;

						if (RandomBelow < Runtime.At(Runtime.At(EquipmentRows,
														 Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
															 FieldId::StageDataVariantIndex)),
											  1))
						{
							const GameValue EquipmentRows2 = Runtime.Field(Self, FieldId::SessionTablesEquipmentRows);
							const GameValue HeroEntry4 = LongMath::Multiply(HitValueEntry,
								Runtime.At(Runtime.At(EquipmentRows2,
											   Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
												   FieldId::StageDataVariantIndex)),
									2));
							Amount4 = Runtime.Divide(
								LongMath::Multiply(HeroEntry4,
									IntMath::Add(
										100, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHitModifiers), 0))),
								10000,
								true);
							Runtime.SetAt(Runtime.Field(Target, FieldId::BattleActorFlags), 12, int8_t(1));

							if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 55) == 0)
							{
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 1, int16_t(1));
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters),
									55,
									int16_t(CombatRules::HitDisplayTicks));
							}
						}
						else
						{
							Amount4 = Runtime.Divide(
								LongMath::Multiply(HitValueEntry,
									IntMath::Add(
										100, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHitModifiers), 0))),
								100,
								true);
						}

						const GameValue HitParameters = Runtime.Field(Self, FieldId::SessionTablesHitParameters);
						const GameValue ScaledAmount = LongMath::Multiply(Amount4,
							Runtime.At(HitParameters,
								Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
											   FieldId::StageDataStateHistory),
									0)));
						const GameValue HitValues = Runtime.Field(Self, FieldId::SessionTablesHitValues);
						OutgoingDamage = Runtime.Divide(
							LongMath::Multiply(ScaledAmount,
								Runtime.At(
									Runtime.At(HitValues, Runtime.Field(Target, FieldId::StageDataModelIndex)), 1)),
							10000,
							true);

						if (Runtime.Field(Target, FieldId::StageDataModelIndex) >= 1 &&
							Runtime.Field(Target, FieldId::StageDataModelIndex) <= 11)
						{
							if (Runtime.At(Runtime.Field(Target, FieldId::StageDataStateHistory), 0) == 14)
							{
								const GameValue HitValues2 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
								OutgoingDamage = Runtime.Divide(
									LongMath::Multiply(OutgoingDamage,
										Runtime.At(
											Runtime.At(HitValues2, Runtime.Field(Target, FieldId::StageDataModelIndex)),
											5)),
									100,
									true);
							}
						}
						else
						{
							if (Runtime.Field(Target, FieldId::StageDataActorType) == 15 &&
								Runtime.At(Runtime.Field(Target, FieldId::StageDataActionState), 0) == 2)
							{
								OutgoingDamage = LongMath::ShiftLeft(OutgoingDamage, 2);
							}
							else
							{
								const GameValue HitValues2 = Runtime.Field(Self, FieldId::SessionTablesHitValues);
								OutgoingDamage = Runtime.Divide(
									LongMath::Multiply(OutgoingDamage,
										Runtime.At(
											Runtime.At(HitValues2, Runtime.Field(Target, FieldId::StageDataModelIndex)),
											5)),
									100,
									true);
							}
						}

						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 3, int16_t(2));
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 29, int16_t(3));
						Runtime.SetField(Self, FieldId::SessionTablesTickMilliseconds, 40);
						GameSessionLogic::SetStageCounter(Runtime, Self, 1, 1);
					}
				}

				const GameValue ScaledAmount2 =
					Runtime.Divide(LongMath::Multiply(OutgoingDamage,
									   IntMath::Add(100,
										   DrawingContextLogic::RandomRemainder(
											   Runtime, RandomRules::GameSessionCalculateHitScoreVariation))),
						100,
						true);
				Damage = ScaledAmount2;

				if (LongMath::Compare(ScaledAmount2, 1) < 0)
				{
					Damage = 1;
				}

				if (LongMath::Compare(Damage, CombatRules::DamageLimit) > 0)
				{
					Damage = CombatRules::DamageLimit;
				}

				if (Runtime.At(Runtime.Field(Target, FieldId::BattleActorFlags), 12) != 0)
				{
					const GameValue HitObject = Runtime.Field(Self, FieldId::GameSessionHitObject);
					const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 80);
					const GameValue HitPointEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0);
					const GameValue HitPointEntry2 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1);
					const GameValue WorldX =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
					const GameValue Matches2 = WorldX > Runtime.Field(Target, FieldId::StageDataWorldX);
					const GameValue AppliedDamage = 56;
					const GameValue AppliedDamage2 = Matches2 == 0 ? 1 : 2;
					GameSessionLogic::ConfigureStageObject(Runtime,
						Self,
						HitObject,
						Counter,
						AppliedDamage,
						HitPointEntry,
						HitPointEntry2,
						AppliedDamage2,
						26,
						1,
						1,
						-1,
						0,
						1);
				}
				else
				{
					const GameValue HitObject = Runtime.Field(Self, FieldId::GameSessionHitObject);
					const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 80);
					const GameValue HitPointEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0);
					const GameValue HitPointEntry2 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1);
					const GameValue WorldX =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
					const GameValue Matches2 = WorldX > Runtime.Field(Target, FieldId::StageDataWorldX);
					const GameValue AppliedDamage = 55;
					const GameValue AppliedDamage2 = Matches2 == 0 ? 1 : 2;
					GameSessionLogic::ConfigureStageObject(Runtime,
						Self,
						HitObject,
						Counter,
						AppliedDamage,
						HitPointEntry,
						HitPointEntry2,
						AppliedDamage2,
						26,
						1,
						1,
						-1,
						0,
						1);
				}
			}
		}
	}
	else
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 5) == 1)
		{
			Damage = AttackPower;
			const GameValue HitObject = Runtime.Field(Self, FieldId::GameSessionHitObject);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 80);
			const GameValue HitPointEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0);
			const GameValue HitPointEntry2 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1);
			GameSessionLogic::ConfigureStageObject(Runtime,
				Self,
				HitObject,
				Counter,
				55,
				HitPointEntry,
				HitPointEntry2,
				Runtime.Field(Target, FieldId::StageDataFacing),
				26,
				1,
				1,
				-1,
				0,
				1);
		}
	}

	if (Runtime.Field(Target, FieldId::StageDataModelIndex) >= 1 &&
		Runtime.Field(Target, FieldId::StageDataModelIndex) <= 21 && Reaction == 1)
	{
		const GameValue Health =
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth);
		const GameValue HealthEntry = Runtime.At(Health, 0);
		Runtime.SetAt(Health,
			0,
			IntMath::Add(HealthEntry, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHitModifiers), 3)));
		const GameValue HeroEntry =
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth), 0);

		if (HeroEntry >
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth), 1))
		{
			const GameValue Health2 =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth);
			Runtime.SetAt(Health2,
				0,
				Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth), 1));
		}

		const GameValue Energy =
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy);
		const GameValue EnergyEntry = Runtime.At(Energy, 0);
		Runtime.SetAt(Energy,
			0,
			IntMath::Add(EnergyEntry, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHitModifiers), 3)));
		const GameValue HeroEntry2 =
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy), 0);

		if (HeroEntry2 >
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy), 1))
		{
			const GameValue Energy2 =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy);
			Runtime.SetAt(Energy2,
				0,
				Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy), 1));
		}
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) > 0 &&
			Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 44) > 0 ||
		Runtime.Field(Self, FieldId::ProgressDataItemEnabled) != 0)
	{
		Damage = 0;
	}

	// Damage feedback is a signed short. Boss health, including shared body parts, can exceed that range.
	const bool Lethal = Runtime.Combat().OneHit && SourceModel == 0 && TargetModel >= 1 && TargetModel <= 21 &&
		Damage > 0 && !Runtime.At(Counters, 5);

	if (Lethal)
	{
		const GameValue Owner = Runtime.Field(Target, FieldId::StageDataActorType) == 20
			? Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), 0)
			: Target;
		Damage = std::clamp<GameValue>(
			Runtime.At(Runtime.Field(Owner, FieldId::BattleActorHealth), 0), 0, CombatRules::DamageLimit);
	}

	const GameValue CombatValues = Runtime.Field(Target, FieldId::BattleActorCombatValues);
	Runtime.SetAt(CombatValues, 4, int16_t(Damage));

	if (Runtime.At(Runtime.Field(Target, FieldId::BattleActorHealth), 0) > 0)
	{
		if (Runtime.Field(Target, FieldId::StageDataActorType) == 20)
		{
			const GameValue Health = Runtime.Field(
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), 0), FieldId::BattleActorHealth);
			const GameValue HealthEntry = Runtime.At(Health, 0);
			Runtime.SetAt(Health, 0, Lethal ? 0 : IntMath::Subtract(HealthEntry, Damage));

			if (Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), 0),
							   FieldId::BattleActorHealth),
					0) <= 0)
			{
				Runtime.SetAt(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), 0),
								  FieldId::BattleActorHealth),
					0,
					0);
				Runtime.SetAt(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), 0),
								  FieldId::BattleActorFlags),
					1,
					int8_t(1));

				if (Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), 0),
						FieldId::StageDataModelIndex) >= 12 &&
					Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), 0),
						FieldId::StageDataModelIndex) <= 19)
				{
					const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
					const GameValue Enemie = Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), 0);
					GameSessionLogic::ApplyAttackReaction(Runtime,
						Self,
						Hero,
						Enemie,
						Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), 0),
							FieldId::StageDataModelIndex));
				}
			}
		}
		else
		{
			const GameValue Health = Runtime.Field(Target, FieldId::BattleActorHealth);
			const GameValue HealthEntry = Runtime.At(Health, 0);
			Runtime.SetAt(Health, 0, Lethal ? 0 : IntMath::Subtract(HealthEntry, Damage));

			if (Runtime.At(Runtime.Field(Target, FieldId::BattleActorHealth), 0) <= 0)
			{
				Runtime.SetAt(Runtime.Field(Target, FieldId::BattleActorHealth), 0, 0);
				Runtime.SetAt(Runtime.Field(Target, FieldId::BattleActorFlags), 1, int8_t(1));

				if (Runtime.Field(Target, FieldId::StageDataModelIndex) >= 12 &&
					Runtime.Field(Target, FieldId::StageDataModelIndex) <= 19)
				{
					const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
					GameSessionLogic::ApplyAttackReaction(
						Runtime, Self, Hero, Target, Runtime.Field(Target, FieldId::StageDataModelIndex));
				}
			}
		}
	}

	Runtime.SetAt(CombatState, 0, int16_t(0));

	if (Runtime.Field(Target, FieldId::StageDataModelIndex) != 0)
	{
		if (Runtime.Field(Target, FieldId::StageDataModelIndex) >= 1 &&
			Runtime.Field(Target, FieldId::StageDataModelIndex) <= 21)
		{
			if (Runtime.At(Runtime.Field(Target, FieldId::BattleActorFlags), 12) != 0)
			{
				const GameValue AppliedDamage = int32_t(Damage);
				const GameValue HitPointEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0);
				GameSessionLogic::SpawnStageEffect(Runtime,
					Self,
					1,
					AppliedDamage,
					HitPointEntry,
					Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1));
			}
			else
			{
				const GameValue AppliedDamage = int32_t(Damage);
				const GameValue HitPointEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0);
				GameSessionLogic::SpawnStageEffect(Runtime,
					Self,
					0,
					AppliedDamage,
					HitPointEntry,
					Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1));
			}
		}
	}
	else
	{
		const GameValue AppliedDamage = int32_t(Damage);
		const GameValue HitPointEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0);
		GameSessionLogic::SpawnStageEffect(Runtime,
			Self,
			0,
			AppliedDamage,
			HitPointEntry,
			Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1));
	}

	if (TargetModel == 0)
	{
		Runtime.SetAt(CombatState, 1, int16_t(15));
	}
	else
	{
		if (Runtime.At(Runtime.Field(Target, FieldId::BattleActorHealth), 0) == 0)
		{
			const GameValue HudValueEntry = Runtime.At(Runtime.Field(Target, FieldId::BattleActorHudValues), 1);

			GameValue ExperienceAward = 0;

			if (Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) != 6 &&
				Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) != 14 &&
				Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) != 19)
			{
				ExperienceAward = Runtime.Divide(
					IntMath::Multiply(HudValueEntry,
						IntMath::Add(100, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHitModifiers), 4))),
					100);
			}
			else
			{
				ExperienceAward = Runtime.Divide(
					IntMath::Multiply(HudValueEntry,
						IntMath::Add(500, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHitModifiers), 4))),
					100);
			}

			const GameValue HeroEntry = Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorProgressValues), 0);

			if (HeroEntry >= IntMath::Add(Runtime.At(Runtime.Field(Target, FieldId::BattleActorProgressValues), 0), 10))
			{
				ExperienceAward = Runtime.Divide(ExperienceAward, 10);
			}
			else
			{
				const GameValue HeroEntry2 = Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorProgressValues),
					0);

				if (HeroEntry2 >= Runtime.At(Runtime.Field(Target, FieldId::BattleActorProgressValues), 0))
				{
					const GameValue HeroEntry3 = Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
																FieldId::BattleActorProgressValues),
						0);
					ExperienceAward = Runtime.Divide(
						IntMath::Multiply(ExperienceAward,
							IntMath::Subtract(10,
								IntMath::Subtract(HeroEntry3,
									Runtime.At(Runtime.Field(Target, FieldId::BattleActorProgressValues), 0)))),
						10);
				}
			}

			const GameValue RewardRowEntry =
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesRewardRows), 7), 2);

			if (RewardRowEntry > Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesRewardRows), 7), 3) &&
				Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorProgressValues),
					0) >= 40)
			{
				Runtime.SetField(Self,
					FieldId::GameSessionModelPlacement,
					AnimationLibraryLogic::ReadPoseBounds(
						Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero)));
				const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
				const GameValue ModelPlacementEntry4 =
					Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
				const GameValue ModelPlacementEntry5 = IntMath::Add(ModelPlacementEntry4,
					IntMath::ShiftRight(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2), 1));
				const GameValue TotalModelPlacementEntry5 = IntMath::Add(ModelPlacementEntry5,
					IntMath::Multiply(DrawingContextLogic::RandomRemainder(
										  Runtime, RandomRules::GameSessionCalculateHitScoreVariationStep2),
						12));
				const GameValue ModelPlacementEntry6 =
					IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1), 10);
				GameSessionLogic::SpawnActorEffect(Runtime,
					Self,
					Hero,
					1,
					-1,
					TotalModelPlacementEntry5,
					IntMath::Add(ModelPlacementEntry6,
						IntMath::Multiply(DrawingContextLogic::RandomRemainder(
											  Runtime, RandomRules::GameSessionCalculateHitScoreVariationStep2),
							6)));

				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 15) == 0)
				{
					GameSessionLogic::GrantBonus(Runtime, Self, 7);
					Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 15, int16_t(1));
				}
			}
			else
			{
				GameSessionLogic::ApplyHeroStats(
					Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero), ExperienceAward);
			}

			const GameValue RewardThresholdEntry =
				Runtime.At(Runtime.Field(Self, FieldId::ProgressDataRewardThresholds), 0);

			if (RewardThresholdEntry < Runtime.At(Runtime.Field(Self, FieldId::ProgressDataRewardThresholds), 1))
			{
				const GameValue RewardThresholds = Runtime.Field(Self, FieldId::ProgressDataRewardThresholds);
				Runtime.SetAt(RewardThresholds, 0, IntMath::Add(Runtime.At(RewardThresholds, 0), 1));

				if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataRewardThresholds), 0) >=
					GrowthRules::AdvancedEventCount)
				{
					GameSessionLogic::TriggerEvent(Runtime, Self, 81);
				}
				else
				{
					if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataRewardThresholds), 0) >=
						GrowthRules::FirstEventCount)
					{
						GameSessionLogic::TriggerEvent(Runtime, Self, 80);
					}
				}
			}
		}
	}

	if (Runtime.Field(Target, FieldId::StageDataModelIndex) >= 1 &&
		Runtime.Field(Target, FieldId::StageDataModelIndex) <= 21)
	{
		Runtime.SetAt(
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 10, int8_t(1));
	}
}

void GameSessionLogic::ResolveHeroAttacks(Engine& Runtime, GameValue Self, GameValue Hero, bool IncludeMagic)
{
	const GameValue Enemies = Runtime.Field(Self, FieldId::GameSessionEnemies);

	if (!Enemies)
	{
		return;
	}

	for (GameValue Index = 0; Index < Runtime.Length(Enemies); ++Index)
	{
		const GameValue Enemy = Runtime.At(Enemies, Index);

		if (!Enemy)
		{
			continue;
		}

		ResolveHeroTarget(Runtime, Self, Hero, Enemy, IncludeMagic);
		const GameValue Parts = Runtime.Field(Enemy, FieldId::EnemyActorEnemyActors);

		if (!Parts)
		{
			continue;
		}

		for (GameValue Slot = 0; Slot < Runtime.Length(Parts); ++Slot)
		{
			const GameValue Part = Runtime.At(Parts, Slot);

			if (Part && Runtime.Field(Part, FieldId::BattleActorPoseVisible))
			{
				ResolveHeroTarget(Runtime, Self, Hero, Part, IncludeMagic);
			}
		}
	}
}

void GameSessionLogic::ResolveHeroTarget(
	Engine& Runtime, GameValue Self, GameValue Hero, GameValue Enemy, bool IncludeMagic)
{
	const GameValue Model = Runtime.Field(Enemy, FieldId::StageDataModelIndex);

	if (Model < 1 || Model > 21 ||
		Runtime.At(Runtime.Field(Enemy, FieldId::StageDataStateHistory), 0) == (Model < 12 ? 9 : 10))
	{
		return;
	}

	if (IncludeMagic)
	{
		ResolveActorAttack(Runtime, Self, 2, Hero, Enemy);
	}

	ResolveActorAttack(Runtime, Self, 1, Hero, Enemy);
}
