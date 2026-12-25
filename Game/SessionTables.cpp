#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

void SessionTablesLogic::InitializeSessionTables(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	AnimationLibraryLogic::InitializeAnimationLibrary(Runtime, Self);
	Runtime.SetField(
		Self, FieldId::SessionTablesHeroUpdateValues, Runtime.LoadTable(GameTables::SessionTablesHeroUpdateValues));
	Runtime.SetField(
		Self, FieldId::SessionTablesActionScripts, Runtime.LoadTable(GameTables::SessionTablesActionScripts));
	Runtime.SetField(
		Self, FieldId::SessionTablesRoleImageIndices, Runtime.LoadTable(GameTables::SessionTablesRoleImageIndices));
	Runtime.SetField(
		Self, FieldId::SessionTablesActorActions, Runtime.LoadTable(GameTables::SessionTablesActorActions));
	Runtime.SetField(
		Self, FieldId::SessionTablesAttackPatterns, Runtime.LoadTable(GameTables::SessionTablesAttackPatterns));
	Runtime.SetField(
		Self, FieldId::SessionTablesActorSetupValues, Runtime.LoadTable(GameTables::SessionTablesActorSetupValues));
	Runtime.SetField(
		Self, FieldId::SessionTablesInteractionData, Runtime.LoadTable(GameTables::SessionTablesInteractionData));
	Runtime.SetField(
		Self, FieldId::SessionTablesEquipmentRows, Runtime.LoadTable(GameTables::SessionTablesEquipmentRows));
	Runtime.SetField(
		Self, FieldId::SessionTablesHitParameters, Runtime.LoadTable(GameTables::SessionTablesHitParameters));
	Runtime.SetField(
		Self, FieldId::SessionTablesEquipmentBonuses, Runtime.LoadTable(GameTables::SessionTablesEquipmentBonuses));
	Runtime.SetField(
		Self, FieldId::SessionTablesDamageParameters, Runtime.LoadTable(GameTables::SessionTablesDamageParameters));
	Runtime.SetField(Self, FieldId::SessionTablesHitValues, Runtime.LoadTable(GameTables::SessionTablesHitValues));
	Runtime.SetField(Self, FieldId::SessionTablesUpgradeRows, Runtime.LoadTable(GameTables::SessionTablesUpgradeRows));
	Runtime.SetField(Self, FieldId::SessionTablesHudValues, Runtime.LoadTable(GameTables::SessionTablesHudValues));
	Runtime.SetField(
		Self, FieldId::SessionTablesEnchantmentValues, Runtime.LoadTable(GameTables::SessionTablesEnchantmentValues));
	Runtime.SetField(
		Self, FieldId::SessionTablesActorCreationRows, Runtime.LoadTable(GameTables::SessionTablesActorCreationRows));
	Runtime.SetField(
		Self, FieldId::SessionTablesPriceFactors, Runtime.LoadTable(GameTables::SessionTablesPriceFactors));
	Runtime.SetField(
		Self, FieldId::SessionTablesGrowthFactors, Runtime.LoadTable(GameTables::SessionTablesGrowthFactors));
	Runtime.SetField(Self, FieldId::SessionTablesCounters, Runtime.Array(Kind::ArrayOfShort, 110));
	Runtime.SetField(Self, FieldId::SessionTablesEquipmentValues, Runtime.Array(Kind::ArrayOfInt, 30));
	Runtime.SetField(Self, FieldId::SessionTablesMainChoices, Runtime.LoadTable(GameTables::SessionTablesMainChoices));
	Runtime.SetField(Self, FieldId::SessionTablesMenuChoices, Runtime.LoadTable(GameTables::SessionTablesMenuChoices));
	Runtime.SetField(
		Self, FieldId::SessionTablesPauseChoices, Runtime.LoadTable(GameTables::SessionTablesPauseChoices));
	Runtime.SetField(Self, FieldId::SessionTablesMenuPages, Runtime.LoadTable(GameTables::SessionTablesMenuPages));
	Runtime.SetField(Self,
		FieldId::SessionTablesUpgradeRowCount,
		int8_t(Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows))));
	Runtime.SetField(Self, FieldId::SessionTablesDialogValue, 29);
	Runtime.SetField(Self, FieldId::SessionTablesMenuLayout, Runtime.LoadTable(GameTables::SessionTablesMenuLayout));
	Runtime.SetField(Self, FieldId::SessionTablesMenuOrder, Runtime.LoadTable(GameTables::SessionTablesMenuOrder));
	Runtime.SetField(Self, FieldId::SessionTablesMenuSpacing, Runtime.LoadTable(GameTables::SessionTablesMenuSpacing));
	Runtime.SetField(
		Self, FieldId::SessionTablesInventoryChoices, Runtime.LoadTable(GameTables::SessionTablesInventoryChoices));
	Runtime.SetField(Self, FieldId::SessionTablesStatChanges, Runtime.LoadTable(GameTables::SessionTablesStatChanges2));
	Runtime.SetField(Self, FieldId::SessionTablesDialogOption, 18);
	Runtime.SetField(Self, FieldId::SessionTablesItemChanges, Runtime.LoadTable(GameTables::SessionTablesItemChanges2));
	Runtime.SetField(Self, FieldId::SessionTablesDialogChoice, 6);
	Runtime.SetField(Self, FieldId::SessionTablesEventValues, Runtime.Array(Kind::ArrayOfInt, 0));
	Runtime.SetField(Self, FieldId::SessionTablesInventory, Runtime.Array(Kind::ArrayOfInt, 29));
	Runtime.SetField(Self, FieldId::SessionTablesTickMilliseconds, 80);
	Runtime.SetField(
		Self, FieldId::SessionTablesDefeatOptions, Runtime.LoadTable(GameTables::SessionTablesDefeatOptions));
	Runtime.SetField(Self, FieldId::SessionTablesStageSetup, Runtime.LoadTable(GameTables::SessionTablesStageSetup));
	Runtime.SetField(
		Self, FieldId::SessionTablesObjectMovement, Runtime.LoadTable(GameTables::SessionTablesObjectMovement));
	Runtime.SetField(Self, FieldId::SessionTablesGameStorage, GameStorageLogic::GetInstance(Runtime));
	Runtime.SetField(Self, FieldId::SessionTablesRewardIndex, 0);
	Runtime.SetField(Self, FieldId::SessionTablesRewardProgress, 0);
	Runtime.SetField(Self, FieldId::SessionTablesRewardAmount, 0);
	Runtime.SetField(Self, FieldId::SessionTablesProgressSlot, 0);
	Runtime.SetField(Self, FieldId::SessionTablesLinesPerPage, 11);
	Runtime.SetField(Self, FieldId::SessionTablesSaveMarker, 30);
	Runtime.SetField(
		Self, FieldId::SessionTablesEquipmentGroups, Runtime.LoadTable(GameTables::SessionTablesEquipmentGroups));
	Runtime.SetField(
		Self, FieldId::SessionTablesCollectionChoices, Runtime.LoadTable(GameTables::SessionTablesCollectionChoices));
	Runtime.SetField(Self, FieldId::SessionTablesHelpText, 0);
}
