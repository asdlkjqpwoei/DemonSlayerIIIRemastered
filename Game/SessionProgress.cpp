#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

void GameSessionLogic::ApplyReward(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (GameSessionLogic::IsHeld(Runtime, Self, 50) == 1 || GameSessionLogic::IsHeld(Runtime, Self, -1) == 1)
	{
		GameSessionLogic::ClearKeys(Runtime, Self);

		if (Runtime.Field(Self, FieldId::SessionTablesRewardProgress) != 0)
		{
			return;
		}

		if (Runtime.Field(Self, FieldId::SessionTablesRewardIndex) == 2)
		{
			Runtime.SetField(Self, FieldId::SessionTablesRewardIndex, 1);
		}
		else
		{
			if (Runtime.Field(Self, FieldId::SessionTablesRewardIndex) == 4)
			{
				Runtime.SetField(Self, FieldId::SessionTablesRewardIndex, 3);
			}
		}

		const GameValue RewardRows = Runtime.Field(Self, FieldId::SessionTablesRewardRows);
		const GameValue RewardIndexEntry =
			Runtime.At(Runtime.At(RewardRows, Runtime.Field(Self, FieldId::SessionTablesRewardIndex)), 2);
		const GameValue RewardRows2 = Runtime.Field(Self, FieldId::SessionTablesRewardRows);

		if (RewardIndexEntry <=
			Runtime.At(Runtime.At(RewardRows2, Runtime.Field(Self, FieldId::SessionTablesRewardIndex)), 1))
		{
			Runtime.SetField(Self, FieldId::SessionTablesRewardAmount, 1);
			return;
		}

		const GameValue RewardRows3 = Runtime.Field(Self, FieldId::SessionTablesRewardRows);
		const GameValue RewardIndexEntry2 =
			Runtime.At(Runtime.At(RewardRows3, Runtime.Field(Self, FieldId::SessionTablesRewardIndex)), 2);
		const GameValue RewardRows4 = Runtime.Field(Self, FieldId::SessionTablesRewardRows);
		const GameValue RewardIndexEntry3 = IntMath::Subtract(RewardIndexEntry2,
			Runtime.At(Runtime.At(RewardRows4, Runtime.Field(Self, FieldId::SessionTablesRewardIndex)), 3));
		const GameValue RewardRows5 = Runtime.Field(Self, FieldId::SessionTablesRewardRows);
		Runtime.SetField(Self,
			FieldId::SessionTablesRewardAmount,
			Runtime.Divide(RewardIndexEntry3,
				Runtime.At(Runtime.At(RewardRows5, Runtime.Field(Self, FieldId::SessionTablesRewardIndex)), 1)));
		return;
	}

	if (GameSessionLogic::IsHeld(Runtime, Self, 56) == 1 || GameSessionLogic::IsHeld(Runtime, Self, -2) == 1)
	{
		GameSessionLogic::ClearKeys(Runtime, Self);

		if (Runtime.Field(Self, FieldId::SessionTablesRewardProgress) != 0)
		{
			return;
		}

		if (Runtime.Field(Self, FieldId::SessionTablesRewardIndex) == 1)
		{
			Runtime.SetField(Self, FieldId::SessionTablesRewardIndex, 2);
		}
		else
		{
			if (Runtime.Field(Self, FieldId::SessionTablesRewardIndex) == 3)
			{
				Runtime.SetField(Self, FieldId::SessionTablesRewardIndex, 4);
			}
		}

		const GameValue RewardRows = Runtime.Field(Self, FieldId::SessionTablesRewardRows);
		const GameValue RewardIndexEntry =
			Runtime.At(Runtime.At(RewardRows, Runtime.Field(Self, FieldId::SessionTablesRewardIndex)), 2);
		const GameValue RewardRows2 = Runtime.Field(Self, FieldId::SessionTablesRewardRows);

		if (RewardIndexEntry <=
			Runtime.At(Runtime.At(RewardRows2, Runtime.Field(Self, FieldId::SessionTablesRewardIndex)), 1))
		{
			Runtime.SetField(Self, FieldId::SessionTablesRewardAmount, 1);
			return;
		}

		const GameValue RewardRows3 = Runtime.Field(Self, FieldId::SessionTablesRewardRows);
		const GameValue RewardIndexEntry2 =
			Runtime.At(Runtime.At(RewardRows3, Runtime.Field(Self, FieldId::SessionTablesRewardIndex)), 2);
		const GameValue RewardRows4 = Runtime.Field(Self, FieldId::SessionTablesRewardRows);
		const GameValue RewardIndexEntry3 = IntMath::Subtract(RewardIndexEntry2,
			Runtime.At(Runtime.At(RewardRows4, Runtime.Field(Self, FieldId::SessionTablesRewardIndex)), 3));
		const GameValue RewardRows5 = Runtime.Field(Self, FieldId::SessionTablesRewardRows);
		Runtime.SetField(Self,
			FieldId::SessionTablesRewardAmount,
			Runtime.Divide(RewardIndexEntry3,
				Runtime.At(Runtime.At(RewardRows5, Runtime.Field(Self, FieldId::SessionTablesRewardIndex)), 1)));
		return;
	}

	if (GameSessionLogic::IsHeld(Runtime, Self, 53) != 1 && GameSessionLogic::IsHeld(Runtime, Self, -6) != 1 &&
		GameSessionLogic::IsHeld(Runtime, Self, -5) != 1)
	{
		if (GameSessionLogic::IsHeld(Runtime, Self, -7) != 1 && GameSessionLogic::IsHeld(Runtime, Self, -11) != 1)
		{
			return;
		}

		GameSessionLogic::ClearKeys(Runtime, Self);

		const int RewardProgress = int(Runtime.Field(Self, FieldId::SessionTablesRewardProgress));

		if (RewardProgress == 0 || RewardProgress == 4)
		{
			const int RewardIndex = int(Runtime.Field(Self, FieldId::SessionTablesRewardIndex));

			if (RewardIndex == 0 || RewardIndex == 7)
			{
				Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
				const GameValue Mode = Runtime.Field(Self, FieldId::GameSessionMode);
				DrawingContextLogic::PushState(
					Runtime, Mode, Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 1));
				const GameValue Screen = Runtime.Field(Self, FieldId::GameSessionScreen);
				DrawingContextLogic::PushByteState(
					Runtime, Screen, Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 1));
				return;
			}
			else if (RewardIndex == 1 || RewardIndex == 2)
			{
				const GameValue Mode = Runtime.Field(Self, FieldId::GameSessionMode);
				DrawingContextLogic::PushState(
					Runtime, Mode, Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 1));
				const GameValue Screen = Runtime.Field(Self, FieldId::GameSessionScreen);
				DrawingContextLogic::PushByteState(
					Runtime, Screen, Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 1));
				return;
			}
			else if (RewardIndex == 3 || RewardIndex == 4)
			{
				const GameValue Mode = Runtime.Field(Self, FieldId::GameSessionMode);
				DrawingContextLogic::PushState(
					Runtime, Mode, Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 1));
				const GameValue Screen = Runtime.Field(Self, FieldId::GameSessionScreen);
				DrawingContextLogic::PushByteState(
					Runtime, Screen, Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 1));
				return;
			}
			else if (RewardIndex == 5 || RewardIndex == 6)
			{
				Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
				DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
				DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
				return;
			}

			return;
		}
		else
		{
			return;
		}
	}

	const int RewardProgress = int(Runtime.Field(Self, FieldId::SessionTablesRewardProgress));

	if (RewardProgress == 0 || RewardProgress == 4)
	{
		// The confirmation guard above already accepts the weapon and menu keys.
		Runtime.SetField(Self, FieldId::SessionTablesRewardProgress, 2);
		GameSessionLogic::ProcessReward(Runtime, Self);
	}
	else
	{
		switch (RewardProgress)
		{
			case 1:
			{
				break;
			}
			default:
			{
				break;
			}
			case 2:
			{
				const int RewardIndex = int(Runtime.Field(Self, FieldId::SessionTablesRewardIndex));

				if (RewardIndex == 0 || RewardIndex == 7)
				{
					Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
					DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
					DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
				}
				else if (RewardIndex == 1 || RewardIndex == 2)
				{
					const GameValue Mode = Runtime.Field(Self, FieldId::GameSessionMode);
					DrawingContextLogic::PushState(
						Runtime, Mode, Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 1));
					const GameValue Screen = Runtime.Field(Self, FieldId::GameSessionScreen);
					DrawingContextLogic::PushByteState(
						Runtime, Screen, Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 1));
				}
				else if (RewardIndex == 3 || RewardIndex == 4)
				{
					Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 72, int16_t(0));
					Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
					DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
					DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
					GameSessionLogic::ResumeMusic(Runtime, Self);
				}
				else if (RewardIndex == 5 || RewardIndex == 6)
				{
					Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
					DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
					DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
				}

				Runtime.SetField(Self, FieldId::SessionTablesRewardProgress, 0);
				break;
			}
			case 3:
			{
				Runtime.SetField(Self, FieldId::SessionTablesRewardProgress, 0);
				break;
			}
		}
	}

	GameSessionLogic::ClearKeys(Runtime, Self);
}

void GameSessionLogic::GrantBonus(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Matches = 0;

	if (Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesRewardRows), Index), 0) == 0)
	{
		const GameValue RewardRowEntry =
			Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesRewardRows), Index), 3);

		if (RewardRowEntry < Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesRewardRows), Index), 2))
		{
			Matches = 1;
		}
	}
	else
	{
		Matches = 1;
	}

	if (Matches == 0)
	{
		if (Index != 0)
		{
			if (Index != 5)
			{
				return;
			}

			GameSessionLogic::ConfigureMapObject(Runtime, Self);
			GameSessionLogic::OpenMenuPage(Runtime, Self);
			return;
		}

		GameSessionLogic::ConfigureMapObject(Runtime, Self);

		if (Runtime.Field(Self, FieldId::SessionTablesHelpText) == 0)
		{
			Runtime.SetField(Self,
				FieldId::SessionTablesHelpText,
				DrawingContextLogic::LoadTextRows(Runtime, Runtime.Intern(ResourceNames::PathDataDataGamesecretMid)));
		}

		Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 1);
		DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 4);
		DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 32);
		Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 0, 0);
		GameSessionLogic::ResetMenus(Runtime, Self);
		GameSessionLogic::ConfigureStageMarker(Runtime, Self);
		GameSessionLogic::StopMusic(Runtime, Self);
		return;
	}

	GameSessionLogic::ConfigureMapObject(Runtime, Self);
	const GameValue RewardRowEntry2 =
		Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesRewardRows), Index), 2);

	if (RewardRowEntry2 > Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesRewardRows), Index), 1))
	{
		const GameValue RewardRowEntry =
			Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesRewardRows), Index), 2);
		const GameValue RewardRowEntry3 = IntMath::Subtract(
			RewardRowEntry, Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesRewardRows), Index), 3));
		Runtime.SetField(Self,
			FieldId::SessionTablesRewardAmount,
			Runtime.Divide(RewardRowEntry3,
				Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesRewardRows), Index), 1)));
	}
	else
	{
		Runtime.SetField(Self, FieldId::SessionTablesRewardAmount, 1);
	}

	DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 4);
	DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 31);
	Runtime.SetField(Self, FieldId::SessionTablesRewardProgress, 0);
	Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 1);
	Runtime.SetField(Self, FieldId::SessionTablesRewardIndex, Index);
	GameSessionLogic::ConfigureStageMarker(Runtime, Self);
}

void GameSessionLogic::LoadGame(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RewardRows = Runtime.Array(
		Kind::ArrayOfInt, IntMath::Add(Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesRewardRows)), 1));

	const GameValue ScaledNumbers = IntMath::ShiftLeft(Runtime.Length(RewardRows), 2);

	GameValue Bytes = Runtime.Array(Kind::ArrayOfByte, ScaledNumbers);
	GameValue Bytes2 = Runtime.Array(Kind::ArrayOfByte, 4);
	const GameValue RecordStorage = Runtime.New(Kind::RecordStorage);
	RecordStorageLogic::InitializeRecordStorage(
		Runtime, RecordStorage, Runtime.Field(Self, FieldId::ProgressDataSaveStoreName));

	if (RecordStorageLogic::Count(Runtime, RecordStorage) == 0)
	{
		const GameValue Count = Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesRewardRows));
		Runtime.SetAt(RewardRows, Count, Runtime.Field(Self, FieldId::SessionTablesSaveMarker));
		GameValue NumberIndex = 0;
		GameValue Index = 0;

		while (NumberIndex < Runtime.Length(RewardRows))
		{
			Bytes2 = DrawingContextLogic::EncodeNumber(Runtime, Runtime.At(RewardRows, NumberIndex), 4);
			GameValue ByteIndex = 0;

			while (ByteIndex < Runtime.Length(Bytes2))
			{
				const GameValue Index2 = Index;
				Index = IntMath::Add(Index, 1);
				Runtime.SetAt(Bytes, Index2, int8_t(Runtime.At(Bytes2, ByteIndex)));
				ByteIndex = IntMath::Add(ByteIndex, 1);
			}

			NumberIndex = IntMath::Add(NumberIndex, 1);
		}

		RecordStorageLogic::Append(Runtime, RecordStorage, Bytes, 0, Runtime.Length(Bytes));
	}
	else
	{
		const GameValue Read = RecordStorageLogic::Read(Runtime, RecordStorage, 1);
		Bytes = Read;

		if (Runtime.Length(Read) != ScaledNumbers)
		{
			const GameValue Count = Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesRewardRows));
			Runtime.SetAt(RewardRows, Count, Runtime.Field(Self, FieldId::SessionTablesSaveMarker));
			GameValue NumberIndex = 0;
			GameValue Index = 0;

			while (NumberIndex < Runtime.Length(RewardRows))
			{
				Bytes2 = DrawingContextLogic::EncodeNumber(Runtime, Runtime.At(RewardRows, NumberIndex), 4);
				GameValue ByteIndex = 0;

				while (ByteIndex < Runtime.Length(Bytes2))
				{
					const GameValue Index2 = Index;
					Index = IntMath::Add(Index, 1);
					Runtime.SetAt(Read, Index2, int8_t(Runtime.At(Bytes2, ByteIndex)));
					ByteIndex = IntMath::Add(ByteIndex, 1);
				}

				NumberIndex = IntMath::Add(NumberIndex, 1);
			}

			RecordStorageLogic::Write(Runtime, RecordStorage, 1, Read, 0, Runtime.Length(Read));
		}
	}

	GameValue NumberIndex2 = 0;
	GameValue Index3 = 0;

	while (NumberIndex2 < Runtime.Length(RewardRows))
	{
		for (GameValue ByteIndex = 0; ByteIndex < Runtime.Length(Bytes2); ByteIndex = IntMath::Add(ByteIndex, 1))
		{
			const GameValue Index = Index3;
			Index3 = IntMath::Add(Index3, 1);
			Runtime.SetAt(Bytes2, ByteIndex, int8_t(Runtime.At(Bytes, Index)));
		}

		Runtime.SetAt(RewardRows, NumberIndex2, int32_t(DrawingContextLogic::SaveChecksum(Runtime, Bytes2)));
		NumberIndex2 = IntMath::Add(NumberIndex2, 1);
	}

	GameValue NumberIndex3 = 0;

	for (GameValue Index4 = 0; Index4 < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesRewardRows));
		Index4 = IntMath::Add(Index4, 1))
	{
		const GameValue NumberIndex = NumberIndex3;
		NumberIndex3 = IntMath::Add(NumberIndex3, 1);
		const GameValue RewardRowEntry = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesRewardRows), Index4);
		Runtime.SetAt(RewardRowEntry, 3, Runtime.At(RewardRows, NumberIndex));
	}

	Runtime.SetField(Self, FieldId::SessionTablesProgressSlot, Runtime.At(RewardRows, NumberIndex3));
	RecordStorageLogic::Close(Runtime, RecordStorage);
	Runtime.OpenStory(Self);
}

void GameSessionLogic::SaveGame(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::GameSessionHero, 0);
	const GameValue SaveGameCells = Runtime.Array(Kind::ArrayOfInt, 2000);
	const GameValue AdjustedNumbers = IntMath::Add(1, IntMath::ShiftLeft(Runtime.Length(SaveGameCells), 2));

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

	const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
	Runtime.SetAt(Counters, 34, int16_t(int16_t(Runtime.At(Bytes, 0))));
	RecordStorageLogic::Close(Runtime, RecordStorage);
	GameValue NumberIndex = 0;
	GameValue Index = 1;

	while (NumberIndex < Runtime.Length(SaveGameCells))
	{
		for (GameValue ByteIndex = 0; ByteIndex < Runtime.Length(Bytes2); ByteIndex = IntMath::Add(ByteIndex, 1))
		{
			const GameValue Index2 = Index;
			Index = IntMath::Add(Index, 1);
			Runtime.SetAt(Bytes2, ByteIndex, int8_t(Runtime.At(Bytes, Index2)));
		}

		Runtime.SetAt(SaveGameCells, NumberIndex, int32_t(DrawingContextLogic::SaveChecksum(Runtime, Bytes2)));
		NumberIndex = IntMath::Add(NumberIndex, 1);
	}

	Runtime.SetField(Self, FieldId::AnimationLibraryStageIndex, Runtime.At(SaveGameCells, 0));
	Runtime.SetField(Self, FieldId::AnimationLibraryLocationIndex, Runtime.At(SaveGameCells, 1));
	const GameValue ByteGroups = GameSessionLogic::ReadByteGroups(
		Runtime, SaveGameCells, 2, Runtime.Field(Self, FieldId::SessionTablesAttackPatterns), 0);
	const GameValue ByteGroups2 = GameSessionLogic::ReadByteGroups(
		Runtime, SaveGameCells, ByteGroups, Runtime.Field(Self, FieldId::SessionTablesAttackPatterns), 6);
	const GameValue UpgradeRows = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
	GameValue Index3 = ByteGroups2;

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(UpgradeRows); RowIndex = IntMath::Add(RowIndex, 1))
	{
		GameValue Index2 = 0;

		while (Index2 < Runtime.Length(Runtime.At(UpgradeRows, RowIndex)))
		{
			const GameValue Index4 = Index3;
			Index3 = IntMath::Add(Index3, 1);
			const GameValue UpgradeRowEntry = Runtime.At(UpgradeRows, RowIndex);
			Runtime.SetAt(UpgradeRowEntry, Index2, int8_t(int8_t(Runtime.At(SaveGameCells, Index4))));
			Index2 = IntMath::Add(Index2, 1);
		}
	}

	GameValue Index5 = Index3;

	for (GameValue Index6 = 0; Index6 < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesHudValues));
		Index6 = IntMath::Add(Index6, 1))
	{
		const GameValue Index2 = Index5;
		Index5 = IntMath::Add(Index5, 1);
		const GameValue HudValues = Runtime.Field(Self, FieldId::SessionTablesHudValues);
		Runtime.SetAt(HudValues, Index6, Runtime.At(SaveGameCells, Index2));
	}

	for (GameValue Index7 = 0; Index7 < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEnchantmentValues));
		Index7 = IntMath::Add(Index7, 1))
	{
		const GameValue Index2 = Index5;
		Index5 = IntMath::Add(Index5, 1);
		const GameValue EnchantmentValues = Runtime.Field(Self, FieldId::SessionTablesEnchantmentValues);
		Runtime.SetAt(EnchantmentValues, Index7, Runtime.At(SaveGameCells, Index2));
	}

	for (GameValue Index8 = 0; Index8 < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues));
		Index8 = IntMath::Add(Index8, 1))
	{
		const GameValue Index2 = Index5;
		Index5 = IntMath::Add(Index5, 1);
		const GameValue EquipmentValues = Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
		Runtime.SetAt(EquipmentValues, Index8, Runtime.At(SaveGameCells, Index2));
	}

	Runtime.SetField(Self,
		FieldId::SessionTablesEquipmentOrder,
		GameSessionLogic::PackSaveValues(
			Runtime, SaveGameCells, Index5, Runtime.Field(Self, FieldId::SessionTablesUpgradeRowCount)));
	const GameValue Index9 = IntMath::Add(Index5, Runtime.Field(Self, FieldId::SessionTablesUpgradeRowCount));
	Runtime.SetField(Self,
		FieldId::SessionTablesItemOrder,
		GameSessionLogic::PackSaveValues(
			Runtime, SaveGameCells, Index9, Runtime.Field(Self, FieldId::SessionTablesDialogValue)));
	const GameValue Index10 = IntMath::Add(Index9, Runtime.Field(Self, FieldId::SessionTablesDialogValue));
	Runtime.SetField(Self,
		FieldId::SessionTablesItemChanges,
		GameSessionLogic::PackSaveValues(
			Runtime, SaveGameCells, Index10, Runtime.Field(Self, FieldId::SessionTablesDialogChoice)));
	const GameValue Index11 = IntMath::Add(Index10, Runtime.Field(Self, FieldId::SessionTablesDialogChoice));
	Runtime.SetField(Self,
		FieldId::SessionTablesStatChanges,
		GameSessionLogic::PackSaveValues(
			Runtime, SaveGameCells, Index11, Runtime.Field(Self, FieldId::SessionTablesDialogOption)));
	GameValue Index12 = IntMath::Add(Index11, Runtime.Field(Self, FieldId::SessionTablesDialogOption));

	for (GameValue InventoryIndex = 0;
		InventoryIndex < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesInventory));
		InventoryIndex = IntMath::Add(InventoryIndex, 1))
	{
		const GameValue Index2 = Index12;
		Index12 = IntMath::Add(Index12, 1);
		const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
		Runtime.SetAt(Inventory, InventoryIndex, Runtime.At(SaveGameCells, Index2));
	}

	const GameValue Index13 = Index12;
	const GameValue Index14 = IntMath::Add(Index12, 1);
	const GameValue CameraPosition = Runtime.Static(Kind::GameSession, Shared::GameSessionCameraPosition);
	Runtime.SetAt(CameraPosition, 0, Runtime.At(SaveGameCells, Index13));

	const GameValue Index16 = IntMath::Add(Index14, 1);
	const GameValue CameraPosition2 = Runtime.Static(Kind::GameSession, Shared::GameSessionCameraPosition);
	Runtime.SetAt(CameraPosition2, 1, Runtime.At(SaveGameCells, Index14));
	const GameValue CameraPositionEntry =
		Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionCameraPosition), 0);
	const GameValue CameraPositionEntry2 =
		Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionCameraPosition), 1);
	const GameValue MapHeight = Runtime.Field(Self, FieldId::AnimationLibraryMapHeight);
	const GameValue MapWidth = Runtime.Field(Self, FieldId::AnimationLibraryMapWidth);
	const GameValue StageActor = GameSessionLogic::CreateStageActor(Runtime,
		Self,
		0,
		1,
		CameraPositionEntry,
		CameraPositionEntry2,
		0,
		MapHeight,
		MapWidth,
		Runtime.Field(Self, FieldId::AnimationLibraryMapHeight),
		1);
	Runtime.Check(StageActor, Kind::HeroStats);
	Runtime.SetField(Self, FieldId::GameSessionHero, StageActor);
	const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
	const GameValue CameraPositionEntry3 =
		Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionCameraPosition), 0);
	BattleActorLogic::SetWorldPosition(Runtime,
		Hero,
		CameraPositionEntry3,
		Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionCameraPosition), 1));

	const GameValue Index18 = IntMath::Add(Index16, 1);
	const GameValue Hero6 =
		Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorProgressValues);
	Runtime.SetAt(Hero6, 0, Runtime.At(SaveGameCells, Index16));

	const GameValue Index20 = IntMath::Add(Index18, 1);
	const GameValue Hero7 =
		Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorAttackValues);
	Runtime.SetAt(Hero7, 0, Runtime.At(SaveGameCells, Index18));

	const GameValue Index22 = IntMath::Add(Index20, 1);
	const GameValue Hero8 = Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHitValues);
	Runtime.SetAt(Hero8, 0, Runtime.At(SaveGameCells, Index20));

	const GameValue Index24 = IntMath::Add(Index22, 1);
	const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
	Runtime.SetField(Hero2, FieldId::BattleActorUpgradeCategory, int8_t(Runtime.At(SaveGameCells, Index22)));

	const GameValue Index26 = IntMath::Add(Index24, 1);
	const GameValue Hero3 = Runtime.Field(Self, FieldId::GameSessionHero);
	Runtime.SetField(Hero3, FieldId::BattleActorUpgradeIndex, int8_t(Runtime.At(SaveGameCells, Index24)));

	const GameValue Index28 = IntMath::Add(Index26, 1);
	const GameValue Hero4 = Runtime.Field(Self, FieldId::GameSessionHero);
	Runtime.SetField(Hero4, FieldId::StageDataVariantIndex, int8_t(Runtime.At(SaveGameCells, Index26)));

	const GameValue Index30 = IntMath::Add(Index28, 1);
	const GameValue Health = Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth);
	Runtime.SetAt(Health, 1, Runtime.At(SaveGameCells, Index28));

	const GameValue Index32 = IntMath::Add(Index30, 1);
	const GameValue Energy = Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy);
	Runtime.SetAt(Energy, 1, Runtime.At(SaveGameCells, Index30));

	const GameValue Index34 = IntMath::Add(Index32, 1);
	const GameValue Hero9 = Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHudValues);
	Runtime.SetAt(Hero9, 0, Runtime.At(SaveGameCells, Index32));

	const GameValue Index36 = IntMath::Add(Index34, 1);
	const GameValue Wallet = Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet);
	Runtime.SetAt(Wallet, 0, Runtime.At(SaveGameCells, Index34));

	const GameValue Index38 = IntMath::Add(Index36, 1);
	const GameValue PlayerPosition = Runtime.Field(Self, FieldId::GameSessionPlayerPosition);
	Runtime.SetAt(PlayerPosition, 0, Runtime.At(SaveGameCells, Index36));

	const GameValue Index40 = IntMath::Add(Index38, 1);
	const GameValue PlayerPosition2 = Runtime.Field(Self, FieldId::GameSessionPlayerPosition);
	Runtime.SetAt(PlayerPosition2, 1, Runtime.At(SaveGameCells, Index38));

	const GameValue Index42 = IntMath::Add(Index40, 1);
	const GameValue Hero5 = Runtime.Field(Self, FieldId::GameSessionHero);
	Runtime.SetField(Hero5, FieldId::StageDataFacing, int8_t(Runtime.At(SaveGameCells, Index40)));
	const GameValue ByteTableRange = GameSessionLogic::ReadByteTableRange(
		Runtime, SaveGameCells, Index42, Runtime.Field(Self, FieldId::ProgressDataActorModels));
	const GameValue ByteTables = GameSessionLogic::ReadByteTables(
		Runtime, SaveGameCells, ByteTableRange, Runtime.Field(Self, FieldId::SessionResourcesMapData));
	const GameValue StageEnemies = Runtime.Field(Self, FieldId::SessionResourcesStageEnemies);
	GameValue Index43 = ByteTables;

	for (GameValue RowIndex2 = 0; RowIndex2 < Runtime.Length(StageEnemies); RowIndex2 = IntMath::Add(RowIndex2, 1))
	{
		if (Runtime.Length(Runtime.At(StageEnemies, RowIndex2)) > 0)
		{
			GameValue Index2 = 0;

			while (Index2 < Runtime.Length(Runtime.At(StageEnemies, RowIndex2)))
			{
				const GameValue Index4 = Index43;
				Index43 = IntMath::Add(Index43, 1);
				const GameValue StageEnemieEntry = Runtime.At(StageEnemies, RowIndex2);
				Runtime.SetAt(StageEnemieEntry, Index2, int8_t(int8_t(Runtime.At(SaveGameCells, Index4))));
				Index2 = IntMath::Add(Index2, 1);
			}
		}
	}

	GameValue Index44 = Index43;

	for (GameValue Index45 = 0; Index45 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataStageRecords));
		Index45 = IntMath::Add(Index45, 1))
	{
		GameValue Index2 = 0;

		while (Index2 < Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataStageRecords), Index45)))
		{
			const GameValue Index4 = Index44;
			Index44 = IntMath::Add(Index44, 1);
			const GameValue StageRecordEntry =
				Runtime.At(Runtime.Field(Self, FieldId::ProgressDataStageRecords), Index45);
			Runtime.SetAt(StageRecordEntry, Index2, int8_t(int8_t(Runtime.At(SaveGameCells, Index4))));
			Index2 = IntMath::Add(Index2, 1);
		}
	}

	for (GameValue Index46 = 70; Index46 <= 115; Index46 = IntMath::Add(Index46, 1))
	{
		const GameValue Index2 = Index44;
		Index44 = IntMath::Add(Index44, 1);
		const GameValue MapObjectEntry = Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMapObjects), Index46);
		Runtime.SetAt(MapObjectEntry, 0, int8_t(int8_t(Runtime.At(SaveGameCells, Index2))));
	}

	for (GameValue Index47 = 0; Index47 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataDialogEvents));
		Index47 = IntMath::Add(Index47, 1))
	{
		const GameValue Index2 = Index44;
		Index44 = IntMath::Add(Index44, 1);
		const GameValue DialogEventEntry = Runtime.At(Runtime.Field(Self, FieldId::ProgressDataDialogEvents), Index47);
		Runtime.SetAt(DialogEventEntry, 0, int16_t(int8_t(Runtime.At(SaveGameCells, Index2))));
	}

	for (GameValue Index48 = 0; Index48 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataPlayTimeValues));
		Index48 = IntMath::Add(Index48, 1))
	{
		const GameValue Index2 = Index44;
		Index44 = IntMath::Add(Index44, 1);
		const GameValue PlayTimeValues = Runtime.Field(Self, FieldId::ProgressDataPlayTimeValues);
		Runtime.SetAt(PlayTimeValues, Index48, Runtime.At(SaveGameCells, Index2));
	}

	for (GameValue Index49 = 0; Index49 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataRewardThresholds));
		Index49 = IntMath::Add(Index49, 1))
	{
		const GameValue Index2 = Index44;
		Index44 = IntMath::Add(Index44, 1);
		const GameValue RewardThresholds = Runtime.Field(Self, FieldId::ProgressDataRewardThresholds);
		Runtime.SetAt(RewardThresholds, Index49, Runtime.At(SaveGameCells, Index2));
	}

	for (GameValue Index50 = 0; Index50 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataProgressFlags));
		Index50 = IntMath::Add(Index50, 1))
	{
		GameValue Index2 = 0;

		while (Index2 < Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataProgressFlags), Index50)))
		{
			const GameValue Index4 = Index44;
			Index44 = IntMath::Add(Index44, 1);
			const GameValue ProgressFlagEntry =
				Runtime.At(Runtime.Field(Self, FieldId::ProgressDataProgressFlags), Index50);
			Runtime.SetAt(ProgressFlagEntry, Index2, int8_t(int8_t(Runtime.At(SaveGameCells, Index4))));
			Index2 = IntMath::Add(Index2, 1);
		}
	}

	for (GameValue Index51 = 0; Index51 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataRewardClaims));
		Index51 = IntMath::Add(Index51, 1))
	{
		const GameValue Index2 = Index44;
		Index44 = IntMath::Add(Index44, 1);
		const GameValue RewardClaims = Runtime.Field(Self, FieldId::ProgressDataRewardClaims);
		Runtime.SetAt(RewardClaims, Index51, int8_t(int8_t(Runtime.At(SaveGameCells, Index2))));
	}

	for (GameValue Index52 = 0; Index52 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataRewardStatus));
		Index52 = IntMath::Add(Index52, 1))
	{
		const GameValue Index2 = Index44;
		Index44 = IntMath::Add(Index44, 1);
		const GameValue RewardStatus = Runtime.Field(Self, FieldId::ProgressDataRewardStatus);
		Runtime.SetAt(RewardStatus, Index52, int8_t(int8_t(Runtime.At(SaveGameCells, Index2))));
	}

	const GameValue EquipmentGroups = Runtime.Field(Self, FieldId::SessionTablesEquipmentGroups);
	const GameValue Index53 = Index44;

	GameValue Index54 = Index53;

	for (GameValue RowIndex3 = 0; RowIndex3 < Runtime.Length(EquipmentGroups); RowIndex3 = IntMath::Add(RowIndex3, 1))
	{
		if (Runtime.Length(Runtime.At(EquipmentGroups, RowIndex3)) > 0)
		{
			for (GameValue Index2 = 0; Index2 < Runtime.Length(Runtime.At(EquipmentGroups, RowIndex3));
				Index2 = IntMath::Add(Index2, 1))
			{
				if (Runtime.Length(Runtime.At(Runtime.At(EquipmentGroups, RowIndex3), Index2)) > 0)
				{
					for (GameValue Index4 = 1;
						Index4 < Runtime.Length(Runtime.At(Runtime.At(EquipmentGroups, RowIndex3), Index2));
						Index4 = IntMath::Add(Index4, 1))
					{
						const GameValue Index55 = Index54;
						Index54 = IntMath::Add(Index54, 1);
						const GameValue EquipmentGroupEntry =
							Runtime.At(Runtime.At(Runtime.At(EquipmentGroups, RowIndex3), Index2), Index4);
						Runtime.SetAt(EquipmentGroupEntry, 3, int8_t(int8_t(Runtime.At(SaveGameCells, Index55))));
					}
				}
			}
		}
	}

	const GameValue Health2 = Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth);
	Runtime.SetAt(Health2,
		0,
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth), 1));
	const GameValue Energy2 = Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy);
	Runtime.SetAt(Energy2,
		0,
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy), 1));

	for (GameValue Index56 = 0; Index56 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataEquipmentImages));
		Index56 = IntMath::Add(Index56, 1))
	{
		const GameValue EquipmentImageEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), 0);
		const GameValue EquipmentImageEntry2 =
			Runtime.At(Runtime.Field(Self, FieldId::ProgressDataEquipmentImages), Index56);
		const GameValue EquipmentImageEntry3 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), 0);
		const GameValue EquipmentRows = Runtime.Field(Self, FieldId::ProgressDataEquipmentRows);
		Runtime.SetAt(EquipmentImageEntry,
			EquipmentImageEntry2,
			Runtime.At(EquipmentImageEntry3,
				Runtime.At(
					Runtime.At(EquipmentRows,
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex)),
					Index56)));
	}

	const GameValue Hero10 =
		Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHudValues);
	Runtime.SetAt(Hero10,
		1,
		GameSessionLogic::ExperienceForNextLevel(Runtime,
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorProgressValues), 0)));
}

void GameSessionLogic::StartGame(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(
		Self, FieldId::AnimationLibraryPreviousStage, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
	Runtime.SetField(Self, FieldId::AnimationLibraryStageIndex, 0);
	Runtime.SetField(Self, FieldId::AnimationLibraryLocationIndex, 0);
	const GameValue TileWidth = IntMath::Multiply(Runtime.Field(Self, FieldId::AnimationLibraryTileWidth), 3);
	const GameValue TileHeight = IntMath::Multiply(Runtime.Field(Self, FieldId::AnimationLibraryTileHeight), 3);
	const GameValue MapHeight = Runtime.Field(Self, FieldId::AnimationLibraryMapHeight);
	const GameValue MapWidth = Runtime.Field(Self, FieldId::AnimationLibraryMapWidth);
	const GameValue StageActor = GameSessionLogic::CreateStageActor(Runtime,
		Self,
		0,
		1,
		TileWidth,
		TileHeight,
		0,
		MapHeight,
		MapWidth,
		Runtime.Field(Self, FieldId::AnimationLibraryMapHeight),
		1);
	Runtime.Check(StageActor, Kind::HeroStats);
	Runtime.SetField(Self, FieldId::GameSessionHero, StageActor);
	Runtime.SetAt(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHudValues), 0, 0);
	const GameValue Hero = Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHudValues);
	Runtime.SetAt(Hero,
		1,
		GameSessionLogic::ExperienceForNextLevel(Runtime,
			Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorProgressValues), 0)));
	Runtime.SetAt(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth), 1, 350);
	const GameValue Health = Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth);
	Runtime.SetAt(Health,
		0,
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth), 1));
	Runtime.SetAt(
		Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorAttackValues), 0, 20);
	Runtime.SetAt(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHitValues), 0, 10);
	Runtime.SetAt(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy), 1, 100);
	const GameValue Energy = Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy);
	Runtime.SetAt(Energy,
		0,
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy), 1));
	Runtime.SetAt(
		Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorProgressValues), 0, 1);
	Runtime.SetAt(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet), 0, 6000);
	Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing, 1);

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows));
		Index = IntMath::Add(Index, 1))
	{
		GameSessionLogic::ClearObjectRow(Runtime, Self, Index);
	}

	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), 0), 0, int8_t(1));
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), 0), 1, int8_t(6));
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), 0), 2, int8_t(4));
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), 0), 3, int8_t(1));
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), 0), 4, int8_t(10));
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), 0), 5, int8_t(1));
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), 0), 6, int8_t(7));
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), 0), 7, int8_t(1));
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), 0), 8, int8_t(16));
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesHudValues), 0, 0);
	Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex, 0);
	GameSessionLogic::EquipItem(Runtime, Self, 0);
	Runtime.SetField(
		Self, FieldId::SessionTablesEquipmentOrder, Runtime.LoadTable(GameTables::SessionTablesEquipmentOrder));

	for (GameValue Index2 = 0; Index2 < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEnchantmentValues));
		Index2 = IntMath::Add(Index2, 1))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesEnchantmentValues), Index2, 0);
	}

	const GameValue EnchantmentValues = Runtime.Field(Self, FieldId::SessionTablesEnchantmentValues);
	const GameValue EquipmentRows = Runtime.Field(Self, FieldId::SessionTablesEquipmentRows);
	Runtime.SetAt(EnchantmentValues,
		0,
		Runtime.Divide(
			Runtime.At(Runtime.At(EquipmentRows,
						   Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), 0), 1)),
				0),
			20));

	for (GameValue Index3 = 0; Index3 < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesAttackPatterns));
		Index3 = IntMath::Add(Index3, 1))
	{
		if (Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesAttackPatterns), Index3)) > 0)
		{
			GameValue Index4 = 0;

			while (
				Index4 < Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesAttackPatterns), Index3)))
			{
				GameValue Index5 = 1;

				while (Index5 <
					Runtime.Length(Runtime.At(
						Runtime.At(Runtime.Field(Self, FieldId::SessionTablesAttackPatterns), Index3), Index4)))
				{
					Runtime.SetAt(
						Runtime.At(
							Runtime.At(
								Runtime.At(Runtime.Field(Self, FieldId::SessionTablesAttackPatterns), Index3), Index4),
							Index5),
						0,
						int8_t(0));
					Runtime.SetAt(
						Runtime.At(
							Runtime.At(
								Runtime.At(Runtime.Field(Self, FieldId::SessionTablesAttackPatterns), Index3), Index4),
							Index5),
						6,
						int8_t(0));
					Index5 = IntMath::Add(Index5, 1);
				}

				Index4 = IntMath::Add(Index4, 1);
			}
		}
	}

	for (GameValue Index6 = 0; Index6 < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesHudValues));
		Index6 = IntMath::Add(Index6, 1))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesHudValues), Index6, 0);
	}

	for (GameValue InventoryIndex = 0;
		InventoryIndex < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesInventory));
		InventoryIndex = IntMath::Add(InventoryIndex, 1))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesInventory), InventoryIndex, 0);
	}

	const GameValue StartGameCells = Runtime.Array(Kind::ArrayOfInt, 500);
	static_cast<void>(GameSessionLogic::ReadByteTables(
		Runtime, StartGameCells, 0, Runtime.Field(Self, FieldId::SessionResourcesMapData)));
	static_cast<void>(GameSessionLogic::ReadByteTableRange(
		Runtime, StartGameCells, 0, Runtime.Field(Self, FieldId::ProgressDataActorModels)));

	for (GameValue Index7 = 0; Index7 < Runtime.Length(Runtime.Field(Self, FieldId::SessionResourcesStageEnemies));
		Index7 = IntMath::Add(Index7, 1))
	{
		GameValue Index4 = 0;

		while (Index4 < Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::SessionResourcesStageEnemies), Index7)))
		{
			Runtime.SetAt(
				Runtime.At(Runtime.Field(Self, FieldId::SessionResourcesStageEnemies), Index7), Index4, int8_t(0));
			Index4 = IntMath::Add(Index4, 1);
		}
	}

	Runtime.SetField(Self, FieldId::SessionTablesItemOrder, Runtime.LoadTable(GameTables::SessionTablesItemOrder));

	for (GameValue InventoryIndex2 = 0;
		InventoryIndex2 < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesInventory));
		InventoryIndex2 = IntMath::Add(InventoryIndex2, 1))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesInventory), InventoryIndex2, 0);
	}

	const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
	Runtime.SetAt(Inventory, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesItemOrder), 0), 1);
	Runtime.SetField(Self, FieldId::SessionTablesStatChanges, Runtime.LoadTable(GameTables::SessionTablesStatChanges));
	Runtime.SetField(Self, FieldId::SessionTablesItemChanges, Runtime.LoadTable(GameTables::SessionTablesItemChanges));
	GameSessionLogic::BuildEquipmentOrder(Runtime, Self);

	for (GameValue Index8 = 0; Index8 < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues));
		Index8 = IntMath::Add(Index8, 1))
	{
		if (Index8 >= 1 && Index8 <= 9)
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), Index8, 22500);
		}
		else
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), Index8, 0);
		}
	}

	for (GameValue Index9 = 0; Index9 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataMapObjects));
		Index9 = IntMath::Add(Index9, 1))
	{
		if (Index9 >= 70 && Index9 <= 87 || Index9 >= 94 && Index9 <= 115)
		{
			Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMapObjects), Index9), 0, int8_t(1));
		}
		else
		{
			Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMapObjects), Index9), 0, int8_t(-1));
		}
	}

	for (GameValue Index10 = 0; Index10 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataDialogEvents));
		Index10 = IntMath::Add(Index10, 1))
	{
		if (Index10 != 0 && Index10 != 6 && Index10 != 12)
		{
			Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataDialogEvents), Index10), 0, int16_t(0));
		}
		else
		{
			Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataDialogEvents), Index10), 0, int16_t(1));
		}
	}

	Runtime.SetField(
		Self, FieldId::ProgressDataPlayTimeValues, Runtime.LoadTable(GameTables::ProgressDataPlayTimeValues2));
	Runtime.SetField(
		Self, FieldId::ProgressDataRewardThresholds, Runtime.LoadTable(GameTables::ProgressDataRewardThresholds2));

	for (GameValue Index11 = 0; Index11 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataProgressFlags));
		Index11 = IntMath::Add(Index11, 1))
	{
		GameValue Index4 = 0;

		while (Index4 < Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataProgressFlags), Index11)))
		{
			if (Index11 >= 0 && Index11 <= 2 && Index4 == 1 || Index11 >= 0 && Index11 <= 1 && Index4 == 0)
			{
				Runtime.SetAt(
					Runtime.At(Runtime.Field(Self, FieldId::ProgressDataProgressFlags), Index11), Index4, int8_t(1));
			}
			else
			{
				Runtime.SetAt(
					Runtime.At(Runtime.Field(Self, FieldId::ProgressDataProgressFlags), Index11), Index4, int8_t(0));
			}

			Index4 = IntMath::Add(Index4, 1);
		}
	}

	for (GameValue Index12 = 0; Index12 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataRewardClaims));
		Index12 = IntMath::Add(Index12, 1))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataRewardClaims), Index12, int8_t(0));
	}

	for (GameValue Index13 = 0; Index13 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataRewardStatus));
		Index13 = IntMath::Add(Index13, 1))
	{
		if (Index13 == 0)
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataRewardStatus), Index13, int8_t(1));
		}
		else
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataRewardStatus), Index13, int8_t(0));
		}
	}

	for (GameValue Index14 = 0; Index14 < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEquipmentGroups));
		Index14 = IntMath::Add(Index14, 1))
	{
		if (Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentGroups), Index14)) > 0)
		{
			for (GameValue Index4 = 0; Index4 <
				Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentGroups), Index14));
				Index4 = IntMath::Add(Index4, 1))
			{
				if (Runtime.Length(Runtime.At(
						Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentGroups), Index14), Index4)) > 0)
				{
					for (GameValue Index5 = 1; Index5 <
						Runtime.Length(Runtime.At(
							Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentGroups), Index14), Index4));
						Index5 = IntMath::Add(Index5, 1))
					{
						Runtime.SetAt(
							Runtime.At(Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentGroups),
													  Index14),
										   Index4),
								Index5),
							3,
							int8_t(0));
					}
				}
			}
		}
	}
}
