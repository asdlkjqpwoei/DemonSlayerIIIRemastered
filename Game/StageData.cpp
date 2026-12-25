#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

void StageDataLogic::InitializeStageData(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::StageDataLayerVisible, 0);
	Runtime.SetField(Self, FieldId::StageDataModelIndex, 0);
	Runtime.SetField(Self, FieldId::StageDataActorType, 0);
	Runtime.SetField(Self, FieldId::StageDataMapObjectType, 0);
	Runtime.SetField(Self, FieldId::StageDataMovementSteps, Runtime.LoadTable(GameTables::StageDataMovementSteps));
	Runtime.SetField(Self, FieldId::StageDataModelParameter, -1);
	Runtime.SetField(Self, FieldId::StageDataFrameTicks, 0);
	Runtime.SetField(Self, FieldId::StageDataPoseValues, Runtime.LoadTable(GameTables::StageDataPoseValues));
	Runtime.SetField(Self, FieldId::StageDataAnimationFinished, 0);
	Runtime.SetField(Self, FieldId::StageDataActionState, Runtime.Array(Kind::ArrayOfByte, 2));
	Runtime.SetField(Self, FieldId::StageDataFrameIndex, 0);
	Runtime.SetField(Self, FieldId::StageDataFramePhase, 0);
	Runtime.SetField(Self, FieldId::StageDataObjectState, Runtime.LoadTable(GameTables::StageDataObjectState));
	Runtime.SetField(Self, FieldId::StageDataActionChanged, 0);
	Runtime.SetField(Self, FieldId::StageDataMotionVariant, -1);
	Runtime.SetField(Self, FieldId::StageDataAnimationOffsets, Runtime.Array(Kind::ArrayOfInt, 2));
	Runtime.SetField(Self, FieldId::StageDataFacing, 1);
	Runtime.SetField(Self, FieldId::StageDataHitState, 0);
	Runtime.SetField(Self, FieldId::StageDataMovementState, 0);
	Runtime.SetField(Self, FieldId::StageDataItemRows, 0);
	Runtime.SetField(Self, FieldId::StageDataVariantIndex, -1);
	Runtime.SetField(Self, FieldId::StageDataRestartAction, 0);
	Runtime.SetField(Self, FieldId::StageDataScriptOffset, 0);
	Runtime.SetField(Self, FieldId::StageDataStateHistory, Runtime.LoadTable(GameTables::StageDataStateHistory));
	Runtime.SetField(Self, FieldId::StageDataScriptDelay, 0);
	Runtime.SetField(Self, FieldId::StageDataModelVariant, 0);
}
