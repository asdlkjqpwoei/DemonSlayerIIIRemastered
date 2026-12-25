#include "Logic.h"
#include "ActorScript.h"
#include "Symbols.h"
#include "IntegerMath.h"

void GameSessionLogic::ApplyAttackReaction(
	Engine& Runtime, GameValue Self, GameValue BattleActor, GameValue BattleActor2, GameValue ReactionIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (ReactionIndex == 0)
	{
		if (Runtime.At(Runtime.Field(BattleActor2, FieldId::BattleActorCombatValues), 4) <= 0)
		{
			return;
		}

		if (Runtime.At(Runtime.Field(BattleActor2, FieldId::BattleActorHealth), 0) <= 0)
		{
			return;
		}

		const GameValue HeroEntry = IntMath::Multiply(
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorCombatValues), 4),
			100);
		const GameValue ScaledProduct = Runtime.Divide(HeroEntry,
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth), 0));
		const GameValue Hero6 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);

		if (Runtime.At(Runtime.At(Runtime.At(Hero6,
									  Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
										  FieldId::StageDataVariantIndex)),
						   0),
				0) == 1)
		{
			const GameValue HeroAttributes = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);

			if (Runtime.At(
					Runtime.At(HeroAttributes,
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex)),
					4) == 1)
			{
				return;
			}
		}

		if (ScaledProduct < 1)
		{
			return;
		}

		if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 13) !=
			0)
		{
			const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
			const GameValue WorldX = Runtime.Field(BattleActor, FieldId::StageDataWorldX);
			const GameValue Facing =
				WorldX > Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX) ? 1 : 2;
			Runtime.SetField(Hero, FieldId::StageDataFacing, Facing);
		}

		const GameValue Hero7 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);

		if (Runtime.At(Runtime.At(Runtime.At(Hero7,
									  Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
										  FieldId::StageDataVariantIndex)),
						   0),
				0) == 1)
		{
			const GameValue HeroAttributes = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);

			if (Runtime.At(
					Runtime.At(HeroAttributes,
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex)),
					4) == 2)
			{
				const GameValue Hero8 =
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorReactionOptions);
				const GameValue Hero10 =
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex);
				Runtime.SetAt(Hero8, Hero10, int8_t(int8_t(IntMath::Subtract(Runtime.At(Hero8, Hero10), 1))));
				const GameValue Hero9 =
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);
				Runtime.SetAt(Runtime.At(Runtime.At(Hero9,
											 Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
												 FieldId::StageDataVariantIndex)),
								  0),
					0,
					int16_t(0));
				GameSessionLogic::SetKeyState(Runtime, Self, 55, 0);
				GameSessionLogic::SetKeyState(Runtime, Self, 57, 0);
			}
		}

		if (ScaledProduct >= 1 && ScaledProduct < 20)
		{
			if (Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 5) != 0)
			{
				Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);
				GameSessionLogic::SetActorState(Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 5, 0);
				return;
			}

			Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);
			GameSessionLogic::SetActorState(Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 6, 0);
			return;
		}

		if (ScaledProduct < 20)
		{
			return;
		}

		Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);
		GameSessionLogic::SetActorState(Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 4, 0);
		const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
		Runtime.SetField(Hero2,
			FieldId::StageDataHitState,
			int16_t(IntMath::And(Runtime.Field(Hero2, FieldId::StageDataHitState), 3)));
		const GameValue Hero3 = Runtime.Field(Self, FieldId::GameSessionHero);
		Runtime.SetField(Hero3,
			FieldId::StageDataMovementState,
			int16_t(IntMath::And(Runtime.Field(Hero3, FieldId::StageDataMovementState), 3)));
		const GameValue Hero4 = Runtime.Field(Self, FieldId::GameSessionHero);
		const GameValue HitState = Runtime.Field(Hero4, FieldId::StageDataHitState);
		const GameValue Facing2 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing) == 1 ? 4 : 8;
		Runtime.SetField(Hero4, FieldId::StageDataHitState, int16_t(IntMath::Or(HitState, Facing2)));
		Runtime.SetAt(
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 9, int8_t(1));
		Runtime.SetAt(
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 4, int8_t(1));
		Runtime.SetAt(
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 5, int8_t(0));
		const GameValue Hero5 = Runtime.Field(Self, FieldId::GameSessionHero);
		const GameValue ActorStats = Runtime.Field(Self, FieldId::SessionTablesActorStats);
		BattleActorLogic::ReadActorStats(
			Runtime, Hero5, ActorStats, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90), 3, 0);
		return;
	}

	if (ReactionIndex < 1 || ReactionIndex > 11)
	{
		if (ReactionIndex < 12)
		{
			return;
		}

		if (ReactionIndex > 21)
		{
			return;
		}

		const GameValue AttackPatterns = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
		const GameValue StageIndexEntry =
			Runtime.At(AttackPatterns, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

		if (Runtime.At(Runtime.At(Runtime.At(StageIndexEntry,
									  Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
						   1),
				5) != 1 ||
			Runtime.At(Runtime.Field(BattleActor2, FieldId::BattleActorHealth), 0) != 0)
		{
			const GameValue AttackPatterns2 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
			const GameValue StageIndexEntry2 =
				Runtime.At(AttackPatterns2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

			if (Runtime.At(Runtime.At(Runtime.At(StageIndexEntry2,
										  Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
							   1),
					5) != 0)
			{
				return;
			}

			const GameValue ScaledBattleActor =
				IntMath::Multiply(Runtime.At(Runtime.Field(BattleActor2, FieldId::BattleActorHealth), 0), 100);
			const GameValue ScaledBattleActor2 = Runtime.Divide(
				ScaledBattleActor, Runtime.At(Runtime.Field(BattleActor2, FieldId::BattleActorHealth), 1));
			const GameValue AttackPatterns3 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
			const GameValue StageIndexEntry3 =
				Runtime.At(AttackPatterns3, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

			if (ScaledBattleActor2 >
				Runtime.At(Runtime.At(Runtime.At(StageIndexEntry3,
										  Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
							   1),
					4))
			{
				return;
			}
		}

		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 62, int16_t(20));
		DrawingContextLogic::PushByteState(Runtime, Runtime.Field(BattleActor2, FieldId::BattleActorReactionValues), 4);
		Runtime.SetField(BattleActor2, FieldId::BattleActorReactionFlag, 0);
		return;
	}

	if (Runtime.At(Runtime.Field(BattleActor2, FieldId::BattleActorFlags), 1) != 0)
	{
		const int ReactionId = int(ReactionIndex);

		if (ReactionId == 1 || ReactionId == 3 || ReactionId == 4 || ReactionId == 8 || ReactionId == 10 ||
			ReactionId == 11)
		{
			DrawingContextLogic::PushByteState(
				Runtime, Runtime.Field(BattleActor2, FieldId::BattleActorReactionValues), 4);
			return;
		}
		else if (ReactionId == 2 || ReactionId == 5 || ReactionId == 6)
		{
			if (Runtime.At(Runtime.Field(BattleActor2, FieldId::StageDataStateHistory), 0) != 11 &&
				Runtime.At(Runtime.Field(BattleActor2, FieldId::StageDataStateHistory), 0) != 12)
			{
				DrawingContextLogic::PushByteState(
					Runtime, Runtime.Field(BattleActor2, FieldId::BattleActorReactionValues), 4);
				return;
			}

			DrawingContextLogic::PushByteState(
				Runtime, Runtime.Field(BattleActor2, FieldId::BattleActorReactionValues), 11);
			return;
		}
		else if (ReactionId == 7 || ReactionId == 9)
		{
			DrawingContextLogic::PushByteState(
				Runtime, Runtime.Field(BattleActor2, FieldId::BattleActorReactionValues), 11);
			return;
		}

		return;
	}

	const int ReactionId = int(ReactionIndex);

	if (ReactionId == 2 || ReactionId == 5 || ReactionId == 6)
	{
		if (Runtime.At(Runtime.Field(BattleActor2, FieldId::StageDataStateHistory), 0) == 12)
		{
			return;
		}

		if (Runtime.At(Runtime.Field(BattleActor2, FieldId::StageDataStateHistory), 0) == 11 &&
			Runtime.At(Runtime.Field(BattleActor2, FieldId::BattleActorCombatValues), 7) == 0)
		{
			DrawingContextLogic::PushByteState(
				Runtime, Runtime.Field(BattleActor2, FieldId::BattleActorReactionValues), 7);
			return;
		}

		if (Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) != 20 &&
			Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) != 21 &&
			Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) != 24 &&
			Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) != 25)
		{
			DrawingContextLogic::PushByteState(
				Runtime, Runtime.Field(BattleActor2, FieldId::BattleActorReactionValues), 3);
			return;
		}

		DrawingContextLogic::PushByteState(Runtime, Runtime.Field(BattleActor2, FieldId::BattleActorReactionValues), 6);
		return;
	}

	switch (ReactionId)
	{
		case 1:
		{
			DrawingContextLogic::PushByteState(
				Runtime, Runtime.Field(BattleActor2, FieldId::BattleActorReactionValues), 3);
			return;
		}
		case 3:
		{
			const GameValue HeroAttributes = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);

			if (Runtime.Divide(
					Runtime.At(
						Runtime.At(HeroAttributes, Runtime.Field(BattleActor, FieldId::StageDataVariantIndex)), 12),
					3) == 1 &&
				Runtime.At(Runtime.Field(BattleActor2, FieldId::BattleActorCombatValues), 7) == 1)
			{
				DrawingContextLogic::PushByteState(
					Runtime, Runtime.Field(BattleActor2, FieldId::BattleActorReactionValues), 9);
			}

			if (Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) != 20 &&
				Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) != 21 &&
				Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) != 24 &&
				Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) != 25)
			{
				DrawingContextLogic::PushByteState(
					Runtime, Runtime.Field(BattleActor2, FieldId::BattleActorReactionValues), 3);
				return;
			}

			DrawingContextLogic::PushByteState(
				Runtime, Runtime.Field(BattleActor2, FieldId::BattleActorReactionValues), 6);
			return;
		}
		case 4:
		{
			if (Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) != 20 &&
				Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) != 21 &&
				Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) != 24 &&
				Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) != 25)
			{
				DrawingContextLogic::PushByteState(
					Runtime, Runtime.Field(BattleActor2, FieldId::BattleActorReactionValues), 3);
				return;
			}

			DrawingContextLogic::PushByteState(
				Runtime, Runtime.Field(BattleActor2, FieldId::BattleActorReactionValues), 6);
			return;
		}
		case 7:
		{
			if (Runtime.At(Runtime.Field(BattleActor2, FieldId::StageDataStateHistory), 0) == 14 &&
				(Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) == 20 ||
					Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) == 21 ||
					Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) == 24 ||
					Runtime.At(Runtime.Field(BattleActor, FieldId::StageDataStateHistory), 0) == 25))
			{
				DrawingContextLogic::PushByteState(
					Runtime, Runtime.Field(BattleActor2, FieldId::BattleActorReactionValues), 6);
				return;
			}

			if (Runtime.At(Runtime.Field(BattleActor2, FieldId::StageDataStateHistory), 0) == 12)
			{
				return;
			}

			if (Runtime.At(Runtime.Field(BattleActor2, FieldId::StageDataStateHistory), 0) == 14)
			{
				return;
			}

			if (Runtime.At(Runtime.Field(BattleActor2, FieldId::StageDataStateHistory), 0) == 15)
			{
				return;
			}

			if (Runtime.At(Runtime.Field(BattleActor2, FieldId::BattleActorCombatValues), 7) == 1)
			{
				DrawingContextLogic::PushByteState(
					Runtime, Runtime.Field(BattleActor2, FieldId::BattleActorReactionValues), 3);
				return;
			}

			DrawingContextLogic::PushByteState(
				Runtime, Runtime.Field(BattleActor2, FieldId::BattleActorReactionValues), 7);
			return;
		}
		case 9:
		{
			if (Runtime.At(Runtime.Field(BattleActor2, FieldId::BattleActorCombatValues), 7) == 1)
			{
				DrawingContextLogic::PushByteState(
					Runtime, Runtime.Field(BattleActor2, FieldId::BattleActorReactionValues), 6);
				return;
			}

			if (Runtime.At(Runtime.Field(BattleActor2, FieldId::StageDataStateHistory), 0) == 14)
			{
				return;
			}

			DrawingContextLogic::PushByteState(
				Runtime, Runtime.Field(BattleActor2, FieldId::BattleActorReactionValues), 3);
			return;
		}
		default:
		{
			return;
		}
	}
}

GameValue GameSessionLogic::ResolveActorAttack(Engine& Runtime,
	GameValue Self,
	GameValue Attacker,
	GameValue Defender,
	GameValue SourceModel,
	GameValue TargetModel,
	GameValue AttackX,
	GameValue AttackY,
	GameValue AttackWidth,
	GameValue AttackHeight,
	GameValue Reaction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Contact = 3000;

	if ((SourceModel == 0 || SourceModel >= 1 && SourceModel <= 11 || SourceModel >= 12 && SourceModel <= 21) &&
		Runtime.At(Runtime.Field(Attacker, FieldId::BattleActorFlags), 11) != 0)
	{
		Runtime.SetAt(Runtime.Field(Defender, FieldId::BattleActorFlags), 13, int8_t(1));
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 5, int16_t(0));
		const GameValue AttackPower = Runtime.At(Runtime.Field(Attacker, FieldId::BattleActorAttackValues), 1);
		const GameValue HitResult = GameSessionLogic::ResolveAttackContact(Runtime,
			Self,
			Defender,
			AttackX,
			AttackY,
			AttackWidth,
			AttackHeight,
			AttackPower,
			Reaction,
			Runtime.At(Runtime.Field(Attacker, FieldId::BattleActorCombatValues), 9),
			SourceModel);
		Contact = HitResult;

		if (HitResult == 1000 && (TargetModel == 0 || TargetModel >= 1 && TargetModel <= 11))
		{
			GameSessionLogic::ApplyAttackReaction(Runtime, Self, Attacker, Defender, TargetModel);
		}
	}

	return Contact;
}

void GameSessionLogic::ResolveActorAttack(
	Engine& Runtime, GameValue Self, GameValue AttackIndex, GameValue Attacker, GameValue Target)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue ResolveActorAttackSelection = 0;
	const GameValue ModelIndex = Runtime.Field(Attacker, FieldId::StageDataModelIndex);
	const GameValue ModelIndex2 = Runtime.Field(Target, FieldId::StageDataModelIndex);
	GameValue Index = 0;

	if (AttackIndex == 0)
	{
		Index = Runtime.Field(Self, FieldId::AnimationLibraryPoseBounds);
		ResolveActorAttackSelection = 0;
	}
	else
	{
		if (AttackIndex == 1)
		{
			Index = Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
			ResolveActorAttackSelection = 1;
		}
		else
		{
			if (AttackIndex == 2)
			{
				Index = Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
				ResolveActorAttackSelection = 2;
			}
			else
			{
				if (AttackIndex != 3 && AttackIndex != 4)
				{
					if (AttackIndex == 5)
					{
						Index = Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
						ResolveActorAttackSelection = 3;
					}
				}
				else
				{
					Index = Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
				}
			}
		}
	}

	GameValue ResolveActorAttackStep = 0;
	GameValue CollectionItem = 0;
	GameValue ResolveActorAttackStep2 = 0;
	GameValue CollectionItem2 = 0;
	GameValue CollectionItem3 = 0;
	GameValue CollectionItem4 = 0;
	const int AttackId = int(AttackIndex);

	if (AttackId == 0 || AttackId == 1 || AttackId == 5)
	{
		const GameValue IndexEntry = Runtime.At(Index, ModelIndex);
		const GameValue PoseValueEntry =
			Runtime.At(Runtime.At(IndexEntry, Runtime.At(Runtime.Field(Attacker, FieldId::StageDataPoseValues), 0)), 2);
		const GameValue IndexEntry2 = Runtime.At(Index, ModelIndex);
		const GameValue PoseValueEntry2 = IntMath::Subtract(PoseValueEntry,
			Runtime.At(
				Runtime.At(IndexEntry2, Runtime.At(Runtime.Field(Attacker, FieldId::StageDataPoseValues), 0)), 0));
		const GameValue IndexEntry3 = Runtime.At(Index, ModelIndex);
		const GameValue PoseValueEntry3 = Runtime.At(
			Runtime.At(IndexEntry3, Runtime.At(Runtime.Field(Attacker, FieldId::StageDataPoseValues), 0)), 3);
		const GameValue IndexEntry4 = Runtime.At(Index, ModelIndex);
		const GameValue PoseValueEntry4 = IntMath::Subtract(PoseValueEntry3,
			Runtime.At(
				Runtime.At(IndexEntry4, Runtime.At(Runtime.Field(Attacker, FieldId::StageDataPoseValues), 0)), 1));
		const GameValue WorldX = Runtime.Field(Attacker, FieldId::StageDataWorldX);

		if (Runtime.Field(Attacker, FieldId::StageDataFacing) == 1)
		{
			const GameValue IndexEntry5 = Runtime.At(Index, ModelIndex);
			ResolveActorAttackStep = Runtime.At(
				Runtime.At(IndexEntry5, Runtime.At(Runtime.Field(Attacker, FieldId::StageDataPoseValues), 0)), 0);
		}
		else
		{
			const GameValue IndexEntry5 = Runtime.At(Index, ModelIndex);
			ResolveActorAttackStep = IntMath::Subtract(0,
				Runtime.At(
					Runtime.At(IndexEntry5, Runtime.At(Runtime.Field(Attacker, FieldId::StageDataPoseValues), 0)), 2));
		}

		const GameValue AdjustedWorldX = IntMath::Add(WorldX, ResolveActorAttackStep);
		const GameValue WorldY = Runtime.Field(Attacker, FieldId::StageDataWorldY);
		const GameValue IndexEntry6 = Runtime.At(Index, ModelIndex);
		const GameValue AdjustedWorldY = IntMath::Subtract(WorldY,
			Runtime.At(
				Runtime.At(IndexEntry6, Runtime.At(Runtime.Field(Attacker, FieldId::StageDataPoseValues), 0)), 1));

		if (GameSessionLogic::ResolveActorAttack(Runtime,
				Self,
				Attacker,
				Target,
				ModelIndex,
				ModelIndex2,
				AdjustedWorldX,
				AdjustedWorldY,
				PoseValueEntry2,
				PoseValueEntry4,
				ResolveActorAttackSelection) != 1000)
		{
			return;
		}

		if (ModelIndex != 0)
		{
			return;
		}

		if (Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeIndex) >= 4)
		{
			return;
		}

		const GameValue HudValues = Runtime.Field(Self, FieldId::SessionTablesHudValues);
		const GameValue Hero =
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory);
		Runtime.SetAt(HudValues, Hero, IntMath::Add(Runtime.At(HudValues, Hero), 1));
		return;
	}

	switch (AttackId)
	{
		case 2:
		{
			GameValue Index2 = 0;

			while (Index2 < Runtime.Length(Runtime.Field(Attacker, FieldId::BattleActorActionValues)))
			{
				if (Runtime.At(Runtime.Field(Attacker, FieldId::BattleActorActionValues), Index2) != 0)
				{
					GameValue Index3 = 0;

					while (Index3 <
						Runtime.Length(Runtime.At(Runtime.Field(Attacker, FieldId::BattleActorActionValues), Index2)))
					{
						const GameValue ActionValueEntry = Runtime.At(
							Runtime.At(Runtime.Field(Attacker, FieldId::BattleActorActionValues), Index2), Index3);
						const GameValue ActionValueEntry2 = ActionValueEntry;

						if (Runtime.At(ActionValueEntry, 0) == 1)
						{
							if (Runtime.Field(Attacker, FieldId::StageDataModelIndex) < 1 ||
								Runtime.Field(Attacker, FieldId::StageDataModelIndex) > 21 || ModelIndex2 != 0 ||
								Runtime.At(ActionValueEntry, 15) != 1)
							{
								const GameValue AnimationGroups =
									Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
								const GameValue AnimationTables =
									Runtime.At(AnimationGroups, Runtime.At(ActionValueEntry2, 11));
								const GameValue AnimationTable =
									Runtime.At(AnimationTables, Runtime.At(ActionValueEntry2, 7));
								const GameValue AnimationTableEntry2 =
									Runtime.At(Runtime.At(AnimationTable, Runtime.At(ActionValueEntry2, 6)), 1);
								const GameValue ActionValueEntry2Entry = Runtime.At(ActionValueEntry2, 3);

								if (Runtime.At(ActionValueEntry2, 5) == 1)
								{
									const GameValue AttackBounds6 =
										Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
									CollectionItem = Runtime.At(
										Runtime.At(Runtime.At(AttackBounds6, Runtime.At(ActionValueEntry2, 11)),
											AnimationTableEntry2),
										0);
								}
								else
								{
									const GameValue AttackBounds6 =
										Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
									CollectionItem = IntMath::Subtract(0,
										Runtime.At(
											Runtime.At(Runtime.At(AttackBounds6, Runtime.At(ActionValueEntry2, 11)),
												AnimationTableEntry2),
											2));
								}

								const GameValue ResolveActorAttackStep3 =
									IntMath::Add(ActionValueEntry2Entry, CollectionItem);
								const GameValue ActionValueEntry2Entry2 = Runtime.At(ActionValueEntry2, 4);
								const GameValue AttackBounds7 =
									Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
								const GameValue ResolveActorAttackStep4 = IntMath::Subtract(ActionValueEntry2Entry2,
									Runtime.At(Runtime.At(Runtime.At(AttackBounds7, Runtime.At(ActionValueEntry2, 11)),
												   AnimationTableEntry2),
										1));
								const GameValue AttackBounds8 =
									Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
								const GameValue AttackBounds8Entry =
									Runtime.At(Runtime.At(Runtime.At(AttackBounds8, Runtime.At(ActionValueEntry2, 11)),
												   AnimationTableEntry2),
										2);
								const GameValue AttackBounds9 =
									Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
								const GameValue AdjustedElement = IntMath::Subtract(AttackBounds8Entry,
									Runtime.At(Runtime.At(Runtime.At(AttackBounds9, Runtime.At(ActionValueEntry2, 11)),
												   AnimationTableEntry2),
										0));
								const GameValue AttackBounds10 =
									Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
								const GameValue AttackBounds10Entry =
									Runtime.At(Runtime.At(Runtime.At(AttackBounds10, Runtime.At(ActionValueEntry2, 11)),
												   AnimationTableEntry2),
										3);
								const GameValue AttackBounds11 =
									Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
								const GameValue AdjustedElement2 = IntMath::Subtract(AttackBounds10Entry,
									Runtime.At(Runtime.At(Runtime.At(AttackBounds11, Runtime.At(ActionValueEntry2, 11)),
												   AnimationTableEntry2),
										1));

								if (GameSessionLogic::ResolveActorAttack(Runtime,
										Self,
										Attacker,
										Target,
										ModelIndex,
										ModelIndex2,
										ResolveActorAttackStep3,
										ResolveActorAttackStep4,
										AdjustedElement,
										AdjustedElement2,
										ResolveActorAttackSelection) == 1000)
								{
									if (Runtime.Field(Attacker, FieldId::StageDataModelIndex) == 0 &&
										Runtime.Divide(Runtime.At(Runtime.At(Runtime.Field(Self,
																				 FieldId::ProgressDataHeroAttributes),
																	  Index2),
														   12),
											3) == 0 &&
										Runtime.At(ActionValueEntry2, 7) == 34 &&
										Runtime.At(ActionValueEntry2, 12) > -1)
									{
										Runtime.SetAt(ActionValueEntry2, 6, int16_t(0));
										Runtime.SetAt(ActionValueEntry2, 7, int16_t(Runtime.At(ActionValueEntry2, 13)));
										const GameValue AnimationGroups2 =
											Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
										const GameValue AnimationTables2 =
											Runtime.At(AnimationGroups2, Runtime.At(ActionValueEntry2, 11));
										const GameValue AnimationTable2 =
											Runtime.At(AnimationTables2, Runtime.At(ActionValueEntry2, 7));
										const GameValue AnimationGroups3 =
											Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
										const GameValue AnimationTables3 =
											Runtime.At(AnimationGroups3, Runtime.At(ActionValueEntry2, 11));
										const GameValue AnimationTableEntry = Runtime.At(AnimationTable2,
											IntMath::Subtract(Runtime.Length(Runtime.At(
																  AnimationTables3, Runtime.At(ActionValueEntry2, 7))),
												1));
										Runtime.SetAt(
											AnimationTableEntry, 0, int16_t(Runtime.At(ActionValueEntry2, 14)));
										const GameValue AttackTables =
											Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
										const GameValue ActorTypeEntry = Runtime.At(
											AttackTables, Runtime.Field(Attacker, FieldId::StageDataActorType));
										Runtime.SetAt(ActionValueEntry2,
											13,
											int16_t(Runtime.At(
												Runtime.At(ActorTypeEntry, Runtime.At(ActionValueEntry2, 12)), 9)));
										const GameValue AttackTables2 =
											Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
										const GameValue ActorTypeEntry2 = Runtime.At(
											AttackTables2, Runtime.Field(Attacker, FieldId::StageDataActorType));
										Runtime.SetAt(ActionValueEntry2,
											14,
											int16_t(Runtime.At(
												Runtime.At(ActorTypeEntry2, Runtime.At(ActionValueEntry2, 12)), 10)));
										const GameValue AttackTables3 =
											Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
										const GameValue ActorTypeEntry3 = Runtime.At(
											AttackTables3, Runtime.Field(Attacker, FieldId::StageDataActorType));
										Runtime.SetAt(ActionValueEntry2,
											12,
											int16_t(Runtime.At(
												Runtime.At(ActorTypeEntry3, Runtime.At(ActionValueEntry2, 12)), 8)));
									}
									else
									{
										if (Runtime.Field(Attacker, FieldId::StageDataActorType) == 12 && Index2 == 0 ||
											Runtime.Field(Attacker, FieldId::StageDataActorType) == 14 ||
											Runtime.Field(Attacker, FieldId::StageDataActorType) == 15)
										{
											Runtime.SetAt(ActionValueEntry2, 0, int16_t(0));
											const GameValue ReactionOptions =
												Runtime.Field(Attacker, FieldId::BattleActorReactionOptions);
											Runtime.SetAt(ReactionOptions,
												Index2,
												int8_t(
													int8_t(IntMath::Subtract(Runtime.At(ReactionOptions, Index2), 1))));
										}
									}
								}
							}
							else
							{
								for (GameValue EnemieIndex = 0;
									EnemieIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionEnemies));
									EnemieIndex = IntMath::Add(EnemieIndex, 1))
								{
									if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex) != 0)
									{
										GameSessionLogic::ResolveActorAttack(Runtime,
											Self,
											2,
											Attacker,
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex));
									}
								}
							}
						}

						Index3 = IntMath::Add(Index3, 1);
					}
				}

				Index2 = IntMath::Add(Index2, 1);
			}

			return;
		}
		case 3:
		{
			GameValue Index2 = 0;

			while (Index2 < Runtime.Length(Runtime.Field(Target, FieldId::BattleActorActionValues)))
			{
				if (Runtime.At(Runtime.Field(Target, FieldId::BattleActorActionValues), Index2) != 0)
				{
					GameValue Index3 = 0;

					while (Index3 <
						Runtime.Length(Runtime.At(Runtime.Field(Target, FieldId::BattleActorActionValues), Index2)))
					{
						const GameValue ActionValueEntry = Runtime.At(
							Runtime.At(Runtime.Field(Target, FieldId::BattleActorActionValues), Index2), Index3);
						const GameValue ActionValueEntry2 = ActionValueEntry;

						if (Runtime.At(ActionValueEntry, 0) == 1 &&
							(Runtime.Field(Target, FieldId::StageDataActorType) == 12 && Index2 == 0 ||
								Runtime.Field(Target, FieldId::StageDataActorType) == 14 ||
								Runtime.Field(Target, FieldId::StageDataActorType) == 15))
						{
							const GameValue IndexEntry = Runtime.At(Index, ModelIndex);
							const GameValue PoseValueEntry =
								Runtime.At(Runtime.At(IndexEntry,
											   Runtime.At(Runtime.Field(Attacker, FieldId::StageDataPoseValues), 0)),
									2);
							const GameValue IndexEntry2 = Runtime.At(Index, ModelIndex);
							const GameValue PoseValueEntry2 = IntMath::Subtract(PoseValueEntry,
								Runtime.At(Runtime.At(IndexEntry2,
											   Runtime.At(Runtime.Field(Attacker, FieldId::StageDataPoseValues), 0)),
									0));
							const GameValue IndexEntry3 = Runtime.At(Index, ModelIndex);
							const GameValue PoseValueEntry3 =
								Runtime.At(Runtime.At(IndexEntry3,
											   Runtime.At(Runtime.Field(Attacker, FieldId::StageDataPoseValues), 0)),
									3);
							const GameValue IndexEntry4 = Runtime.At(Index, ModelIndex);
							const GameValue PoseValueEntry4 = IntMath::Subtract(PoseValueEntry3,
								Runtime.At(Runtime.At(IndexEntry4,
											   Runtime.At(Runtime.Field(Attacker, FieldId::StageDataPoseValues), 0)),
									1));
							const GameValue WorldX = Runtime.Field(Attacker, FieldId::StageDataWorldX);

							if (Runtime.Field(Attacker, FieldId::StageDataFacing) == 1)
							{
								const GameValue IndexEntry5 = Runtime.At(Index, ModelIndex);
								ResolveActorAttackStep2 = Runtime.At(
									Runtime.At(IndexEntry5,
										Runtime.At(Runtime.Field(Attacker, FieldId::StageDataPoseValues), 0)),
									0);
							}
							else
							{
								const GameValue IndexEntry5 = Runtime.At(Index, ModelIndex);
								ResolveActorAttackStep2 = IntMath::Subtract(0,
									Runtime.At(
										Runtime.At(IndexEntry5,
											Runtime.At(Runtime.Field(Attacker, FieldId::StageDataPoseValues), 0)),
										2));
							}

							const GameValue AdjustedWorldX = IntMath::Add(WorldX, ResolveActorAttackStep2);
							const GameValue WorldY = Runtime.Field(Attacker, FieldId::StageDataWorldY);
							const GameValue IndexEntry6 = Runtime.At(Index, ModelIndex);
							const GameValue AdjustedWorldY = IntMath::Subtract(WorldY,
								Runtime.At(Runtime.At(IndexEntry6,
											   Runtime.At(Runtime.Field(Attacker, FieldId::StageDataPoseValues), 0)),
									1));
							const GameValue AnimationGroups =
								Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
							const GameValue AnimationTables =
								Runtime.At(AnimationGroups, Runtime.At(ActionValueEntry2, 11));
							const GameValue AnimationTable =
								Runtime.At(AnimationTables, Runtime.At(ActionValueEntry2, 7));
							const GameValue AnimationTableEntry2 =
								Runtime.At(Runtime.At(AnimationTable, Runtime.At(ActionValueEntry2, 6)), 1);
							const GameValue ActionValueEntry2Entry = Runtime.At(ActionValueEntry2, 3);

							if (Runtime.At(ActionValueEntry2, 5) == 1)
							{
								const GameValue AttackBounds6 =
									Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
								CollectionItem2 =
									Runtime.At(Runtime.At(Runtime.At(AttackBounds6, Runtime.At(ActionValueEntry2, 11)),
												   AnimationTableEntry2),
										0);
							}
							else
							{
								const GameValue AttackBounds6 =
									Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
								CollectionItem2 = IntMath::Subtract(0,
									Runtime.At(Runtime.At(Runtime.At(AttackBounds6, Runtime.At(ActionValueEntry2, 11)),
												   AnimationTableEntry2),
										2));
							}

							const GameValue ResolveActorAttackStep3 =
								IntMath::Add(ActionValueEntry2Entry, CollectionItem2);
							const GameValue ActionValueEntry2Entry2 = Runtime.At(ActionValueEntry2, 4);
							const GameValue AttackBounds7 = Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
							const GameValue ResolveActorAttackStep4 = IntMath::Subtract(ActionValueEntry2Entry2,
								Runtime.At(Runtime.At(Runtime.At(AttackBounds7, Runtime.At(ActionValueEntry2, 11)),
											   AnimationTableEntry2),
									1));
							const GameValue AttackBounds8 = Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
							const GameValue AttackBounds8Entry =
								Runtime.At(Runtime.At(Runtime.At(AttackBounds8, Runtime.At(ActionValueEntry2, 11)),
											   AnimationTableEntry2),
									2);
							const GameValue AttackBounds9 = Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
							const GameValue AdjustedElement = IntMath::Subtract(AttackBounds8Entry,
								Runtime.At(Runtime.At(Runtime.At(AttackBounds9, Runtime.At(ActionValueEntry2, 11)),
											   AnimationTableEntry2),
									0));
							const GameValue AttackBounds10 = Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
							const GameValue AttackBounds10Entry =
								Runtime.At(Runtime.At(Runtime.At(AttackBounds10, Runtime.At(ActionValueEntry2, 11)),
											   AnimationTableEntry2),
									3);
							const GameValue AttackBounds11 = Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
							const GameValue AdjustedElement2 = IntMath::Subtract(AttackBounds10Entry,
								Runtime.At(Runtime.At(Runtime.At(AttackBounds11, Runtime.At(ActionValueEntry2, 11)),
											   AnimationTableEntry2),
									1));

							if (AnimationLibraryLogic::ClassifyCollision(Runtime,
									AdjustedWorldX,
									AdjustedWorldY,
									PoseValueEntry2,
									PoseValueEntry4,
									ResolveActorAttackStep3,
									ResolveActorAttackStep4,
									AdjustedElement,
									AdjustedElement2,
									4) < 3000)
							{
								if (Runtime.Field(Target, FieldId::StageDataActorType) == 14)
								{
									if (Index2 == 3 && Runtime.At(ActionValueEntry2, 15) == 0)
									{
										const GameValue ActionValueEntry2Entry3 = Runtime.At(ActionValueEntry2, 3);
										const GameValue ActionValueEntry2Entry4 = Runtime.At(ActionValueEntry2, 4);
										const GameValue WorldX2 = Runtime.Field(Target, FieldId::StageDataWorldX);
										const GameValue WorldY2 = Runtime.Field(Target, FieldId::StageDataWorldY);
										Runtime.SetAt(ActionValueEntry2,
											9,
											int16_t(int16_t(GameSessionLogic::FindIntersection(Runtime,
												ActionValueEntry2Entry3,
												ActionValueEntry2Entry4,
												WorldX2,
												IntMath::Add(
													WorldY2, DrawingContextLogic::PassThrough(Runtime, 30))))));
										Runtime.SetAt(ActionValueEntry2, 15, int16_t(1));
										Runtime.SetField(Self,
											FieldId::GameSessionHitRange,
											GameSessionLogic::IntersectionBounds(Runtime,
												AdjustedWorldX,
												AdjustedWorldY,
												PoseValueEntry2,
												PoseValueEntry4,
												ResolveActorAttackStep3,
												ResolveActorAttackStep4,
												AdjustedElement,
												AdjustedElement2));
										Runtime.SetField(Self,
											FieldId::GameSessionHitPoint,
											GameSessionLogic::RandomPointInBounds(
												Runtime, Runtime.Field(Self, FieldId::GameSessionHitRange)));
										const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
										Runtime.SetAt(Counters,
											81,
											int16_t(GameSessionLogic::ClampShort(Runtime,
												Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 81),
												1,
												0,
												1)));
										const GameValue Counter =
											Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 81);
										const GameValue HitPointEntry =
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0);
										const GameValue HitPointEntry2 =
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1);
										GameSessionLogic::ConfigureStageObject(Runtime,
											Self,
											Target,
											Counter,
											55,
											HitPointEntry,
											HitPointEntry2,
											Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
												FieldId::StageDataFacing),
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
									Runtime.SetAt(ActionValueEntry2, 0, int16_t(0));
									const GameValue ReactionOptions =
										Runtime.Field(Target, FieldId::BattleActorReactionOptions);
									Runtime.SetAt(ReactionOptions,
										Index2,
										int8_t(int8_t(IntMath::Subtract(Runtime.At(ReactionOptions, Index2), 1))));
									Runtime.SetField(Self,
										FieldId::GameSessionHitRange,
										GameSessionLogic::IntersectionBounds(Runtime,
											AdjustedWorldX,
											AdjustedWorldY,
											PoseValueEntry2,
											PoseValueEntry4,
											ResolveActorAttackStep3,
											ResolveActorAttackStep4,
											AdjustedElement,
											AdjustedElement2));
									Runtime.SetField(Self,
										FieldId::GameSessionHitPoint,
										GameSessionLogic::RandomPointInBounds(
											Runtime, Runtime.Field(Self, FieldId::GameSessionHitRange)));
									const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
									Runtime.SetAt(Counters,
										81,
										int16_t(GameSessionLogic::ClampShort(Runtime,
											Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 81),
											1,
											0,
											1)));
									const GameValue Counter =
										Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 81);
									const GameValue HitPointEntry =
										Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0);
									const GameValue HitPointEntry2 =
										Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1);
									GameSessionLogic::ConfigureStageObject(Runtime,
										Self,
										Target,
										Counter,
										55,
										HitPointEntry,
										HitPointEntry2,
										Runtime.Field(
											Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing),
										26,
										1,
										1,
										-1,
										0,
										1);
								}
							}
						}

						Index3 = IntMath::Add(Index3, 1);
					}
				}

				Index2 = IntMath::Add(Index2, 1);
			}

			return;
		}
		case 4:
		{
			for (GameValue Index2 = 0; Index2 < Runtime.Length(Runtime.Field(Target, FieldId::BattleActorActionValues));
				Index2 = IntMath::Add(Index2, 1))
			{
				if (Runtime.At(Runtime.Field(Target, FieldId::BattleActorActionValues), Index2) != 0)
				{
					for (GameValue Index3 = 0; Index3 <
						Runtime.Length(Runtime.At(Runtime.Field(Target, FieldId::BattleActorActionValues), Index2));
						Index3 = IntMath::Add(Index3, 1))
					{
						const GameValue ActionValueEntry = Runtime.At(
							Runtime.At(Runtime.Field(Target, FieldId::BattleActorActionValues), Index2), Index3);
						const GameValue ActionValueEntry2 = ActionValueEntry;

						if (Runtime.At(ActionValueEntry, 0) == 1 &&
							(Runtime.Field(Target, FieldId::StageDataActorType) == 12 && Index2 == 0 ||
								Runtime.Field(Target, FieldId::StageDataActorType) == 15))
						{
							const GameValue AnimationGroups =
								Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
							const GameValue AnimationTables =
								Runtime.At(AnimationGroups, Runtime.At(ActionValueEntry2, 11));
							const GameValue AnimationTable =
								Runtime.At(AnimationTables, Runtime.At(ActionValueEntry2, 7));
							const GameValue AnimationTableEntry2 =
								Runtime.At(Runtime.At(AnimationTable, Runtime.At(ActionValueEntry2, 6)), 1);
							GameValue Index4 = 0;

							while (true)
							{
								const GameValue ActionValues =
									Runtime.Field(Attacker, FieldId::BattleActorActionValues);

								if (Index4 >= Runtime.Length(Runtime.At(ActionValues,
												  Runtime.Field(Attacker, FieldId::StageDataVariantIndex))))
								{
									break;
								}
								else
								{
									const GameValue ActionValues2 =
										Runtime.Field(Attacker, FieldId::BattleActorActionValues);
									const GameValue VariantIndexEntry =
										Runtime.At(Runtime.At(ActionValues2,
													   Runtime.Field(Attacker, FieldId::StageDataVariantIndex)),
											Index4);

									if (Runtime.At(VariantIndexEntry, 0) == 1)
									{
										const GameValue AnimationGroups2 =
											Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
										const GameValue AnimationTables2 =
											Runtime.At(AnimationGroups2, Runtime.At(VariantIndexEntry, 11));
										const GameValue AnimationTable2 =
											Runtime.At(AnimationTables2, Runtime.At(VariantIndexEntry, 7));
										const GameValue AttackBounds8Entry = Runtime.At(
											Runtime.At(AnimationTable2, Runtime.At(VariantIndexEntry, 6)), 1);
										const GameValue AttackBounds6 =
											Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
										const GameValue AttackBounds10Entry = Runtime.At(
											Runtime.At(Runtime.At(AttackBounds6, Runtime.At(VariantIndexEntry, 11)),
												AttackBounds8Entry),
											2);
										const GameValue AttackBounds7 =
											Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
										const GameValue AdjustedElement = IntMath::Subtract(AttackBounds10Entry,
											Runtime.At(
												Runtime.At(Runtime.At(AttackBounds7, Runtime.At(VariantIndexEntry, 11)),
													AttackBounds8Entry),
												0));
										const GameValue AttackBounds8 =
											Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
										const GameValue AttackBounds8Entry2 = Runtime.At(
											Runtime.At(Runtime.At(AttackBounds8, Runtime.At(VariantIndexEntry, 11)),
												AttackBounds8Entry),
											3);
										const GameValue AttackBounds9 =
											Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
										const GameValue AdjustedElement2 = IntMath::Subtract(AttackBounds8Entry2,
											Runtime.At(
												Runtime.At(Runtime.At(AttackBounds9, Runtime.At(VariantIndexEntry, 11)),
													AttackBounds8Entry),
												1));
										const GameValue VariantIndexEntry2Entry = Runtime.At(VariantIndexEntry, 3);

										if (Runtime.At(VariantIndexEntry, 5) == 1)
										{
											const GameValue AttackBounds10 =
												Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
											CollectionItem3 = Runtime.At(
												Runtime.At(
													Runtime.At(AttackBounds10, Runtime.At(VariantIndexEntry, 11)),
													AttackBounds8Entry),
												0);
										}
										else
										{
											const GameValue AttackBounds10 =
												Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
											CollectionItem3 = IntMath::Subtract(0,
												Runtime.At(Runtime.At(Runtime.At(AttackBounds10,
																		  Runtime.At(VariantIndexEntry, 11)),
															   AttackBounds8Entry),
													2));
										}

										const GameValue AdjustedVariantIndexEntry2Entry =
											IntMath::Add(VariantIndexEntry2Entry, CollectionItem3);
										const GameValue VariantIndexEntry2Entry2 = Runtime.At(VariantIndexEntry, 4);
										const GameValue AttackBounds11 =
											Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
										const GameValue AdjustedVariantIndexEntry2Entry2 =
											IntMath::Subtract(VariantIndexEntry2Entry2,
												Runtime.At(Runtime.At(Runtime.At(AttackBounds11,
																		  Runtime.At(VariantIndexEntry, 11)),
															   AttackBounds8Entry),
													1));
										const GameValue ActionValueEntry2Entry = Runtime.At(ActionValueEntry2, 3);

										if (Runtime.At(ActionValueEntry2, 5) == 1)
										{
											const GameValue AttackBounds10 =
												Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
											CollectionItem4 = Runtime.At(
												Runtime.At(
													Runtime.At(AttackBounds10, Runtime.At(ActionValueEntry2, 11)),
													AnimationTableEntry2),
												0);
										}
										else
										{
											const GameValue AttackBounds10 =
												Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
											CollectionItem4 = IntMath::Subtract(0,
												Runtime.At(Runtime.At(Runtime.At(AttackBounds10,
																		  Runtime.At(ActionValueEntry2, 11)),
															   AnimationTableEntry2),
													2));
										}

										const GameValue ResolveActorAttackStep3 =
											IntMath::Add(ActionValueEntry2Entry, CollectionItem4);
										const GameValue ActionValueEntry2Entry2 = Runtime.At(ActionValueEntry2, 4);
										const GameValue AttackBounds =
											Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
										const GameValue ResolveActorAttackStep4 = IntMath::Subtract(
											ActionValueEntry2Entry2,
											Runtime.At(
												Runtime.At(Runtime.At(AttackBounds, Runtime.At(ActionValueEntry2, 11)),
													AnimationTableEntry2),
												1));
										const GameValue AttackBounds2 =
											Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
										const GameValue AttackBounds2Entry = Runtime.At(
											Runtime.At(Runtime.At(AttackBounds2, Runtime.At(ActionValueEntry2, 11)),
												AnimationTableEntry2),
											2);
										const GameValue AttackBounds3 =
											Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
										const GameValue AdjustedElement3 = IntMath::Subtract(AttackBounds2Entry,
											Runtime.At(
												Runtime.At(Runtime.At(AttackBounds3, Runtime.At(ActionValueEntry2, 11)),
													AnimationTableEntry2),
												0));
										const GameValue AttackBounds4 =
											Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
										const GameValue AttackBounds4Entry = Runtime.At(
											Runtime.At(Runtime.At(AttackBounds4, Runtime.At(ActionValueEntry2, 11)),
												AnimationTableEntry2),
											3);
										const GameValue AttackBounds5 =
											Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
										const GameValue AdjustedElement4 = IntMath::Subtract(AttackBounds4Entry,
											Runtime.At(
												Runtime.At(Runtime.At(AttackBounds5, Runtime.At(ActionValueEntry2, 11)),
													AnimationTableEntry2),
												1));

										if (AnimationLibraryLogic::ClassifyCollision(Runtime,
												AdjustedVariantIndexEntry2Entry,
												AdjustedVariantIndexEntry2Entry2,
												AdjustedElement,
												AdjustedElement2,
												ResolveActorAttackStep3,
												ResolveActorAttackStep4,
												AdjustedElement3,
												AdjustedElement4,
												4) < 3000)
										{
											Runtime.SetAt(ActionValueEntry2, 0, int16_t(0));
											const GameValue ReactionOptions =
												Runtime.Field(Target, FieldId::BattleActorReactionOptions);
											Runtime.SetAt(ReactionOptions,
												Index2,
												int8_t(
													int8_t(IntMath::Subtract(Runtime.At(ReactionOptions, Index2), 1))));
											Runtime.SetField(Self,
												FieldId::GameSessionHitRange,
												GameSessionLogic::IntersectionBounds(Runtime,
													AdjustedVariantIndexEntry2Entry,
													AdjustedVariantIndexEntry2Entry2,
													AdjustedElement,
													AdjustedElement2,
													ResolveActorAttackStep3,
													ResolveActorAttackStep4,
													AdjustedElement3,
													AdjustedElement4));
											Runtime.SetField(Self,
												FieldId::GameSessionHitPoint,
												GameSessionLogic::RandomPointInBounds(
													Runtime, Runtime.Field(Self, FieldId::GameSessionHitRange)));
											const GameValue Counters =
												Runtime.Field(Self, FieldId::SessionTablesCounters);
											Runtime.SetAt(Counters,
												81,
												int16_t(GameSessionLogic::ClampShort(Runtime,
													Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 81),
													1,
													0,
													1)));
											const GameValue Counter =
												Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 81);
											const GameValue HitPointEntry =
												Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 0);
											const GameValue HitPointEntry2 =
												Runtime.At(Runtime.Field(Self, FieldId::GameSessionHitPoint), 1);
											GameSessionLogic::ConfigureStageObject(Runtime,
												Self,
												Target,
												Counter,
												55,
												HitPointEntry,
												HitPointEntry2,
												Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
													FieldId::StageDataFacing),
												26,
												1,
												1,
												-1,
												0,
												1);
										}
									}

									Index4 = IntMath::Add(Index4, 1);
								}
							}
						}
					}
				}
			}

			return;
		}
		default:
		{
			return;
		}
	}
}

bool GameSessionLogic::RunActorScript(Engine& Runtime, GameValue Self, GameValue Actor, GameValue Target)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ActorType = Runtime.Field(Actor, FieldId::StageDataActorType);
	const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue AnimationTables = Runtime.At(AnimationGroups, Runtime.Field(Actor, FieldId::StageDataModelIndex));
	const GameValue FrameCount =
		Runtime.Length(Runtime.At(AnimationTables, Runtime.At(Runtime.Field(Actor, FieldId::StageDataActionState), 0)));

	if (IntMath::Subtract(Runtime.Field(Actor, FieldId::StageDataScriptDelay), 1) >= 0)
	{
		Runtime.SetField(Actor,
			FieldId::StageDataScriptDelay,
			IntMath::Subtract(Runtime.Field(Actor, FieldId::StageDataScriptDelay), 1));
		return true;
	}

	if (Runtime.Field(Actor, FieldId::StageDataRestartAction) == 0 &&
		Runtime.Field(Actor, FieldId::StageDataAnimationFinished) == 0)
	{
		const GameValue AnimationGroups2 = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
		const GameValue AnimationTables2 =
			Runtime.At(AnimationGroups2, Runtime.Field(Actor, FieldId::StageDataModelIndex));
		const GameValue AnimationTable =
			Runtime.At(AnimationTables2, Runtime.At(Runtime.Field(Actor, FieldId::StageDataActionState), 0));

		if (Runtime.At(Runtime.At(AnimationTable, IntMath::Subtract(FrameCount, 1)), 0) > 0)
		{
			return true;
		}
	}

	if (Runtime.At(Runtime.Field(Actor, FieldId::StageDataStateHistory), 0) >= 0)
	{
		ActorScript Script(Runtime, Self, Actor, Target, ActorType);

		if (!Script.Run())
		{
			return true;
		}
	}

	Runtime.SetField(Actor, FieldId::StageDataRestartAction, 0);
	return true;
}
