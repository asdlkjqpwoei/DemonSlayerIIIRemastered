#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

bool GameStorageLogic::CheckRecord(Engine& Runtime, GameValue InputText, GameValue SecondaryText)
{
	Frame Scope(Runtime, Kind::GameStorage, __FUNCTION__);
	return false;
}

GameValue GameStorageLogic::GetInstance(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GameStorage, __FUNCTION__);

	if (Runtime.Static(Kind::GameStorage, Shared::GameStorageInstance) == 0)
	{
		const GameValue GameStorage = Runtime.New(Kind::GameStorage);
		GameStorageLogic::InitializeGameStorage(Runtime, GameStorage);
		Runtime.SetStatic(Kind::GameStorage, Shared::GameStorageInstance, GameStorage);
	}

	return Runtime.Static(Kind::GameStorage, Shared::GameStorageInstance);
}

void GameStorageLogic::InitializeGameStorage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::GameStorageRecordNames, Runtime.LoadTable(GameTables::GameStorageRecordNames));
	Runtime.SetStatic(Kind::GameStorage, Shared::GameStorageInstance, Self);
}

void HeroStatsLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::HeroStats, __FUNCTION__);

	const GameValue Bytes = Runtime.LoadTable(GameTables::HeroStatsDefaultsRow);
}

void HeroStatsLogic::InitializeHeroStats(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleActorLogic::InitializeBattleActor(Runtime, Self);
	Runtime.SetField(Self, FieldId::HeroStatsWallet, Runtime.LoadTable(GameTables::HeroStatsWallet));
	Runtime.SetField(Self, FieldId::StageDataActionState, Runtime.Field(Self, FieldId::StageDataActionState));
	Runtime.SetField(Self, FieldId::BattleActorFlags, Runtime.Field(Self, FieldId::BattleActorFlags));
}
