#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

void GameSessionLogic::ApplyHeroStats(Engine& Runtime, GameValue Self, GameValue HeroStats, GameValue ExperienceGain)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue LevelThreshold = GameSessionLogic::ExperienceForNextLevel(
		Runtime, Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorProgressValues), 0));
	Runtime.SetAt(Runtime.Field(HeroStats, FieldId::BattleActorHudValues), 1, LevelThreshold);
	GameValue Matches = 0;
	const GameValue ProgressValueEntry = Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorProgressValues), 0);

	if (ProgressValueEntry >= Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorProgressValues), 1))
	{
		return;
	}

	if (ExperienceGain > 0)
	{
		if (ExperienceGain > RewardRules::ExperiencePerGrant)
		{
			ExperienceGain = RewardRules::ExperiencePerGrant;
		}

		Runtime.SetField(
			Self, FieldId::GameSessionModelPlacement, AnimationLibraryLogic::ReadPoseBounds(Runtime, Self, HeroStats));
		const GameValue ModelPlacementEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 0);
		const GameValue ModelPlacementEntry2 = IntMath::Add(ModelPlacementEntry,
			IntMath::ShiftRight(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2), 1));
		const GameValue TotalModelPlacementEntry2 = IntMath::Add(ModelPlacementEntry2,
			IntMath::Multiply(
				DrawingContextLogic::RandomRemainder(Runtime, RandomRules::GameSessionApplyHeroStatsVariation), 12));
		const GameValue ModelPlacementEntry3 =
			IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1), 10);
		GameSessionLogic::SpawnActorEffect(Runtime,
			Self,
			HeroStats,
			1,
			ExperienceGain,
			TotalModelPlacementEntry2,
			IntMath::Add(ModelPlacementEntry3,
				IntMath::Multiply(
					DrawingContextLogic::RandomRemainder(Runtime, RandomRules::GameSessionApplyHeroStatsVariation),
					6)));
		const GameValue HudValues = Runtime.Field(HeroStats, FieldId::BattleActorHudValues);
		Runtime.SetAt(HudValues, 0, IntMath::Add(Runtime.At(HudValues, 0), ExperienceGain));

		if (Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorHudValues), 0) >= LevelThreshold)
		{
			const GameValue ProgressValues = Runtime.Field(HeroStats, FieldId::BattleActorProgressValues);
			Runtime.SetAt(
				ProgressValues, 2, Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorProgressValues), 0));
			const GameValue Health = Runtime.Field(HeroStats, FieldId::BattleActorHealth);
			Runtime.SetAt(Health, 2, Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorHealth), 1));
			const GameValue Energy = Runtime.Field(HeroStats, FieldId::BattleActorEnergy);
			Runtime.SetAt(Energy, 2, Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorEnergy), 1));
			const GameValue HitValues = Runtime.Field(HeroStats, FieldId::BattleActorHitValues);
			Runtime.SetAt(HitValues, 2, Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorHitValues), 0));
			const GameValue AttackValues = Runtime.Field(HeroStats, FieldId::BattleActorAttackValues);
			Runtime.SetAt(AttackValues, 2, Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorAttackValues), 0));
		}

		while (Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorHudValues), 0) >= LevelThreshold)
		{
			const GameValue HudValues2 = Runtime.Field(HeroStats, FieldId::BattleActorHudValues);
			Runtime.SetAt(HudValues2, 0, IntMath::Subtract(Runtime.At(HudValues2, 0), LevelThreshold));
			const GameValue ProgressValueEntry2 =
				Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorProgressValues), 0);

			if (ProgressValueEntry2 < Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorProgressValues), 1))
			{
				const GameValue ProgressValues = Runtime.Field(HeroStats, FieldId::BattleActorProgressValues);
				Runtime.SetAt(ProgressValues, 0, IntMath::Add(Runtime.At(ProgressValues, 0), 1));
				const GameValue HudValues3 = Runtime.Field(HeroStats, FieldId::BattleActorHudValues);
				Runtime.SetAt(HudValues3,
					1,
					GameSessionLogic::ExperienceForNextLevel(
						Runtime, Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorProgressValues), 0)));
				Matches = 1;
				LevelThreshold = GameSessionLogic::ExperienceForNextLevel(
					Runtime, Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorProgressValues), 0));
				const GameValue Health = Runtime.Field(HeroStats, FieldId::BattleActorHealth);
				Runtime.SetAt(Health, 1, IntMath::Add(Runtime.At(Health, 1), GrowthRules::HealthPerLevel));
				const GameValue Energy = Runtime.Field(HeroStats, FieldId::BattleActorEnergy);
				Runtime.SetAt(Energy, 1, IntMath::Add(Runtime.At(Energy, 1), GrowthRules::EnergyPerLevel));
				const GameValue HitValues = Runtime.Field(HeroStats, FieldId::BattleActorHitValues);
				const GameValue HitValueEntry = Runtime.At(HitValues, 0);
				Runtime.SetAt(HitValues,
					0,
					IntMath::Add(HitValueEntry,
						IntMath::Add(2,
							Runtime.Divide(
								Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorProgressValues), 0), 12))));
				const GameValue AttackValues = Runtime.Field(HeroStats, FieldId::BattleActorAttackValues);
				const GameValue AttackValueEntry = Runtime.At(AttackValues, 0);
				Runtime.SetAt(AttackValues,
					0,
					IntMath::Add(AttackValueEntry,
						IntMath::Add(2,
							Runtime.Divide(
								Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorProgressValues), 0), 6))));

				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 0) != 0)
				{
					continue;
				}

				GameSessionLogic::TriggerEvent(Runtime, Self, 92);
				continue;
			}
		}
	}

	if (Matches == 0)
	{
		return;
	}

	const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		Hero,
		0,
		54,
		0,
		0,
		Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing),
		26,
		1,
		1,
		-1,
		1,
		1);
	const GameValue Health2 = Runtime.Field(HeroStats, FieldId::BattleActorHealth);
	Runtime.SetAt(Health2, 0, Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorHealth), 1));
	const GameValue Energy2 = Runtime.Field(HeroStats, FieldId::BattleActorEnergy);
	Runtime.SetAt(Energy2, 0, Runtime.At(Runtime.Field(HeroStats, FieldId::BattleActorEnergy), 1));
	const GameValue ApplyHeroStatsRows = Runtime.Array(Kind::ArrayOfObject, 6);
	Runtime.Fill(ApplyHeroStatsRows,
		0,
		{Runtime.LoadTable(GameTables::GameSessionApplyHeroStatsRow),
			Runtime.LoadTable(GameTables::GameSessionApplyHeroStatsRow2),
			Runtime.LoadTable(GameTables::GameSessionApplyHeroStatsRow3),
			Runtime.LoadTable(GameTables::GameSessionApplyHeroStatsRow4),
			Runtime.LoadTable(GameTables::GameSessionApplyHeroStatsRow5),
			Runtime.LoadTable(GameTables::GameSessionApplyHeroStatsRow6)});

	for (GameValue Index2 = 0; Index2 < Runtime.Length(ApplyHeroStatsRows); Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue HeroEntry = Runtime.At(
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorProgressValues), 0);

		if (HeroEntry >= Runtime.At(Runtime.At(ApplyHeroStatsRows, Index2), 0))
		{
			for (GameValue Index3 = 1; Index3 < Runtime.Length(Runtime.At(ApplyHeroStatsRows, Index2));
				Index3 = IntMath::Add(Index3, 1))
			{
				const GameValue ApplyHeroStatsRows2Entry = Runtime.At(Runtime.At(ApplyHeroStatsRows, Index2), Index3);

				if (DrawingContextLogic::FindByte(
						Runtime, ApplyHeroStatsRows2Entry, Runtime.Field(Self, FieldId::SessionTablesStatChanges)) < 0)
				{
					const GameValue StatChanges = Runtime.Field(Self, FieldId::SessionTablesStatChanges);
					Runtime.SetField(Self,
						FieldId::SessionTablesStatChanges,
						GameSessionLogic::InsertByte(Runtime,
							Self,
							StatChanges,
							Runtime.At(Runtime.At(ApplyHeroStatsRows, Index2), Index3),
							1,
							0));
					Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 23, 1);
				}
			}
		}
	}
}

void GameSessionLogic::CheckHeroStatus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 1) != 0)
	{
		Runtime.SetAt(
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 1, int8_t(0));
		Runtime.SetAt(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth), 0, 0);
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 58, int16_t(1));
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 59, int16_t(3));
		Runtime.SetField(Self, FieldId::SessionTablesTickMilliseconds, 300);
		GameSessionLogic::ConfigureMapObject(Runtime, Self);
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 58) != 0)
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 58) == 1)
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 59) <= 0)
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 58, int16_t(2));
				GameSessionLogic::SetTransition(Runtime, Self, 0, 4, 1);
			}
			else
			{
				const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
				Runtime.SetAt(Counters, 59, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters, 59), 1))));
			}
		}
		else
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 58) == 2)
			{
				if (GameSessionLogic::TickOverlay(Runtime, Self) != 0 &&
					Runtime.At(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 5) == 1)
				{
					Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 58, int16_t(3));
					Runtime.SetField(Self, FieldId::SessionTablesTickMilliseconds, 80);
					GameSessionLogic::PlayMusic(Runtime, Self, 9, 1);
					GameSessionLogic::SetTransition(Runtime, Self, 4, 5, 1);
				}
			}
			else
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 58) == 3 &&
					GameSessionLogic::TickOverlay(Runtime, Self) != 0 &&
					Runtime.At(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 5) == 1)
				{
					GameSessionLogic::ConfigureMapObject(Runtime, Self);
					Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 58, int16_t(0));
					Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 61, int16_t(0));
					Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 76, int16_t(0));
					Runtime.SetField(Self, FieldId::SessionTablesTickMilliseconds, 80);
					DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
					DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 19);
					Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 1);

					if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), 8) > 0)
					{
						Runtime.SetField(Self, FieldId::GameSessionDialogState, 1);
					}
					else
					{
						Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
						const GameValue RewardRowEntry =
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesRewardRows), 0), 3);

						if (RewardRowEntry >=
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesRewardRows), 0), 2))
						{
							GameSessionLogic::GrantBonus(Runtime, Self, 3);
						}
					}
				}
			}
		}
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 58) <= 0)
	{
		return;
	}

	Runtime.SetAt(
		Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataActionState), 0, int8_t(5));
	Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFrameIndex, 0);
}

void GameSessionLogic::UpdateHero(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeIndex) < 4)
	{
		const GameValue HudValues = Runtime.Field(Self, FieldId::SessionTablesHudValues);
		const GameValue HeroEntry4 = Runtime.At(HudValues,
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory));
		const GameValue Hero15 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex);

		if (HeroEntry4 >=
			GameSessionLogic::ScaleByColor(Runtime,
				Self,
				Hero15,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeIndex)))
		{
			const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
			Runtime.SetAt(Counters,
				23,
				int16_t(int16_t(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeIndex))));
			const GameValue UpgradeRows2 = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
			const GameValue HeroEntry5 = Runtime.At(UpgradeRows2,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory));
			Runtime.SetAt(HeroEntry5, 2, int8_t(int8_t(IntMath::Add(Runtime.At(HeroEntry5, 2), 1))));
			const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
			const GameValue UpgradeRows3 = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
			Runtime.SetField(Hero,
				FieldId::BattleActorUpgradeIndex,
				Runtime.At(Runtime.At(UpgradeRows3,
							   Runtime.Field(
								   Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory)),
					2));
			const GameValue HudValues2 = Runtime.Field(Self, FieldId::SessionTablesHudValues);
			Runtime.SetAt(HudValues2,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory),
				0);
			const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
			GameSessionLogic::ConfigureStageObject(Runtime,
				Self,
				Hero2,
				0,
				54,
				0,
				0,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing),
				26,
				1,
				1,
				-1,
				1,
				1);
			GameSessionLogic::TriggerEvent(Runtime, Self, 93);
			GameSessionLogic::ConfigureMapObject(Runtime, Self);
		}
	}

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataHitModifiers));
		Index = IntMath::Add(Index, 1))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataHitModifiers), Index, 0);
	}

	for (GameValue Index2 = 0; Index2 < 3; Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue UpgradeRows2 = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
		const GameValue HeroEntry5 = Runtime.At(UpgradeRows2,
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory));

		if (Runtime.At(HeroEntry5, IntMath::Add(3, IntMath::ShiftLeft(Index2, 1))) > 0)
		{
			const GameValue HitModifiers = Runtime.Field(Self, FieldId::ProgressDataHitModifiers);
			const GameValue UpgradeRows3 = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
			const GameValue HeroEntry6 = Runtime.At(UpgradeRows3,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory));
			const GameValue UpdateHeroStep = Runtime.Divide(
				Runtime.At(HeroEntry6, IntMath::Add(IntMath::Add(3, IntMath::ShiftLeft(Index2, 1)), 1)), 3);
			const GameValue HitModifierEntry = Runtime.At(HitModifiers, UpdateHeroStep);
			const GameValue DialogEvents = Runtime.Field(Self, FieldId::ProgressDataDialogEvents);
			const GameValue UpgradeRows = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
			const GameValue HeroEntry7 = Runtime.At(UpgradeRows,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory));
			Runtime.SetAt(HitModifiers,
				UpdateHeroStep,
				IntMath::Add(HitModifierEntry,
					Runtime.At(
						Runtime.At(DialogEvents,
							Runtime.At(HeroEntry7, IntMath::Add(IntMath::Add(3, IntMath::ShiftLeft(Index2, 1)), 1))),
						1)));
		}
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) != 0)
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) > 0)
		{
			const GameValue MapObjects = Runtime.Field(Self, FieldId::ProgressDataMapObjects);

			if ((Runtime.At(
					 Runtime.At(MapObjects, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0)),
					 3) >= 57) &&
				(Runtime.Field(Self, FieldId::GameSessionMenuOpen) == 0))
			{
				if (Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) == 6 ||
					Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) == 14 ||
					Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) == 19)
				{
					if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 51) > 0)
					{
						const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
						Runtime.SetAt(Counters, 51, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters, 51), 1))));
					}
					else
					{
						if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 51) == 0)
						{
							Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 51, int16_t(-1));
							DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
							DrawingContextLogic::PushByteState(
								Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
							Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
							Runtime.SetField(Self, FieldId::ProgressDataItemEnabled, 1);
							GameSessionLogic::SetKeyState(Runtime, Self, 55, 0);
							GameSessionLogic::SetKeyState(Runtime, Self, 57, 0);
							GameSessionLogic::SetTransition(Runtime, Self, 2, 16, 2);
							Runtime.SetField(Self, FieldId::AnimationLibrarySelectedStage, 1);
						}
					}
				}

				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 6) > 0)
				{
					const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
					Runtime.SetAt(Counters, 6, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters, 6), 1))));
				}

				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesDefeatOptions), 0) > 0)
				{
					const GameValue DefeatOptions = Runtime.Field(Self, FieldId::SessionTablesDefeatOptions);
					Runtime.SetAt(DefeatOptions, 0, IntMath::Subtract(Runtime.At(DefeatOptions, 0), 1));

					if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesDefeatOptions), 0) == 0)
					{
						const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
						const GameValue Matches =
							Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90) != 1;
						const GameValue BranchCode = 19;
						const GameValue UpdateHeroStep3 = Matches == 0 ? 81 : 80;
						GameSessionLogic::ConfigureStageObject(Runtime,
							Self,
							Hero,
							BranchCode,
							UpdateHeroStep3,
							0,
							0,
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing),
							26,
							1,
							0,
							-1,
							1,
							0);
					}
				}
				else
				{
					const GameValue HeroEntry = Runtime.At(
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorCombatValues),
						0);

					if (HeroEntry < Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
												   FieldId::BattleActorCombatValues),
										1))
					{
						const GameValue Hero8 = Runtime.Field(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorCombatValues);
						Runtime.SetAt(Hero8, 0, int16_t(int16_t(IntMath::Add(Runtime.At(Hero8, 0), 1))));
					}
				}

				if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth),
						0) > 0)
				{
					const GameValue HeroEntry = Runtime.At(
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth), 0);

					if (HeroEntry <=
						Runtime.Divide(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
													  FieldId::BattleActorHealth),
										   1),
							4))
					{
						const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
						Runtime.SetAt(Counters, 69, int16_t(int16_t(GameSessionLogic::FindHealingItem(Runtime, Self))));

						if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 61) == 0 &&
							Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 69) >= 0)
						{
							const GameValue ArrowModel = Runtime.Field(Self, FieldId::GameSessionArrowModel);
							GameSessionLogic::ConfigureStageObject(Runtime,
								Self,
								ArrowModel,
								6,
								IntMath::Add(56,
									IntMath::Subtract(
										Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 69), 12)),
								0,
								0,
								1,
								28,
								1,
								1,
								-1,
								1,
								1);
							Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 61, int16_t(1));
						}
					}
				}

				if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth),
						0) > 0)
				{
					const GameValue HeroEntry = Runtime.At(
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy), 0);

					if (HeroEntry <=
						Runtime.Divide(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
													  FieldId::BattleActorEnergy),
										   1),
							5))
					{
						const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
						Runtime.SetAt(Counters, 75, int16_t(int16_t(GameSessionLogic::FindManaItem(Runtime, Self))));

						if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 76) == 0 &&
							Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 75) >= 0)
						{
							const GameValue ArrowModel = Runtime.Field(Self, FieldId::GameSessionArrowModel);
							GameSessionLogic::ConfigureStageObject(Runtime,
								Self,
								ArrowModel,
								8,
								IntMath::Add(63,
									IntMath::Subtract(
										Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 75), 15)),
								0,
								0,
								1,
								28,
								1,
								1,
								-1,
								1,
								1);
							Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 76, int16_t(1));
						}
					}
				}

				const GameValue Hero9 =
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);

				if (Runtime.At(Runtime.At(Runtime.At(Hero9,
											  Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
												  FieldId::StageDataVariantIndex)),
								   0),
						0) == 1)
				{
					if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 6) == 0 &&
						Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) != 0)
					{
						const GameValue Energy =
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy);
						const GameValue EnergyEntry = Runtime.At(Energy, 0);
						const GameValue HeroAttributes = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);
						Runtime.SetAt(Energy,
							0,
							IntMath::Subtract(EnergyEntry,
								GameSessionLogic::TierBonus(Runtime,
									Runtime.At(Runtime.At(HeroAttributes,
												   Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
													   FieldId::StageDataVariantIndex)),
										12))));
					}

					const GameValue HeroEntry = Runtime.At(
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy), 0);
					const GameValue HeroAttributes2 = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);

					if (HeroEntry < GameSessionLogic::TierBonus(Runtime,
										Runtime.At(Runtime.At(HeroAttributes2,
													   Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														   FieldId::StageDataVariantIndex)),
											12)))
					{
						const GameValue Hero10 = Runtime.Field(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);
						Runtime.SetAt(Runtime.At(Runtime.At(Hero10,
													 Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														 FieldId::StageDataVariantIndex)),
										  0),
							0,
							int16_t(0));
						const GameValue Hero11 = Runtime.Field(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorReactionOptions);
						const GameValue Hero15 = Runtime.Field(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex);
						Runtime.SetAt(Hero11, Hero15, int8_t(int8_t(IntMath::Subtract(Runtime.At(Hero11, Hero15), 1))));
						const GameValue HeroAttributes = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);

						if (Runtime.At(Runtime.At(HeroAttributes,
										   Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
											   FieldId::StageDataVariantIndex)),
								4) == 2)
						{
							const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
							const GameValue ActionScriptEntry =
								Runtime.At(Runtime.Field(Self, FieldId::SessionTablesActionScripts), 0);
							const GameValue HeroEntry8 = Runtime.At(ActionScriptEntry,
								Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
											   FieldId::StageDataStateHistory),
									0));
							const GameValue HeroEntry9 = Runtime.At(HeroEntry8,
								IntMath::Add(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
												 FieldId::StageDataScriptOffset),
									1));
							const GameValue ActionScriptEntry2 =
								Runtime.At(Runtime.Field(Self, FieldId::SessionTablesActionScripts), 0);
							const GameValue HeroEntry10 = Runtime.At(ActionScriptEntry2,
								Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
											   FieldId::StageDataStateHistory),
									0));
							GameSessionLogic::SetObjectAction(Runtime,
								Self,
								Hero,
								HeroEntry9,
								Runtime.At(HeroEntry10,
									IntMath::Add(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
													 FieldId::StageDataScriptOffset),
										2)));
							const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
							Runtime.SetField(Hero2,
								FieldId::StageDataScriptOffset,
								IntMath::Add(Runtime.Field(Hero2, FieldId::StageDataScriptOffset), 3));
						}

						GameSessionLogic::SetKeyState(Runtime, Self, 55, 0);
						GameSessionLogic::SetKeyState(Runtime, Self, 57, 0);
					}
				}
				else
				{
					const GameValue HeroUpdateValues = Runtime.Field(Self, FieldId::SessionTablesHeroUpdateValues);
					const GameValue UpdateHeroStep4 = IntMath::Subtract(Runtime.At(HeroUpdateValues, 0), 1);
					Runtime.SetAt(HeroUpdateValues, 0, UpdateHeroStep4);

					if (UpdateHeroStep4 <= 0)
					{
						const GameValue HeroUpdateValues2 = Runtime.Field(Self, FieldId::SessionTablesHeroUpdateValues);
						Runtime.SetAt(HeroUpdateValues2,
							0,
							Runtime.At(Runtime.Field(Self, FieldId::SessionTablesHeroUpdateValues), 1));
						const GameValue Energy =
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy);
						Runtime.SetAt(Energy, 0, IntMath::Add(Runtime.At(Energy, 0), 1));
						const GameValue HeroEntry = Runtime.At(
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy),
							0);

						if (HeroEntry >= Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														FieldId::BattleActorEnergy),
											 1))
						{
							const GameValue Energy2 = Runtime.Field(
								Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy);
							Runtime.SetAt(Energy2,
								0,
								Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
											   FieldId::BattleActorEnergy),
									1));
						}
					}
				}
			}
		}
	}
	else
	{
		if (Runtime.Field(Self, FieldId::GameSessionMenuOpen) == 0)
		{
			if (Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) == 6 ||
				Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) == 14 ||
				Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) == 19)
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 51) > 0)
				{
					const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
					Runtime.SetAt(Counters, 51, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters, 51), 1))));
				}
				else
				{
					if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 51) == 0)
					{
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 51, int16_t(-1));
						DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
						DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
						Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
						Runtime.SetField(Self, FieldId::ProgressDataItemEnabled, 1);
						GameSessionLogic::SetKeyState(Runtime, Self, 55, 0);
						GameSessionLogic::SetKeyState(Runtime, Self, 57, 0);
						GameSessionLogic::SetTransition(Runtime, Self, 2, 16, 2);
						Runtime.SetField(Self, FieldId::AnimationLibrarySelectedStage, 1);
					}
				}
			}

			if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 6) > 0)
			{
				const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
				Runtime.SetAt(Counters, 6, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters, 6), 1))));
			}

			if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesDefeatOptions), 0) > 0)
			{
				const GameValue DefeatOptions = Runtime.Field(Self, FieldId::SessionTablesDefeatOptions);
				Runtime.SetAt(DefeatOptions, 0, IntMath::Subtract(Runtime.At(DefeatOptions, 0), 1));

				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesDefeatOptions), 0) == 0)
				{
					const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
					const GameValue Matches = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90) != 1;
					const GameValue BranchCode = 19;
					const GameValue UpdateHeroStep3 = Matches == 0 ? 81 : 80;
					GameSessionLogic::ConfigureStageObject(Runtime,
						Self,
						Hero,
						BranchCode,
						UpdateHeroStep3,
						0,
						0,
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing),
						26,
						1,
						0,
						-1,
						1,
						0);
				}
			}
			else
			{
				const GameValue HeroEntry = Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorCombatValues), 0);

				if (HeroEntry < Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
											   FieldId::BattleActorCombatValues),
									1))
				{
					const GameValue Hero8 =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorCombatValues);
					Runtime.SetAt(Hero8, 0, int16_t(int16_t(IntMath::Add(Runtime.At(Hero8, 0), 1))));
				}
			}

			if (Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth), 0) > 0)
			{
				const GameValue HeroEntry = Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth), 0);

				if (HeroEntry <= Runtime.Divide(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
															   FieldId::BattleActorHealth),
													1),
									 4))
				{
					const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
					Runtime.SetAt(Counters, 69, int16_t(int16_t(GameSessionLogic::FindHealingItem(Runtime, Self))));

					if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 61) == 0 &&
						Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 69) >= 0)
					{
						const GameValue ArrowModel = Runtime.Field(Self, FieldId::GameSessionArrowModel);
						GameSessionLogic::ConfigureStageObject(Runtime,
							Self,
							ArrowModel,
							6,
							IntMath::Add(56,
								IntMath::Subtract(
									Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 69), 12)),
							0,
							0,
							1,
							28,
							1,
							1,
							-1,
							1,
							1);
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 61, int16_t(1));
					}
				}
			}

			if (Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth), 0) > 0)
			{
				const GameValue HeroEntry = Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy), 0);

				if (HeroEntry <= Runtime.Divide(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
															   FieldId::BattleActorEnergy),
													1),
									 5))
				{
					const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
					Runtime.SetAt(Counters, 75, int16_t(int16_t(GameSessionLogic::FindManaItem(Runtime, Self))));

					if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 76) == 0 &&
						Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 75) >= 0)
					{
						const GameValue ArrowModel = Runtime.Field(Self, FieldId::GameSessionArrowModel);
						GameSessionLogic::ConfigureStageObject(Runtime,
							Self,
							ArrowModel,
							8,
							IntMath::Add(63,
								IntMath::Subtract(
									Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 75), 15)),
							0,
							0,
							1,
							28,
							1,
							1,
							-1,
							1,
							1);
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 76, int16_t(1));
					}
				}
			}

			const GameValue Hero9 =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);

			if (Runtime.At(Runtime.At(Runtime.At(Hero9,
										  Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
											  FieldId::StageDataVariantIndex)),
							   0),
					0) == 1)
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 6) == 0 &&
					Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) != 0)
				{
					const GameValue Energy =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy);
					const GameValue EnergyEntry = Runtime.At(Energy, 0);
					const GameValue HeroAttributes = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);
					Runtime.SetAt(Energy,
						0,
						IntMath::Subtract(EnergyEntry,
							GameSessionLogic::TierBonus(Runtime,
								Runtime.At(Runtime.At(HeroAttributes,
											   Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
												   FieldId::StageDataVariantIndex)),
									12))));
				}

				const GameValue HeroEntry = Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy), 0);
				const GameValue HeroAttributes2 = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);

				if (HeroEntry < GameSessionLogic::TierBonus(Runtime,
									Runtime.At(Runtime.At(HeroAttributes2,
												   Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
													   FieldId::StageDataVariantIndex)),
										12)))
				{
					const GameValue Hero10 =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);
					Runtime.SetAt(Runtime.At(Runtime.At(Hero10,
												 Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
													 FieldId::StageDataVariantIndex)),
									  0),
						0,
						int16_t(0));
					const GameValue Hero11 = Runtime.Field(
						Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorReactionOptions);
					const GameValue Hero15 =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex);
					Runtime.SetAt(Hero11, Hero15, int8_t(int8_t(IntMath::Subtract(Runtime.At(Hero11, Hero15), 1))));
					const GameValue HeroAttributes = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);

					if (Runtime.At(Runtime.At(HeroAttributes,
									   Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
										   FieldId::StageDataVariantIndex)),
							4) == 2)
					{
						const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
						const GameValue ActionScriptEntry =
							Runtime.At(Runtime.Field(Self, FieldId::SessionTablesActionScripts), 0);
						const GameValue HeroEntry8 = Runtime.At(ActionScriptEntry,
							Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
										   FieldId::StageDataStateHistory),
								0));
						const GameValue HeroEntry9 = Runtime.At(HeroEntry8,
							IntMath::Add(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
											 FieldId::StageDataScriptOffset),
								1));
						const GameValue ActionScriptEntry2 =
							Runtime.At(Runtime.Field(Self, FieldId::SessionTablesActionScripts), 0);
						const GameValue HeroEntry10 = Runtime.At(ActionScriptEntry2,
							Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
										   FieldId::StageDataStateHistory),
								0));
						GameSessionLogic::SetObjectAction(Runtime,
							Self,
							Hero,
							HeroEntry9,
							Runtime.At(HeroEntry10,
								IntMath::Add(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
												 FieldId::StageDataScriptOffset),
									2)));
						const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
						Runtime.SetField(Hero2,
							FieldId::StageDataScriptOffset,
							IntMath::Add(Runtime.Field(Hero2, FieldId::StageDataScriptOffset), 3));
					}

					GameSessionLogic::SetKeyState(Runtime, Self, 55, 0);
					GameSessionLogic::SetKeyState(Runtime, Self, 57, 0);
				}
			}
			else
			{
				const GameValue HeroUpdateValues = Runtime.Field(Self, FieldId::SessionTablesHeroUpdateValues);
				const GameValue UpdateHeroStep4 = IntMath::Subtract(Runtime.At(HeroUpdateValues, 0), 1);
				Runtime.SetAt(HeroUpdateValues, 0, UpdateHeroStep4);

				if (UpdateHeroStep4 <= 0)
				{
					const GameValue HeroUpdateValues2 = Runtime.Field(Self, FieldId::SessionTablesHeroUpdateValues);
					Runtime.SetAt(HeroUpdateValues2,
						0,
						Runtime.At(Runtime.Field(Self, FieldId::SessionTablesHeroUpdateValues), 1));
					const GameValue Energy =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy);
					Runtime.SetAt(Energy, 0, IntMath::Add(Runtime.At(Energy, 0), 1));
					const GameValue HeroEntry = Runtime.At(
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy), 0);

					if (HeroEntry >= Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
													FieldId::BattleActorEnergy),
										 1))
					{
						const GameValue Energy2 =
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy);
						Runtime.SetAt(Energy2,
							0,
							Runtime.At(Runtime.Field(
										   Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy),
								1));
					}
				}
			}
		}
	}

	const GameValue Hero12 =
		Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorAttackValues);
	const GameValue HeroEntry2 =
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorAttackValues), 0);
	const GameValue EnchantmentValues = Runtime.Field(Self, FieldId::SessionTablesEnchantmentValues);
	const GameValue HeroEntry11 = Runtime.At(EnchantmentValues,
		Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory));
	const GameValue EquipmentBonuses = Runtime.Field(Self, FieldId::SessionTablesEquipmentBonuses);
	Runtime.SetAt(Hero12,
		1,
		IntMath::Add(HeroEntry2,
			Runtime.Divide(IntMath::Multiply(HeroEntry11,
							   Runtime.At(EquipmentBonuses,
								   Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
									   FieldId::BattleActorUpgradeIndex))),
				100)));

	if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorAttackValues), 1) >=
		500)
	{
		GameSessionLogic::TriggerEvent(Runtime, Self, 71);
	}

	const GameValue Hero13 =
		Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHitValues);
	const GameValue HeroEntry3 =
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHitValues), 0);
	Runtime.SetAt(Hero13,
		1,
		Runtime.Divide(IntMath::Multiply(HeroEntry3,
						   IntMath::Add(100, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHitModifiers), 2))),
			100));

	if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy), 1) >= 300)
	{
		GameSessionLogic::TriggerEvent(Runtime, Self, 73);
	}

	if (Runtime.At(
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorProgressValues), 0) >= 70)
	{
		GameSessionLogic::TriggerEvent(Runtime, Self, 113);
	}

	if (Runtime.At(
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorProgressValues), 0) >= 45)
	{
		GameSessionLogic::TriggerEvent(Runtime, Self, 106);
		GameSessionLogic::TriggerEvent(Runtime, Self, 108);
	}

	if (Runtime.At(
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorProgressValues), 0) >= 20)
	{
		GameSessionLogic::TriggerEvent(Runtime, Self, 83);
	}

	if (Runtime.At(
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorProgressValues), 0) >= 15)
	{
		GameSessionLogic::TriggerEvent(Runtime, Self, 100);
	}

	if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet), 0) >= 30000)
	{
		GameSessionLogic::TriggerEvent(Runtime, Self, 86);
	}

	GameValue StageObjectIndex = 0;

	while (StageObjectIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionStageObjects)))
	{
		Runtime.SetAt(
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 13, int8_t(0));
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 5, int16_t(1));
		const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
		const GameValue WorldX =
			Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionStageObjects), StageObjectIndex),
				FieldId::StageDataWorldX);

		if (GameSessionLogic::ResolveAttackContact(Runtime,
				Self,
				Hero,
				WorldX,
				IntMath::Add(
					Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionStageObjects), StageObjectIndex),
						FieldId::StageDataWorldY),
					20),
				20,
				20,
				10,
				CombatRules::GameSessionUpdateHeroDefense,
				100,
				-1) == 1000 &&
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorCombatValues),
				0) == 0 &&
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth), 0) > 0)
		{
			const GameValue Hero9 =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);

			if (Runtime.At(Runtime.At(Runtime.At(Hero9,
										  Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
											  FieldId::StageDataVariantIndex)),
							   0),
					0) == 1)
			{
				const GameValue HeroAttributes = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);

				if (Runtime.At(Runtime.At(HeroAttributes,
								   Runtime.Field(
									   Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex)),
						4) == 1)
				{
					StageObjectIndex = IntMath::Add(StageObjectIndex, 1);
					continue;
				}
			}

			const GameValue Hero10 =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);

			if (Runtime.At(Runtime.At(Runtime.At(Hero10,
										  Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
											  FieldId::StageDataVariantIndex)),
							   0),
					0) == 1)
			{
				const GameValue HeroAttributes = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);

				if (Runtime.At(Runtime.At(HeroAttributes,
								   Runtime.Field(
									   Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex)),
						4) == 2)
				{
					const GameValue Hero14 =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);
					Runtime.SetAt(Runtime.At(Runtime.At(Hero14,
												 Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
													 FieldId::StageDataVariantIndex)),
									  0),
						0,
						int16_t(0));
					const GameValue Hero11 = Runtime.Field(
						Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorReactionOptions);
					const GameValue Hero15 =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex);
					Runtime.SetAt(Hero11, Hero15, int8_t(int8_t(IntMath::Subtract(Runtime.At(Hero11, Hero15), 1))));
					const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
					const GameValue ActionScriptEntry =
						Runtime.At(Runtime.Field(Self, FieldId::SessionTablesActionScripts), 0);
					const GameValue HeroEntry8 = Runtime.At(ActionScriptEntry,
						Runtime.At(Runtime.Field(
									   Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
							0));
					const GameValue HeroEntry9 = Runtime.At(HeroEntry8,
						IntMath::Add(Runtime.Field(
										 Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataScriptOffset),
							1));
					const GameValue ActionScriptEntry2 =
						Runtime.At(Runtime.Field(Self, FieldId::SessionTablesActionScripts), 0);
					const GameValue HeroEntry10 = Runtime.At(ActionScriptEntry2,
						Runtime.At(Runtime.Field(
									   Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
							0));
					GameSessionLogic::SetObjectAction(Runtime,
						Self,
						Hero2,
						HeroEntry9,
						Runtime.At(HeroEntry10,
							IntMath::Add(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
											 FieldId::StageDataScriptOffset),
								2)));
					const GameValue Hero3 = Runtime.Field(Self, FieldId::GameSessionHero);
					Runtime.SetField(Hero3,
						FieldId::StageDataScriptOffset,
						IntMath::Add(Runtime.Field(Hero3, FieldId::StageDataScriptOffset), 3));
					GameSessionLogic::SetKeyState(Runtime, Self, 55, 0);
					GameSessionLogic::SetKeyState(Runtime, Self, 57, 0);
				}
			}

			GameSessionLogic::SetActorState(Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 4, 0);
			Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);
			const GameValue Hero4 = Runtime.Field(Self, FieldId::GameSessionHero);
			Runtime.SetField(Hero4,
				FieldId::StageDataHitState,
				int16_t(IntMath::And(Runtime.Field(Hero4, FieldId::StageDataHitState), 3)));
			const GameValue Hero5 = Runtime.Field(Self, FieldId::GameSessionHero);
			Runtime.SetField(Hero5,
				FieldId::StageDataMovementState,
				int16_t(IntMath::And(Runtime.Field(Hero5, FieldId::StageDataMovementState), 3)));
			const GameValue Hero6 = Runtime.Field(Self, FieldId::GameSessionHero);
			const GameValue HitState = Runtime.Field(Hero6, FieldId::StageDataHitState);
			const GameValue Facing =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing) == 1 ? 4 : 8;
			Runtime.SetField(Hero6, FieldId::StageDataHitState, int16_t(IntMath::Or(HitState, Facing)));
			Runtime.SetAt(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 9, int8_t(1));
			Runtime.SetAt(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 4, int8_t(1));
			Runtime.SetAt(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 5, int8_t(0));
			const GameValue Hero7 = Runtime.Field(Self, FieldId::GameSessionHero);
			const GameValue ActorStats = Runtime.Field(Self, FieldId::SessionTablesActorStats);
			BattleActorLogic::ReadActorStats(
				Runtime, Hero7, ActorStats, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90), 3, 0);
		}

		StageObjectIndex = IntMath::Add(StageObjectIndex, 1);
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 0) == 0 &&
		Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 71) == 1)
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 71, int16_t(0));
		GameSessionLogic::ConfigureStageMarker(Runtime, Self);
		GameSessionLogic::ResetMenus(Runtime, Self);
		Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 1);
		DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 25);
	}

	if (GameSessionLogic::CompletionPercentage(Runtime, Self) >= 75)
	{
		GameSessionLogic::TriggerEvent(Runtime, Self, 114);
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 55) <= 0)
	{
		return;
	}

	const GameValue Counters2 = Runtime.Field(Self, FieldId::SessionTablesCounters);
	Runtime.SetAt(Counters2, 55, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters2, 55), 1))));
}

void GameSessionLogic::UpdateHeroAction(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 5) != 0)
	{
		const int HeroState = int(Runtime.At(
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0));

		if (HeroState == 1 || HeroState == 2)
		{
			if (IntMath::And(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataHitState), 12) == 0)
			{
				GameSessionLogic::SetActorState(Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 3, 0);
				Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);
			}
			else
			{
				if (Runtime.At(
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
						0) != 1)
				{
					if (Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing) == 2 &&
							IntMath::And(Runtime.Field(
											 Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataHitState),
								12) == 8 ||
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing) == 1 &&
							IntMath::And(Runtime.Field(
											 Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataHitState),
								12) == 4)
					{
						GameSessionLogic::SetActorState(Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 1, 0);
						Runtime.SetField(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);
					}
					else
					{
						GameSessionLogic::SetActorState(Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 2, 0);
					}

					if (IntMath::And(
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataHitState),
							12) == 4)
					{
						Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing, 2);
					}
					else
					{
						if (IntMath::And(Runtime.Field(
											 Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataHitState),
								12) == 8)
						{
							Runtime.SetField(
								Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing, 1);
						}
					}
				}
			}
		}
	}
	else
	{
		const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
		Runtime.SetField(
			Hero, FieldId::StageDataHitState, int16_t(IntMath::Or(Runtime.Field(Hero, FieldId::StageDataHitState), 2)));

		const int HeroState = int(Runtime.At(
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0));

		if (HeroState == 0 || HeroState == 2 || HeroState == 7 || HeroState == 15 || HeroState == 17)
		{
			GameSessionLogic::SetActorState(Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 9, 0);
			Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);
			const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
			const GameValue ActorStats = Runtime.Field(Self, FieldId::SessionTablesActorStats);
			BattleActorLogic::ReadActorStats(
				Runtime, Hero2, ActorStats, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90), 1, 0);
		}
		else if (HeroState == 9)
		{
			GameSessionLogic::SetActorState(Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 9, 0);
			Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);
		}
	}

	if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 9) == 0 &&
		(IntMath::And(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataHitState), 12) ==
				4 ||
			IntMath::And(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataHitState), 12) == 8))
	{
		if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 5) ==
				0 ||
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
				0) == 15 ||
			(IntMath::And(
				 Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataHitState), 12) != 4 ||
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing) != 1) &&
				(IntMath::And(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataHitState),
					 12) != 8 ||
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing) != 2) ||
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
				0) != 11 &&
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
					0) != 12 &&
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
					0) != 18 &&
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
					0) != 19 &&
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
					0) != 20 &&
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
					0) != 13 &&
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
					0) != 22)
		{
			if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
					0) == 0 ||
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
					0) == 2 ||
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
					0) == 3 ||
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
					0) == 7 ||
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
					0) == 17 ||
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
					0) == 8 ||
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
					0) == 9 ||
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
					0) == 10 ||
				(Runtime.At(
					 Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0) ==
						12 ||
					Runtime.At(
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
						0) == 19) &&
					Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags),
						5) != 0 &&
					IntMath::And(
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataHitState), 12) !=
						0)
			{
				const int HeroState = int(Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0));

				if (HeroState == 0 || HeroState == 2 || HeroState == 3 || HeroState == 7 || HeroState == 12 ||
					HeroState == 17 || HeroState == 19)
				{
					Runtime.SetAt(Runtime.At(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
															FieldId::BattleActorActionValues),
												 0),
									  0),
						0,
						int16_t(0));

					if (Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing) == 2 &&
							IntMath::And(Runtime.Field(
											 Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataHitState),
								12) == 8 ||
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing) == 1 &&
							IntMath::And(Runtime.Field(
											 Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataHitState),
								12) == 4)
					{
						GameSessionLogic::SetActorState(Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 1, 0);
						Runtime.SetField(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);
					}
					else
					{
						GameSessionLogic::SetActorState(Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 2, 0);

						if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
										   FieldId::StageDataActionState),
								0) != 1)
						{
							Runtime.SetAt(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
											  FieldId::StageDataActionState),
								0,
								int8_t(1));
							Runtime.SetField(
								Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFrameIndex, 0);
						}
					}
				}

				if (IntMath::And(
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataHitState), 12) ==
					4)
				{
					Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing, 2);
				}
				else
				{
					if (IntMath::And(
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataHitState),
							12) == 8)
					{
						Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing, 1);
					}
				}
			}
		}
		else
		{
			GameSessionLogic::SetActorState(Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 15, 0);
			Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 0, int16_t(0));
		}
	}

	if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 14) != 0)
	{
		if (IntMath::And(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataMovementState), 12) == 4)
		{
			const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
			Runtime.SetField(Hero,
				FieldId::StageDataHitState,
				int16_t(IntMath::And(Runtime.Field(Hero, FieldId::StageDataHitState), 3)));
			const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
			Runtime.SetField(Hero2,
				FieldId::StageDataHitState,
				int16_t(IntMath::Or(Runtime.Field(Hero2, FieldId::StageDataHitState), 4)));
			Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing, 2);
		}
		else
		{
			if (IntMath::And(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataMovementState),
					12) == 8)
			{
				const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
				Runtime.SetField(Hero,
					FieldId::StageDataHitState,
					int16_t(IntMath::And(Runtime.Field(Hero, FieldId::StageDataHitState), 3)));
				const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
				Runtime.SetField(Hero2,
					FieldId::StageDataHitState,
					int16_t(IntMath::Or(Runtime.Field(Hero2, FieldId::StageDataHitState), 8)));
				Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing, 1);
			}
		}
	}

	if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 16) == 0)
	{
		return;
	}

	if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0) ==
		17)
	{
		const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
		const GameValue WorldX = Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
		BattleActorLogic::SetWorldPosition(Runtime,
			Hero,
			WorldX,
			IntMath::Subtract(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY), 2));
		return;
	}

	if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0) !=
			0 &&
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0) !=
			3 &&
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0) !=
			10 &&
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0) !=
			12 &&
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0) !=
			11 &&
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0) !=
			19 &&
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0) !=
			18 &&
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0) !=
			20 &&
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0) !=
			13 &&
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory), 0) !=
			22)
	{
		return;
	}

	GameSessionLogic::SetActorState(Runtime, Runtime.Field(Self, FieldId::GameSessionHero), 17, 0);
	GameSessionLogic::SetObjectAction(Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero), 7, 1);
	Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataRestartAction, 1);
}
