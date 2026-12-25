#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

void EnemyActorLogic::InitializeEnemyActor(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	BattleActorLogic::InitializeBattleActor(Runtime, Self);
	Runtime.SetField(Self, FieldId::EnemyActorGroupIndex, 0);
	Runtime.SetField(Self, FieldId::EnemyActorGroupStep, 0);
}
