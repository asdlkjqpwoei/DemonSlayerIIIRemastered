#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

void ProgressDataLogic::InitializeProgressData(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SessionTablesLogic::InitializeSessionTables(Runtime, Self);
	Runtime.SetField(Self, FieldId::ProgressDataActorModels, Runtime.LoadTable(GameTables::ProgressDataActorModels));
	Runtime.SetField(Self, FieldId::ProgressDataMapLocations, Runtime.LoadTable(GameTables::ProgressDataMapLocations));
	Runtime.SetField(Self, FieldId::ProgressDataCameraBounds, Runtime.LoadTable(GameTables::ProgressDataCameraBounds));
	Runtime.SetField(Self, FieldId::ProgressDataActorRoles, Runtime.LoadTable(GameTables::ProgressDataActorRoles));
	Runtime.SetField(Self, FieldId::ProgressDataStageRecords, 0);
	Runtime.SetField(Self, FieldId::ProgressDataEnemyActions, Runtime.LoadTable(GameTables::ProgressDataEnemyActions));
	Runtime.SetField(
		Self, FieldId::ProgressDataStageSelection, Runtime.LoadTable(GameTables::ProgressDataStageSelection));
	Runtime.SetField(
		Self, FieldId::ProgressDataMessageValues, Runtime.LoadTable(GameTables::ProgressDataMessageValues));
	Runtime.SetField(Self, FieldId::ProgressDataMapObjects, Runtime.LoadTable(GameTables::ProgressDataMapObjects));
	Runtime.SetField(Self, FieldId::ProgressDataDialogStoreName, Runtime.Intern(GameMessages::ProgressDataSetupLabel));
	Runtime.SetField(Self, FieldId::ProgressDataSaveStoreName, Runtime.Intern(GameMessages::ProgressDataSetupLabel2));
	Runtime.SetField(Self, FieldId::ProgressDataItemEnabled, 0);
	Runtime.SetField(Self, FieldId::ProgressDataActorIds, Runtime.LoadTable(GameTables::ProgressDataActorIds));
	Runtime.SetField(
		Self, FieldId::ProgressDataConsumableValues, Runtime.LoadTable(GameTables::ProgressDataConsumableValues));
	Runtime.SetField(
		Self, FieldId::ProgressDataEnchantmentLevels, Runtime.LoadTable(GameTables::ProgressDataEnchantmentLevels));
	Runtime.SetField(
		Self, FieldId::ProgressDataEquipmentLevels, Runtime.LoadTable(GameTables::ProgressDataEquipmentLevels));
	Runtime.SetField(
		Self, FieldId::ProgressDataHeroAttributes, Runtime.LoadTable(GameTables::ProgressDataHeroAttributes));
	Runtime.SetField(
		Self, FieldId::ProgressDataEquipmentImages, Runtime.LoadTable(GameTables::ProgressDataEquipmentImages));
	Runtime.SetField(
		Self, FieldId::ProgressDataEquipmentRows, Runtime.LoadTable(GameTables::ProgressDataEquipmentRows));
	Runtime.SetField(Self, FieldId::ProgressDataLayerOffsets, Runtime.LoadTable(GameTables::ProgressDataLayerOffsets));
	Runtime.SetField(Self, FieldId::ProgressDataHitModifiers, Runtime.LoadTable(GameTables::ProgressDataHitModifiers));
	Runtime.SetField(Self, FieldId::ProgressDataDialogEvents, Runtime.LoadTable(GameTables::ProgressDataDialogEvents));
	Runtime.SetField(
		Self, FieldId::ProgressDataPlayTimeValues, Runtime.LoadTable(GameTables::ProgressDataPlayTimeValues));
	Runtime.SetField(
		Self, FieldId::ProgressDataRewardThresholds, Runtime.LoadTable(GameTables::ProgressDataRewardThresholds));
	Runtime.SetField(
		Self, FieldId::ProgressDataProgressFlags, Runtime.LoadTable(GameTables::ProgressDataProgressFlags));
	Runtime.SetField(Self, FieldId::ProgressDataRewardClaims, Runtime.LoadTable(GameTables::ProgressDataRewardClaims));
	Runtime.SetField(Self, FieldId::ProgressDataRewardStatus, Runtime.LoadTable(GameTables::ProgressDataRewardStatus));
	Runtime.SetField(Self, FieldId::ProgressDataScriptValues, Runtime.LoadTable(GameTables::ProgressDataScriptValues));
	Runtime.SetField(
		Self, FieldId::ProgressDataSessionDefaults, Runtime.LoadTable(GameTables::ProgressDataSessionDefaults));
	Runtime.SetField(Self, FieldId::ProgressDataMapRecords, Runtime.LoadTable(GameTables::ProgressDataMapRecords));
}
