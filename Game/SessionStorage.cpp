#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

GameValue GameSessionLogic::InsertByte(
	Engine& Runtime, GameValue Self, GameValue ItemChanges, GameValue InsertIndex, GameValue Number, GameValue Capacity)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Count = Runtime.Length(ItemChanges);
	const GameValue Count2 = Runtime.Length(ItemChanges);

	GameValue Bytes = 0;

	if (Number == 0)
	{
		Bytes = Runtime.Array(Kind::ArrayOfByte, IntMath::Subtract(Runtime.Length(ItemChanges), 1));
		GameValue Index = 0;

		while (Index < Runtime.Length(ItemChanges))
		{
			if (Runtime.At(ItemChanges, Index) == InsertIndex)
			{
				Count = Index;
				break;
			}
			else
			{
				Index = IntMath::Add(Index, 1);
			}
		}

		if (Count == Runtime.Length(ItemChanges))
		{
			return ItemChanges;
		}

		GameValue Index2 = 0;

		while (Index2 < Count)
		{
			Runtime.SetAt(Bytes, Index2, int8_t(Runtime.At(ItemChanges, Index2)));
			Index2 = IntMath::Add(Index2, 1);
		}

		GameValue Index3 = Count;

		while (Index3 < Runtime.Length(Bytes))
		{
			Runtime.SetAt(Bytes, Index3, int8_t(Runtime.At(ItemChanges, IntMath::Add(Index3, 1))));
			Index3 = IntMath::Add(Index3, 1);
		}
	}
	else
	{
		Bytes = Runtime.Array(Kind::ArrayOfByte, IntMath::Add(Runtime.Length(ItemChanges), 1));
		GameValue Index = 0;

		while (Index < Runtime.Length(ItemChanges))
		{
			if (InsertIndex == Runtime.At(ItemChanges, Index))
			{
				return ItemChanges;
			}
			else
			{
				const GameValue InsertionSlot = GameSessionLogic::InsertionSlot(Runtime, Self, InsertIndex, Capacity);

				if (InsertionSlot <
					GameSessionLogic::InsertionSlot(Runtime, Self, Runtime.At(ItemChanges, Index), Capacity))
				{
					Count = Index;
				}
				else
				{
					if (Index == IntMath::Subtract(Runtime.Length(ItemChanges), 1))
					{
						const GameValue InsertionSlot2 =
							GameSessionLogic::InsertionSlot(Runtime, Self, InsertIndex, Capacity);

						if (InsertionSlot2 >
							GameSessionLogic::InsertionSlot(Runtime, Self, Runtime.At(ItemChanges, Index), Capacity))
						{
							Count = IntMath::Add(Index, 1);
						}
						else
						{
							const GameValue InsertionSlot3 =
								GameSessionLogic::InsertionSlot(Runtime, Self, InsertIndex, Capacity);

							if (InsertionSlot3 > GameSessionLogic::InsertionSlot(
													 Runtime, Self, Runtime.At(ItemChanges, Index), Capacity))
							{
								const GameValue InsertionSlot4 =
									GameSessionLogic::InsertionSlot(Runtime, Self, InsertIndex, Capacity);

								if (InsertionSlot4 <
									GameSessionLogic::InsertionSlot(
										Runtime, Self, Runtime.At(ItemChanges, IntMath::Add(Index, 1)), Capacity))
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
							GameSessionLogic::InsertionSlot(Runtime, Self, Runtime.At(ItemChanges, Index), Capacity))
						{
							const GameValue InsertionSlot3 =
								GameSessionLogic::InsertionSlot(Runtime, Self, InsertIndex, Capacity);

							if (InsertionSlot3 <
								GameSessionLogic::InsertionSlot(
									Runtime, Self, Runtime.At(ItemChanges, IntMath::Add(Index, 1)), Capacity))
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
			Runtime.SetAt(Bytes, Index2, int8_t(Runtime.At(ItemChanges, Index2)));
		}

		for (GameValue Index3 = Count2; Index3 > Count; Index3 = IntMath::Add(Index3, -1))
		{
			Runtime.SetAt(Bytes, Index3, int8_t(Runtime.At(ItemChanges, IntMath::Subtract(Index3, 1))));
		}

		Runtime.SetAt(Bytes, Count, int8_t(InsertIndex));
	}

	return Bytes;
}

GameValue GameSessionLogic::IsEnemyInRange(
	Engine& Runtime, GameValue BattleActor, GameValue EnemyActor, GameValue EnemySetup, GameValue)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	GameValue Matches = 0;
	const GameValue WorldX = Runtime.Field(BattleActor, FieldId::StageDataWorldX);
	const GameValue WorldX2 = Runtime.Field(EnemyActor, FieldId::StageDataWorldX);
	const GameValue AdjustedWorldX = IntMath::Add(WorldX2, Runtime.At(EnemySetup, 0));

	if (WorldX < IntMath::Add(AdjustedWorldX, Runtime.At(EnemySetup, 2)))
	{
		const GameValue WorldX3 = Runtime.Field(BattleActor, FieldId::StageDataWorldX);
		const GameValue WorldX4 = Runtime.Field(EnemyActor, FieldId::StageDataWorldX);

		if (WorldX3 > IntMath::Add(WorldX4, Runtime.At(EnemySetup, 0)))
		{
			const GameValue WorldY = Runtime.Field(BattleActor, FieldId::StageDataWorldY);
			const GameValue WorldY2 = Runtime.Field(EnemyActor, FieldId::StageDataWorldY);
			const GameValue AdjustedWorldY = IntMath::Add(WorldY2, Runtime.At(EnemySetup, 1));

			if (WorldY > IntMath::Subtract(AdjustedWorldY, Runtime.At(EnemySetup, 3)))
			{
				const GameValue WorldY3 = Runtime.Field(BattleActor, FieldId::StageDataWorldY);
				const GameValue WorldY4 = Runtime.Field(EnemyActor, FieldId::StageDataWorldY);

				if (WorldY3 < IntMath::Add(WorldY4, Runtime.At(EnemySetup, 1)))
				{
					Matches = 1;
				}
			}
		}
	}

	return Matches;
}

GameValue GameSessionLogic::PackSaveValues(
	Engine& Runtime, GameValue PackSaveValuesData, GameValue StartIndex, GameValue Count)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	GameValue Bytes = Runtime.Array(Kind::ArrayOfByte, Count);
	const GameValue Bytes2 = Runtime.Array(Kind::ArrayOfByte, Count);
	GameValue ByteIndex = 0;

	while (ByteIndex < Runtime.Length(Bytes2))
	{
		const GameValue StartIndex2 = StartIndex;
		StartIndex = IntMath::Add(StartIndex, 1);
		Runtime.SetAt(Bytes2, ByteIndex, int8_t(int8_t(Runtime.At(PackSaveValuesData, StartIndex2))));

		if (Runtime.At(Bytes2, ByteIndex) < 0)
		{
			Bytes = Runtime.Array(Kind::ArrayOfByte, ByteIndex);
			break;
		}
		else
		{
			ByteIndex = IntMath::Add(ByteIndex, 1);
		}
	}

	for (GameValue ByteIndex2 = 0; ByteIndex2 < Runtime.Length(Bytes); ByteIndex2 = IntMath::Add(ByteIndex2, 1))
	{
		Runtime.SetAt(Bytes, ByteIndex2, int8_t(Runtime.At(Bytes2, ByteIndex2)));
	}

	return Bytes;
}

void GameSessionLogic::ProcessReward(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	const GameValue RewardIndex = Runtime.Field(Self, FieldId::SessionTablesRewardIndex);
	const GameValue Reward = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesRewardRows), RewardIndex);
	const GameValue Increment = Runtime.At(Reward, 1);
	const GameValue Target = Runtime.At(Reward, 2);
	const GameValue Progress = IntMath::Add(Runtime.At(Reward, 3), Increment);
	Runtime.SetAt(Reward, 3, Progress);
	Runtime.SetField(
		Self, FieldId::SessionTablesRewardAmount, Runtime.Divide(IntMath::Subtract(Target, Progress), Increment));

	if (Progress < Target)
	{
		SaveProgress(Runtime, Self);
		Runtime.SetField(Self, FieldId::SessionTablesRewardProgress, 4);
		return;
	}

	if (Runtime.At(Reward, 0) == 1)
	{
		Runtime.SetAt(Reward, 3, 0);
	}

	const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
	const GameValue Level = Runtime.At(Runtime.Field(Hero, FieldId::BattleActorProgressValues), 0);

	if (RewardIndex == 0 || RewardIndex == 1 || RewardIndex == 2)
	{
		GameValue Coins = RewardRules::SmallPurse;

		if (RewardIndex == 1)
		{
			Coins =
				OfflineRequestLogic::RequestState(Runtime) == 0 ? RewardRules::StandardPurse : RewardRules::BonusPurse;
		}
		else if (RewardIndex == 2)
		{
			Coins = RewardRules::LargePurse;
		}

		const GameValue Wallet = Runtime.Field(Hero, FieldId::HeroStatsWallet);
		Runtime.SetAt(Wallet, 0, IntMath::Add(Runtime.At(Wallet, 0), Coins));
	}
	else if (RewardIndex == 3 || RewardIndex == 4)
	{
		GrantRewardLevels(Runtime, Self, Hero, Level, RewardIndex == 4);
	}
	else if (RewardIndex == 5 || RewardIndex == 6)
	{
		GrantStageEquipment(Runtime, Self);
	}

	SaveProgress(Runtime, Self);
	Runtime.SetField(Self, FieldId::SessionTablesRewardProgress, 2);
}

GameValue GameSessionLogic::ReadByteGroups(
	Engine& Runtime, GameValue Buffer, GameValue Offset, GameValue Groups, GameValue Column)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	for (GameValue GroupIndex = 0; GroupIndex < Runtime.Length(Groups); ++GroupIndex)
	{
		const GameValue Group = Runtime.At(Groups, GroupIndex);

		for (GameValue TableIndex = 0; TableIndex < Runtime.Length(Group); ++TableIndex)
		{
			const GameValue GroupEntry = Runtime.At(Group, TableIndex);

			// Row zero is excluded from both the reader and the writer.
			for (GameValue Index = 1; Index < Runtime.Length(GroupEntry); ++Index)
			{
				const GameValue Row = Runtime.At(GroupEntry, Index);
				Runtime.SetAt(Row, Column, int8_t(Runtime.At(Buffer, Offset)));
				Offset = IntMath::Add(Offset, 1);
			}
		}
	}

	return Offset;
}

GameValue GameSessionLogic::ReadByteTableRange(Engine& Runtime, GameValue Buffer, GameValue Offset, GameValue Table)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	for (GameValue TableIndex = 12; TableIndex <= 19; TableIndex = IntMath::Add(TableIndex, 1))
	{
		const GameValue Offset2 = Offset;
		Offset = IntMath::Add(Offset, 1);
		const GameValue TableEntry = Runtime.At(Runtime.At(Table, TableIndex), 1);
		Runtime.SetAt(TableEntry, 0, int8_t(int8_t(Runtime.At(Buffer, Offset2))));
	}

	return Offset;
}

GameValue GameSessionLogic::ReadByteTables(Engine& Runtime, GameValue Buffer, GameValue Offset, GameValue Tables)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	for (GameValue TableIndex = 0; TableIndex < Runtime.Length(Tables); ++TableIndex)
	{
		const GameValue TableEntry = Runtime.At(Tables, TableIndex);

		for (GameValue Index = 0; Index < Runtime.Length(TableEntry); ++Index)
		{
			const GameValue Row = Runtime.At(TableEntry, Index);

			for (GameValue Column = 0; Column < Runtime.Length(Row); ++Column)
			{
				Runtime.SetAt(Row, Column, int8_t(Runtime.At(Buffer, Offset)));
				Offset = IntMath::Add(Offset, 1);
			}
		}
	}

	return Offset;
}

GameValue GameSessionLogic::ReorderInventory(Engine& Runtime,
	GameValue Self,
	GameValue EquipmentOrder,
	GameValue UpgradeRows,
	GameValue SourceIndex,
	GameValue DestinationIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue ReorderInventoryResult = 0;

	if (SourceIndex == 0)
	{
		ReorderInventoryResult = Runtime.Array(Kind::ArrayOfByte, IntMath::Subtract(Runtime.Length(EquipmentOrder), 1));
		const GameValue Byte = DrawingContextLogic::FindByte(Runtime, int8_t(DestinationIndex), EquipmentOrder);
		GameValue Amount = IntMath::Subtract(Runtime.Length(EquipmentOrder), 1);
		GameValue ByteIndex = 0;

		while (ByteIndex < Runtime.Length(EquipmentOrder))
		{
			if (Runtime.At(Runtime.At(UpgradeRows, Runtime.At(EquipmentOrder, ByteIndex)), 0) == 0)
			{
				Amount = ByteIndex;
				break;
			}
			else
			{
				ByteIndex = IntMath::Add(ByteIndex, 1);
			}
		}

		GameValue RowIndex = 0;

		while (RowIndex < Byte)
		{
			Runtime.SetAt(ReorderInventoryResult, RowIndex, int8_t(Runtime.At(EquipmentOrder, RowIndex)));
			RowIndex = IntMath::Add(RowIndex, 1);
		}

		GameValue Byte2 = Byte;

		while (Byte2 < Amount)
		{
			Runtime.SetAt(ReorderInventoryResult, Byte2, int8_t(Runtime.At(EquipmentOrder, IntMath::Add(Byte2, 1))));
			Byte2 = IntMath::Add(Byte2, 1);
		}

		GameSessionLogic::ClearObjectRow(Runtime, Self, DestinationIndex);
	}
	else
	{
		if (SourceIndex == 1)
		{
			const GameValue Count = Runtime.Length(EquipmentOrder);

			if (Count >= Runtime.Field(Self, FieldId::SessionTablesUpgradeRowCount))
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 78, int16_t(-1));
				return EquipmentOrder;
			}

			GameValue Index = 0;

			while (Index < Runtime.Length(UpgradeRows))
			{
				if (Runtime.At(Runtime.At(UpgradeRows, Index), 0) == 0)
				{
					const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
					Runtime.SetAt(Counters, 12, int16_t(Index));
					break;
				}
				else
				{
					Index = IntMath::Add(Index, 1);
				}
			}

			ReorderInventoryResult = Runtime.Array(Kind::ArrayOfByte, IntMath::Add(Runtime.Length(EquipmentOrder), 1));
			GameValue Count2 = Runtime.Length(EquipmentOrder);
			const GameValue Count3 = Runtime.Length(EquipmentOrder);
			GameValue ByteIndex = 0;

			while (ByteIndex < Runtime.Length(EquipmentOrder))
			{
				const GameValue InsertionSlot = GameSessionLogic::InsertionSlot(Runtime, Self, DestinationIndex, 3);

				if (InsertionSlot < GameSessionLogic::InsertionSlot(Runtime,
										Self,
										Runtime.At(Runtime.At(UpgradeRows, Runtime.At(EquipmentOrder, ByteIndex)), 1),
										3))
				{
					Count2 = 0;
				}
				else
				{
					if (Runtime.At(Runtime.At(UpgradeRows, Runtime.At(EquipmentOrder, ByteIndex)), 0) == 1 &&
						ByteIndex != IntMath::Subtract(Runtime.Length(EquipmentOrder), 1))
					{
						const GameValue InsertionSlot2 =
							GameSessionLogic::InsertionSlot(Runtime, Self, DestinationIndex, 3);

						if (InsertionSlot2 >=
							GameSessionLogic::InsertionSlot(Runtime,
								Self,
								Runtime.At(Runtime.At(UpgradeRows, Runtime.At(EquipmentOrder, ByteIndex)), 1),
								3))
						{
							const GameValue InsertionSlot3 =
								GameSessionLogic::InsertionSlot(Runtime, Self, DestinationIndex, 3);

							if (InsertionSlot3 <
								GameSessionLogic::InsertionSlot(Runtime,
									Self,
									Runtime.At(
										Runtime.At(UpgradeRows, Runtime.At(EquipmentOrder, IntMath::Add(ByteIndex, 1))),
										1),
									3))
							{
								Count2 = IntMath::Add(ByteIndex, 1);
								break;
							}
						}
					}

					ByteIndex = IntMath::Add(ByteIndex, 1);
					continue;
				}

				break;
			}

			for (GameValue RowIndex = 0; RowIndex < Count2; RowIndex = IntMath::Add(RowIndex, 1))
			{
				Runtime.SetAt(ReorderInventoryResult, RowIndex, int8_t(Runtime.At(EquipmentOrder, RowIndex)));
			}

			for (GameValue Byte2 = Count3; Byte2 > Count2; Byte2 = IntMath::Add(Byte2, -1))
			{
				Runtime.SetAt(
					ReorderInventoryResult, Byte2, int8_t(Runtime.At(EquipmentOrder, IntMath::Subtract(Byte2, 1))));
			}

			Runtime.SetAt(ReorderInventoryResult,
				Count2,
				int8_t(int8_t(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 12))));
			GameSessionLogic::ClearObjectRow(
				Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 12));
			Runtime.SetAt(Runtime.At(UpgradeRows, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 12)),
				0,
				int8_t(1));
			const GameValue ByteRow =
				Runtime.At(UpgradeRows, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 12));
			Runtime.SetAt(ByteRow, 1, int8_t(DestinationIndex));
			const GameValue Counters2 = Runtime.Field(Self, FieldId::SessionTablesCounters);
			Runtime.SetAt(Counters2, 78, int16_t(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 12)));
		}
	}

	return ReorderInventoryResult;
}

void GameSessionLogic::SaveProgress(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue SaveProgressCells = Runtime.Array(Kind::ArrayOfInt, 2000);
	const GameValue AdjustedNumbers = IntMath::Add(1, IntMath::ShiftLeft(Runtime.Length(SaveProgressCells), 2));

	GameValue Bytes = Runtime.Array(Kind::ArrayOfByte, AdjustedNumbers);
	const GameValue Bytes2 = Runtime.Array(Kind::ArrayOfByte, 4);
	const GameValue RecordStorage = Runtime.New(Kind::RecordStorage);
	RecordStorageLogic::InitializeRecordStorage(
		Runtime, RecordStorage, Runtime.Field(Self, FieldId::ProgressDataDialogStoreName));

	if (RecordStorageLogic::Count(Runtime, RecordStorage) == 0)
	{
		Runtime.SetAt(Bytes, 0, int8_t(-1));
		RecordStorageLogic::Append(Runtime, RecordStorage, Bytes, 0, Runtime.Length(Bytes));
	}
	else
	{
		const GameValue Read = RecordStorageLogic::Read(Runtime, RecordStorage, 1);
		Bytes = Read;

		if (Runtime.Length(Read) != AdjustedNumbers)
		{
			const GameValue Bytes3 = Runtime.Array(Kind::ArrayOfByte, AdjustedNumbers);
			Bytes = Bytes3;
			Runtime.SetAt(Bytes3, 0, int8_t(-1));
			RecordStorageLogic::Write(Runtime, RecordStorage, 1, Bytes3, 0, Runtime.Length(Bytes3));
		}
	}

	GameValue NumberIndex = 0;
	GameValue Index = 1;

	while (NumberIndex < Runtime.Length(SaveProgressCells))
	{
		for (GameValue ByteIndex = 0; ByteIndex < Runtime.Length(Bytes2); ByteIndex = IntMath::Add(ByteIndex, 1))
		{
			const GameValue Index2 = Index;
			Index = IntMath::Add(Index, 1);
			Runtime.SetAt(Bytes2, ByteIndex, int8_t(Runtime.At(Bytes, Index2)));
		}

		Runtime.SetAt(SaveProgressCells, NumberIndex, int32_t(DrawingContextLogic::SaveChecksum(Runtime, Bytes2)));
		NumberIndex = IntMath::Add(NumberIndex, 1);
	}

	const int RewardIndex = int(Runtime.Field(Self, FieldId::SessionTablesRewardIndex));

	if (RewardIndex == 0 || RewardIndex == 1 || RewardIndex == 2)
	{
		Runtime.SetAt(SaveProgressCells,
			505,
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet), 0));
	}
	else if (RewardIndex == 3 || RewardIndex == 4)
	{
		Runtime.SetAt(SaveProgressCells,
			496,
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorProgressValues), 0));
		Runtime.SetAt(SaveProgressCells,
			497,
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorAttackValues), 0));
		Runtime.SetAt(SaveProgressCells,
			498,
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHitValues), 0));
		Runtime.SetAt(SaveProgressCells,
			502,
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth), 1));
		Runtime.SetAt(SaveProgressCells,
			503,
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy), 1));
		Runtime.SetAt(SaveProgressCells,
			504,
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHudValues), 0));
	}
	else if (RewardIndex == 5 || RewardIndex == 6)
	{
		Runtime.SetAt(SaveProgressCells,
			499,
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory));
		Runtime.SetAt(SaveProgressCells,
			500,
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeIndex));
		Runtime.SetAt(SaveProgressCells,
			501,
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex));
		GameValue Index2 = 292;

		for (GameValue Index3 = 0; Index3 < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesHudValues));
			Index3 = IntMath::Add(Index3, 1))
		{
			const GameValue Index4 = Index2;
			Index2 = IntMath::Add(Index2, 1);
			Runtime.SetAt(
				SaveProgressCells, Index4, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesHudValues), Index3));
		}

		GameValue Index5 = 322;

		for (GameValue Index6 = 0;
			Index6 < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEnchantmentValues));
			Index6 = IntMath::Add(Index6, 1))
		{
			const GameValue Index4 = Index5;
			Index5 = IntMath::Add(Index5, 1);
			Runtime.SetAt(SaveProgressCells,
				Index4,
				Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEnchantmentValues), Index6));
		}

		const GameValue UpgradeRowCount = Runtime.Field(Self, FieldId::SessionTablesUpgradeRowCount);
		static_cast<void>(GameSessionLogic::WriteSlotValues(Runtime,
			SaveProgressCells,
			382,
			UpgradeRowCount,
			Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder)));
		static_cast<void>(GameSessionLogic::WriteByteRows(
			Runtime, SaveProgressCells, 22, Runtime.Field(Self, FieldId::SessionTablesUpgradeRows)));
		static_cast<void>(GameSessionLogic::WriteGroupColumnThree(
			Runtime, SaveProgressCells, 1714, Runtime.Field(Self, FieldId::SessionTablesEquipmentGroups)));
		GameValue Index7 = 1638;

		for (GameValue Index8 = 0; Index8 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataProgressFlags));
			Index8 = IntMath::Add(Index8, 1))
		{
			GameValue Index4 = 0;

			while (Index4 < Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataProgressFlags), Index8)))
			{
				const GameValue Index9 = Index7;
				Index7 = IntMath::Add(Index7, 1);
				Runtime.SetAt(SaveProgressCells,
					Index9,
					Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataProgressFlags), Index8), Index4));
				Index4 = IntMath::Add(Index4, 1);
			}
		}

		GameValue Index10 = 1704;

		for (GameValue Index11 = 0; Index11 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataRewardStatus));
			Index11 = IntMath::Add(Index11, 1))
		{
			const GameValue Index4 = Index10;
			Index10 = IntMath::Add(Index10, 1);
			Runtime.SetAt(
				SaveProgressCells, Index4, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataRewardStatus), Index11));
		}
	}

	GameValue Index12 = 1;

	for (GameValue NumberIndex2 = 0; NumberIndex2 < Runtime.Length(SaveProgressCells);
		NumberIndex2 = IntMath::Add(NumberIndex2, 1))
	{
		const GameValue EncodeNumber =
			DrawingContextLogic::EncodeNumber(Runtime, Runtime.At(SaveProgressCells, NumberIndex2), 4);
		GameValue EncodeNumberIndex = 0;

		while (EncodeNumberIndex < Runtime.Length(EncodeNumber))
		{
			const GameValue Index2 = Index12;
			Index12 = IntMath::Add(Index12, 1);
			Runtime.SetAt(Bytes, Index2, int8_t(Runtime.At(EncodeNumber, EncodeNumberIndex)));
			EncodeNumberIndex = IntMath::Add(EncodeNumberIndex, 1);
		}
	}

	RecordStorageLogic::Write(Runtime, RecordStorage, 1, Bytes, 0, Runtime.Length(Bytes));
	RecordStorageLogic::Close(Runtime, RecordStorage);
	const GameValue RewardRows = Runtime.Array(
		Kind::ArrayOfInt, IntMath::Add(Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesRewardRows)), 1));

	const GameValue ScaledNumbers = IntMath::ShiftLeft(Runtime.Length(RewardRows), 2);
	const GameValue Bytes4 = Runtime.Array(Kind::ArrayOfByte, ScaledNumbers);
	GameValue NumberIndex3 = 0;

	for (GameValue Index13 = 0; Index13 < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesRewardRows));
		Index13 = IntMath::Add(Index13, 1))
	{
		const GameValue NumberIndex4 = NumberIndex3;
		NumberIndex3 = IntMath::Add(NumberIndex3, 1);
		Runtime.SetAt(RewardRows,
			NumberIndex4,
			Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesRewardRows), Index13), 3));
	}

	Runtime.SetAt(RewardRows, NumberIndex3, Runtime.Field(Self, FieldId::SessionTablesProgressSlot));
	GameValue Index14 = 0;

	for (GameValue NumberIndex5 = 0; NumberIndex5 < Runtime.Length(RewardRows);
		NumberIndex5 = IntMath::Add(NumberIndex5, 1))
	{
		const GameValue EncodeNumber =
			DrawingContextLogic::EncodeNumber(Runtime, Runtime.At(RewardRows, NumberIndex5), 4);

		for (GameValue EncodeNumberIndex = 0; EncodeNumberIndex < Runtime.Length(EncodeNumber);
			EncodeNumberIndex = IntMath::Add(EncodeNumberIndex, 1))
		{
			const GameValue Index2 = Index14;
			Index14 = IntMath::Add(Index14, 1);
			Runtime.SetAt(Bytes4, Index2, int8_t(Runtime.At(EncodeNumber, EncodeNumberIndex)));
		}
	}

	const GameValue RecordStorage2 = Runtime.New(Kind::RecordStorage);
	RecordStorageLogic::InitializeRecordStorage(
		Runtime, RecordStorage2, Runtime.Field(Self, FieldId::ProgressDataSaveStoreName));

	if (RecordStorageLogic::Count(Runtime, RecordStorage2) == 0)
	{
		RecordStorageLogic::Append(Runtime, RecordStorage2, Bytes4, 0, Runtime.Length(Bytes4));
	}
	else
	{
		RecordStorageLogic::Write(Runtime, RecordStorage2, 1, Bytes4, 0, Runtime.Length(Bytes4));
	}

	RecordStorageLogic::Close(Runtime, RecordStorage2);
}

GameValue GameSessionLogic::WriteByteGroups(
	Engine& Runtime, GameValue Buffer, GameValue Offset, GameValue Groups, GameValue Column)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	for (GameValue GroupIndex = 0; GroupIndex < Runtime.Length(Groups); ++GroupIndex)
	{
		const GameValue Group = Runtime.At(Groups, GroupIndex);

		for (GameValue TableIndex = 0; TableIndex < Runtime.Length(Group); ++TableIndex)
		{
			const GameValue GroupEntry = Runtime.At(Group, TableIndex);

			// Row zero is excluded from both the reader and the writer.
			for (GameValue Index = 1; Index < Runtime.Length(GroupEntry); ++Index)
			{
				const GameValue Row = Runtime.At(GroupEntry, Index);
				Runtime.SetAt(Buffer, Offset, Runtime.At(Row, Column));
				Offset = IntMath::Add(Offset, 1);
			}
		}
	}

	return Offset;
}

GameValue GameSessionLogic::WriteByteRows(Engine& Runtime, GameValue Buffer, GameValue Offset, GameValue Rows)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	for (GameValue Index = 0; Index < Runtime.Length(Rows); ++Index)
	{
		const GameValue Row = Runtime.At(Rows, Index);

		for (GameValue Column = 0; Column < Runtime.Length(Row); ++Column)
		{
			Runtime.SetAt(Buffer, Offset, Runtime.At(Row, Column));
			Offset = IntMath::Add(Offset, 1);
		}
	}

	return Offset;
}

GameValue GameSessionLogic::WriteGroupColumnThree(Engine& Runtime, GameValue Buffer, GameValue Offset, GameValue Groups)
{
	constexpr GameValue Column = 3;
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	for (GameValue GroupIndex = 0; GroupIndex < Runtime.Length(Groups); ++GroupIndex)
	{
		const GameValue Group = Runtime.At(Groups, GroupIndex);

		for (GameValue TableIndex = 0; TableIndex < Runtime.Length(Group); ++TableIndex)
		{
			const GameValue GroupEntry = Runtime.At(Group, TableIndex);

			// Row zero is excluded from both the reader and the writer.
			for (GameValue Index = 1; Index < Runtime.Length(GroupEntry); ++Index)
			{
				const GameValue Row = Runtime.At(GroupEntry, Index);
				Runtime.SetAt(Buffer, Offset, Runtime.At(Row, Column));
				Offset = IntMath::Add(Offset, 1);
			}
		}
	}

	return Offset;
}

GameValue GameSessionLogic::WriteSlotValues(
	Engine& Runtime, GameValue Buffer, GameValue Offset, GameValue Table, GameValue Count)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	for (GameValue CountIndex = 0; CountIndex < Table; CountIndex = IntMath::Add(CountIndex, 1))
	{
		if (CountIndex < Runtime.Length(Count))
		{
			const GameValue Offset2 = Offset;
			Offset = IntMath::Add(Offset, 1);
			Runtime.SetAt(Buffer, Offset2, Runtime.At(Count, CountIndex));
		}
		else
		{
			const GameValue Offset2 = Offset;
			Offset = IntMath::Add(Offset, 1);
			Runtime.SetAt(Buffer, Offset2, -1);
		}
	}

	return Offset;
}

void GameSessionLogic::GrantRewardLevels(
	Engine& Runtime, GameValue Self, GameValue Hero, GameValue Level, bool Enhanced)
{
	const GameValue Health = Runtime.Field(Hero, FieldId::BattleActorHealth);
	const GameValue Energy = Runtime.Field(Hero, FieldId::BattleActorEnergy);
	Runtime.SetAt(Health, 0, Runtime.At(Health, 1));
	Runtime.SetAt(Energy, 0, Runtime.At(Energy, 1));

	// Preserve the per-level callbacks and the experience limit of a single grant.
	const GameValue TargetLevel =
		IntMath::Add(Level, Enhanced ? RewardRules::EnhancedLevels : RewardRules::StandardLevels);

	for (GameValue Current = Level; Current < TargetLevel; ++Current)
	{
		GameValue Remaining = ExperienceForNextLevel(Runtime, Current);

		while (Remaining > 0)
		{
			const GameValue Award = std::min<GameValue>(Remaining, RewardRules::ExperiencePerGrant);
			ApplyHeroStats(Runtime, Self, Hero, Award);
			Remaining -= Award;
		}
	}

	Runtime.SetAt(Runtime.Field(Hero, FieldId::BattleActorFlags), 1, 0);
	SetActorState(Runtime, Hero, 0, 0);
	Runtime.SetField(Hero, FieldId::StageDataRestartAction, 1);

	if (Enhanced)
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesDefeatOptions), 0, RewardRules::EnhancedDuration);
		const bool Alternate = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90) == 1;
		ConfigureStageObject(Runtime,
			Self,
			Hero,
			19,
			Alternate ? 81 : 80,
			0,
			0,
			Runtime.Field(Hero, FieldId::StageDataFacing),
			26,
			1,
			1,
			-1,
			1,
			0);
		Runtime.SetAt(Runtime.Field(Hero, FieldId::BattleActorCombatValues), 0, 2);
	}
}

void GameSessionLogic::GrantStageEquipment(Engine& Runtime, GameValue Self)
{
	const GameValue Stage = Runtime.Field(Self, FieldId::AnimationLibraryStageIndex);
	const GameValue Groups = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentGroups), Stage);

	for (GameValue Index = 0; Index < Runtime.Length(Groups); ++Index)
	{
		const GameValue Group = Runtime.At(Groups, Index);
		const GameValue Location = Runtime.At(Runtime.At(Group, 0), 0);

		if (Location != Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex))
		{
			continue;
		}

		const GameValue Definition = Runtime.At(Group, 1);
		Runtime.SetAt(Definition, 3, 1);
		UpdateInventoryOrder(Runtime, Self, Runtime.At(Definition, 2), 1, 0);

		switch (Runtime.At(Definition, 2))
		{
			case 21:
			{
				TriggerEvent(Runtime, Self, 99);
				break;
			}
			case 23:
			{
				TriggerEvent(Runtime, Self, 101);
				break;
			}
			case 25:
			{
				TriggerEvent(Runtime, Self, 109);
				break;
			}
			default:
			{
				break;
			}
		}

		const GameValue Slot = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 78);
		const GameValue Item = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), Slot);
		Runtime.SetAt(Item, 2, RewardRules::EquipmentQuality);

		for (int Modifier = 0; Modifier < 3; ++Modifier)
		{
			Runtime.SetAt(Item, 3 + Modifier * 2, 1);
			Runtime.SetAt(Item, 4 + Modifier * 2, int8_t(Runtime.At(Definition, 7 + Modifier)));
		}

		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesHudValues), Slot, 0);
		const GameValue Equipment =
			Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentRows), Runtime.At(Item, 1));
		const GameValue Bonus = IntMath::Multiply(Runtime.At(Definition, 6), Runtime.At(Equipment, 0));
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesEnchantmentValues), Slot, Runtime.Divide(Bonus, 100));
		Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionEnemyActors), 0, 0);
		EquipItem(Runtime, Self, Slot);
		break;
	}
}
