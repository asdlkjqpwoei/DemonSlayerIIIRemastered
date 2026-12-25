#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

void GameSessionLogic::ConfigureEnemy(
	Engine& Runtime, GameValue Self, GameValue EnemyActor, GameValue EnemyIndex, GameValue SpawnX, GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(EnemyIndex))
	{
		case 1:
		{
			Runtime.SetField(EnemyActor, FieldId::BattleActorPoseVisible, 1);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				Runtime.Field(EnemyActor, FieldId::BattleActorEnemySetup),
				EnemyBounds::Model1OffsetX,
				EnemyBounds::Model1OffsetY,
				EnemyBounds::Model1Width,
				EnemyBounds::Model1Height);
			Runtime.SetField(Self,
				FieldId::GameSessionModelPlacement,
				GameSessionLogic::BuildAttackStats(
					Runtime, Self, Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex)));
			const GameValue ActorModelValues = Runtime.Field(EnemyActor, FieldId::BattleActorActorModelValues);
			const GameValue ModelPlacementEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
			const GameValue ModelPlacementEntry2 =
				IntMath::Subtract(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1), 40);
			const GameValue ModelPlacementEntry3 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				ActorModelValues,
				ModelPlacementEntry,
				ModelPlacementEntry2,
				ModelPlacementEntry3,
				IntMath::Subtract(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3), 80));
			const GameValue ModelPlacement = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
			Runtime.SetAt(ModelPlacement, 0, IntMath::Subtract(SpawnX, 40));
			const GameValue ModelPlacement2 = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
			Runtime.SetAt(ModelPlacement2, 1, IntMath::Add(SpawnY, 40));
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2, 80);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3, 80);
			Runtime.SetField(Self,
				FieldId::GameSessionHitPoint,
				GameSessionLogic::RandomPointInBounds(
					Runtime, Runtime.Field(Self, FieldId::GameSessionModelPlacement)));
			const GameValue HitPointEntry =
				IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0), 10);
			BattleActorLogic::SetWorldPosition(Runtime,
				EnemyActor,
				HitPointEntry,
				IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1), 23));
			return;
		}
		case 2:
		{
			Runtime.SetField(EnemyActor, FieldId::BattleActorPoseVisible, 1);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				Runtime.Field(EnemyActor, FieldId::BattleActorEnemySetup),
				EnemyBounds::Model2OffsetX,
				EnemyBounds::Model2OffsetY,
				EnemyBounds::Model2Width,
				EnemyBounds::Model2Height);
			const GameValue ModelPlacement = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
			Runtime.SetAt(ModelPlacement, 0, IntMath::Subtract(SpawnX, 100));
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1, SpawnY);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2, 200);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3, 0);
			const GameValue ActorModelValues = Runtime.Field(EnemyActor, FieldId::BattleActorActorModelValues);
			const GameValue ModelPlacementEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
			const GameValue ModelPlacementEntry3 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1);
			const GameValue ModelPlacementEntry4 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				ActorModelValues,
				ModelPlacementEntry,
				ModelPlacementEntry3,
				ModelPlacementEntry4,
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3));
			const GameValue ModelPlacement2 = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
			Runtime.SetAt(ModelPlacement2, 0, IntMath::Subtract(SpawnX, 80));
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1, SpawnY);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2, 160);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3, 0);
			Runtime.SetField(Self,
				FieldId::GameSessionHitPoint,
				GameSessionLogic::RandomPointInBounds(
					Runtime, Runtime.Field(Self, FieldId::GameSessionModelPlacement)));
			const GameValue HitPointEntry =
				IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0), 17);
			BattleActorLogic::SetWorldPosition(
				Runtime, EnemyActor, HitPointEntry, Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1));
			return;
		}
		case 3:
		{
			Runtime.SetField(EnemyActor, FieldId::BattleActorPoseVisible, 1);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				Runtime.Field(EnemyActor, FieldId::BattleActorEnemySetup),
				EnemyBounds::Model3OffsetX,
				EnemyBounds::Model3OffsetY,
				EnemyBounds::Model3Width,
				EnemyBounds::Model3Height);
			Runtime.SetField(Self,
				FieldId::GameSessionModelPlacement,
				GameSessionLogic::BuildAttackStats(
					Runtime, Self, Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex)));
			const GameValue ActorModelValues = Runtime.Field(EnemyActor, FieldId::BattleActorActorModelValues);
			const GameValue ModelPlacementEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
			const GameValue ModelPlacementEntry2 =
				IntMath::Subtract(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1), 40);
			const GameValue ModelPlacementEntry3 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				ActorModelValues,
				ModelPlacementEntry,
				ModelPlacementEntry2,
				ModelPlacementEntry3,
				IntMath::Subtract(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3), 80));
			const GameValue ModelPlacement = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
			Runtime.SetAt(ModelPlacement, 0, IntMath::Subtract(SpawnX, 40));
			const GameValue ModelPlacement2 = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
			Runtime.SetAt(ModelPlacement2, 1, IntMath::Add(SpawnY, 40));
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2, 80);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3, 80);
			Runtime.SetField(Self,
				FieldId::GameSessionHitPoint,
				GameSessionLogic::RandomPointInBounds(
					Runtime, Runtime.Field(Self, FieldId::GameSessionModelPlacement)));
			const GameValue HitPointEntry =
				IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0), 14);
			BattleActorLogic::SetWorldPosition(Runtime,
				EnemyActor,
				HitPointEntry,
				IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1), 9));
			return;
		}
		case 4:
		{
			Runtime.SetField(EnemyActor, FieldId::BattleActorPoseVisible, 1);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				Runtime.Field(EnemyActor, FieldId::BattleActorEnemySetup),
				EnemyBounds::Model4OffsetX,
				EnemyBounds::Model4OffsetY,
				EnemyBounds::Model4Width,
				EnemyBounds::Model4Height);
			Runtime.SetField(Self,
				FieldId::GameSessionModelPlacement,
				GameSessionLogic::BuildAttackStats(
					Runtime, Self, Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex)));
			const GameValue ActorModelValues = Runtime.Field(EnemyActor, FieldId::BattleActorActorModelValues);
			const GameValue ModelPlacementEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
			const GameValue ModelPlacementEntry2 =
				IntMath::Subtract(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1), 40);
			const GameValue ModelPlacementEntry3 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				ActorModelValues,
				ModelPlacementEntry,
				ModelPlacementEntry2,
				ModelPlacementEntry3,
				IntMath::Subtract(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3), 80));
			const GameValue ModelPlacement = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
			Runtime.SetAt(ModelPlacement, 0, IntMath::Subtract(SpawnX, 40));
			const GameValue ModelPlacement2 = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
			Runtime.SetAt(ModelPlacement2, 1, IntMath::Add(SpawnY, 40));
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2, 80);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3, 80);
			Runtime.SetField(Self,
				FieldId::GameSessionHitPoint,
				GameSessionLogic::RandomPointInBounds(
					Runtime, Runtime.Field(Self, FieldId::GameSessionModelPlacement)));
			const GameValue HitPointEntry =
				IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0), 11);
			BattleActorLogic::SetWorldPosition(Runtime,
				EnemyActor,
				HitPointEntry,
				IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1), 28));
			return;
		}
		case 5:
		{
			Runtime.SetField(EnemyActor, FieldId::StageDataModelIndex, EnemyIndex);
			Runtime.SetField(EnemyActor, FieldId::StageDataFrameIndex, 0);
			Runtime.SetField(EnemyActor, FieldId::StageDataHitState, 0);
			Runtime.SetField(EnemyActor, FieldId::BattleActorScriptCondition, -1);
			Runtime.SetField(EnemyActor, FieldId::BattleActorPoseVisible, 1);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				Runtime.Field(EnemyActor, FieldId::BattleActorEnemySetup),
				EnemyBounds::Model5OffsetX,
				EnemyBounds::Model5OffsetY,
				EnemyBounds::Model5Width,
				EnemyBounds::Model5Height);
			const GameValue ModelPlacement = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
			Runtime.SetAt(ModelPlacement, 0, IntMath::Subtract(SpawnX, 100));
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1, SpawnY);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2, 200);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3, 0);
			const GameValue ActorModelValues = Runtime.Field(EnemyActor, FieldId::BattleActorActorModelValues);
			const GameValue ModelPlacementEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
			const GameValue ModelPlacementEntry3 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1);
			const GameValue ModelPlacementEntry4 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				ActorModelValues,
				ModelPlacementEntry,
				ModelPlacementEntry3,
				ModelPlacementEntry4,
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3));
			const GameValue ModelPlacement2 = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
			Runtime.SetAt(ModelPlacement2, 0, IntMath::Subtract(SpawnX, 80));
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1, SpawnY);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2, 160);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3, 0);
			Runtime.SetField(Self,
				FieldId::GameSessionHitPoint,
				GameSessionLogic::RandomPointInBounds(
					Runtime, Runtime.Field(Self, FieldId::GameSessionModelPlacement)));
			const GameValue HitPointEntry =
				IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0), 26);
			BattleActorLogic::SetWorldPosition(
				Runtime, EnemyActor, HitPointEntry, Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1));
			return;
		}
		case 6:
		{
			Runtime.SetField(EnemyActor, FieldId::BattleActorPoseVisible, 1);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				Runtime.Field(EnemyActor, FieldId::BattleActorEnemySetup),
				EnemyBounds::Model6OffsetX,
				EnemyBounds::Model6OffsetY,
				EnemyBounds::Model6Width,
				EnemyBounds::Model6Height);
			const GameValue ModelPlacement = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
			Runtime.SetAt(ModelPlacement, 0, IntMath::Subtract(SpawnX, 100));
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1, SpawnY);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2, 200);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3, 0);
			const GameValue ActorModelValues = Runtime.Field(EnemyActor, FieldId::BattleActorActorModelValues);
			const GameValue ModelPlacementEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
			const GameValue ModelPlacementEntry3 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1);
			const GameValue ModelPlacementEntry4 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				ActorModelValues,
				ModelPlacementEntry,
				ModelPlacementEntry3,
				ModelPlacementEntry4,
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3));
			const GameValue ModelPlacement2 = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
			Runtime.SetAt(ModelPlacement2, 0, IntMath::Subtract(SpawnX, 60));
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1, SpawnY);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2, 120);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3, 0);
			Runtime.SetField(Self,
				FieldId::GameSessionHitPoint,
				GameSessionLogic::RandomPointInBounds(
					Runtime, Runtime.Field(Self, FieldId::GameSessionModelPlacement)));
			const GameValue HitPointEntry =
				IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0), 10);
			BattleActorLogic::SetWorldPosition(
				Runtime, EnemyActor, HitPointEntry, Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1));
			return;
		}
		case 7:
		{
			Runtime.SetField(EnemyActor, FieldId::BattleActorPoseVisible, 1);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				Runtime.Field(EnemyActor, FieldId::BattleActorEnemySetup),
				EnemyBounds::Model7OffsetX,
				EnemyBounds::Model7OffsetY,
				EnemyBounds::Model7Width,
				EnemyBounds::Model7Height);
			const GameValue ModelPlacement = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
			Runtime.SetAt(ModelPlacement, 0, IntMath::Subtract(SpawnX, 100));
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1, SpawnY);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2, 200);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3, 0);
			const GameValue ActorModelValues = Runtime.Field(EnemyActor, FieldId::BattleActorActorModelValues);
			const GameValue ModelPlacementEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
			const GameValue ModelPlacementEntry3 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1);
			const GameValue ModelPlacementEntry4 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				ActorModelValues,
				ModelPlacementEntry,
				ModelPlacementEntry3,
				ModelPlacementEntry4,
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3));
			const GameValue ModelPlacement2 = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
			Runtime.SetAt(ModelPlacement2, 0, IntMath::Subtract(SpawnX, 60));
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1, SpawnY);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2, 120);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3, 0);
			Runtime.SetField(Self,
				FieldId::GameSessionHitPoint,
				GameSessionLogic::RandomPointInBounds(
					Runtime, Runtime.Field(Self, FieldId::GameSessionModelPlacement)));
			const GameValue HitPointEntry =
				IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0), 10);
			BattleActorLogic::SetWorldPosition(
				Runtime, EnemyActor, HitPointEntry, Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1));
			return;
		}
		case 8:
		{
			Runtime.SetField(EnemyActor, FieldId::BattleActorPoseVisible, 1);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				Runtime.Field(EnemyActor, FieldId::BattleActorEnemySetup),
				EnemyBounds::Model8OffsetX,
				EnemyBounds::Model8OffsetY,
				EnemyBounds::Model8Width,
				EnemyBounds::Model8Height);
			const GameValue ModelPlacement = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
			Runtime.SetAt(ModelPlacement, 0, IntMath::Subtract(SpawnX, 100));
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1, SpawnY);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2, 200);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3, 0);
			const GameValue ActorModelValues = Runtime.Field(EnemyActor, FieldId::BattleActorActorModelValues);
			const GameValue ModelPlacementEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
			const GameValue ModelPlacementEntry3 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1);
			const GameValue ModelPlacementEntry4 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				ActorModelValues,
				ModelPlacementEntry,
				ModelPlacementEntry3,
				ModelPlacementEntry4,
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3));
			const GameValue ModelPlacement2 = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
			Runtime.SetAt(ModelPlacement2, 0, IntMath::Subtract(SpawnX, 60));
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1, SpawnY);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2, 120);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3, 0);
			Runtime.SetField(Self,
				FieldId::GameSessionHitPoint,
				GameSessionLogic::RandomPointInBounds(
					Runtime, Runtime.Field(Self, FieldId::GameSessionModelPlacement)));
			const GameValue HitPointEntry =
				IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0), 12);
			BattleActorLogic::SetWorldPosition(
				Runtime, EnemyActor, HitPointEntry, Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1));
			return;
		}
		case 9:
		{
			Runtime.SetField(EnemyActor, FieldId::BattleActorPoseVisible, 1);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				Runtime.Field(EnemyActor, FieldId::BattleActorEnemySetup),
				EnemyBounds::Model9OffsetX,
				EnemyBounds::Model9OffsetY,
				EnemyBounds::Model9Width,
				EnemyBounds::Model9Height);
			const GameValue ModelPlacement = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
			Runtime.SetAt(ModelPlacement, 0, IntMath::Subtract(SpawnX, 100));
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1, SpawnY);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2, 200);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3, 0);
			const GameValue ActorModelValues = Runtime.Field(EnemyActor, FieldId::BattleActorActorModelValues);
			const GameValue ModelPlacementEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
			const GameValue ModelPlacementEntry3 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1);
			const GameValue ModelPlacementEntry4 =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				ActorModelValues,
				ModelPlacementEntry,
				ModelPlacementEntry3,
				ModelPlacementEntry4,
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3));
			const GameValue ModelPlacement2 = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
			Runtime.SetAt(ModelPlacement2, 0, IntMath::Subtract(SpawnX, 40));
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1, SpawnY);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2, 80);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3, 0);
			Runtime.SetField(Self,
				FieldId::GameSessionHitPoint,
				GameSessionLogic::RandomPointInBounds(
					Runtime, Runtime.Field(Self, FieldId::GameSessionModelPlacement)));
			const GameValue HitPointEntry =
				IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0), 20);
			BattleActorLogic::SetWorldPosition(
				Runtime, EnemyActor, HitPointEntry, Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1));
			return;
		}
		case 10:
		{
			Runtime.SetField(EnemyActor, FieldId::BattleActorPoseVisible, 1);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				Runtime.Field(EnemyActor, FieldId::BattleActorEnemySetup),
				EnemyBounds::Model10OffsetX,
				EnemyBounds::Model10OffsetY,
				EnemyBounds::Model10Width,
				EnemyBounds::Model10Height);
			BattleActorLogic::SetWorldPosition(Runtime, EnemyActor, IntMath::Add(SpawnX, 20), SpawnY);
			const GameValue ActorModelValues = Runtime.Field(EnemyActor, FieldId::BattleActorActorModelValues);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				ActorModelValues,
				IntMath::Add(SpawnX, 20),
				SpawnY,
				EnemyBounds::Model10WidthStep2,
				EnemyBounds::Model10HeightStep2);
			return;
		}
		case 11:
		{
			Runtime.SetField(EnemyActor, FieldId::BattleActorPoseVisible, 1);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				Runtime.Field(EnemyActor, FieldId::BattleActorEnemySetup),
				EnemyBounds::Model11OffsetX,
				EnemyBounds::Model11OffsetY,
				EnemyBounds::Model11Width,
				EnemyBounds::Model11Height);
			BattleActorLogic::SetWorldPosition(Runtime, EnemyActor, IntMath::Add(SpawnX, 20), SpawnY);
			const GameValue ActorModelValues = Runtime.Field(EnemyActor, FieldId::BattleActorActorModelValues);
			BattleActorLogic::SetCoordinatePairs(Runtime,
				ActorModelValues,
				IntMath::Add(SpawnX, 20),
				SpawnY,
				EnemyBounds::Model11WidthStep2,
				EnemyBounds::Model11HeightStep2);
			return;
		}
		default:
		{
			return;
		}
	}
}

void GameSessionLogic::LoadEnemies(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 22, int16_t(-1));
	const GameValue AttackPatterns = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);

	if (Runtime.Length(Runtime.At(AttackPatterns, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))) > 0)
	{
		GameValue Index = 0;

		while (true)
		{
			const GameValue AttackPatterns11 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);

			if (Index <
				Runtime.Length(Runtime.At(AttackPatterns11, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))))
			{
				const GameValue LocationIndex = Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex);
				const GameValue AttackPatterns12 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);

				if (LocationIndex !=
					Runtime.At(Runtime.At(Runtime.At(Runtime.At(AttackPatterns12,
														 Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)),
											  Index),
								   0),
						0))
				{
					Index = IntMath::Add(Index, 1);
					continue;
				}

				const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
				Runtime.SetAt(Counters, 22, int16_t(Index));
			}

			break;
		}

		if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22) < 0)
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 22, int16_t(-1));
		}
		else
		{
			const GameValue AttackPatterns11 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
			const GameValue StageIndexEntry =
				Runtime.At(AttackPatterns11, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

			if (Runtime.At(Runtime.At(Runtime.At(StageIndexEntry,
										  Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
							   1),
					6) != 0)
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 22, int16_t(-1));
			}
			else
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 71, int16_t(1));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 45, int16_t(0));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 54, int16_t(0));
				const GameValue AttackPatterns12 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
				const GameValue StageIndexEntry2 =
					Runtime.At(AttackPatterns12, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
				Runtime.SetField(Self,
					FieldId::GameSessionEnemies,
					Runtime.Array(Kind::ArrayOfObject,
						IntMath::Subtract(Runtime.Length(Runtime.At(StageIndexEntry2,
											  Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22))),
							1)));
				Runtime.SetField(Self,
					FieldId::GameSessionModelPlacement,
					GameSessionLogic::BuildAttackStats(
						Runtime, Self, Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex)));

				for (GameValue EnemieIndex = 0;
					EnemieIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionEnemies));
					EnemieIndex = IntMath::Add(EnemieIndex, 1))
				{
					const GameValue AttackPatterns2 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
					const GameValue StageIndexEntry3 =
						Runtime.At(AttackPatterns2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
					const GameValue CounterEntry = Runtime.At(
						StageIndexEntry3, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22));
					const GameValue CollectionItem =
						Runtime.At(Runtime.At(CounterEntry, IntMath::Add(EnemieIndex, 1)), 1);
					GameSessionLogic::LoadActorActions(Runtime, Self, CollectionItem);
					GameSessionLogic::LoadRoleImages(Runtime, Self, CollectionItem);
					const GameValue Enemies = Runtime.Field(Self, FieldId::GameSessionEnemies);
					const GameValue WorldX =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
					const GameValue AttackPatterns3 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
					const GameValue StageIndexEntry4 =
						Runtime.At(AttackPatterns3, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
					const GameValue CounterEntry2 = Runtime.At(
						StageIndexEntry4, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22));
					const GameValue CollectionItem2 =
						Runtime.At(Runtime.At(CounterEntry2, IntMath::Add(EnemieIndex, 1)), 13);
					const GameValue TileWidth = WorldX >=
							IntMath::Multiply(CollectionItem2, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth))
						? 1
						: 2;
					const GameValue AttackPatterns4 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
					const GameValue StageIndexEntry5 =
						Runtime.At(AttackPatterns4, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
					const GameValue CounterEntry3 = Runtime.At(
						StageIndexEntry5, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22));
					const GameValue CollectionItem3 =
						Runtime.At(Runtime.At(CounterEntry3, IntMath::Add(EnemieIndex, 1)), 13);
					const GameValue ScaledElement =
						IntMath::Multiply(CollectionItem3, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth));
					const GameValue AttackPatterns5 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
					const GameValue StageIndexEntry6 =
						Runtime.At(AttackPatterns5, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
					const GameValue CounterEntry4 = Runtime.At(
						StageIndexEntry6, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22));
					const GameValue CollectionItem4 =
						Runtime.At(Runtime.At(CounterEntry4, IntMath::Add(EnemieIndex, 1)), 14);
					const GameValue ScaledElement2 =
						IntMath::Multiply(CollectionItem4, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight));
					const GameValue ModelPlacementEntry =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
					const GameValue TileWidth2 =
						IntMath::Add(ModelPlacementEntry, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth));
					const GameValue ModelPlacementEntry2 =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1);
					const GameValue TileHeight = IntMath::Subtract(
						ModelPlacementEntry2, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight));
					const GameValue ModelPlacementEntry3 =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2);
					const GameValue TileWidth3 = IntMath::Subtract(ModelPlacementEntry3,
						IntMath::Multiply(2, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth)));
					const GameValue ModelPlacementEntry4 =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3);
					const GameValue TileHeight2 = IntMath::Subtract(ModelPlacementEntry4,
						IntMath::Multiply(2, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight)));
					const GameValue AttackPatterns6 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
					const GameValue StageIndexEntry7 =
						Runtime.At(AttackPatterns6, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
					const GameValue CounterEntry5 = Runtime.At(
						StageIndexEntry7, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22));
					const GameValue StageActor = GameSessionLogic::CreateStageActor(Runtime,
						Self,
						CollectionItem,
						TileWidth,
						ScaledElement,
						ScaledElement2,
						TileWidth2,
						TileHeight,
						TileWidth3,
						TileHeight2,
						IntMath::Subtract(Runtime.At(Runtime.At(CounterEntry5, IntMath::Add(EnemieIndex, 1)), 15), 5));
					Runtime.Check(StageActor, Kind::EnemyActor);
					Runtime.SetAt(Enemies, EnemieIndex, StageActor);

					if (Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
							FieldId::StageDataActorType) == 14)
					{
						GameSessionLogic::LoadActorActions(Runtime, Self, 25);
					}

					if (CollectionItem == 15)
					{
						const GameValue AttackPatterns13 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
						const GameValue StageIndexEntry8 =
							Runtime.At(AttackPatterns13, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

						if (Runtime.At(
								Runtime.At(Runtime.At(StageIndexEntry8,
											   Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
									1),
								0) == 0)
						{
							BattleActorLogic::PushAction(
								Runtime, Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex), 11);
						}
					}

					const GameValue AttackPatterns7 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
					const GameValue StageIndexEntry9 =
						Runtime.At(AttackPatterns7, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
					const GameValue CounterEntry6 = Runtime.At(
						StageIndexEntry9, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22));

					if (Runtime.At(Runtime.At(CounterEntry6, IntMath::Add(EnemieIndex, 1)), 10) == 1)
					{
						const GameValue AttackPatterns13 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
						const GameValue StageIndexEntry8 =
							Runtime.At(AttackPatterns13, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
						const GameValue CounterEntry7 = Runtime.At(
							StageIndexEntry8, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22));
						GameSessionLogic::LoadActorActions(
							Runtime, Self, Runtime.At(Runtime.At(CounterEntry7, IntMath::Add(EnemieIndex, 1)), 11));
						const GameValue AttackPatterns8 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
						const GameValue StageIndexEntry10 =
							Runtime.At(AttackPatterns8, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
						const GameValue CounterEntry8 = Runtime.At(
							StageIndexEntry10, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22));
						GameSessionLogic::LoadRoleImages(
							Runtime, Self, Runtime.At(Runtime.At(CounterEntry8, IntMath::Add(EnemieIndex, 1)), 11));
						const GameValue Enemie =
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex);
						const GameValue AttackPatterns9 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
						const GameValue StageIndexEntry11 =
							Runtime.At(AttackPatterns9, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
						const GameValue CounterEntry9 = Runtime.At(
							StageIndexEntry11, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22));
						Runtime.SetField(Enemie,
							FieldId::EnemyActorEnemyActors,
							Runtime.Array(Kind::ArrayOfObject,
								Runtime.At(Runtime.At(CounterEntry9, IntMath::Add(EnemieIndex, 1)), 12)));

						for (GameValue RowIndex = 0;
							RowIndex < Runtime.Length(Runtime.Field(
										   Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
										   FieldId::EnemyActorEnemyActors));
							RowIndex = IntMath::Add(RowIndex, 1))
						{
							const GameValue EnemieEntry =
								Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
									FieldId::EnemyActorEnemyActors);
							const GameValue AttackPatterns10 =
								Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
							const GameValue StageIndexEntry12 =
								Runtime.At(AttackPatterns10, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
							const GameValue CounterEntry10 = Runtime.At(
								StageIndexEntry12, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22));
							const GameValue CollectionItem5 =
								Runtime.At(Runtime.At(CounterEntry10, IntMath::Add(EnemieIndex, 1)), 11);
							const GameValue WorldX2 =
								Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
							const GameValue TileWidth4 =
								WorldX2 >= IntMath::Multiply(0, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth))
								? 1
								: 2;
							const GameValue TileWidth5 =
								IntMath::Multiply(0, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth));
							const GameValue StageActor2 = GameSessionLogic::CreateStageActor(Runtime,
								Self,
								CollectionItem5,
								TileWidth4,
								TileWidth5,
								IntMath::Multiply(0, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight)),
								0,
								0,
								0,
								0,
								0);
							Runtime.Check(StageActor2, Kind::EnemyActor);
							Runtime.SetAt(EnemieEntry, RowIndex, StageActor2);
							Runtime.SetField(
								Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies),
															 EnemieIndex),
											   FieldId::EnemyActorEnemyActors),
									RowIndex),
								FieldId::BattleActorPoseVisible,
								0);
						}
					}
				}

				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 4, int16_t(1));
				GameSessionLogic::CreateEffectObject(
					Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 4));
			}
		}
	}

	Runtime.SetField(Self, FieldId::GameSessionEnemiesLoaded, 0);
}

void GameSessionLogic::ResetEnemyStats(
	Engine& Runtime, GameValue Self, GameValue EnemyActor, GameValue EnemyIndex, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(EnemyActor, FieldId::StageDataHitState, 0);
	Runtime.SetField(EnemyActor, FieldId::BattleActorScriptCondition, -1);
	Runtime.SetField(EnemyActor, FieldId::StageDataAnimationFinished, 1);
	Runtime.SetField(EnemyActor, FieldId::StageDataRestartAction, 1);
	GameSessionLogic::SetActorState(Runtime, EnemyActor, EnemyIndex, 0);
	Runtime.SetField(EnemyActor, FieldId::StageDataScriptDelay, 0);
	DrawingContextLogic::PushByteState(Runtime, Runtime.Field(EnemyActor, FieldId::BattleActorReactionValues), 2);
}

void GameSessionLogic::UpdateEnemyAction(Engine& Runtime, GameValue Self, GameValue Enemy)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Enemy, FieldId::StageDataModelVariant) == 0)
	{
		GameSessionLogic::UpdateStageObject(Runtime, Self, Enemy);
	}

	if (Runtime.Field(Enemy, FieldId::StageDataModelIndex) < 1 ||
		Runtime.Field(Enemy, FieldId::StageDataModelIndex) > 11)
	{
		if (Runtime.Field(Enemy, FieldId::StageDataModelIndex) >= 12 &&
			Runtime.Field(Enemy, FieldId::StageDataModelIndex) <= 19 && (Enemy != 0))
		{
			const GameValue ModelIndex = Runtime.Field(Enemy, FieldId::StageDataModelIndex);

			if (Runtime.Field(Enemy, FieldId::BattleActorPoseVisible) != 0)
			{
				GameValue Index2 = 0;

				switch (int(Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 0)))
				{
					case 0:
					{
						Runtime.SetAt(Runtime.Field(Enemy, FieldId::BattleActorFlags), 11, int8_t(1));
						DrawingContextLogic::PushByteState(
							Runtime, Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 1);
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 72, int16_t(0));
						break;
					}
					case 1:
					{
						const GameValue UpdateEnemyActionRows = Runtime.Array(Kind::ArrayOfObject, 2);
						const GameValue UpdateEnemyActionRows2 = Runtime.Array(Kind::ArrayOfObject, 5);
						Runtime.Fill(UpdateEnemyActionRows2,
							0,
							{Runtime.LoadTable(GameTables::GameSessionUpdateEnemyActionRow),
								Runtime.LoadTable(GameTables::GameSessionUpdateEnemyActionRow2),
								Runtime.LoadTable(GameTables::GameSessionUpdateEnemyActionRow3),
								Runtime.LoadTable(GameTables::GameSessionUpdateEnemyActionRow4),
								Runtime.LoadTable(GameTables::GameSessionUpdateEnemyActionRow5)});
						Runtime.SetAt(UpdateEnemyActionRows, 0, UpdateEnemyActionRows2);
						const GameValue UpdateEnemyActionRows3 = Runtime.Array(Kind::ArrayOfObject, 5);
						Runtime.Fill(UpdateEnemyActionRows3,
							0,
							{Runtime.LoadTable(GameTables::GameSessionUpdateEnemyActionRow6),
								Runtime.LoadTable(GameTables::GameSessionUpdateEnemyActionRow7),
								Runtime.LoadTable(GameTables::GameSessionUpdateEnemyActionRow8),
								Runtime.LoadTable(GameTables::GameSessionUpdateEnemyActionRow9),
								Runtime.LoadTable(GameTables::GameSessionUpdateEnemyActionRow10)});
						Runtime.SetAt(UpdateEnemyActionRows, 1, UpdateEnemyActionRows3);

						GameValue Index = 0;

						if (Runtime.Field(Enemy, FieldId::StageDataModelIndex) == 17 ||
							Runtime.Field(Enemy, FieldId::StageDataModelIndex) == 18 ||
							Runtime.Field(Enemy, FieldId::StageDataModelIndex) == 19 ||
							Runtime.Field(Enemy, FieldId::StageDataModelIndex) == 16)
						{
							Index = 1;
						}

						const GameValue HealthEntry = Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorHealth), 1);
						const GameValue ScaledHealthEntry =
							IntMath::Multiply(IntMath::Subtract(HealthEntry,
												  Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorHealth), 0)),
								100);
						const GameValue ScaledHealthEntry2 =
							Runtime.Divide(Runtime.Divide(ScaledHealthEntry,
											   Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorHealth), 1)),
								20);

						if (ScaledHealthEntry2 > Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 24) &&
							ScaledHealthEntry2 < 5)
						{
							const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
							Runtime.SetAt(Counters, 24, int16_t(ScaledHealthEntry2));
							const GameValue Row = Runtime.At(UpdateEnemyActionRows, Index);
							Index2 = IntMath::Subtract(
								Runtime.Length(Runtime.At(
									Row, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 24))),
								1);
						}
						else
						{
							const GameValue Row = Runtime.At(UpdateEnemyActionRows, Index);
							Index2 = GameSessionLogic::ChooseWeightedIndex(Runtime,
								Runtime.At(Row, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 24)));
						}

						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 72, int16_t(0));
						GameSessionLogic::SetActorState(Runtime, Enemy, Index2, 0);
						DrawingContextLogic::PushByteState(
							Runtime, Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 2);
						static_cast<void>(Runtime.At(Runtime.Field(Enemy, FieldId::StageDataStateHistory), 0) != -1);
						break;
					}
					case 2:
					{
						if (Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 1) == 4)
						{
							static_cast<void>(GameSessionLogic::RunActorScript(
								Runtime, Self, Enemy, Runtime.Field(Self, FieldId::GameSessionHero)));

							if (Runtime.Field(Enemy, FieldId::StageDataScriptOffset) == -1)
							{
								Runtime.SetField(Enemy, FieldId::BattleActorPoseVisible, 0);
							}
						}

						if (Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 1) == 6)
						{
							static_cast<void>(GameSessionLogic::RunActorScript(
								Runtime, Self, Enemy, Runtime.Field(Self, FieldId::GameSessionHero)));

							if (Runtime.Field(Enemy, FieldId::StageDataScriptOffset) == -1)
							{
								DrawingContextLogic::PushByteState(
									Runtime, Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 0);
								Runtime.SetField(Self, FieldId::ProgressDataItemEnabled, 0);
								GameSessionLogic::TriggerEvent(Runtime, Self, 162);
							}
						}
						else
						{
							static_cast<void>(GameSessionLogic::RunActorScript(
								Runtime, Self, Enemy, Runtime.Field(Self, FieldId::GameSessionHero)));

							if (Runtime.Field(Enemy, FieldId::StageDataScriptOffset) == -1)
							{
								DrawingContextLogic::PushByteState(
									Runtime, Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 1);
							}
						}

						break;
					}
					case 4:
					{
						Runtime.SetField(Enemy, FieldId::StageDataHitState, 0);
						Runtime.SetField(Enemy, FieldId::BattleActorScriptCondition, -1);
						Runtime.SetField(Enemy, FieldId::StageDataAnimationFinished, 1);
						const GameValue AttackPatterns4 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
						const GameValue StageIndexEntry =
							Runtime.At(AttackPatterns4, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

						if (Runtime.At(
								Runtime.At(Runtime.At(StageIndexEntry,
											   Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
									1),
								5) == 0)
						{
							const GameValue AttackPatterns5 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
							const GameValue StageIndexEntry2 =
								Runtime.At(AttackPatterns5, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

							if (Runtime.At(
									Runtime.At(Runtime.At(StageIndexEntry2,
												   Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
										1),
									8) == 1)
							{
								Runtime.SetField(Enemy, FieldId::StageDataFacing, 1);
							}
							else
							{
								Runtime.SetField(Enemy, FieldId::StageDataFacing, 2);
							}

							GameSessionLogic::SetActorState(Runtime, Enemy, 11, 0);
							GameSessionLogic::UpdateActorCounters(Runtime, Self, Enemy, 1);
						}
						else
						{
							GameSessionLogic::SetActorState(Runtime, Enemy, 10, 0);
						}

						Runtime.SetField(Enemy, FieldId::StageDataRestartAction, 1);
						Runtime.SetField(Enemy, FieldId::StageDataScriptDelay, 0);

						if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90) == 1)
						{
							const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
							Runtime.SetAt(ModelFrames,
								0,
								Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryModelFrames), 24));
							const GameValue ModelFrameGroups =
								Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
							Runtime.SetAt(ModelFrameGroups,
								0,
								Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups), 24));
							const GameValue PoseBounds = Runtime.Field(Self, FieldId::AnimationLibraryPoseBounds);
							Runtime.SetAt(PoseBounds,
								0,
								Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryPoseBounds), 24));
							const GameValue AnimationGroups =
								Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
							Runtime.SetAt(AnimationGroups,
								0,
								Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups), 24));
							const GameValue AttackBounds = Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
							Runtime.SetAt(AttackBounds,
								0,
								Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds), 24));
							const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
							const GameValue WorldY = Runtime.Field(Hero, FieldId::StageDataWorldY);
							Runtime.SetField(Hero,
								FieldId::StageDataWorldY,
								IntMath::Subtract(WorldY, DrawingContextLogic::PassThrough(Runtime, 50)));

							if (Runtime.Field(Self, FieldId::AnimationLibraryStageVariant) == 2)
							{
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 90, int16_t(2));
							}
							else
							{
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 90, int16_t(0));
							}

							Runtime.SetAt(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														 FieldId::StageDataItemRows),
											  19),
								1,
								80);
						}

						if (Runtime.Field(Enemy, FieldId::BattleActorActionValues) != 0 &&
							Runtime.Length(Runtime.Field(Enemy, FieldId::BattleActorActionValues)) > 0)
						{
							GameValue Index = 0;

							while (Index < Runtime.Length(Runtime.Field(Enemy, FieldId::BattleActorActionValues)))
							{
								GameValue Index3 = 0;

								while (Index3 < Runtime.Length(Runtime.At(
													Runtime.Field(Enemy, FieldId::BattleActorActionValues), Index)))
								{
									Runtime.SetAt(
										Runtime.At(
											Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorActionValues), Index),
											Index3),
										0,
										int16_t(0));
									const GameValue ReactionOptions =
										Runtime.Field(Enemy, FieldId::BattleActorReactionOptions);
									Runtime.SetAt(ReactionOptions,
										Index,
										int8_t(int8_t(IntMath::Subtract(Runtime.At(ReactionOptions, Index), 1))));
									Index3 = IntMath::Add(Index3, 1);
								}

								Index = IntMath::Add(Index, 1);
							}
						}

						Runtime.SetField(Enemy, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {26, 12}));
						Runtime.SetField(Enemy, FieldId::EnemyActorEnemyActors, 0);
						DrawingContextLogic::PushByteState(
							Runtime, Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 2);
						GameSessionLogic::ResumeMusic(Runtime, Self);
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 4, int16_t(0));
						GameSessionLogic::CreateEffectObject(
							Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 4));
						const GameValue AttackPatterns = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
						const GameValue StageIndexEntry3 =
							Runtime.At(AttackPatterns, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

						if (Runtime.At(
								Runtime.At(Runtime.At(StageIndexEntry3,
											   Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
									1),
								0) == 0)
						{
							const GameValue AttackPatterns5 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
							const GameValue StageIndexEntry2 =
								Runtime.At(AttackPatterns5, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
							Runtime.SetAt(
								Runtime.At(Runtime.At(StageIndexEntry2,
											   Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
									1),
								0,
								int8_t(1));

							switch (int(ModelIndex))
							{
								case 12:
								{
									GameSessionLogic::TriggerEvent(Runtime,
										Self,
										IntMath::Add(34,
											IntMath::ShiftLeft(
												Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22),
												1)));
									const GameValue AttackPatterns6 =
										Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
									const GameValue StageIndexEntry4 = Runtime.At(
										AttackPatterns6, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

									if (Runtime.At(Runtime.At(Runtime.At(StageIndexEntry4,
																  Runtime.At(Runtime.Field(
																				 Self, FieldId::SessionTablesCounters),
																	  22)),
													   1),
											5) == 1)
									{
										GameSessionLogic::TriggerEvent(Runtime, Self, 85);
										GameSessionLogic::TriggerEvent(Runtime, Self, 98);
									}

									break;
								}
								case 13:
								{
									GameSessionLogic::TriggerEvent(Runtime,
										Self,
										IntMath::Add(36,
											IntMath::ShiftLeft(
												Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22),
												1)));
									const GameValue AttackPatterns6 =
										Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
									const GameValue StageIndexEntry4 = Runtime.At(
										AttackPatterns6, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

									if (Runtime.At(Runtime.At(Runtime.At(StageIndexEntry4,
																  Runtime.At(Runtime.Field(
																				 Self, FieldId::SessionTablesCounters),
																	  22)),
													   1),
											5) == 1)
									{
										GameSessionLogic::TriggerEvent(Runtime, Self, 79);
									}

									break;
								}
								case 14:
								{
									GameSessionLogic::TriggerEvent(Runtime,
										Self,
										IntMath::Add(38,
											IntMath::ShiftLeft(
												Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22),
												1)));
									const GameValue AttackPatterns6 =
										Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
									const GameValue StageIndexEntry4 = Runtime.At(
										AttackPatterns6, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

									if (Runtime.At(Runtime.At(Runtime.At(StageIndexEntry4,
																  Runtime.At(Runtime.Field(
																				 Self, FieldId::SessionTablesCounters),
																	  22)),
													   1),
											5) == 1)
									{
										GameSessionLogic::TriggerEvent(Runtime, Self, 77);
									}

									break;
								}
								case 15:
								{
									GameSessionLogic::TriggerEvent(Runtime,
										Self,
										IntMath::Add(40,
											IntMath::ShiftLeft(
												Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22),
												1)));
									const GameValue AttackPatterns6 =
										Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
									const GameValue StageIndexEntry4 = Runtime.At(
										AttackPatterns6, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

									if (Runtime.At(Runtime.At(Runtime.At(StageIndexEntry4,
																  Runtime.At(Runtime.Field(
																				 Self, FieldId::SessionTablesCounters),
																	  22)),
													   1),
											5) == 1)
									{
										GameSessionLogic::TriggerEvent(Runtime, Self, 74);
									}

									break;
								}
								case 16:
								{
									GameSessionLogic::TriggerEvent(Runtime,
										Self,
										IntMath::Add(42,
											IntMath::ShiftLeft(
												Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22),
												1)));
									break;
								}
								case 17:
								{
									GameSessionLogic::TriggerEvent(Runtime,
										Self,
										IntMath::Add(44,
											IntMath::ShiftLeft(
												Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22),
												1)));
									break;
								}
								case 19:
								{
									GameSessionLogic::TriggerEvent(Runtime,
										Self,
										IntMath::Add(47,
											IntMath::ShiftLeft(
												Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22),
												1)));
									break;
								}
								default:
								{
									break;
								}
							}
						}

						const GameValue AttackPatterns2 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
						const GameValue StageIndexEntry5 =
							Runtime.At(AttackPatterns2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

						if (Runtime.At(
								Runtime.At(Runtime.At(StageIndexEntry5,
											   Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
									1),
								6) == 0)
						{
							const GameValue AttackPatterns5 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
							const GameValue StageIndexEntry2 =
								Runtime.At(AttackPatterns5, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
							Runtime.SetAt(
								Runtime.At(Runtime.At(StageIndexEntry2,
											   Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
									1),
								6,
								int8_t(1));
						}

						const GameValue AttackPatterns3 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
						const GameValue StageIndexEntry6 =
							Runtime.At(AttackPatterns3, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

						if (Runtime.At(
								Runtime.At(Runtime.At(StageIndexEntry6,
											   Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
									1),
								5) == 1 &&
							(ModelIndex == 17 || ModelIndex == 18 || ModelIndex == 19 || ModelIndex == 16))
						{
							const GameValue AttackPatterns5 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
							const GameValue StageIndexEntry2 =
								Runtime.At(AttackPatterns5, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
							const GameValue Index = IntMath::Subtract(
								IntMath::Add(1,
									Runtime.At(
										Runtime.At(
											Runtime.At(StageIndexEntry2,
												Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
											1),
										1)),
								12);
							const GameValue EnemyCounter = Runtime.Field(Self, FieldId::GameSessionEnemyCounter);

							if (EnemyCounter <=
								Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), Index))
							{
								const GameValue EquipmentValues =
									Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
								Runtime.SetAt(
									EquipmentValues, Index, Runtime.Field(Self, FieldId::GameSessionEnemyCounter));
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 63, int16_t(1));

								if (Runtime.Field(Self, FieldId::GameSessionEnemyCounter) < 387)
								{
									switch (int(ModelIndex))
									{
										case 16:
										{
											GameSessionLogic::TriggerEvent(Runtime, Self, 87);
											break;
										}
										case 17:
										{
											GameSessionLogic::TriggerEvent(Runtime, Self, 78);
											break;
										}
										case 18:
										{
											GameSessionLogic::TriggerEvent(Runtime, Self, 75);
											break;
										}
										case 19:
										{
											GameSessionLogic::TriggerEvent(Runtime, Self, 72);
											break;
										}
										default:
										{
											break;
										}
									}
								}
							}
							else
							{
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 63, int16_t(0));
							}

							Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 64, int16_t(40));
							GameSessionLogic::TriggerEvent(Runtime, Self, 130);
						}

						break;
					}
					case 5:
					{
						if (Runtime.Field(Enemy, FieldId::BattleActorReactionFlag) == 0)
						{
							const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);

							if (GameSessionLogic::IsEnemyInRange(
									Runtime, Hero, Enemy, Runtime.Field(Enemy, FieldId::BattleActorEnemyDecisions), 2) >
								0)
							{
								const GameValue AttackPatterns4 =
									Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
								const GameValue StageIndexEntry = Runtime.At(
									AttackPatterns4, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

								if (Runtime.At(
										Runtime.At(
											Runtime.At(StageIndexEntry,
												Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
											1),
										0) == 0)
								{
									switch (int(ModelIndex))
									{
										case 12:
										{
											GameSessionLogic::TriggerEvent(Runtime,
												Self,
												IntMath::Add(33,
													IntMath::ShiftLeft(
														Runtime.At(
															Runtime.Field(Self, FieldId::SessionTablesCounters), 22),
														1)));
											break;
										}
										case 13:
										{
											GameSessionLogic::TriggerEvent(Runtime,
												Self,
												IntMath::Add(35,
													IntMath::ShiftLeft(
														Runtime.At(
															Runtime.Field(Self, FieldId::SessionTablesCounters), 22),
														1)));
											break;
										}
										case 14:
										{
											GameSessionLogic::TriggerEvent(Runtime,
												Self,
												IntMath::Add(37,
													IntMath::ShiftLeft(
														Runtime.At(
															Runtime.Field(Self, FieldId::SessionTablesCounters), 22),
														1)));
											break;
										}
										case 15:
										{
											GameSessionLogic::TriggerEvent(Runtime,
												Self,
												IntMath::Add(39,
													IntMath::ShiftLeft(
														Runtime.At(
															Runtime.Field(Self, FieldId::SessionTablesCounters), 22),
														1)));
											break;
										}
										case 16:
										{
											GameSessionLogic::TriggerEvent(Runtime,
												Self,
												IntMath::Add(41,
													IntMath::ShiftLeft(
														Runtime.At(
															Runtime.Field(Self, FieldId::SessionTablesCounters), 22),
														1)));
											break;
										}
										case 17:
										{
											GameSessionLogic::TriggerEvent(Runtime,
												Self,
												IntMath::Add(43,
													IntMath::ShiftLeft(
														Runtime.At(
															Runtime.Field(Self, FieldId::SessionTablesCounters), 22),
														1)));
											break;
										}
										case 18:
										{
											GameSessionLogic::TriggerEvent(Runtime,
												Self,
												IntMath::Add(45,
													IntMath::ShiftLeft(
														Runtime.At(
															Runtime.Field(Self, FieldId::SessionTablesCounters), 22),
														1)));
											break;
										}
										case 19:
										{
											GameSessionLogic::TriggerEvent(Runtime,
												Self,
												IntMath::Add(46,
													IntMath::ShiftLeft(
														Runtime.At(
															Runtime.Field(Self, FieldId::SessionTablesCounters), 22),
														1)));
											break;
										}
										default:
										{
											break;
										}
									}
								}

								if (ModelIndex != 15 && ModelIndex != 18 && ModelIndex != 19)
								{
									GameSessionLogic::PlayMusic(Runtime, Self, 7, -1);
								}
								else
								{
									GameSessionLogic::PlayMusic(Runtime, Self, 8, -1);
								}

								Runtime.SetField(Enemy, FieldId::BattleActorReactionFlag, 1);
								DrawingContextLogic::PushByteState(
									Runtime, Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 0);
							}
						}

						break;
					}
					case 6:
					{
						if (ModelIndex == 15)
						{
							Runtime.SetField(Enemy, FieldId::StageDataRestartAction, 1);
							GameSessionLogic::SetActorState(Runtime, Enemy, 11, 0);
							DrawingContextLogic::PushByteState(
								Runtime, Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 2);
							Runtime.SetField(Self, FieldId::ProgressDataItemEnabled, 1);
						}

						break;
					}
					default:
					{
						break;
					}
				}
			}

			if (Runtime.Field(Enemy, FieldId::BattleActorReactionFlag) != 0 &&
				Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorFlags), 1) == 0 &&
				(Runtime.Field(Enemy, FieldId::StageDataModelIndex) == 17 ||
					Runtime.Field(Enemy, FieldId::StageDataModelIndex) == 18 ||
					Runtime.Field(Enemy, FieldId::StageDataModelIndex) == 19 ||
					Runtime.Field(Enemy, FieldId::StageDataModelIndex) == 16))
			{
				Runtime.SetField(Self,
					FieldId::GameSessionEnemyCounter,
					IntMath::Add(Runtime.Field(Self, FieldId::GameSessionEnemyCounter), 1));
			}
		}
	}
	else
	{
		if (Enemy != 0)
		{
			const GameValue ModelIndex = Runtime.Field(Enemy, FieldId::StageDataModelIndex);

			if (Runtime.Field(Enemy, FieldId::BattleActorPoseVisible) == 0)
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 53) < 30 &&
					Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorFlags), 1) != 0 &&
					Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 4) == 1 &&
					Runtime.Field(Enemy, FieldId::StageDataModelIndex) >= 1 &&
					Runtime.Field(Enemy, FieldId::StageDataModelIndex) <= 9)
				{
					const GameValue CombatValues = Runtime.Field(Enemy, FieldId::BattleActorCombatValues);
					Runtime.SetAt(CombatValues, 6, int16_t(int16_t(IntMath::Add(Runtime.At(CombatValues, 6), 1))));

					if (Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorCombatValues), 6) >= 80)
					{
						const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
						Runtime.SetAt(Counters, 53, int16_t(int16_t(IntMath::Add(Runtime.At(Counters, 53), 1))));
						const GameValue ModelIndex2 = Runtime.Field(Enemy, FieldId::StageDataModelIndex);
						const GameValue GroupIndex = Runtime.Field(Enemy, FieldId::EnemyActorGroupIndex);
						const GameValue ScaledGroupIndex =
							IntMath::Multiply(GroupIndex, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth));
						const GameValue GroupStep = Runtime.Field(Enemy, FieldId::EnemyActorGroupStep);
						GameSessionLogic::ConfigureEnemy(Runtime,
							Self,
							Enemy,
							ModelIndex2,
							ScaledGroupIndex,
							IntMath::Multiply(GroupStep, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight)));
						GameSessionLogic::SetObjectAction(Runtime, Self, Enemy, 0, 0);
						Runtime.SetAt(Runtime.Field(Enemy, FieldId::BattleActorCombatValues), 6, int16_t(0));
						Runtime.SetAt(Runtime.Field(Enemy, FieldId::BattleActorFlags), 1, int8_t(0));
						const GameValue Health = Runtime.Field(Enemy, FieldId::BattleActorHealth);
						Runtime.SetAt(Health, 0, Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorHealth), 1));
						DrawingContextLogic::PushByteState(
							Runtime, Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 1);
						Runtime.SetField(Enemy, FieldId::BattleActorReactionFlag, 1);
						GameSessionLogic::SetActorState(Runtime, Enemy, 7, 0);
						Runtime.SetField(Self,
							FieldId::GameSessionModelPlacement,
							AnimationLibraryLogic::ReadPoseBounds(Runtime, Self, Enemy));
						const GameValue WorldX = Runtime.Field(Enemy, FieldId::StageDataWorldX);
						const GameValue WorldY = Runtime.Field(Enemy, FieldId::StageDataWorldY);
						GameSessionLogic::ConfigureStageObject(Runtime,
							Self,
							Enemy,
							0,
							65,
							WorldX,
							IntMath::Add(WorldY,
								Runtime.Divide(
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3), 2)),
							1,
							26,
							1,
							1,
							-1,
							0,
							1);
						Runtime.SetField(Enemy, FieldId::BattleActorPoseVisible, 0);
					}
				}
			}
			else
			{
				switch (int(Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 0)))
				{
					case 0:
					{
						Runtime.SetAt(Runtime.Field(Enemy, FieldId::BattleActorFlags), 11, int8_t(1));
						const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);

						if (GameSessionLogic::IsEnemyInRange(
								Runtime, Hero, Enemy, Runtime.Field(Enemy, FieldId::BattleActorEnemySetup), 2) > 0)
						{
							DrawingContextLogic::PushByteState(
								Runtime, Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 1);
						}
						else
						{
							GameSessionLogic::SetActorState(Runtime, Enemy, 7, 0);
							DrawingContextLogic::PushByteState(
								Runtime, Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 2);
						}

						break;
					}
					case 1:
					{
						DrawingContextLogic::PushByteState(
							Runtime, Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 2);
						const GameValue ChooseWeightedIndex = GameSessionLogic::ChooseWeightedIndex(
							Runtime, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataEnemyActions), ModelIndex));
						GameSessionLogic::SetActorState(Runtime, Enemy, ChooseWeightedIndex, 0);
						static_cast<void>(Runtime.At(Runtime.Field(Enemy, FieldId::StageDataStateHistory), 0) != -1);
						break;
					}
					case 2:
					{
						if (Runtime.At(Runtime.Field(Enemy, FieldId::StageDataStateHistory), 0) == 7 &&
							(Runtime.Field(Enemy, FieldId::StageDataModelIndex) == 2 ||
								Runtime.Field(Enemy, FieldId::StageDataModelIndex) == 4 ||
								Runtime.Field(Enemy, FieldId::StageDataModelIndex) == 5 ||
								Runtime.Field(Enemy, FieldId::StageDataModelIndex) == 6 ||
								Runtime.Field(Enemy, FieldId::StageDataModelIndex) == 7 ||
								Runtime.Field(Enemy, FieldId::StageDataModelIndex) == 8 ||
								Runtime.Field(Enemy, FieldId::StageDataModelIndex) == 9))
						{
							const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);

							if (GameSessionLogic::IsEnemyInRange(
									Runtime, Hero, Enemy, Runtime.Field(Enemy, FieldId::BattleActorEnemySetup), 2) > 0)
							{
								DrawingContextLogic::PushByteState(
									Runtime, Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 1);
							}
							else
							{
								static_cast<void>(GameSessionLogic::RunActorScript(
									Runtime, Self, Enemy, Runtime.Field(Self, FieldId::GameSessionHero)));

								if (Runtime.Field(Enemy, FieldId::StageDataScriptOffset) == -1)
								{
									DrawingContextLogic::PushByteState(
										Runtime, Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 0);
								}
							}
						}
						else
						{
							if (Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 1) != 4 &&
								Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 1) != 11)
							{
								if (Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 1) != 3 &&
									Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 1) != 6)
								{
									static_cast<void>(GameSessionLogic::RunActorScript(
										Runtime, Self, Enemy, Runtime.Field(Self, FieldId::GameSessionHero)));

									if (Runtime.Field(Enemy, FieldId::StageDataScriptOffset) == -1 ||
										Runtime.Field(Enemy, FieldId::StageDataAnimationFinished) != 0)
									{
										DrawingContextLogic::PushByteState(
											Runtime, Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 0);
									}
								}
								else
								{
									static_cast<void>(GameSessionLogic::RunActorScript(
										Runtime, Self, Enemy, Runtime.Field(Self, FieldId::GameSessionHero)));

									if (Runtime.Field(Enemy, FieldId::StageDataScriptOffset) == -1 ||
										Runtime.Field(Enemy, FieldId::StageDataAnimationFinished) != 0)
									{
										Runtime.SetAt(Runtime.Field(Enemy, FieldId::BattleActorFlags), 11, int8_t(1));
										const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);

										if (GameSessionLogic::IsEnemyInRange(Runtime,
												Hero,
												Enemy,
												Runtime.Field(Enemy, FieldId::BattleActorEnemySetup),
												2) > 0)
										{
											DrawingContextLogic::PushByteState(
												Runtime, Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 1);
										}
										else
										{
											GameSessionLogic::SetActorState(Runtime, Enemy, 7, 0);
											DrawingContextLogic::PushByteState(
												Runtime, Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 2);
										}
									}
								}
							}
							else
							{
								static_cast<void>(GameSessionLogic::RunActorScript(
									Runtime, Self, Enemy, Runtime.Field(Self, FieldId::GameSessionHero)));

								if (Runtime.Field(Enemy, FieldId::StageDataScriptOffset) == -1 ||
									Runtime.At(Runtime.Field(Enemy, FieldId::StageDataStateHistory), 0) == -1)
								{
									Runtime.SetField(Enemy, FieldId::BattleActorPoseVisible, 0);

									if (Runtime.Field(Enemy, FieldId::StageDataModelIndex) == 10 ||
										Runtime.Field(Enemy, FieldId::StageDataModelIndex) == 11)
									{
										Runtime.SetAt(
											Runtime.Field(Self, FieldId::SessionTablesCounters), 4, int16_t(0));
										GameSessionLogic::CreateEffectObject(Runtime,
											Self,
											Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 4));
										const GameValue StageEnemies =
											Runtime.Field(Self, FieldId::SessionResourcesStageEnemies);
										const GameValue StageIndexEntry7 = Runtime.At(
											StageEnemies, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
										Runtime.SetAt(StageIndexEntry7,
											Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex),
											int8_t(1));
									}
								}
							}
						}

						break;
					}
					case 3:
					{
						GameSessionLogic::ResetEnemyStats(Runtime, Self, Enemy, 8, 2);
						break;
					}
					case 4:
					{
						GameSessionLogic::ResetEnemyStats(Runtime, Self, Enemy, 9, 2);
						break;
					}
					case 5:
					{
						if (Runtime.Field(Enemy, FieldId::BattleActorReactionFlag) == 0)
						{
							const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);

							if (GameSessionLogic::IsEnemyInRange(
									Runtime, Hero, Enemy, Runtime.Field(Enemy, FieldId::BattleActorEnemyDecisions), 2) >
								0)
							{
								Runtime.SetField(Enemy, FieldId::BattleActorReactionFlag, 1);
								DrawingContextLogic::PushByteState(
									Runtime, Runtime.Field(Enemy, FieldId::BattleActorReactionValues), 0);
							}
						}

						break;
					}
					case 6:
					{
						GameSessionLogic::ResetEnemyStats(Runtime, Self, Enemy, 11, 2);
						break;
					}
					case 7:
					{
						GameSessionLogic::ResetEnemyStats(Runtime, Self, Enemy, 12, 2);
						break;
					}
					case 8:
					{
						GameSessionLogic::ResetEnemyStats(Runtime, Self, Enemy, 13, 2);
						break;
					}
					case 9:
					{
						GameSessionLogic::ResetEnemyStats(Runtime, Self, Enemy, 14, 2);
						break;
					}
					case 10:
					{
						GameSessionLogic::ResetEnemyStats(Runtime, Self, Enemy, 15, 2);
						break;
					}
					case 11:
					{
						GameSessionLogic::ResetEnemyStats(Runtime, Self, Enemy, 16, 2);
						break;
					}
					default:
					{
						break;
					}
				}
			}
		}
	}

	if (Runtime.At(Runtime.Field(Enemy, FieldId::StageDataMovementSteps), 0) > 0 &&
		Runtime.Field(Enemy, FieldId::BattleActorScriptCondition) == 0)
	{
		const GameValue WorldX = Runtime.Field(Enemy, FieldId::StageDataWorldX);
		const GameValue WorldY = Runtime.Field(Enemy, FieldId::StageDataWorldY);
		const GameValue MotionCoordinateEntry =
			Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorMotionCoordinates), 2);
		const GameValue MotionCoordinateEntry2 =
			Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorMotionCoordinates), 3);
		const GameValue UpdateEnemyActionRow11 = Runtime.LoadTable(GameTables::GameSessionUpdateEnemyActionRow11);
		const GameValue UpdateEnemyActionStep = IntMath::Subtract(MotionCoordinateEntry, WorldX);
		const GameValue UpdateEnemyActionStep2 = IntMath::Subtract(MotionCoordinateEntry2, WorldY);
		const GameValue ComputeMovement = GameSessionLogic::ComputeMovement(Runtime,
			UpdateEnemyActionStep,
			UpdateEnemyActionStep2,
			Runtime.At(Runtime.Field(Enemy, FieldId::StageDataMovementSteps), 0));
		const GameValue Index =
			IntMath::Subtract(Runtime.Field(Enemy, FieldId::StageDataMotionStartX), MotionCoordinateEntry);
		const GameValue Index3 =
			IntMath::Subtract(Runtime.Field(Enemy, FieldId::StageDataMotionStartY), MotionCoordinateEntry2);
		const GameValue ScaledIndex = IntMath::Multiply(Index, Index);
		const GameValue AdjustedScaledIndex = IntMath::Add(ScaledIndex, IntMath::Multiply(Index3, Index3));
		const GameValue MovementStepEntry = Runtime.At(Runtime.Field(Enemy, FieldId::StageDataMovementSteps), 0);

		if (AdjustedScaledIndex <=
			IntMath::Multiply(MovementStepEntry, Runtime.At(Runtime.Field(Enemy, FieldId::StageDataMovementSteps), 0)))
		{
			Runtime.SetAt(ComputeMovement, 2, 1);
			Runtime.SetField(Enemy, FieldId::StageDataMotionStartX, MotionCoordinateEntry);
			Runtime.SetField(Enemy, FieldId::StageDataMotionStartY, MotionCoordinateEntry2);
		}
		else
		{
			const GameValue MotionStartX2 = Runtime.Field(Enemy, FieldId::StageDataMotionStartX);
			Runtime.SetField(
				Enemy, FieldId::StageDataMotionStartX, IntMath::Add(MotionStartX2, Runtime.At(ComputeMovement, 0)));
			const GameValue MotionStartY2 = Runtime.Field(Enemy, FieldId::StageDataMotionStartY);
			Runtime.SetField(
				Enemy, FieldId::StageDataMotionStartY, IntMath::Add(MotionStartY2, Runtime.At(ComputeMovement, 1)));
		}

		Runtime.SetField(Enemy, FieldId::StageDataWorldX, Runtime.Field(Enemy, FieldId::StageDataMotionStartX));
		Runtime.SetField(Enemy, FieldId::StageDataWorldY, Runtime.Field(Enemy, FieldId::StageDataMotionStartY));

		if (Runtime.At(ComputeMovement, 2) != 1)
		{
			const GameValue MotionStartX2 = Runtime.Field(Enemy, FieldId::StageDataMotionStartX);

			if (MotionStartX2 < Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorActorModelValues), 0))
			{
				Runtime.SetField(Enemy,
					FieldId::StageDataMotionStartX,
					Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorActorModelValues), 0));
				Runtime.SetAt(ComputeMovement, 2, 1);
			}
			else
			{
				const GameValue MotionStartX = Runtime.Field(Enemy, FieldId::StageDataMotionStartX);
				const GameValue ActorModelValueEntry =
					Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorActorModelValues), 0);

				if (MotionStartX > IntMath::Add(ActorModelValueEntry,
									   Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorActorModelValues), 2)))
				{
					const GameValue ActorModelValueEntry2 =
						Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorActorModelValues), 0);
					Runtime.SetField(Enemy,
						FieldId::StageDataMotionStartX,
						IntMath::Add(ActorModelValueEntry2,
							Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorActorModelValues), 2)));
					Runtime.SetAt(ComputeMovement, 2, 1);
				}
				else
				{
					const GameValue MotionStartY2 = Runtime.Field(Enemy, FieldId::StageDataMotionStartY);
					const GameValue ActorModelValueEntry2 =
						Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorActorModelValues), 1);

					if (MotionStartY2 < IntMath::Subtract(ActorModelValueEntry2,
											Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorActorModelValues), 3)))
					{
						const GameValue ActorModelValueEntry3 =
							Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorActorModelValues), 1);
						Runtime.SetField(Enemy,
							FieldId::StageDataMotionStartY,
							IntMath::Subtract(ActorModelValueEntry3,
								Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorActorModelValues), 3)));
						Runtime.SetAt(ComputeMovement, 2, 1);
					}
					else
					{
						const GameValue MotionStartY = Runtime.Field(Enemy, FieldId::StageDataMotionStartY);

						if (MotionStartY > Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorActorModelValues), 1))
						{
							Runtime.SetField(Enemy,
								FieldId::StageDataMotionStartY,
								Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorActorModelValues), 1));
							Runtime.SetAt(ComputeMovement, 2, 1);
						}
					}
				}
			}
		}

		if (Runtime.At(ComputeMovement, 2) == 1)
		{
			Runtime.SetField(Enemy, FieldId::StageDataWorldX, Runtime.Field(Enemy, FieldId::StageDataMotionStartX));
			Runtime.SetField(Enemy, FieldId::StageDataWorldY, Runtime.Field(Enemy, FieldId::StageDataMotionStartY));
			Runtime.SetField(Enemy, FieldId::StageDataHitState, 0);
			Runtime.SetField(Enemy, FieldId::BattleActorScriptCondition, -1);
		}
	}

	GameSessionLogic::UpdateBattleMotion(Runtime, Self, Enemy);
	GameSessionLogic::UpdateActorAnimation(Runtime, Self, Enemy);
	GameSessionLogic::UpdateBattleActor(Runtime, Self, Enemy);

	if (Enemy != 0 && Runtime.Field(Enemy, FieldId::BattleActorBattleActors) != 0)
	{
		GameValue RowIndex = 0;

		while (RowIndex < Runtime.Length(Runtime.Field(Enemy, FieldId::BattleActorBattleActors)))
		{
			if (Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex) != 0)
			{
				GameValue RowIndex2 = 0;

				while (RowIndex2 <
					Runtime.Length(Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex)))
				{
					if (Runtime.At(Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex),
							RowIndex2) != 0)
					{
						if (Runtime.Field(
								Runtime.At(Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex),
									RowIndex2),
								FieldId::StageDataModelVariant) == 0)
						{
							GameSessionLogic::UpdateStageObject(Runtime,
								Self,
								Runtime.At(Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex),
									RowIndex2));
						}

						if (Runtime.Field(Self, FieldId::GameSessionMenuOpen) == 0)
						{
							static_cast<void>(GameSessionLogic::ResolveVerticalMotion(Runtime,
								Self,
								Runtime.At(Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex),
									RowIndex2)));
							static_cast<void>(GameSessionLogic::ResolveHorizontalMotion(Runtime,
								Self,
								Runtime.At(Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex),
									RowIndex2)));
							const GameValue WorldX = Runtime.Field(
								Runtime.At(Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex),
									RowIndex2),
								FieldId::StageDataWorldX);

							if (WorldX <
								Runtime.At(Runtime.Field(Runtime.At(Runtime.At(Runtime.Field(Enemy,
																				   FieldId::BattleActorBattleActors),
																		RowIndex),
															 RowIndex2),
											   FieldId::BattleActorActorModelValues),
									0))
							{
								const GameValue BattleActorEntry = Runtime.At(
									Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex),
									RowIndex2);
								Runtime.SetField(BattleActorEntry,
									FieldId::StageDataWorldX,
									Runtime.At(
										Runtime.Field(Runtime.At(Runtime.At(Runtime.Field(Enemy,
																				FieldId::BattleActorBattleActors),
																	 RowIndex),
														  RowIndex2),
											FieldId::BattleActorActorModelValues),
										0));
							}
							else
							{
								const GameValue WorldX2 = Runtime.Field(
									Runtime.At(
										Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex),
										RowIndex2),
									FieldId::StageDataWorldX);
								const GameValue BattleActorEntry = Runtime.At(
									Runtime.Field(
										Runtime.At(Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors),
													   RowIndex),
											RowIndex2),
										FieldId::BattleActorActorModelValues),
									0);

								if (WorldX2 >
									IntMath::Add(BattleActorEntry,
										Runtime.At(
											Runtime.Field(Runtime.At(Runtime.At(Runtime.Field(Enemy,
																					FieldId::BattleActorBattleActors),
																		 RowIndex),
															  RowIndex2),
												FieldId::BattleActorActorModelValues),
											2)))
								{
									const GameValue BattleActorEntry2 = Runtime.At(
										Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex),
										RowIndex2);
									const GameValue BattleActorEntry3 = Runtime.At(
										Runtime.Field(Runtime.At(Runtime.At(Runtime.Field(Enemy,
																				FieldId::BattleActorBattleActors),
																	 RowIndex),
														  RowIndex2),
											FieldId::BattleActorActorModelValues),
										0);
									Runtime.SetField(BattleActorEntry2,
										FieldId::StageDataWorldX,
										IntMath::Add(BattleActorEntry3,
											Runtime.At(Runtime.Field(
														   Runtime.At(Runtime.At(Runtime.Field(Enemy,
																					 FieldId::BattleActorBattleActors),
																		  RowIndex),
															   RowIndex2),
														   FieldId::BattleActorActorModelValues),
												2)));
								}
							}
						}
					}

					RowIndex2 = IntMath::Add(RowIndex2, 1);
				}
			}

			RowIndex = IntMath::Add(RowIndex, 1);
		}
	}

	if (Runtime.Field(Enemy, FieldId::BattleActorBattleActors) != 0)
	{
		for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Enemy, FieldId::BattleActorBattleActors));
			RowIndex = IntMath::Add(RowIndex, 1))
		{
			if (Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex) != 0)
			{
				for (GameValue RowIndex2 = 0; RowIndex2 <
					Runtime.Length(Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex));
					RowIndex2 = IntMath::Add(RowIndex2, 1))
				{
					if (Runtime.At(Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex),
							RowIndex2) != 0)
					{
						const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);

						if (AnimationLibraryLogic::ProbeActorCollision(Runtime,
								Self,
								Hero,
								Runtime.At(Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex),
									RowIndex2),
								2,
								0,
								0) >= 3000)
						{
							if (Runtime.At(Runtime.Field(Runtime.At(Runtime.At(Runtime.Field(Enemy,
																				   FieldId::BattleActorBattleActors),
																		RowIndex),
															 RowIndex2),
											   FieldId::BattleActorFlags),
									17) != 0)
							{
								Runtime.SetAt(
									Runtime.Field(
										Runtime.At(Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors),
													   RowIndex),
											RowIndex2),
										FieldId::BattleActorFlags),
									17,
									int8_t(0));
							}
						}
						else
						{
							if (Runtime.Field(
									Runtime.At(
										Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex),
										RowIndex2),
									FieldId::StageDataModelParameter) >= 18 &&
								Runtime.Field(
									Runtime.At(
										Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex),
										RowIndex2),
									FieldId::StageDataModelParameter) <= 27)
							{
								const GameValue Count =
									Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder));

								if (Count >= Runtime.Field(Self, FieldId::SessionTablesUpgradeRowCount))
								{
									if (Runtime.At(
											Runtime.Field(Runtime.At(Runtime.At(Runtime.Field(Enemy,
																					FieldId::BattleActorBattleActors),
																		 RowIndex),
															  RowIndex2),
												FieldId::BattleActorFlags),
											17) == 0)
									{
										GameSessionLogic::TriggerEvent(Runtime, Self, 126);
									}

									Runtime.SetAt(
										Runtime.Field(Runtime.At(Runtime.At(Runtime.Field(Enemy,
																				FieldId::BattleActorBattleActors),
																	 RowIndex),
														  RowIndex2),
											FieldId::BattleActorFlags),
										17,
										int8_t(1));
								}
								else
								{
									const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
									const GameValue InventoryEntry = Runtime.At(Inventory,
										Runtime.Field(Runtime.At(Runtime.At(Runtime.Field(Enemy,
																				FieldId::BattleActorBattleActors),
																	 RowIndex),
														  RowIndex2),
											FieldId::StageDataModelParameter));
									const GameValue InventoryEntry2 =
										Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), 2) == 1 ? 999
																												 : 10;

									if (InventoryEntry < InventoryEntry2)
									{
										GameSessionLogic::TriggerItemEvent(Runtime,
											Self,
											Runtime.Field(Runtime.At(Runtime.At(Runtime.Field(Enemy,
																					FieldId::BattleActorBattleActors),
																		 RowIndex),
															  RowIndex2),
												FieldId::StageDataModelParameter));
										const GameValue CombatValues =
											Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
												FieldId::BattleActorCombatValues);
										Runtime.SetAt(CombatValues,
											5,
											int16_t(GameSessionLogic::ClampShort(Runtime,
												Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
															   FieldId::BattleActorCombatValues),
													5),
												1,
												1,
												3)));
										const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
										const GameValue HeroEntry =
											Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														   FieldId::BattleActorCombatValues),
												5);
										const GameValue WorldX = Runtime.Field(
											Runtime.At(
												Runtime.At(
													Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex),
												RowIndex2),
											FieldId::StageDataWorldX);
										const GameValue WorldY = Runtime.Field(
											Runtime.At(
												Runtime.At(
													Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex),
												RowIndex2),
											FieldId::StageDataWorldY);
										GameSessionLogic::ConfigureStageObject(Runtime,
											Self,
											Hero2,
											HeroEntry,
											59,
											WorldX,
											WorldY,
											Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
												FieldId::StageDataFacing),
											26,
											1,
											1,
											-1,
											0,
											1);
										Runtime.SetAt(Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors),
														  RowIndex),
											RowIndex2,
											0);
									}
									else
									{
										if (Runtime.At(Runtime.Field(
														   Runtime.At(Runtime.At(Runtime.Field(Enemy,
																					 FieldId::BattleActorBattleActors),
																		  RowIndex),
															   RowIndex2),
														   FieldId::BattleActorFlags),
												17) == 0)
										{
											Runtime.SetAt(
												Runtime.Field(
													Runtime.At(Runtime.At(Runtime.Field(
																			  Enemy, FieldId::BattleActorBattleActors),
																   RowIndex),
														RowIndex2),
													FieldId::BattleActorFlags),
												17,
												int8_t(1));
											Runtime.SetField(Self,
												FieldId::GameSessionModelPlacement,
												AnimationLibraryLogic::ReadPoseBounds(
													Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero)));
											const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
											const GameValue ModelPlacementEntry =
												Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
											const GameValue ModelPlacementEntry2 = IntMath::Add(ModelPlacementEntry,
												IntMath::ShiftRight(
													Runtime.At(
														Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2),
													1));
											GameSessionLogic::SpawnActorTrail(Runtime,
												Self,
												Hero2,
												18,
												ModelPlacementEntry2,
												IntMath::Add(
													Runtime.At(
														Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1),
													10));
										}
									}
								}
							}
							else
							{
								const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
								const GameValue InventoryEntry = Runtime.At(Inventory,
									Runtime.Field(
										Runtime.At(Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors),
													   RowIndex),
											RowIndex2),
										FieldId::StageDataModelParameter));
								const GameValue InventoryEntry2 =
									Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), 2) == 1 ? 999 : 10;

								if (InventoryEntry < InventoryEntry2)
								{
									GameSessionLogic::TriggerItemEvent(Runtime,
										Self,
										Runtime.Field(Runtime.At(Runtime.At(Runtime.Field(Enemy,
																				FieldId::BattleActorBattleActors),
																	 RowIndex),
														  RowIndex2),
											FieldId::StageDataModelParameter));
									const GameValue CombatValues =
										Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
											FieldId::BattleActorCombatValues);
									Runtime.SetAt(CombatValues,
										5,
										int16_t(GameSessionLogic::ClampShort(Runtime,
											Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														   FieldId::BattleActorCombatValues),
												5),
											1,
											1,
											3)));
									const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
									const GameValue HeroEntry =
										Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
													   FieldId::BattleActorCombatValues),
											5);
									const GameValue WorldX = Runtime.Field(
										Runtime.At(Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors),
													   RowIndex),
											RowIndex2),
										FieldId::StageDataWorldX);
									const GameValue WorldY = Runtime.Field(
										Runtime.At(Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors),
													   RowIndex),
											RowIndex2),
										FieldId::StageDataWorldY);
									GameSessionLogic::ConfigureStageObject(Runtime,
										Self,
										Hero2,
										HeroEntry,
										59,
										WorldX,
										WorldY,
										Runtime.Field(
											Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing),
										26,
										1,
										1,
										-1,
										0,
										1);
									Runtime.SetAt(
										Runtime.At(Runtime.Field(Enemy, FieldId::BattleActorBattleActors), RowIndex),
										RowIndex2,
										0);
								}
								else
								{
									if (Runtime.At(
											Runtime.Field(Runtime.At(Runtime.At(Runtime.Field(Enemy,
																					FieldId::BattleActorBattleActors),
																		 RowIndex),
															  RowIndex2),
												FieldId::BattleActorFlags),
											17) == 0)
									{
										Runtime.SetAt(
											Runtime.Field(Runtime.At(Runtime.At(Runtime.Field(Enemy,
																					FieldId::BattleActorBattleActors),
																		 RowIndex),
															  RowIndex2),
												FieldId::BattleActorFlags),
											17,
											int8_t(1));
										Runtime.SetField(Self,
											FieldId::GameSessionModelPlacement,
											AnimationLibraryLogic::ReadPoseBounds(
												Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero)));
										const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
										const GameValue ModelPlacementEntry =
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
										const GameValue ModelPlacementEntry2 = IntMath::Add(ModelPlacementEntry,
											IntMath::ShiftRight(
												Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2),
												1));
										GameSessionLogic::SpawnActorTrail(Runtime,
											Self,
											Hero2,
											18,
											ModelPlacementEntry2,
											IntMath::Add(
												Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1),
												10));
									}
								}
							}
						}
					}
				}
			}
		}
	}

	if (Runtime.Field(Enemy, FieldId::EnemyActorEnemyActors) == 0)
	{
		return;
	}

	for (GameValue RowIndex3 = 0; RowIndex3 < Runtime.Length(Runtime.Field(Enemy, FieldId::EnemyActorEnemyActors));
		RowIndex3 = IntMath::Add(RowIndex3, 1))
	{
		if (Runtime.Field(Runtime.At(Runtime.Field(Enemy, FieldId::EnemyActorEnemyActors), RowIndex3),
				FieldId::BattleActorPoseVisible) != 0)
		{
			GameSessionLogic::UpdateEnemyAction(
				Runtime, Self, Runtime.At(Runtime.Field(Enemy, FieldId::EnemyActorEnemyActors), RowIndex3));
		}
	}
}

void GameSessionLogic::UpdateEnemyGroup(Engine& Runtime, GameValue Self, GameValue EnemyActor)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 24, int16_t(4));

	for (GameValue CounterIndex = 0;
		CounterIndex < IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 24), 2);
		CounterIndex = IntMath::Add(CounterIndex, 1))
	{
		if (Runtime.Field(EnemyActor, FieldId::EnemyActorEnemyActors) != 0 &&
			Runtime.Field(Runtime.At(Runtime.Field(EnemyActor, FieldId::EnemyActorEnemyActors), CounterIndex),
				FieldId::BattleActorPoseVisible) == 0)
		{
			if (Runtime.Field(EnemyActor, FieldId::StageDataActorType) == 12)
			{
				Runtime.SetField(Self,
					FieldId::GameSessionModelPlacement,
					GameSessionLogic::BuildAttackStats(
						Runtime, Self, Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex)));
				Runtime.SetField(Self,
					FieldId::GameSessionHitPoint,
					GameSessionLogic::RandomPointInBounds(
						Runtime, Runtime.Field(Self, FieldId::GameSessionModelPlacement)));
			}
			else
			{
				if (Runtime.Field(EnemyActor, FieldId::StageDataActorType) != 13 &&
					Runtime.Field(EnemyActor, FieldId::StageDataActorType) != 14)
				{
					if (Runtime.Field(EnemyActor, FieldId::StageDataActorType) == 15)
					{
						const GameValue ModelPlacement2 = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
						const GameValue WorldX =
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
						Runtime.SetAt(ModelPlacement2,
							0,
							IntMath::Subtract(WorldX, DrawingContextLogic::PassThrough(Runtime, 80)));
						const GameValue ModelPlacement3 = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
						const GameValue WorldY =
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY);
						Runtime.SetAt(
							ModelPlacement3, 1, IntMath::Add(WorldY, DrawingContextLogic::PassThrough(Runtime, 110)));
						const GameValue ModelPlacement4 = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
						Runtime.SetAt(ModelPlacement4, 2, DrawingContextLogic::PassThrough(Runtime, 160));
						Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3, 1);
						Runtime.SetField(Self,
							FieldId::GameSessionHitPoint,
							GameSessionLogic::RandomPointInBounds(
								Runtime, Runtime.Field(Self, FieldId::GameSessionModelPlacement)));
					}
				}
				else
				{
					Runtime.SetField(Self,
						FieldId::GameSessionModelPlacement,
						AnimationLibraryLogic::ReadPoseBounds(Runtime, Self, EnemyActor));
					const GameValue PassThrough = DrawingContextLogic::PassThrough(Runtime, 40);
					const GameValue ModelPlacement2 = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
					Runtime.SetAt(ModelPlacement2, 0, IntMath::Subtract(Runtime.At(ModelPlacement2, 0), PassThrough));
					const GameValue ModelPlacement3 = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
					Runtime.SetAt(ModelPlacement3, 1, IntMath::Add(Runtime.At(ModelPlacement3, 1), PassThrough));
					const GameValue ModelPlacement4 = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
					const GameValue ModelPlacement4Entry = Runtime.At(ModelPlacement4, 2);
					Runtime.SetAt(
						ModelPlacement4, 2, IntMath::Add(ModelPlacement4Entry, IntMath::ShiftLeft(PassThrough, 1)));
					const GameValue ModelPlacement = Runtime.Field(Self, FieldId::GameSessionModelPlacement);
					const GameValue ModelPlacementEntry = Runtime.At(ModelPlacement, 3);
					Runtime.SetAt(
						ModelPlacement, 3, IntMath::Add(ModelPlacementEntry, IntMath::ShiftLeft(PassThrough, 1)));
					Runtime.SetField(Self,
						FieldId::GameSessionHitPoint,
						GameSessionLogic::RandomPointInBounds(
							Runtime, Runtime.Field(Self, FieldId::GameSessionModelPlacement)));
				}
			}

			const GameValue EnemyActorEntry =
				Runtime.At(Runtime.Field(EnemyActor, FieldId::EnemyActorEnemyActors), CounterIndex);
			const GameValue ModelIndex =
				Runtime.Field(Runtime.At(Runtime.Field(EnemyActor, FieldId::EnemyActorEnemyActors), CounterIndex),
					FieldId::StageDataModelIndex);
			const GameValue HitPointEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0);
			GameSessionLogic::ConfigureEnemy(Runtime,
				Self,
				EnemyActorEntry,
				ModelIndex,
				HitPointEntry,
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1));
			GameSessionLogic::SetObjectAction(Runtime,
				Self,
				Runtime.At(Runtime.Field(EnemyActor, FieldId::EnemyActorEnemyActors), CounterIndex),
				0,
				0);
			Runtime.SetAt(
				Runtime.Field(Runtime.At(Runtime.Field(EnemyActor, FieldId::EnemyActorEnemyActors), CounterIndex),
					FieldId::BattleActorFlags),
				1,
				int8_t(0));
			const GameValue Health =
				Runtime.Field(Runtime.At(Runtime.Field(EnemyActor, FieldId::EnemyActorEnemyActors), CounterIndex),
					FieldId::BattleActorHealth);
			Runtime.SetAt(Health,
				0,
				Runtime.At(
					Runtime.Field(Runtime.At(Runtime.Field(EnemyActor, FieldId::EnemyActorEnemyActors), CounterIndex),
						FieldId::BattleActorHealth),
					1));
			DrawingContextLogic::PushByteState(Runtime,
				Runtime.Field(Runtime.At(Runtime.Field(EnemyActor, FieldId::EnemyActorEnemyActors), CounterIndex),
					FieldId::BattleActorReactionValues),
				1);
			Runtime.SetField(Runtime.At(Runtime.Field(EnemyActor, FieldId::EnemyActorEnemyActors), CounterIndex),
				FieldId::BattleActorReactionFlag,
				1);
			GameSessionLogic::SetActorState(
				Runtime, Runtime.At(Runtime.Field(EnemyActor, FieldId::EnemyActorEnemyActors), CounterIndex), 7, 0);
			Runtime.SetField(Self,
				FieldId::GameSessionModelPlacement,
				AnimationLibraryLogic::ReadPoseBounds(Runtime,
					Self,
					Runtime.At(Runtime.Field(EnemyActor, FieldId::EnemyActorEnemyActors), CounterIndex)));
			const GameValue EnemyActorEntry2 =
				Runtime.At(Runtime.Field(EnemyActor, FieldId::EnemyActorEnemyActors), CounterIndex);
			const GameValue WorldX2 =
				Runtime.Field(Runtime.At(Runtime.Field(EnemyActor, FieldId::EnemyActorEnemyActors), CounterIndex),
					FieldId::StageDataWorldX);
			const GameValue WorldY2 =
				Runtime.Field(Runtime.At(Runtime.Field(EnemyActor, FieldId::EnemyActorEnemyActors), CounterIndex),
					FieldId::StageDataWorldY);
			GameSessionLogic::ConfigureStageObject(Runtime,
				Self,
				EnemyActorEntry2,
				0,
				65,
				WorldX2,
				IntMath::Add(
					WorldY2, Runtime.Divide(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 3), 2)),
				1,
				26,
				1,
				1,
				-1,
				0,
				1);
		}
	}
}
