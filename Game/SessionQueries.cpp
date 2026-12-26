#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

GameValue GameSessionLogic::BuildAttackStats(Engine& Runtime, GameValue Self, GameValue AttackIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue BuildAttackStatsCells = Runtime.Array(Kind::ArrayOfInt, 4);
	const GameValue ActorRoles = Runtime.Field(Self, FieldId::ProgressDataActorRoles);
	const GameValue PlayerLocations = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
	const GameValue StageIndexEntry =
		Runtime.At(PlayerLocations, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
	const GameValue BuildAttackStatsEntry =
		Runtime.At(ActorRoles, IntMath::ShiftLeft(Runtime.At(StageIndexEntry, IntMath::ShiftLeft(AttackIndex, 2)), 1));
	Runtime.SetAt(BuildAttackStatsCells,
		2,
		IntMath::Multiply(BuildAttackStatsEntry, Runtime.Field(Self, FieldId::AnimationLibraryViewWidth)));
	const GameValue ActorRoles2 = Runtime.Field(Self, FieldId::ProgressDataActorRoles);
	const GameValue PlayerLocations2 = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
	const GameValue StageIndexEntry2 =
		Runtime.At(PlayerLocations2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
	const GameValue BuildAttackStatsEntry2 = Runtime.At(ActorRoles2,
		IntMath::Add(IntMath::ShiftLeft(Runtime.At(StageIndexEntry2, IntMath::ShiftLeft(AttackIndex, 2)), 1), 1));
	Runtime.SetAt(BuildAttackStatsCells,
		3,
		IntMath::Multiply(BuildAttackStatsEntry2, Runtime.Field(Self, FieldId::AnimationLibraryViewHeight)));
	Runtime.SetAt(BuildAttackStatsCells, 0, 0);
	Runtime.SetAt(BuildAttackStatsCells, 1, Runtime.At(BuildAttackStatsCells, 3));
	return BuildAttackStatsCells;
}

GameValue GameSessionLogic::CalculateLevelGrowth(
	Engine& Runtime, GameValue BaseAmount, GameValue LinearGrowth, GameValue SquareDivisor, GameValue Level)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	const GameValue TotalBaseAmount = IntMath::Add(BaseAmount, IntMath::Multiply(Level, LinearGrowth));
	return IntMath::Add(TotalBaseAmount, Runtime.Divide(IntMath::Multiply(Level, Level), SquareDivisor));
}

GameValue GameSessionLogic::ClampShort(
	Engine& Runtime, GameValue Current, GameValue Delta, GameValue Minimum, GameValue Maximum)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	GameValue ClampShortResult = 0;

	if (Current >= Minimum && Current <= Maximum)
	{
		const GameValue ShortValue = int16_t(IntMath::Add(Current, Delta));
		ClampShortResult = ShortValue;

		if (ShortValue > Maximum)
		{
			ClampShortResult = int16_t(Minimum);
		}
	}
	else
	{
		ClampShortResult = int16_t(Minimum);
	}

	return ClampShortResult;
}

GameValue GameSessionLogic::CompletionPercentage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Total = 0;

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataDialogEvents));
		Index = IntMath::Add(Index, 1))
	{
		Total = IntMath::Add(
			Total, Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataDialogEvents), Index), 0));
	}

	const GameValue ScaledTotal = IntMath::Multiply(Total, 100);
	return Runtime.Divide(ScaledTotal, Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataDialogEvents)));
}

GameValue GameSessionLogic::ComputeMovement(Engine& Runtime, GameValue Index, GameValue Index2, GameValue Ticks)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	const GameValue ComputeMovementRow = Runtime.LoadTable(GameTables::GameSessionComputeMovementRow);

	const GameValue ScaledIndex = LongMath::Multiply(Index, Index);
	const GameValue IntegerSquareRoot =
		DrawingContextLogic::IntegerSquareRoot(Runtime, LongMath::Add(ScaledIndex, LongMath::Multiply(Index2, Index2)));

	if (IntegerSquareRoot == 0)
	{
		Runtime.SetAt(ComputeMovementRow, 2, 1);
		return ComputeMovementRow;
	}

	if (LongMath::Compare(Index2, 0) != 0)
	{
		Runtime.SetAt(
			ComputeMovementRow, 0, int32_t(Runtime.Divide(LongMath::Multiply(Ticks, Index), IntegerSquareRoot, true)));
	}

	if (LongMath::Compare(Index, 0) != 0)
	{
		Runtime.SetAt(
			ComputeMovementRow, 1, int32_t(Runtime.Divide(LongMath::Multiply(Ticks, Index2), IntegerSquareRoot, true)));
	}

	if (LongMath::Compare(Index, 0) == 0)
	{
		Runtime.SetAt(ComputeMovementRow, 0, 0);
		const GameValue ScaledTicks = LongMath::Multiply(2, Ticks);
		Runtime.SetAt(ComputeMovementRow,
			1,
			int32_t(LongMath::Add(Ticks,
				LongMath::Multiply(ScaledTicks, LongMath::ShiftRight(LongMath::And(Index2, -2147483648LL), 31)))));
	}

	if (LongMath::Compare(Index2, 0) == 0)
	{
		Runtime.SetAt(ComputeMovementRow, 1, 0);
		const GameValue ScaledTicks = LongMath::Multiply(2, Ticks);
		Runtime.SetAt(ComputeMovementRow,
			0,
			int32_t(LongMath::Add(Ticks,
				LongMath::Multiply(ScaledTicks, LongMath::ShiftRight(LongMath::And(Index, -2147483648LL), 31)))));
	}

	return ComputeMovementRow;
}

GameValue GameSessionLogic::CountProgressFlags(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Total = 0;

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataRewardClaims));
		Index = IntMath::Add(Index, 1))
	{
		Total = IntMath::Add(Total, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataRewardClaims), Index));
	}

	return Total;
}

GameValue GameSessionLogic::EnchantmentValue(
	Engine& Runtime, GameValue Self, GameValue PropertyIndex, GameValue Level, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Index2 = 0;
	GameValue Index3 = 0;

	switch (int(PropertyIndex))
	{
		case 1:
		{
			Index2 = 1;
			break;
		}
		case 2:
		{
			Index2 = 1;
			break;
		}
		case 3:
		{
			Index2 = 3;
			break;
		}
		case 4:
		{
			Index2 = 5;
			break;
		}
		default:
		{
			break;
		}
	}

	switch (int(Level))
	{
		case 0:
		{
			Index3 = 1;
			break;
		}
		case 4044011:
		{
			Index3 = 5;
			break;
		}
		case 6674541:
		{
			Index3 = 3;
			break;
		}
		case 11689977:
		{
			Index3 = 7;
			break;
		}
		default:
		{
			break;
		}
	}

	return IntMath::Multiply(
		IntMath::Multiply(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesGrowthFactors), Index), Index2), Index3);
}

GameValue GameSessionLogic::ExperienceForNextLevel(Engine& Runtime, GameValue Level)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	const GameValue TotalLevel = IntMath::Add(Level, GrowthRules::ExperienceBase);
	return IntMath::Add(
		TotalLevel, IntMath::Multiply(IntMath::Multiply(Level, Level), GrowthRules::ExperienceQuadratic));
}

GameValue GameSessionLogic::FindHealingItem(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue FindHealingItemResult = -1;

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), 14) > 0)
	{
		FindHealingItemResult = 14;
	}
	else
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), 13) > 0)
		{
			FindHealingItemResult = 13;
		}
		else
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), 12) > 0)
			{
				FindHealingItemResult = 12;
			}
		}
	}

	return FindHealingItemResult;
}

GameValue GameSessionLogic::FindIntersection(
	Engine& Runtime, GameValue Left, GameValue Top, GameValue Right, GameValue Bottom)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	const GameValue FindIntersectionStep = Right < Left;
	const GameValue AdjustedRight = IntMath::Subtract(Right, Left);
	const GameValue AdjustedBottom = IntMath::Subtract(Bottom, Top);
	const GameValue ScaledAdjustedValue = IntMath::Multiply(AdjustedRight, AdjustedRight);
	const GameValue IntegerSquareRoot = DrawingContextLogic::IntegerSquareRoot(
		Runtime, IntMath::Add(ScaledAdjustedValue, IntMath::Multiply(AdjustedBottom, AdjustedBottom)));
	const GameValue ScaledAdjustedValue2 = Runtime.Divide(
		IntMath::Multiply(AdjustedBottom, DrawingContextLogic::ScaleSteps(Runtime, 2, 16)), IntegerSquareRoot);

	if (FindIntersectionStep == 0)
	{
		GameValue Index = 0;

		while (Index < 24)
		{
			if (ScaledAdjustedValue2 ==
				Runtime.At(
					Runtime.At(Runtime.Static(Kind::DrawingContext, Shared::DrawingContextMotionTable), Index), 1))
			{
				return Index;
			}
			else
			{
				if (ScaledAdjustedValue2 >
					Runtime.At(
						Runtime.At(Runtime.Static(Kind::DrawingContext, Shared::DrawingContextMotionTable), Index), 1))
				{
					const GameValue MotionTable =
						Runtime.Static(Kind::DrawingContext, Shared::DrawingContextMotionTable);

					if (ScaledAdjustedValue2 < Runtime.At(Runtime.At(MotionTable, IntMath::Add(Index, 1)), 1))
					{
						return Index;
					}
				}

				Index = IntMath::Add(Index, 1);
			}
		}

		return -1;
	}

	GameValue Index2 = 6;

	while (Index2 <= 18)
	{
		if (ScaledAdjustedValue2 ==
			Runtime.At(Runtime.At(Runtime.Static(Kind::DrawingContext, Shared::DrawingContextMotionTable), Index2), 1))
		{
			return Index2;
		}
		else
		{
			if (ScaledAdjustedValue2 <
				Runtime.At(
					Runtime.At(Runtime.Static(Kind::DrawingContext, Shared::DrawingContextMotionTable), Index2), 1))
			{
				const GameValue MotionTable = Runtime.Static(Kind::DrawingContext, Shared::DrawingContextMotionTable);

				if (ScaledAdjustedValue2 > Runtime.At(Runtime.At(MotionTable, IntMath::Add(Index2, 1)), 1))
				{
					return Index2;
				}
			}

			Index2 = IntMath::Add(Index2, 1);
		}
	}

	return -1;
}

GameValue GameSessionLogic::FindManaItem(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue FindManaItemResult = -1;

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), 15) > 0)
	{
		FindManaItemResult = 15;
	}
	else
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), 16) > 0)
		{
			FindManaItemResult = 16;
		}
	}

	return FindManaItemResult;
}

GameValue GameSessionLogic::HeroMotionValue(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue HeroAttributes = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);
	return Runtime.At(Runtime.At(HeroAttributes,
						  Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex)),
		13);
}

GameValue GameSessionLogic::InsertionSlot(Engine& Runtime, GameValue Self, GameValue Index, GameValue ItemIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue InsertionSlotResult = -1;

	switch (int(ItemIndex))
	{
		case 0:
		{
			const GameValue InsertionSlotCells = Runtime.LoadTable(GameTables::GameSessionInsertionSlotCells);
			InsertionSlotResult = DrawingContextLogic::FindNumber(Runtime, Index, InsertionSlotCells);
			break;
		}
		case 1:
		{
			const GameValue InsertionSlotCells = Runtime.LoadTable(GameTables::GameSessionInsertionSlotCells2);
			InsertionSlotResult = DrawingContextLogic::FindNumber(Runtime,
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMapObjects), Index), 3),
				InsertionSlotCells);
			break;
		}
		case 3:
		{
			const GameValue InsertionSlotCells = Runtime.LoadTable(GameTables::GameSessionInsertionSlotCells3);
			InsertionSlotResult = DrawingContextLogic::FindNumber(Runtime, Index, InsertionSlotCells);
			break;
		}
		default:
		{
			break;
		}
	}

	return InsertionSlotResult;
}

GameValue GameSessionLogic::InsertNumber(
	Engine& Runtime, GameValue Self, GameValue EventValues, GameValue InsertIndex, GameValue Number, GameValue Capacity)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Count = Runtime.Length(EventValues);
	const GameValue Count2 = Runtime.Length(EventValues);

	GameValue InsertNumberCells = 0;

	if (Number == 0)
	{
		InsertNumberCells = Runtime.Array(Kind::ArrayOfInt, IntMath::Subtract(Runtime.Length(EventValues), 1));
		GameValue Index = 0;

		while (Index < Runtime.Length(EventValues))
		{
			if (Runtime.At(EventValues, Index) == InsertIndex)
			{
				Count = Index;
				break;
			}
			else
			{
				Index = IntMath::Add(Index, 1);
			}
		}

		if (Count == Runtime.Length(EventValues))
		{
			return EventValues;
		}

		GameValue Index2 = 0;

		while (Index2 < Count)
		{
			Runtime.SetAt(InsertNumberCells, Index2, Runtime.At(EventValues, Index2));
			Index2 = IntMath::Add(Index2, 1);
		}

		GameValue Index3 = Count;

		while (Index3 < Runtime.Length(InsertNumberCells))
		{
			Runtime.SetAt(InsertNumberCells, Index3, Runtime.At(EventValues, IntMath::Add(Index3, 1)));
			Index3 = IntMath::Add(Index3, 1);
		}
	}
	else
	{
		InsertNumberCells = Runtime.Array(Kind::ArrayOfInt, IntMath::Add(Runtime.Length(EventValues), 1));
		GameValue Index = 0;

		while (Index < Runtime.Length(EventValues))
		{
			if (InsertIndex == Runtime.At(EventValues, Index))
			{
				return EventValues;
			}
			else
			{
				const GameValue InsertionSlot = GameSessionLogic::InsertionSlot(Runtime, Self, InsertIndex, Capacity);

				if (InsertionSlot <
					GameSessionLogic::InsertionSlot(Runtime, Self, Runtime.At(EventValues, Index), Capacity))
				{
					Count = Index;
				}
				else
				{
					if (Index == IntMath::Subtract(Runtime.Length(EventValues), 1))
					{
						const GameValue InsertionSlot2 =
							GameSessionLogic::InsertionSlot(Runtime, Self, InsertIndex, Capacity);

						if (InsertionSlot2 >
							GameSessionLogic::InsertionSlot(Runtime, Self, Runtime.At(EventValues, Index), Capacity))
						{
							Count = IntMath::Add(Index, 1);
						}
						else
						{
							const GameValue InsertionSlot3 =
								GameSessionLogic::InsertionSlot(Runtime, Self, InsertIndex, Capacity);

							if (InsertionSlot3 > GameSessionLogic::InsertionSlot(
													 Runtime, Self, Runtime.At(EventValues, Index), Capacity))
							{
								const GameValue InsertionSlot4 =
									GameSessionLogic::InsertionSlot(Runtime, Self, InsertIndex, Capacity);

								if (InsertionSlot4 <
									GameSessionLogic::InsertionSlot(
										Runtime, Self, Runtime.At(EventValues, IntMath::Add(Index, 1)), Capacity))
								{
									Count = IntMath::Add(Index, 1);
									break;
								}
							}

							Index = IntMath::Add(Index, 1);
							continue;
						}
					}
					else
					{
						const GameValue InsertionSlot2 =
							GameSessionLogic::InsertionSlot(Runtime, Self, InsertIndex, Capacity);

						if (InsertionSlot2 >
							GameSessionLogic::InsertionSlot(Runtime, Self, Runtime.At(EventValues, Index), Capacity))
						{
							const GameValue InsertionSlot3 =
								GameSessionLogic::InsertionSlot(Runtime, Self, InsertIndex, Capacity);

							if (InsertionSlot3 <
								GameSessionLogic::InsertionSlot(
									Runtime, Self, Runtime.At(EventValues, IntMath::Add(Index, 1)), Capacity))
							{
								Count = IntMath::Add(Index, 1);
								break;
							}
						}

						Index = IntMath::Add(Index, 1);
						continue;
					}
				}

				break;
			}
		}

		for (GameValue Index2 = 0; Index2 < Count; Index2 = IntMath::Add(Index2, 1))
		{
			Runtime.SetAt(InsertNumberCells, Index2, Runtime.At(EventValues, Index2));
		}

		for (GameValue Index3 = Count2; Index3 > Count; Index3 = IntMath::Add(Index3, -1))
		{
			Runtime.SetAt(InsertNumberCells, Index3, Runtime.At(EventValues, IntMath::Subtract(Index3, 1)));
		}

		Runtime.SetAt(InsertNumberCells, Count, InsertIndex);
	}

	return InsertNumberCells;
}

GameValue GameSessionLogic::IntersectionBounds(Engine& Runtime,
	GameValue Left,
	GameValue Top,
	GameValue Width,
	GameValue Height,
	GameValue OtherLeft,
	GameValue OtherTop,
	GameValue OtherWidth,
	GameValue OtherHeight)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	const GameValue BuildHitRangeCells = Runtime.Array(Kind::ArrayOfInt, 4);

	const GameValue Matches = Left <= OtherLeft;
	const GameValue Index = 0;
	const GameValue BuildHitRangeStep = Matches == 0 ? Left : OtherLeft;
	Runtime.SetAt(BuildHitRangeCells, Index, BuildHitRangeStep);
	const GameValue Matches2 = Top >= OtherTop;
	const GameValue Index2 = 1;
	const GameValue BuildHitRangeStep2 = Matches2 == 0 ? Top : OtherTop;
	Runtime.SetAt(BuildHitRangeCells, Index2, BuildHitRangeStep2);
	const GameValue TotalLeft = IntMath::Add(Left, Width);
	const GameValue BuildHitRangeStep3 = TotalLeft < IntMath::Add(OtherLeft, OtherWidth)
		? IntMath::Add(Left, Width)
		: IntMath::Add(OtherLeft, OtherWidth);

	const GameValue AdjustedTop = IntMath::Subtract(Top, Height);
	const GameValue Index3 = AdjustedTop > IntMath::Subtract(OtherTop, OtherHeight)
		? IntMath::Subtract(Top, Height)
		: IntMath::Subtract(OtherTop, OtherHeight);
	Runtime.SetAt(BuildHitRangeCells, 2, IntMath::Subtract(BuildHitRangeStep3, Runtime.At(BuildHitRangeCells, 0)));
	Runtime.SetAt(BuildHitRangeCells, 3, IntMath::Subtract(Runtime.At(BuildHitRangeCells, 1), Index3));
	return BuildHitRangeCells;
}

GameValue GameSessionLogic::ItemCapacity(Engine& Runtime, GameValue Self, GameValue Item)
{
	const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);

	if (Item < 0 || Item > 27)
	{
		return 0;
	}

	if (Item <= 2)
	{
		return Runtime.At(Inventory, Item) == 0;
	}

	if (Item == 3)
	{
		const GameValue Level =
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorProgressValues);
		return Runtime.At(Level, 0) < Runtime.At(Level, 1);
	}

	if ((Item >= 4 && Item <= 7) || (Item >= 9 && Item <= 11))
	{
		// Permanent potions and coin drops take effect immediately.
		return 1;
	}

	const GameValue Limit = Runtime.At(Inventory, 2) == 1 ? 999 : 10;
	GameValue Space = Limit - ItemCount(Runtime, Self, Item);

	if (Item >= 18)
	{
		const GameValue Slots = Runtime.Field(Self, FieldId::SessionTablesUpgradeRowCount);
		Space = std::min(Space, Slots - Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder)));
	}

	return std::max<GameValue>(0, Space);
}

GameValue GameSessionLogic::ItemCount(Engine& Runtime, GameValue Self, GameValue Item)
{
	if (Item < 0 || Item > 27)
	{
		return 0;
	}

	if (Item < 18)
	{
		return Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), Item);
	}

	// The initial weapon is equipped before the inventory's weapon counts are populated.
	const GameValue Order = Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder);
	const GameValue Weapons = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
	GameValue Count = 0;

	for (GameValue Index = 0; Index < Runtime.Length(Order); ++Index)
	{
		const GameValue Record = Runtime.At(Weapons, Runtime.At(Order, Index));

		if (Runtime.At(Record, 1) == Item - 18)
		{
			++Count;
		}
	}

	return Count;
}

GameValue GameSessionLogic::ItemValue(
	Engine& Runtime, GameValue Self, GameValue InDrawItemPanelDataEntry, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Total = 0;

	if (InDrawItemPanelDataEntry >= 3 && InDrawItemPanelDataEntry <= 7)
	{
		const GameValue ItemValueCells = Runtime.LoadTable(GameTables::GameSessionItemValueFactors);

		const GameValue PriceFactorEntry =
			Runtime.At(Runtime.Field(Self, FieldId::SessionTablesPriceFactors), InDrawItemPanelDataEntry);
		const GameValue EquipmentValues = Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
		const GameValue ItemValueEntry =
			Runtime.At(EquipmentValues, IntMath::Subtract(IntMath::Add(InDrawItemPanelDataEntry, 11), 3));
		Total = IntMath::Add(PriceFactorEntry,
			IntMath::Multiply(
				ItemValueEntry, Runtime.At(ItemValueCells, IntMath::Subtract(InDrawItemPanelDataEntry, 3))));
	}
	else
	{
		Total = IntMath::Multiply(
			Runtime.At(Runtime.Field(Self, FieldId::SessionTablesPriceFactors), InDrawItemPanelDataEntry), Index);
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), 1) == 1)
	{
		Total = Runtime.Divide(Total, 2);
	}

	return Total;
}

GameValue GameSessionLogic::ProgressScore(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Total = 0;

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataRewardStatus));
		Index = IntMath::Add(Index, 1))
	{
		Total = IntMath::Add(Total, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataRewardStatus), Index));
	}

	return IntMath::Multiply(Total, 10);
}

GameValue GameSessionLogic::ProgressThreshold(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataProgressFlags), 8), 0) == 1)
	{
		return 34;
	}

	if (Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataProgressFlags), 4), 0) == 1)
	{
		return 25;
	}

	if (Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataProgressFlags), 2), 0) == 1)
	{
		return 21;
	}

	if (Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataProgressFlags), 1), 0) == 1)
	{
		return 12;
	}

	return 6;
}

GameValue GameSessionLogic::RandomPointInBounds(Engine& Runtime, GameValue Bounds)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	const GameValue RandomPointRow = Runtime.LoadTable(GameTables::GameSessionRandomPointRow);

	if (Runtime.At(Bounds, 2) > 0)
	{
		const GameValue IntEntry = Runtime.At(Bounds, 0);
		Runtime.SetAt(RandomPointRow,
			0,
			IntMath::Add(IntEntry, DrawingContextLogic::RandomBelow(Runtime, Runtime.At(Bounds, 2))));
	}
	else
	{
		Runtime.SetAt(RandomPointRow, 0, Runtime.At(Bounds, 0));
	}

	if (Runtime.At(Bounds, 3) > 0)
	{
		const GameValue IntEntry = Runtime.At(Bounds, 1);
		Runtime.SetAt(RandomPointRow,
			1,
			IntMath::Subtract(IntEntry, DrawingContextLogic::RandomBelow(Runtime, Runtime.At(Bounds, 3))));
	}
	else
	{
		Runtime.SetAt(RandomPointRow, 1, Runtime.At(Bounds, 1));
	}

	return RandomPointRow;
}

GameValue GameSessionLogic::ScaleByColor(Engine& Runtime, GameValue Self, GameValue Index, GameValue Color)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue ScaleByColorSelection = 0;
	GameValue ScaleByColorSelection2 = 0;

	switch (int(GameCanvasLogic::LookupColor(Runtime, Index)))
	{
		case 0:
		{
			ScaleByColorSelection = 0;
			break;
		}
		case 4044011:
		{
			ScaleByColorSelection = 2;
			break;
		}
		case 6674541:
		{
			ScaleByColorSelection = 1;
			break;
		}
		case 11689977:
		{
			ScaleByColorSelection = 3;
			break;
		}
		default:
		{
			break;
		}
	}

	switch (int(Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHeroAttributes), Index), 0)))
	{
		case 0:
		{
			ScaleByColorSelection2 = 60;
			break;
		}
		case 1:
		{
			ScaleByColorSelection2 = 50;
			break;
		}
		case 2:
		{
			ScaleByColorSelection2 = 40;
			break;
		}
		default:
		{
			break;
		}
	}

	return Runtime.Divide(IntMath::Multiply(IntMath::Add(Color, ScaleByColorSelection), ScaleByColorSelection2), 2);
}

GameValue GameSessionLogic::SellPrice(
	Engine& Runtime, GameValue Self, GameValue ItemCategory, GameValue PriceIndex, GameValue Quantity)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue SellPriceResult = 0;

	if (ItemCategory == 0)
	{
		SellPriceResult = IntMath::Multiply(
			IntMath::ShiftRight(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesPriceFactors), PriceIndex), 1),
			Quantity);
	}
	else
	{
		if (ItemCategory == 1)
		{
			const GameValue PriceFactors = Runtime.Field(Self, FieldId::SessionTablesPriceFactors);
			const GameValue UpgradeRowEntry = Runtime.At(PriceFactors,
				IntMath::Add(
					18, Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), PriceIndex), 1)));
			SellPriceResult = Runtime.Divide(
				IntMath::Multiply(UpgradeRowEntry,
					Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), PriceIndex), 2)),
				12);
		}
	}

	return SellPriceResult;
}

GameValue GameSessionLogic::StageGroup(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	const GameValue StageGroupCells = Runtime.LoadTable(GameTables::GameSessionStageGroupCells);
	return Runtime.At(StageGroupCells, Index);
}

GameValue GameSessionLogic::StageVariant(Engine& Runtime, GameValue StageIndex)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	GameValue StageVariantResult = -1;

	switch (int(StageIndex))
	{
		case 0:
		{
			StageVariantResult = 0;
			break;
		}
		case 4:
		{
			StageVariantResult = 0;
			break;
		}
		case 1:
		{
			StageVariantResult = 1;
			break;
		}
		case 2:
		{
			StageVariantResult = 2;
			break;
		}
		case 6:
		{
			StageVariantResult = 2;
			break;
		}
		case 3:
		{
			StageVariantResult = 3;
			break;
		}
		case 7:
		{
			StageVariantResult = 3;
			break;
		}
		case 5:
		{
			StageVariantResult = 4;
			break;
		}
		case 8:
		{
			StageVariantResult = 4;
			break;
		}
		case 9:
		{
			StageVariantResult = 5;
			break;
		}
		default:
		{
			break;
		}
	}

	return StageVariantResult;
}

GameValue GameSessionLogic::TierBonus(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	if (Runtime.Combat().FreeMagic)
	{
		return 0;
	}

	const GameValue TierBonusCells = Runtime.LoadTable(GameTables::GameSessionTierBonusCells);
	return Runtime.At(TierBonusCells, Index);
}

GameValue GameSessionLogic::TierPercent(Engine& Runtime, GameValue Index)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	if (Runtime.Combat().FreeMagic)
	{
		return 0;
	}

	const GameValue TierPercentCells = Runtime.LoadTable(GameTables::GameSessionTierPercentCells);
	return Runtime.At(TierPercentCells, Index);
}

bool GameSessionLogic::TryCastMagic(Engine& Runtime, GameValue Self)
{
	const GameValue Remaining = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 6);

	if (Remaining != 0)
	{
		return Remaining > 0;
	}

	const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
	const GameValue Energy = Runtime.Field(Hero, FieldId::BattleActorEnergy);
	const GameValue Variant = Runtime.Field(Hero, FieldId::StageDataVariantIndex);
	const GameValue Skill = Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHeroAttributes), Variant);
	const GameValue Cost = TierPercent(Runtime, Runtime.At(Skill, 12));

	if (Runtime.At(Energy, 0) < Cost)
	{
		return false;
	}

	if (Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))
	{
		Runtime.SetAt(Energy, 0, Runtime.At(Energy, 0) - Cost);
	}

	return true;
}

GameValue GameSessionLogic::UnlockPercentage(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Total = 0;

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataProgressFlags));
		Index = IntMath::Add(Index, 1))
	{
		Total = IntMath::Add(
			Total, Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataProgressFlags), Index), 0));
	}

	const GameValue ScaledTotal = IntMath::Multiply(Total, 100);
	return Runtime.Divide(ScaledTotal, Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataProgressFlags)));
}
