#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

void BattleActorLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::BattleActor, __FUNCTION__);

	Runtime.SetStatic(
		Kind::BattleActor, Shared::BattleActorAttackTables, Runtime.LoadTable(GameTables::BattleActorAttackTables));
}

void BattleActorLogic::InitializeBattleActor(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	StageDataLogic::InitializeStageData(Runtime, Self);
	Runtime.SetField(
		Self, FieldId::BattleActorReactionValues, Runtime.LoadTable(GameTables::BattleActorReactionValues));
	Runtime.SetField(Self, FieldId::BattleActorPoseVisible, 1);
	Runtime.SetField(Self, FieldId::BattleActorLayerFlag, 1);
	Runtime.SetField(Self, FieldId::BattleActorActive, 0);
	Runtime.SetField(Self, FieldId::BattleActorReactionFlag, 0);
	Runtime.SetField(Self, FieldId::BattleActorScriptCondition, -1);
	Runtime.SetField(Self, FieldId::BattleActorHealth, Runtime.LoadTable(GameTables::BattleActorHealth));
	Runtime.SetField(Self, FieldId::BattleActorAttackValues, Runtime.LoadTable(GameTables::BattleActorAttackValues));
	Runtime.SetField(Self, FieldId::BattleActorHitValues, Runtime.LoadTable(GameTables::BattleActorHitValues));
	Runtime.SetField(Self, FieldId::BattleActorEnergy, Runtime.LoadTable(GameTables::BattleActorEnergy));
	Runtime.SetField(Self, FieldId::BattleActorHudValues, Runtime.LoadTable(GameTables::BattleActorHudValues));
	Runtime.SetField(
		Self, FieldId::BattleActorProgressValues, Runtime.LoadTable(GameTables::BattleActorProgressValues));
	Runtime.SetField(Self, FieldId::BattleActorUpgradeCategory, -1);
	Runtime.SetField(Self, FieldId::BattleActorUpgradeIndex, 1);
	Runtime.SetField(Self, FieldId::BattleActorFlags, Runtime.Array(Kind::ArrayOfBool, 20));
	Runtime.SetField(Self, FieldId::BattleActorCombatValues, Runtime.Array(Kind::ArrayOfShort, 10));
	Runtime.SetField(Self, FieldId::BattleActorVerticalVelocity, 0);
	Runtime.SetField(Self, FieldId::BattleActorMotionGroup, 0);
	Runtime.SetField(Self, FieldId::BattleActorMotionIndex, 0);
	Runtime.SetField(Self, FieldId::BattleActorMotionTicks, 0);
	Runtime.SetField(Self, FieldId::BattleActorMotionCoordinates, Runtime.Array(Kind::ArrayOfInt, 4));
	Runtime.SetField(Self, FieldId::BattleActorEnemySetup, Runtime.Array(Kind::ArrayOfInt, 4));
	Runtime.SetField(Self, FieldId::BattleActorEnemyDecisions, Runtime.Array(Kind::ArrayOfInt, 4));
	Runtime.SetField(Self, FieldId::BattleActorActorModelValues, Runtime.Array(Kind::ArrayOfInt, 4));
}

void BattleActorLogic::PushAction(Engine& Runtime, GameValue BattleActor, GameValue PushActionCode)
{
	Frame Scope(Runtime, Kind::BattleActor, __FUNCTION__);

	Runtime.SetAt(Runtime.Field(BattleActor, FieldId::StageDataActionState), 0, int8_t(PushActionCode));
	const GameValue ActionState = Runtime.Field(BattleActor, FieldId::StageDataActionState);
	Runtime.SetAt(ActionState, 1, int8_t(Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataActionState), 0)));
}

void BattleActorLogic::ReadActorStats(
	Engine& Runtime, GameValue Self, GameValue ActorStats, GameValue Index, GameValue Index2, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::BattleActorMotionGroup, Index);
	Runtime.SetField(Self, FieldId::BattleActorMotionIndex, Index2);
	Runtime.SetField(Self, FieldId::BattleActorMotionTicks, 0);
	Runtime.SetField(
		Self, FieldId::BattleActorVerticalVelocity, Runtime.At(Runtime.At(Runtime.At(ActorStats, Index), Index2), 0));
}

void BattleActorLogic::SaveState(Engine& Runtime, GameValue BattleActor, GameValue)
{
	Frame Scope(Runtime, Kind::BattleActor, __FUNCTION__);

	Runtime.SetAt(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0, int8_t(0));
	const GameValue StateHistory = Runtime.Field(BattleActor, FieldId::StageDataStateHistory);
	Runtime.SetAt(StateHistory, 1, int8_t(Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0)));
}

void BattleActorLogic::SetCoordinatePairs(
	Engine& Runtime, GameValue Coordinates, GameValue OriginX, GameValue OriginY, GameValue ExtentX, GameValue ExtentY)
{
	Frame Scope(Runtime, Kind::BattleActor, __FUNCTION__);

	Runtime.SetAt(Coordinates, 0, OriginX);
	Runtime.SetAt(Coordinates, 1, OriginY);
	Runtime.SetAt(Coordinates, 2, ExtentX);
	Runtime.SetAt(Coordinates, 3, ExtentY);
}

void BattleActorLogic::SetWorldPosition(Engine& Runtime, GameValue BattleActor, GameValue WorldX, GameValue WorldY)
{
	Frame Scope(Runtime, Kind::BattleActor, __FUNCTION__);

	Runtime.SetField(BattleActor, FieldId::StageDataWorldX, WorldX);
	Runtime.SetField(BattleActor, FieldId::StageDataMotionStartX, WorldX);
	Runtime.SetField(BattleActor, FieldId::StageDataWorldY, WorldY);
	Runtime.SetField(BattleActor, FieldId::StageDataMotionStartY, WorldY);
}
