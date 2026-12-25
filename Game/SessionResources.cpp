#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

void SessionResourcesLogic::InitializeSessionResources(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	ProgressDataLogic::InitializeProgressData(Runtime, Self);
	Runtime.SetField(Self, FieldId::SessionResourcesMapData, Runtime.LoadTable(GameTables::SessionResourcesMapData));
	Runtime.SetField(Self, FieldId::SessionResourcesMenuText, Runtime.LoadTable(GameTables::SessionResourcesMenuText));
	Runtime.SetField(
		Self, FieldId::SessionResourcesDialogText, Runtime.Intern(GameMessages::SessionResourcesSetupLabel));
	Runtime.SetField(
		Self, FieldId::SessionResourcesTrainingText, Runtime.LoadTable(GameTables::SessionResourcesTrainingText));
	Runtime.SetField(
		Self, FieldId::SessionResourcesStageEnemies, Runtime.LoadTable(GameTables::SessionResourcesStageEnemies));
	Runtime.SetField(
		Self, FieldId::SessionResourcesStageAssets, Runtime.LoadTable(GameTables::SessionResourcesStageAssets));
	Runtime.SetField(
		Self, FieldId::SessionResourcesScreenLayouts, Runtime.LoadTable(GameTables::SessionResourcesScreenLayouts));
}
