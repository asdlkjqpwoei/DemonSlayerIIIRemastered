#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

void GameSessionLogic::InitializeGameSession(Engine& Runtime, GameValue Self, GameValue GameCanvas)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SessionResourcesLogic::InitializeSessionResources(Runtime, Self);
	const GameValue Random = Runtime.New(Kind::Random);
	Runtime.SeedRandom(Random);
	Runtime.SetField(Self, FieldId::GameSessionRandom, Random);
	Runtime.SetField(Self, FieldId::GameSessionStageImages, Runtime.Array(Kind::ArrayOfObject, 1));
	Runtime.SetField(Self, FieldId::GameSessionEnemyCounter, 0);
	Runtime.SetField(Self, FieldId::GameSessionOverlayTimers, Runtime.LoadTable(GameTables::GameSessionOverlayTimers));
	Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
	Runtime.SetField(Self, FieldId::GameSessionMenuLayers, Runtime.Array(Kind::ArrayOfByte, 5));
	Runtime.SetField(Self, FieldId::GameSessionActivePage, 0);
	Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
	Runtime.SetField(Self, FieldId::GameSessionMenuSelections, Runtime.Matrix(Kind::ArrayOfByte, {5, 5, 3}));
	Runtime.SetField(Self, FieldId::GameSessionDefeatState, Runtime.Array(Kind::ArrayOfInt, 4));
	Runtime.SetField(Self, FieldId::GameSessionEnemies, Runtime.Array(Kind::ArrayOfObject, 0));
	Runtime.SetField(Self, FieldId::GameSessionMapObjects, Runtime.Array(Kind::ArrayOfObject, 0));
	Runtime.SetField(Self, FieldId::GameSessionStageObjects, Runtime.Array(Kind::ArrayOfObject, 0));
	const GameValue StageData = Runtime.New(Kind::StageData);
	StageDataLogic::InitializeStageData(Runtime, StageData);
	Runtime.SetField(Self, FieldId::GameSessionInventoryObject, StageData);
	Runtime.SetField(Self, FieldId::GameSessionMapDecorations, Runtime.Array(Kind::ArrayOfObject, 0));
	Runtime.SetField(Self, FieldId::GameSessionBackgroundObjects, Runtime.Array(Kind::ArrayOfObject, 0));
	Runtime.SetField(Self, FieldId::GameSessionForegroundObjects, Runtime.Array(Kind::ArrayOfObject, 0));
	const GameValue StageData2 = Runtime.New(Kind::StageData);
	StageDataLogic::InitializeStageData(Runtime, StageData2);
	Runtime.SetField(Self, FieldId::GameSessionArrowModel, StageData2);
	Runtime.SetField(Self, FieldId::GameSessionMapActors, Runtime.Array(Kind::ArrayOfObject, 0));
	Runtime.SetField(Self, FieldId::GameSessionStageActors, Runtime.Array(Kind::ArrayOfObject, 0));
	const GameValue StageData3 = Runtime.New(Kind::StageData);
	StageDataLogic::InitializeStageData(Runtime, StageData3);
	Runtime.SetField(Self, FieldId::GameSessionHitObject, StageData3);
	Runtime.SetField(Self, FieldId::GameSessionEnemyActors, Runtime.Array(Kind::ArrayOfObject, 0));
	Runtime.SetField(Self, FieldId::GameSessionDialogObject, 0);
	Runtime.SetField(Self, FieldId::GameSessionPlayerPosition, Runtime.Array(Kind::ArrayOfInt, 2));
	Runtime.SetField(Self, FieldId::GameSessionRoleImages, Runtime.Array(Kind::ArrayOfObject, 10));
	Runtime.SetField(Self, FieldId::GameSessionEquipmentImages, Runtime.Array(Kind::ArrayOfObject, 60));
	Runtime.SetField(Self, FieldId::GameSessionLastKey, 0);
	const GameValue GameAudio = Runtime.New(Kind::GameAudio);
	GameAudioLogic::InitializeGameAudio(Runtime, GameAudio);
	Runtime.SetField(Self, FieldId::GameSessionAudio, GameAudio);
	Runtime.SetField(Self, FieldId::GameSessionMusicPlayers, Runtime.Array(Kind::ArrayOfObject, 10));
	Runtime.SetField(Self, FieldId::GameSessionHitRange, Runtime.Array(Kind::ArrayOfInt, 4));
	Runtime.SetField(Self, FieldId::GameSessionKeyTicks, 0);
	Runtime.SetField(Self, FieldId::GameSessionMode, Runtime.LoadTable(GameTables::GameSessionMode));
	Runtime.SetField(Self, FieldId::GameSessionReturnMode, 0);
	Runtime.SetField(Self, FieldId::GameSessionScreen, Runtime.Array(Kind::ArrayOfByte, 2));
	Runtime.SetField(Self, FieldId::GameSessionHitPoint, Runtime.Array(Kind::ArrayOfInt, 2));
	Runtime.SetField(Self, FieldId::GameSessionModelPlacement, Runtime.Array(Kind::ArrayOfInt, 4));
	Runtime.SetField(Self, FieldId::GameSessionEnemiesLoaded, 0);
	Runtime.SetField(Self, FieldId::GameSessionLayerOffset, 80);
	Runtime.SetField(Self, FieldId::GameSessionKeys, Runtime.Array(Kind::ArrayOfInt, 21));
	Runtime.SetField(Self, FieldId::GameSessionMusicTracks, Runtime.Matrix(Kind::ArrayOfInt, {2, 3}));
	Runtime.SetField(Self, FieldId::GameSessionCurrentTrack, -1);
	Runtime.SetField(Self, FieldId::GameSessionConfiguration, Runtime.Array(Kind::ArrayOfInt, 34));
	Runtime.Fill(Runtime.Array(Kind::ArrayOfInt, 5), 0, {1200000, 1200000, 1200000, 1200000, 1200000});
	Runtime.SetField(Self, FieldId::GameSessionScoreText, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
	Runtime.SetField(Self, FieldId::GameSessionMenuState, 0);
	Runtime.SetField(Self, FieldId::GameSessionMenuActions, Runtime.LoadTable(GameTables::GameSessionMenuActions));
	Runtime.SetField(Self, FieldId::GameSessionScoreEditing, 0);
	Runtime.SetField(Self, FieldId::GameSessionScoreConfirmed, 1);
	Runtime.SetField(Self, FieldId::GameSessionDialogSelection, Runtime.Array(Kind::ArrayOfInt, 3));
	Runtime.SetField(Self, FieldId::GameSessionInitialSelection, -1);
	Runtime.SetField(Self, FieldId::GameSessionCanvas, GameCanvas);
	const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
	Runtime.SetField(InventoryObject, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {16, 12}));
	const GameValue ArrowModel = Runtime.Field(Self, FieldId::GameSessionArrowModel);
	Runtime.SetField(ArrowModel, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {12, 12}));
	const GameValue HitObject = Runtime.Field(Self, FieldId::GameSessionHitObject);
	Runtime.SetField(HitObject, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {30, 12}));

	if (Runtime.Field(Self, FieldId::GameSessionRequest) == 0)
	{
		const GameValue OfflineRequest = Runtime.New(Kind::OfflineRequest);
		OfflineRequestLogic::InitializeOfflineRequest(Runtime,
			OfflineRequest,
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionCanvas), FieldId::GameCanvasApplication));
		Runtime.SetField(Self, FieldId::GameSessionRequest, OfflineRequest);
	}

	if (OfflineRequestLogic::RequestState(Runtime) == 0)
	{
		Runtime.SetField(Self,
			FieldId::SessionTablesRewardRows,
			DrawingContextLogic::LoadIntegerRows(Runtime, Runtime.Intern(ResourceNames::PathDataDataSmsdataQqMid)));
		Runtime.SetField(Self,
			FieldId::SessionTablesMenuLabels,
			DrawingContextLogic::LoadTextRows(Runtime, Runtime.Intern(ResourceNames::PathDataDataSmsstringQqMid)));
		return;
	}

	if (OfflineRequestLogic::RequestState(Runtime) != 1)
	{
		return;
	}

	Runtime.SetField(Self,
		FieldId::SessionTablesRewardRows,
		DrawingContextLogic::LoadIntegerRows(Runtime, Runtime.Intern(ResourceNames::PathDataDataSmsdataMdoMid)));
	Runtime.SetField(Self,
		FieldId::SessionTablesMenuLabels,
		DrawingContextLogic::LoadTextRows(Runtime, Runtime.Intern(ResourceNames::PathDataDataSmsstringMdoMid)));
}

void GameSessionLogic::LoadConfiguration(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Index = 0;
	const GameValue Configuration =
		Runtime.Array(Kind::ArrayOfInt, Runtime.Length(Runtime.Field(Self, FieldId::GameSessionConfiguration)));
	const GameValue Bytes = Runtime.Array(Kind::ArrayOfByte,
		IntMath::ShiftLeft(Runtime.Length(Runtime.Field(Self, FieldId::GameSessionConfiguration)), 2));

	for (GameValue Index2 = 0; Index2 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionConfiguration));
		Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue Index3 = Index;
		Index = IntMath::Add(Index, 1);
		Runtime.SetAt(
			Configuration, Index3, Runtime.At(Runtime.Field(Self, FieldId::GameSessionConfiguration), Index2));
	}

	GameValue Index4 = 0;
	Runtime.SetAt(Bytes, 0, int8_t(1));

	for (GameValue Index5 = 0; Index5 < Runtime.Length(Configuration); Index5 = IntMath::Add(Index5, 1))
	{
		const GameValue EncodeNumber = DrawingContextLogic::EncodeNumber(Runtime, Runtime.At(Configuration, Index5), 4);

		for (GameValue EncodeNumberIndex = 0; EncodeNumberIndex < Runtime.Length(EncodeNumber);
			EncodeNumberIndex = IntMath::Add(EncodeNumberIndex, 1))
		{
			const GameValue Index3 = Index4;
			Index4 = IntMath::Add(Index4, 1);
			Runtime.SetAt(Bytes, Index3, int8_t(Runtime.At(EncodeNumber, EncodeNumberIndex)));
		}
	}

	const GameValue RecordStorage = Runtime.New(Kind::RecordStorage);
	RecordStorageLogic::InitializeRecordStorage(
		Runtime, RecordStorage, Runtime.Intern(GameMessages::GameSessionLoadConfigurationLabel));

	if (RecordStorageLogic::Count(Runtime, RecordStorage) == 0)
	{
		RecordStorageLogic::Append(Runtime, RecordStorage, Bytes, 0, Runtime.Length(Bytes));
	}
	else
	{
		RecordStorageLogic::Write(Runtime, RecordStorage, 1, Bytes, 0, Runtime.Length(Bytes));
	}

	RecordStorageLogic::Close(Runtime, RecordStorage);
}

void GameSessionLogic::PauseForHiddenCanvas(Engine& Runtime, GameValue Self)
{
	GameValue* Live[] = {&Self};
	Frame Scope(Runtime, Self, __FUNCTION__, Live);

	GameSessionLogic::ClearKeys(Runtime, Self);

	if (Runtime.Field(Self, FieldId::GameSessionCurrentTrack) >= 0)
	{
		GameSessionLogic::ReleaseMusicPlayers(Runtime, Self);
	}

	switch (int(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 0)))
	{
		case 32:
		{
			break;
		}
		case 33:
		{
			break;
		}
		case 34:
		{
			break;
		}
		case 35:
		{
			break;
		}
		case 36:
		{
			break;
		}
		case 37:
		{
			break;
		}
		case 38:
		{
			break;
		}
		case 39:
		{
			break;
		}
		case 41:
		{
			break;
		}
		case 42:
		{
			break;
		}
		default:
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 0) != 29 &&
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 0) != 31 &&
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 0) != 34)
			{
				Runtime.SetField(
					Self, FieldId::GameSessionReturnMode, Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 0));
				Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionMode), 0, 29);
				static_cast<void>(Runtime.Field(Self, FieldId::GameSessionCanvas));
				Runtime.PresentCanvas(Runtime.Field(Self, FieldId::GameSessionCanvas));
			}

			break;
		}
	}

	Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionCanvas), FieldId::GameCanvasSuspended, 1);
}

void GameSessionLogic::ResumeCanvas(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionCanvas), FieldId::GameCanvasSuspended, 0);
}

void GameSessionLogic::UpdateSession(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 0) == 4 &&
		Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 0) == 1 &&
		Runtime.Field(Self, FieldId::GameSessionDialogObject) != 0)
	{
		GameValue Index = IntMath::Subtract(
			Runtime.Length(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionDialogObject), FieldId::StageDataItemRows)),
			1);

		while (Index >= 0)
		{
			const GameValue DialogObjectEntry = Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionDialogObject), FieldId::StageDataItemRows),
				Index);
			GameSessionLogic::UpdateObjectSequence(
				Runtime, Self, DialogObjectEntry, Runtime.Field(Self, FieldId::GameSessionDialogObject));
			Index = IntMath::Add(Index, -1);
		}
	}

	if (Runtime.Field(Self, FieldId::GameSessionInventoryObject) != 0 &&
		Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), 27) != 0 &&
		Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), 27), 0) != 0)
	{
		GameValue Index = 0;

		while (Index < Runtime.Length(Runtime.Field(
						   Runtime.Field(Self, FieldId::GameSessionInventoryObject), FieldId::StageDataItemRows)))
		{
			const GameValue InventoryObjectEntry = Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionInventoryObject), FieldId::StageDataItemRows),
				Index);
			GameSessionLogic::UpdateObjectSequence(
				Runtime, Self, InventoryObjectEntry, Runtime.Field(Self, FieldId::GameSessionInventoryObject));
			Index = IntMath::Add(Index, 1);
		}
	}

	if (Runtime.Field(Self, FieldId::GameSessionArrowModel) != 0 &&
		Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), 26) != 0 &&
		Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), 26), 0) != 0)
	{
		GameValue Index = 0;

		while (Index < Runtime.Length(Runtime.Field(
						   Runtime.Field(Self, FieldId::GameSessionArrowModel), FieldId::StageDataItemRows)))
		{
			const GameValue ArrowModelEntry = Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionArrowModel), FieldId::StageDataItemRows), Index);
			GameSessionLogic::UpdateObjectSequence(
				Runtime, Self, ArrowModelEntry, Runtime.Field(Self, FieldId::GameSessionArrowModel));
			Index = IntMath::Add(Index, 1);
		}
	}

	if (Runtime.Field(Self, FieldId::GameSessionHitObject) != 0)
	{
		GameValue Index = 0;

		while (Index < Runtime.Length(Runtime.Field(
						   Runtime.Field(Self, FieldId::GameSessionHitObject), FieldId::StageDataItemRows)))
		{
			const GameValue HitObjectEntry = Runtime.At(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHitObject), FieldId::StageDataItemRows), Index);
			GameSessionLogic::UpdateObjectSequence(
				Runtime, Self, HitObjectEntry, Runtime.Field(Self, FieldId::GameSessionHitObject));
			Index = IntMath::Add(Index, 1);
		}
	}

	if (Runtime.Field(Self, FieldId::GameSessionMapDecorations) != 0)
	{
		GameValue UpdateSessionStep = 0;

		while (UpdateSessionStep < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionMapDecorations)))
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), UpdateSessionStep) != 0 &&
				Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), UpdateSessionStep),
					FieldId::StageDataLayerVisible) != 0)
			{
				GameValue Index = 0;

				while (
					Index < Runtime.Length(Runtime.Field(
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), UpdateSessionStep),
								FieldId::StageDataItemRows)))
				{
					const GameValue MapDecorationEntry = Runtime.At(
						Runtime.Field(
							Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), UpdateSessionStep),
							FieldId::StageDataItemRows),
						Index);
					GameSessionLogic::UpdateObjectSequence(Runtime,
						Self,
						MapDecorationEntry,
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), UpdateSessionStep));
					Index = IntMath::Add(Index, 1);
				}
			}

			UpdateSessionStep = IntMath::Add(UpdateSessionStep, 1);
		}
	}

	if (Runtime.Field(Self, FieldId::GameSessionMapObjects) != 0)
	{
		GameValue UpdateSessionStep2 = 0;

		while (UpdateSessionStep2 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionMapObjects)))
		{
			GameValue Index = 0;

			while (Index < Runtime.Length(Runtime.Field(
							   Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), UpdateSessionStep2),
							   FieldId::StageDataItemRows)))
			{
				const GameValue MapObjectEntry = Runtime.At(
					Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), UpdateSessionStep2),
						FieldId::StageDataItemRows),
					Index);
				GameSessionLogic::UpdateObjectSequence(Runtime,
					Self,
					MapObjectEntry,
					Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), UpdateSessionStep2));
				Index = IntMath::Add(Index, 1);
			}

			UpdateSessionStep2 = IntMath::Add(UpdateSessionStep2, 1);
		}
	}

	switch (int(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 0)))
	{
		case 4:
		{
			TickMenuScreen(Runtime, Self);
			break;
		}
		case 7:
		{
			TickActiveStage(Runtime, Self);
			break;
		}
		case 27:
		{
			TickTrainingStage(Runtime, Self);
			break;
		}
		case 32:
		{
			LoadStageActors(Runtime, Self);
			break;
		}
		case 33:
		{
			ReadSessionStores(Runtime, Self);
			break;
		}
		case 34:
		{
			RestoreStageActors(Runtime, Self);
			break;
		}
		case 35:
		{
			PrepareStageEntry(Runtime, Self);
			break;
		}
		case 36:
		{
			RestoreStageResources(Runtime, Self);
			break;
		}
		case 37:
		{
			LoadMenuActors(Runtime, Self);
			break;
		}
		case 38:
		{
			PrepareDialogScene(Runtime, Self);
			break;
		}
		case 41:
		{
			PrepareStageImages(Runtime, Self);
			break;
		}
		case 42:
		{
			break;
		}
		default:
		{
			break;
		}
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 47) == 1 &&
		Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 68) > 0)
	{
		const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
		Runtime.SetAt(Counters, 68, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters, 68), 1))));
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 74) > 0)
	{
		const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
		Runtime.SetAt(Counters, 74, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters, 74), 1))));
	}

	const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
	const GameValue DefeatState = Runtime.Field(Self, FieldId::GameSessionDefeatState);
	Runtime.SetField(Canvas, FieldId::GameCanvasScreenArea, DefeatState);
}

void GameSessionLogic::AdvanceHeroPose(Engine& Runtime, GameValue Self)
{
	const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);

	if (!Hero)
	{
		return;
	}

	const GameValue History = Runtime.Field(Hero, FieldId::StageDataStateHistory);
	const GameValue State = Runtime.At(History, 0);
	const int Ticks = Runtime.HeroFrameTicks(Hero, State);

	for (int Tick = 0; Tick < Ticks; ++Tick)
	{
		UpdateStageObject(Runtime, Self, Hero);

		if (Tick + 1 == Ticks || Runtime.At(History, 0) != State ||
			Runtime.Field(Hero, FieldId::StageDataAnimationFinished))
		{
			break;
		}

		if (State == 1 || State == 2)
		{
			continue;
		}

		ResolveHeroAttacks(Runtime, Self, Hero, false);
	}
}

void GameSessionLogic::LoadMenuActors(Engine& Runtime, GameValue Self)
{
	Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3, 10);
	const GameValue DefeatState2 = Runtime.Field(Self, FieldId::GameSessionDefeatState);
	Runtime.SetAt(DefeatState2, 2, IntMath::Add(Runtime.At(DefeatState2, 2), 1));

	switch (int(Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2)))
	{
		case 2:
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 16) == 44)
			{
				GameSessionLogic::LoadAnimationTables(Runtime, Self, 39);
				GameSessionLogic::LoadObjectImages(Runtime, Self, 33);
				GameSessionLogic::LoadAnimationTables(Runtime, Self, 33);
			}

			GameSessionLogic::LoadActorActions(Runtime, Self, 26);
			GameSessionLogic::LoadRoleImages(Runtime, Self, 26);
			GameSessionLogic::LoadActorActions(Runtime, Self, 31);
			GameSessionLogic::LoadRoleImages(Runtime, Self, 31);
			break;
		}
		case 8:
		{
			GameSessionLogic::LoadStageModel(
				Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 16));
			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue DefeatStateEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2);

	if (DefeatStateEntry >= Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
		DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 27);
		DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
		GameSessionLogic::PlayMusic(Runtime, Self, 6, -1);
		Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
		Runtime.SetField(Self, FieldId::ProgressDataItemEnabled, 1);

		const int CounterValue = int(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 16));

		if (CounterValue == 44 || CounterValue == 46 || CounterValue == 47)
		{
			GameSessionLogic::SetTransition(Runtime, Self, 1, 16, 0);
		}
		else if (CounterValue == 48)
		{
			GameSessionLogic::SetTransition(Runtime, Self, 3, 16, 0);
		}
	}
}

void GameSessionLogic::LoadStageActors(Engine& Runtime, GameValue Self)
{
	Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3, 50);
	const GameValue DefeatState2 = Runtime.Field(Self, FieldId::GameSessionDefeatState);
	Runtime.SetAt(DefeatState2, 2, IntMath::Add(Runtime.At(DefeatState2, 2), 1));

	switch (int(Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2)))
	{
		case 2:
		{
			GameSessionLogic::LoadObjectImages(Runtime, Self, 33);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 33);
			GameSessionLogic::LoadObjectImages(Runtime, Self, 39);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 39);
			GameValue Index = 1;

			while (Index <= 21)
			{
				GameSessionLogic::LoadObjectImages(Runtime, Self, Index);
				GameSessionLogic::LoadAnimationTables(Runtime, Self, Index);
				Index = IntMath::Add(Index, 1);
			}

			GameSessionLogic::LoadObjectImages(Runtime, Self, 29);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 29);
			GameSessionLogic::LoadObjectImages(Runtime, Self, 30);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 30);
			GameSessionLogic::LoadObjectImages(Runtime, Self, 37);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 37);
			GameSessionLogic::LoadObjectImages(Runtime, Self, 41);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 41);
			GameSessionLogic::LoadObjectImages(Runtime, Self, 42);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 42);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 25);
			GameSessionLogic::LoadActorActions(Runtime, Self, 27);
			GameSessionLogic::LoadRoleImages(Runtime, Self, 27);
			GameSessionLogic::LoadActorActions(Runtime, Self, 26);
			GameSessionLogic::LoadRoleImages(Runtime, Self, 26);
			GameSessionLogic::LoadActorActions(Runtime, Self, 24);
			const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
			Runtime.SetAt(ModelFrames, 0, Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryModelFrames), 24));
			const GameValue ModelFrameGroups = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
			Runtime.SetAt(
				ModelFrameGroups, 0, Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups), 24));
			const GameValue PoseBounds = Runtime.Field(Self, FieldId::AnimationLibraryPoseBounds);
			Runtime.SetAt(PoseBounds, 0, Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryPoseBounds), 24));
			const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
			Runtime.SetAt(
				AnimationGroups, 0, Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups), 24));
			const GameValue AttackBounds = Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
			Runtime.SetAt(AttackBounds, 0, Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds), 24));
			GameSessionLogic::LoadRoleImages(Runtime, Self, 0);
			break;
		}
		case 4:
		{
			break;
		}
		case 6:
		{
			break;
		}
		case 8:
		{
			break;
		}
		case 10:
		{
			break;
		}
		case 14:
		{
			break;
		}
		case 22:
		{
			break;
		}
		case 26:
		{
			break;
		}
		case 34:
		{
			break;
		}
		default:
		{
			break;
		}
		case 12:
		{
			GameSessionLogic::LoadActorActions(Runtime, Self, 31);
			GameSessionLogic::LoadRoleImages(Runtime, Self, 31);
			break;
		}
		case 16:
		{
			GameSessionLogic::LoadActorActions(Runtime, Self, 28);
			GameSessionLogic::LoadActorActions(Runtime, Self, 29);
			GameSessionLogic::LoadActorActions(Runtime, Self, 30);
			GameSessionLogic::LoadActorActions(Runtime, Self, 32);
			GameSessionLogic::LoadActorActions(Runtime, Self, 37);
			break;
		}
		case 18:
		{
			GameSessionLogic::LoadRoleImages(Runtime, Self, 24);
			break;
		}
		case 20:
		{
			Runtime.SetField(Self,
				FieldId::ProgressDataPlayerLocations,
				DrawingContextLogic::LoadByteRows(Runtime, Runtime.Intern(ResourceNames::PathDataDataRoomsinfoMid)));
			Runtime.SetField(Self,
				FieldId::SessionTablesActorStats,
				DrawingContextLogic::LoadByteTables(Runtime, Runtime.Intern(ResourceNames::PathDataDataRolejumpMid)));
			Runtime.SetField(
				Self, FieldId::AnimationLibraryPreviousStage, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			Runtime.SetField(Self,
				FieldId::ProgressDataStageRecords,
				Runtime.Array(
					Kind::ArrayOfObject, Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataPlayerLocations))));
			GameValue Index = 0;

			while (Index < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataPlayerLocations)))
			{
				const GameValue StageRecords = Runtime.Field(Self, FieldId::ProgressDataStageRecords);
				Runtime.SetAt(StageRecords,
					Index,
					Runtime.Array(Kind::ArrayOfByte,
						Runtime.Divide(Runtime.Length(Runtime.At(
										   Runtime.Field(Self, FieldId::ProgressDataPlayerLocations), Index)),
							4)));
				Index = IntMath::Add(Index, 1);
			}

			Runtime.SetField(Self,
				FieldId::SessionTablesCounters,
				Runtime.Array(Kind::ArrayOfShort, Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesCounters))));
			Runtime.SetField(Self, FieldId::SessionTablesEventValues, Runtime.Array(Kind::ArrayOfInt, 0));

			if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 34) < 0)
			{
				GameSessionLogic::StartGame(Runtime, Self);
			}
			else
			{
				GameSessionLogic::SaveGame(Runtime, Self);

				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 34) < 0)
				{
					GameSessionLogic::StartGame(Runtime, Self);
				}
			}

			Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorMotionGroup, 0);
			Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorMotionIndex, 2);
			Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorMotionTicks, 0);
			GameSessionLogic::LoadGame(Runtime, Self);
			break;
		}
		case 28:
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 35, int16_t(0));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 86, int16_t(0));

			if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 34) >= 0)
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 35, int16_t(0));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 86, int16_t(1));

				if (Runtime.Field(Self, FieldId::GameSessionMapDecorations) != 0)
				{
					for (GameValue RowIndex = 0;
						RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionMapDecorations));
						RowIndex = IntMath::Add(RowIndex, 1))
					{
						if (Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex),
								FieldId::StageDataModelIndex) == 29)
						{
							GameSessionLogic::SetObjectAction(Runtime,
								Self,
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex),
								0,
								0);
						}
					}
				}
			}

			const GameValue PlayerLocations2 = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
			const GameValue StageIndexEntry3 =
				Runtime.At(PlayerLocations2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			Runtime.SetField(Self,
				FieldId::AnimationLibraryMapEntry,
				Runtime.At(StageIndexEntry3,
					IntMath::ShiftLeft(Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 2)));
			Runtime.SetField(Self,
				FieldId::AnimationLibraryStageGroup,
				GameSessionLogic::StageGroup(Runtime, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)));
			const GameValue StageFrames = Runtime.Field(Self, FieldId::AnimationLibraryStageFrames);
			Runtime.SetAt(StageFrames, Runtime.Field(Self, FieldId::AnimationLibraryStageVariant), 0);
			Runtime.SetField(Self,
				FieldId::AnimationLibraryStageVariant,
				GameSessionLogic::StageVariant(Runtime, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup)));
			const GameValue StageFrames2 = Runtime.Field(Self, FieldId::AnimationLibraryStageFrames);
			const GameValue StageVariant = Runtime.Field(Self, FieldId::AnimationLibraryStageVariant);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathDataDataMapmodule));
			const GameValue TextBuilder2 =
				Runtime.AppendNumber(TextBuilder, Runtime.Field(Self, FieldId::AnimationLibraryStageVariant));
			const GameValue ShortRows = DrawingContextLogic::ReadShortRows(Runtime,
				DrawingContextLogic::OpenResource(Runtime,
					Runtime.FinishText(Runtime.AppendText(TextBuilder2, Runtime.Intern(ResourceNames::PathMid)))));
			Runtime.SetAt(StageFrames2, StageVariant, ShortRows);
			const GameValue StageRecords = Runtime.Field(Self, FieldId::ProgressDataStageRecords);
			const GameValue StageIndexEntry4 =
				Runtime.At(StageRecords, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			Runtime.SetAt(StageIndexEntry4, Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), int8_t(1));
			GameSessionLogic::LoadPackedRoleImages(
				Runtime, Self, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup));
			GameSessionLogic::LoadActorActions(Runtime, Self, 28);
			GameSessionLogic::LoadActorActions(Runtime, Self, 29);
			GameSessionLogic::LoadActorActions(Runtime, Self, 30);
			GameSessionLogic::LoadActorActions(Runtime, Self, 32);
			GameSessionLogic::LoadActorActions(Runtime, Self, 37);
			GameSessionLogic::LoadRoleImages(Runtime, Self, 28);
			GameSessionLogic::LoadRoleImages(Runtime, Self, 29);
			GameSessionLogic::LoadRoleImages(Runtime, Self, 30);
			GameSessionLogic::LoadRoleImages(Runtime, Self, 32);
			GameSessionLogic::LoadRoleImages(Runtime, Self, 37);

			if (Runtime.Field(Self, FieldId::AnimationLibraryStageVariant) == 1)
			{
				GameSessionLogic::SetObjectAction(Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero), 15, 0);
			}
			else
			{
				GameSessionLogic::SetObjectAction(Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero), 0, 0);
			}

			if (Runtime.Field(Self, FieldId::AnimationLibraryStageVariant) == 2)
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 90, int16_t(2));
			}
			else
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 90, int16_t(0));
			}

			GameValue Index = 0;
			GameValue Index2 = 0;

			while (true)
			{
				const GameValue StageRecords2 = Runtime.Field(Self, FieldId::ProgressDataStageRecords);

				if (Index2 <
					Runtime.Length(Runtime.At(StageRecords2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))))
				{
					const GameValue StageRecords3 = Runtime.Field(Self, FieldId::ProgressDataStageRecords);

					if (Runtime.At(Runtime.At(StageRecords3, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)),
							Index2) == 1)
					{
						Index = IntMath::Add(Index, 1);
					}

					Index2 = IntMath::Add(Index2, 1);
				}
				else
				{
					break;
				}
			}

			const GameValue RewardClaims = Runtime.Field(Self, FieldId::ProgressDataRewardClaims);
			const GameValue StageIndex = Runtime.Field(Self, FieldId::AnimationLibraryStageIndex);
			const GameValue ScaledIndex = IntMath::Multiply(Index, 100);
			const GameValue StageRecords4 = Runtime.Field(Self, FieldId::ProgressDataStageRecords);
			Runtime.SetAt(RewardClaims,
				StageIndex,
				int8_t(int8_t(Runtime.Divide(ScaledIndex,
					Runtime.Length(
						Runtime.At(StageRecords4, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)))))));
			const GameValue StageData = Runtime.New(Kind::StageData);
			StageDataLogic::InitializeStageData(Runtime, StageData);
			Runtime.SetField(Self, FieldId::GameSessionArrowModel, StageData);
			const GameValue ArrowModel = Runtime.Field(Self, FieldId::GameSessionArrowModel);
			Runtime.SetField(ArrowModel, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {12, 12}));
			const GameValue StageData2 = Runtime.New(Kind::StageData);
			StageDataLogic::InitializeStageData(Runtime, StageData2);
			Runtime.SetField(Self, FieldId::GameSessionHitObject, StageData2);
			const GameValue HitObject = Runtime.Field(Self, FieldId::GameSessionHitObject);
			Runtime.SetField(HitObject, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {30, 12}));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 4, int16_t(0));
			GameSessionLogic::LoadMap(Runtime, Self, Runtime.Field(Self, FieldId::AnimationLibraryMapEntry));
			GameSessionLogic::CreateStageObjects(Runtime, Self);
			GameSessionLogic::LoadArrowData(Runtime, Self);
			const GameValue MapWidth = Runtime.Field(Self, FieldId::AnimationLibraryMapWidth);
			GameSessionLogic::SetCameraBounds(
				Runtime, Self, 0, MapWidth, Runtime.Field(Self, FieldId::AnimationLibraryMapHeight), 0);
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 87, int16_t(0));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 88, int16_t(0));
			Runtime.SetField(Self,
				FieldId::GameSessionPlayerPosition,
				GameSessionLogic::ClampActorPosition(Runtime, Runtime.Field(Self, FieldId::GameSessionHero)));
			break;
		}
		case 32:
		{
			GameSessionLogic::LoadEnemies(Runtime, Self);
			GameSessionLogic::UpdateCameraMode(Runtime, Self);
			GameSessionLogic::PrepareStageObjects(Runtime, Self);
			GameSessionLogic::BuildEquipmentOrder(Runtime, Self);
			Runtime.SetField(
				Self, FieldId::AnimationLibraryPreviousStage, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			break;
		}
		case 36:
		{
			const GameValue LocationIndex = Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex);
			const GameValue StageAssets = Runtime.Field(Self, FieldId::SessionResourcesStageAssets);
			Runtime.SetField(Self,
				FieldId::GameSessionStageActors,
				GameSessionLogic::CreateBattleActor(Runtime,
					Self,
					LocationIndex,
					Runtime.At(StageAssets, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 24, int16_t(0));
			const GameValue LocationIndex2 = Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex);
			const GameValue EquipmentGroups = Runtime.Field(Self, FieldId::SessionTablesEquipmentGroups);
			Runtime.SetField(Self,
				FieldId::GameSessionEnemyActors,
				GameSessionLogic::CreateBattleActor2(Runtime,
					Self,
					LocationIndex2,
					Runtime.At(EquipmentGroups, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesDefeatOptions), 0, 0);
			const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
			const GameValue Matches = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 90) != 1;
			const GameValue BranchCode = 19;
			const GameValue UpdateSessionStep11 = Matches == 0 ? 81 : 80;
			GameSessionLogic::ConfigureStageObject(Runtime,
				Self,
				Hero,
				BranchCode,
				UpdateSessionStep11,
				0,
				0,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing),
				26,
				1,
				0,
				-1,
				1,
				0);
			break;
		}
	}

	const GameValue DefeatStateEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2);

	if (DefeatStateEntry > Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
		DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
		DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
		Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
		GameSessionLogic::ResumeMusic(Runtime, Self);
		Runtime.SetField(Self, FieldId::ProgressDataItemEnabled, 0);
	}
}

void GameSessionLogic::PrepareDialogScene(Engine& Runtime, GameValue Self)
{
	Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3, 10);
	const GameValue DefeatState2 = Runtime.Field(Self, FieldId::GameSessionDefeatState);
	Runtime.SetAt(DefeatState2, 2, IntMath::Add(Runtime.At(DefeatState2, 2), 1));

	switch (int(Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2)))
	{
		case 2:
		{
			Runtime.SetField(Self, FieldId::GameSessionStageModel, 0);
			GameSessionLogic::LoadObjectImages(Runtime, Self, 49);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 49);
			break;
		}
		case 4:
		{
			const GameValue StageData = Runtime.New(Kind::StageData);
			StageDataLogic::InitializeStageData(Runtime, StageData);
			Runtime.SetField(Self, FieldId::GameSessionDialogObject, StageData);
			const GameValue DialogObject4 = Runtime.Field(Self, FieldId::GameSessionDialogObject);
			Runtime.SetField(DialogObject4, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {4, 12}));
			Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionDialogObject), FieldId::StageDataModelIndex, 39);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 26);
			GameSessionLogic::LoadObjectImages(Runtime, Self, 26);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 24);
			GameSessionLogic::LoadObjectImages(Runtime, Self, 24);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 0);
			GameSessionLogic::LoadObjectImages(Runtime, Self, 0);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 31);
			GameSessionLogic::LoadObjectImages(Runtime, Self, 31);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 37);
			GameSessionLogic::LoadObjectImages(Runtime, Self, 37);
			GameSessionLogic::LoadActorActions(Runtime, Self, 33);
			GameSessionLogic::LoadRoleImages(Runtime, Self, 33);
			GameSessionLogic::LoadActorActions(Runtime, Self, 39);
			GameSessionLogic::LoadRoleImages(Runtime, Self, 39);
			GameSessionLogic::LoadActorActions(Runtime, Self, 27);
			GameSessionLogic::LoadRoleImages(Runtime, Self, 27);

			break;
		}
		case 8:
		{
			GameSessionLogic::ResetViewCounters(Runtime, Self);
			const GameValue DialogObject4 = Runtime.Field(Self, FieldId::GameSessionDialogObject);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
			GameSessionLogic::ConfigureStageObject(Runtime,
				Self,
				DialogObject4,
				0,
				0,
				Counter,
				Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
				1,
				33,
				1,
				1,
				-1,
				2,
				1);
			const GameValue DialogObject = Runtime.Field(Self, FieldId::GameSessionDialogObject);
			const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
			GameSessionLogic::ConfigureStageObject(Runtime,
				Self,
				DialogObject,
				1,
				1,
				Counter2,
				Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
				1,
				33,
				1,
				0,
				-1,
				2,
				0);
			const GameValue DialogObject2 = Runtime.Field(Self, FieldId::GameSessionDialogObject);
			const GameValue Counter3 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
			GameSessionLogic::ConfigureStageObject(Runtime,
				Self,
				DialogObject2,
				2,
				0,
				Counter3,
				Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
				1,
				39,
				1,
				0,
				-1,
				2,
				1);
			const GameValue DialogObject3 = Runtime.Field(Self, FieldId::GameSessionDialogObject);
			const GameValue Counter4 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
			GameSessionLogic::ConfigureStageObject(Runtime,
				Self,
				DialogObject3,
				3,
				2,
				Counter4,
				Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
				1,
				33,
				1,
				1,
				-1,
				2,
				0);
			GameSessionLogic::ResetMenus(Runtime, Self);

			if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 34) > 0)
			{
				const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
				const GameValue MenuSelection =
					Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage));
				const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);
				Runtime.SetAt(Runtime.At(MenuSelection,
								  Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage))),
					0,
					int8_t(1));
			}

			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 73, int16_t(0));
			GameSessionLogic::PlayMusic(Runtime, Self, 5, -1);
			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue DefeatStateEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2);

	if (DefeatStateEntry >= Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3))
	{
		DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 4);
		DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 1);
	}
}

void GameSessionLogic::PrepareStageEntry(Engine& Runtime, GameValue Self)
{
	Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3, 2);
	const GameValue DefeatState2 = Runtime.Field(Self, FieldId::GameSessionDefeatState);
	Runtime.SetAt(DefeatState2, 2, IntMath::Add(Runtime.At(DefeatState2, 2), 1));

	switch (int(Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2)))
	{
		case 1:
		{
			GameSessionLogic::LoadStageResources(Runtime, Self);
			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue DefeatStateEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2);

	if (DefeatStateEntry >= Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);

		if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 21) == 1 &&
			Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 22) == 0)
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 16, int16_t(48));
			DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 37);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 22, 1);
		}
		else
		{
			GameSessionLogic::ResumeMusic(Runtime, Self);
			Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
			DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
			DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
			GameSessionLogic::LoadActorActions(Runtime, Self, 39);
			GameSessionLogic::LoadRoleImages(Runtime, Self, 39);
			GameSessionLogic::ResetViewCounters(Runtime, Self);
			const GameValue ArrowModel = Runtime.Field(Self, FieldId::GameSessionArrowModel);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
			GameSessionLogic::ConfigureStageObject(Runtime,
				Self,
				ArrowModel,
				9,
				0,
				Counter,
				Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
				1,
				39,
				1,
				1,
				-1,
				2,
				1);
		}
	}
}

void GameSessionLogic::PrepareStageImages(Engine& Runtime, GameValue Self)
{
	const GameValue DefeatState2 = Runtime.Field(Self, FieldId::GameSessionDefeatState);
	Runtime.SetAt(DefeatState2, 0, IntMath::Add(Runtime.At(DefeatState2, 0), 1));
	Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 1, 12);
	const GameValue DefeatStateEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 0);

	if (DefeatStateEntry >= Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 1))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 0, 0);

		Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionStageImages), 0, 0);
		Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
		Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3, 50);
		const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
		Runtime.SetAt(EquipmentImages, 34, Runtime.Array(Kind::ArrayOfObject, 1));
		const GameValue EquipmentImageEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), 34);
		Runtime.SetAt(EquipmentImageEntry,
			0,
			DrawingContextLogic::LoadPackedImage(Runtime, Self, Runtime.Intern(ResourceNames::PathDataRoleRole340Mid)));
		const GameValue EquipmentValues = Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
		Runtime.SetAt(EquipmentValues,
			10,
			int16_t(DrawingContextLogic::RandomBelow(Runtime, RandomRules::GameSessionPrepareStageImagesChoices)));
		Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionMode), 0, 33);
	}
}

void GameSessionLogic::ReadSessionStores(Engine& Runtime, GameValue Self)
{
	const GameValue DefeatState2 = Runtime.Field(Self, FieldId::GameSessionDefeatState);
	Runtime.SetAt(DefeatState2, 2, IntMath::Add(Runtime.At(DefeatState2, 2), 1));
	Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3, 20);

	switch (int(Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2)))
	{
		case 2:
		{
			break;
		}
		default:
		{
			break;
		}
		case 6:
		{
			const GameValue RecordStorage = Runtime.New(Kind::RecordStorage);
			RecordStorageLogic::InitializeRecordStorage(
				Runtime, RecordStorage, Runtime.Field(Self, FieldId::ProgressDataDialogStoreName));
			const GameValue Bytes = Runtime.LoadTable(GameTables::GameSessionUpdateSessionRow);
			GameValue Index = Bytes;

			if (RecordStorageLogic::Count(Runtime, RecordStorage) == 0)
			{
				Runtime.SetAt(Bytes, 0, int8_t(-1));
			}
			else
			{
				Index = RecordStorageLogic::Read(Runtime, RecordStorage, 1);
			}

			const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
			Runtime.SetAt(Counters, 34, int16_t(int16_t(Runtime.At(Index, 0))));
			RecordStorageLogic::Close(Runtime, RecordStorage);
			break;
		}
		case 8:
		{
			GameValue Index = 0;

			while (Index < 8)
			{
				const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
				Runtime.SetAt(Counters, IntMath::Add(Index, 100), int16_t(0));
				Index = IntMath::Add(Index, 1);
			}

			break;
		}
		case 10:
		{
			const GameValue UpdateSessionCells =
				Runtime.Array(Kind::ArrayOfInt, Runtime.Length(Runtime.Field(Self, FieldId::GameSessionConfiguration)));
			const GameValue Bytes = Runtime.Array(Kind::ArrayOfByte, 4);
			const GameValue RecordStorage = Runtime.New(Kind::RecordStorage);
			RecordStorageLogic::InitializeRecordStorage(
				Runtime, RecordStorage, Runtime.Intern(GameMessages::GameSessionLoadConfigurationLabel));

			if (RecordStorageLogic::Count(Runtime, RecordStorage) == 0)
			{
				GameSessionLogic::LoadConfiguration(Runtime, Self);
			}
			else
			{
				const GameValue Read = RecordStorageLogic::Read(Runtime, RecordStorage, 1);

				const GameValue Count = Runtime.Length(Read);

				if (Count != IntMath::ShiftLeft(Runtime.Length(UpdateSessionCells), 2))
				{
					RecordStorageLogic::DeleteStore(Runtime, RecordStorage);
					GameSessionLogic::LoadConfiguration(Runtime, Self);
				}

				GameValue NumberIndex = 0;
				GameValue Index = 0;

				while (NumberIndex < Runtime.Length(UpdateSessionCells))
				{
					for (GameValue ByteIndex = 0; ByteIndex < Runtime.Length(Bytes);
						ByteIndex = IntMath::Add(ByteIndex, 1))
					{
						const GameValue Index2 = Index;
						Index = IntMath::Add(Index, 1);
						Runtime.SetAt(Bytes, ByteIndex, int8_t(Runtime.At(Read, Index2)));
					}

					Runtime.SetAt(
						UpdateSessionCells, NumberIndex, int32_t(DrawingContextLogic::SaveChecksum(Runtime, Bytes)));
					NumberIndex = IntMath::Add(NumberIndex, 1);
				}

				GameValue Index3 = 0;

				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 34) < 0)
				{
					Runtime.SetField(Self, FieldId::GameSessionConfiguration, Runtime.Array(Kind::ArrayOfInt, 34));
				}
				else
				{
					GameValue Index2 = 0;

					while (Index2 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionConfiguration)))
					{
						const GameValue Index4 = Index3;
						Index3 = IntMath::Add(Index3, 1);
						const GameValue Configuration = Runtime.Field(Self, FieldId::GameSessionConfiguration);
						Runtime.SetAt(Configuration, Index2, Runtime.At(UpdateSessionCells, Index4));
						Index2 = IntMath::Add(Index2, 1);
					}
				}
			}

			RecordStorageLogic::Close(Runtime, RecordStorage);
			const GameValue MusicPlayers = Runtime.Field(Self, FieldId::GameSessionMusicPlayers);
			Runtime.SetAt(MusicPlayers,
				5,
				GameAudioLogic::OpenPlayer(Runtime, Runtime.Intern(ResourceNames::PathDataMusicMusic5Mid), 1));
			GameAudioLogic::RestoreVolume(Runtime, 1);
			break;
		}
		case 12:
		{
			GameSessionLogic::LoadStageModel(Runtime, Self, 49);
			break;
		}
	}

	const GameValue DefeatStateEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2);

	if (DefeatStateEntry >= Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
		Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3, 50);
		const GameValue EquipmentValues = Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
		Runtime.SetAt(EquipmentValues, 10, IntMath::Add(Runtime.At(EquipmentValues, 10), 1));
		const GameValue EquipmentValues2 = Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
		const GameValue EquipmentValueEntry =
			Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 10);
		const GameValue Matches = EquipmentValueEntry < GameSessionLogic::ProgressThreshold(Runtime, Self);
		const GameValue Index = 10;
		const GameValue EquipmentValueEntry2 =
			Matches == 0 ? 0 : Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 10);
		Runtime.SetAt(EquipmentValues2, Index, EquipmentValueEntry2);
		DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 42);
	}
}

void GameSessionLogic::RestoreStageActors(Engine& Runtime, GameValue Self)
{
	Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3, 10);
	const GameValue DefeatState2 = Runtime.Field(Self, FieldId::GameSessionDefeatState);
	Runtime.SetAt(DefeatState2, 2, IntMath::Add(Runtime.At(DefeatState2, 2), 1));

	switch (int(Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2)))
	{
		case 1:
		{
			GameValue Index = 1;

			while (Index <= 21)
			{
				GameSessionLogic::LoadObjectImages(Runtime, Self, Index);
				GameSessionLogic::LoadAnimationTables(Runtime, Self, Index);
				Index = IntMath::Add(Index, 1);
			}

			Runtime.SetField(Self, FieldId::GameSessionEnemies, 0);
			Runtime.SetField(Self, FieldId::GameSessionStageModel, 0);
			GameValue Index2 = 44;

			while (Index2 <= 48)
			{
				GameSessionLogic::LoadObjectImages(Runtime, Self, Index2);
				GameSessionLogic::LoadAnimationTables(Runtime, Self, Index2);
				Index2 = IntMath::Add(Index2, 1);
			}

			GameSessionLogic::LoadObjectImages(Runtime, Self, 29);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 29);
			GameSessionLogic::LoadObjectImages(Runtime, Self, 30);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 30);
			GameSessionLogic::LoadObjectImages(Runtime, Self, 37);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 37);
			GameSessionLogic::LoadObjectImages(Runtime, Self, 41);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 41);
			GameSessionLogic::LoadObjectImages(Runtime, Self, 42);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 42);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 25);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 33);
			GameSessionLogic::LoadObjectImages(Runtime, Self, 33);
			GameSessionLogic::LoadAnimationTables(Runtime, Self, 39);
			GameSessionLogic::LoadObjectImages(Runtime, Self, 39);
			GameSessionLogic::LoadActorActions(Runtime, Self, 25);

			GameSessionLogic::ConfigureMapObject(Runtime, Self);
			break;
		}
		case 5:
		{
			const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
			const GameValue PlayerPositionEntry =
				Runtime.Divide(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0), 240);
			const GameValue PlayerLocations2 = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
			const GameValue StageIndexEntry3 =
				Runtime.At(PlayerLocations2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			Runtime.SetAt(Counters,
				17,
				int16_t(int16_t(IntMath::Add(PlayerPositionEntry,
					Runtime.At(StageIndexEntry3,
						IntMath::Add(
							IntMath::ShiftLeft(Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 2), 1))))));
			const GameValue Counters2 = Runtime.Field(Self, FieldId::SessionTablesCounters);
			const GameValue PlayerPositionEntry2 =
				Runtime.Divide(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1), 320);
			const GameValue PlayerLocations3 = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
			const GameValue StageIndexEntry5 =
				Runtime.At(PlayerLocations3, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			Runtime.SetAt(Counters2,
				18,
				int16_t(int16_t(IntMath::Add(PlayerPositionEntry2,
					Runtime.At(StageIndexEntry5,
						IntMath::Add(
							IntMath::ShiftLeft(Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 2), 2))))));
			Runtime.SetField(Self,
				FieldId::AnimationLibraryLocationIndex,
				Runtime.Field(Self, FieldId::AnimationLibraryCameraLocation));
			const GameValue PlayerLocations = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
			const GameValue StageIndexEntry6 =
				Runtime.At(PlayerLocations, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			Runtime.SetField(Self,
				FieldId::AnimationLibraryMapEntry,
				Runtime.At(StageIndexEntry6,
					IntMath::ShiftLeft(Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 2)));
			Runtime.SetField(Self,
				FieldId::AnimationLibraryStageGroup,
				GameSessionLogic::StageGroup(Runtime, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)));
			const GameValue StageFrames = Runtime.Field(Self, FieldId::AnimationLibraryStageFrames);
			Runtime.SetAt(StageFrames, Runtime.Field(Self, FieldId::AnimationLibraryStageVariant), 0);
			Runtime.SetField(Self,
				FieldId::AnimationLibraryStageVariant,
				GameSessionLogic::StageVariant(Runtime, Runtime.Field(Self, FieldId::AnimationLibraryStageGroup)));
			const GameValue StageFrames2 = Runtime.Field(Self, FieldId::AnimationLibraryStageFrames);
			const GameValue StageVariant = Runtime.Field(Self, FieldId::AnimationLibraryStageVariant);
			const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

			const GameValue TextBuilder =
				Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathDataDataMapmodule));
			const GameValue TextBuilder2 =
				Runtime.AppendNumber(TextBuilder, Runtime.Field(Self, FieldId::AnimationLibraryStageVariant));
			const GameValue ShortRows = DrawingContextLogic::ReadShortRows(Runtime,
				DrawingContextLogic::OpenResource(Runtime,
					Runtime.FinishText(Runtime.AppendText(TextBuilder2, Runtime.Intern(ResourceNames::PathMid)))));
			Runtime.SetAt(StageFrames2, StageVariant, ShortRows);
			const GameValue StageRecords = Runtime.Field(Self, FieldId::ProgressDataStageRecords);
			const GameValue StageIndexEntry4 =
				Runtime.At(StageRecords, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			Runtime.SetAt(StageIndexEntry4, Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), int8_t(1));
			GameValue Index = 0;
			GameValue Index2 = 0;

			while (true)
			{
				const GameValue StageRecords2 = Runtime.Field(Self, FieldId::ProgressDataStageRecords);

				if (Index2 <
					Runtime.Length(Runtime.At(StageRecords2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))))
				{
					const GameValue StageRecords3 = Runtime.Field(Self, FieldId::ProgressDataStageRecords);

					if (Runtime.At(Runtime.At(StageRecords3, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)),
							Index2) == 1)
					{
						Index = IntMath::Add(Index, 1);
					}

					Index2 = IntMath::Add(Index2, 1);
				}
				else
				{
					break;
				}
			}

			const GameValue RewardClaims = Runtime.Field(Self, FieldId::ProgressDataRewardClaims);
			const GameValue StageIndex = Runtime.Field(Self, FieldId::AnimationLibraryStageIndex);
			const GameValue ScaledIndex = IntMath::Multiply(Index, 100);
			const GameValue StageRecords4 = Runtime.Field(Self, FieldId::ProgressDataStageRecords);
			Runtime.SetAt(RewardClaims,
				StageIndex,
				int8_t(int8_t(Runtime.Divide(ScaledIndex,
					Runtime.Length(
						Runtime.At(StageRecords4, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)))))));
			const GameValue StageData = Runtime.New(Kind::StageData);
			StageDataLogic::InitializeStageData(Runtime, StageData);
			Runtime.SetField(Self, FieldId::GameSessionArrowModel, StageData);
			const GameValue ArrowModel = Runtime.Field(Self, FieldId::GameSessionArrowModel);
			Runtime.SetField(ArrowModel, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {12, 12}));
			const GameValue StageData2 = Runtime.New(Kind::StageData);
			StageDataLogic::InitializeStageData(Runtime, StageData2);
			Runtime.SetField(Self, FieldId::GameSessionHitObject, StageData2);
			const GameValue HitObject = Runtime.Field(Self, FieldId::GameSessionHitObject);
			Runtime.SetField(HitObject, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {30, 12}));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 4, int16_t(0));
			GameSessionLogic::LoadMap(Runtime, Self, Runtime.Field(Self, FieldId::AnimationLibraryMapEntry));
			GameSessionLogic::CreateStageObjects(Runtime, Self);
			const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
			Runtime.SetField(Hero, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {46, 12}));
			const GameValue HeroAttributes = Runtime.Field(Self, FieldId::ProgressDataHeroAttributes);

			if (Runtime.At(
					Runtime.At(HeroAttributes,
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex)),
					4) == 1)
			{
				const GameValue Hero8 =
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);

				if (Runtime.At(Runtime.At(Runtime.At(Hero8,
											  Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
												  FieldId::StageDataVariantIndex)),
								   0),
						0) != 1)
				{
					const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
					Runtime.SetField(Hero2, FieldId::BattleActorActionValues, Runtime.Array(Kind::ArrayOfObject, 10));
					GameValue Index3 = 0;

					while (Index3 < Runtime.Length(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
										FieldId::BattleActorActionValues)))
					{
						const GameValue Hero9 = Runtime.Field(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);
						const GameValue ModelFrames =
							Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
						const GameValue HeroEntry5 = Runtime.At(ModelFrames,
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataActorType));
						Runtime.SetAt(Hero9,
							Index3,
							Runtime.Matrix(Kind::ArrayOfShort,
								{Runtime.At(
									 Runtime.At(HeroEntry5,
										 Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHeroAttributes),
														Index3),
											 1)),
									 6),
									16}));
						Index3 = IntMath::Add(Index3, 1);
					}

					const GameValue Hero3 = Runtime.Field(Self, FieldId::GameSessionHero);
					Runtime.SetField(Hero3, FieldId::BattleActorReactionOptions, Runtime.Array(Kind::ArrayOfByte, 10));
				}
			}
			else
			{
				const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
				Runtime.SetField(Hero2, FieldId::BattleActorActionValues, Runtime.Array(Kind::ArrayOfObject, 10));

				for (GameValue Index3 = 0;
					Index3 < Runtime.Length(Runtime.Field(
								 Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues));
					Index3 = IntMath::Add(Index3, 1))
				{
					const GameValue Hero8 =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);
					const GameValue ModelFrames = Runtime.Static(Kind::BattleActor, Shared::BattleActorAttackTables);
					const GameValue HeroEntry5 = Runtime.At(ModelFrames,
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataActorType));
					Runtime.SetAt(Hero8,
						Index3,
						Runtime.Matrix(Kind::ArrayOfShort,
							{Runtime.At(
								 Runtime.At(HeroEntry5,
									 Runtime.At(
										 Runtime.At(Runtime.Field(Self, FieldId::ProgressDataHeroAttributes), Index3),
										 1)),
								 6),
								16}));
				}

				const GameValue Hero3 = Runtime.Field(Self, FieldId::GameSessionHero);
				Runtime.SetField(Hero3, FieldId::BattleActorReactionOptions, Runtime.Array(Kind::ArrayOfByte, 10));
			}

			GameSessionLogic::LoadArrowData(Runtime, Self);
			GameSessionLogic::ConfigureMapObject(Runtime, Self);
			const GameValue MapWidth = Runtime.Field(Self, FieldId::AnimationLibraryMapWidth);
			GameSessionLogic::SetCameraBounds(
				Runtime, Self, 0, MapWidth, Runtime.Field(Self, FieldId::AnimationLibraryMapHeight), 0);
			const GameValue Hero4 = Runtime.Field(Self, FieldId::GameSessionHero);
			const GameValue CameraPositionEntry =
				Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionCameraPosition), 0);
			BattleActorLogic::SetWorldPosition(Runtime,
				Hero4,
				CameraPositionEntry,
				Runtime.At(Runtime.Static(Kind::GameSession, Shared::GameSessionCameraPosition), 1));
			break;
		}
		case 6:
		{
			Runtime.SetField(Self,
				FieldId::GameSessionPlayerPosition,
				GameSessionLogic::ClampActorPosition(Runtime, Runtime.Field(Self, FieldId::GameSessionHero)));
			GameSessionLogic::UpdateCameraMode(Runtime, Self);
			GameSessionLogic::LoadEnemies(Runtime, Self);
			GameSessionLogic::PrepareStageObjects(Runtime, Self);
			GameSessionLogic::SetStageCounter(Runtime, Self, 0, 0);
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 35, int16_t(0));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 1, int16_t(0));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 55, int16_t(0));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 24, int16_t(0));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 61, int16_t(0));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 76, int16_t(0));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 49, int16_t(0));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 33, int16_t(-1));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 93, int16_t(0));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 96, int16_t(0));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 62, int16_t(5));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 15, int16_t(0));
			Runtime.SetField(Self, FieldId::GameSessionEnemyCounter, 0);
			const GameValue LocationIndex = Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex);
			const GameValue StageAssets = Runtime.Field(Self, FieldId::SessionResourcesStageAssets);
			Runtime.SetField(Self,
				FieldId::GameSessionStageActors,
				GameSessionLogic::CreateBattleActor(Runtime,
					Self,
					LocationIndex,
					Runtime.At(StageAssets, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))));
			const GameValue LocationIndex2 = Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex);
			const GameValue EquipmentGroups = Runtime.Field(Self, FieldId::SessionTablesEquipmentGroups);
			Runtime.SetField(Self,
				FieldId::GameSessionEnemyActors,
				GameSessionLogic::CreateBattleActor2(Runtime,
					Self,
					LocationIndex2,
					Runtime.At(EquipmentGroups, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))));
			const GameValue PreviousStage = Runtime.Field(Self, FieldId::AnimationLibraryPreviousStage);

			if (PreviousStage != Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))
			{
				Runtime.SetField(Self,
					FieldId::AnimationLibraryPreviousStage,
					Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 87, int16_t(0));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 88, int16_t(0));
			}
			else
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 87, int16_t(3));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 88, int16_t(0));
			}

			break;
		}
		case 7:
		{
			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue DefeatStateEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2);

	if (DefeatStateEntry >= Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
		const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
		const GameValue PlayerPositionEntry =
			Runtime.Divide(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0), 240);
		const GameValue PlayerLocations2 = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
		const GameValue StageIndexEntry3 =
			Runtime.At(PlayerLocations2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
		Runtime.SetAt(Counters,
			17,
			int16_t(int16_t(IntMath::Add(PlayerPositionEntry,
				Runtime.At(StageIndexEntry3,
					IntMath::Add(
						IntMath::ShiftLeft(Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 2), 1))))));
		const GameValue Counters2 = Runtime.Field(Self, FieldId::SessionTablesCounters);
		const GameValue PlayerPositionEntry2 =
			Runtime.Divide(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1), 320);
		const GameValue PlayerLocations3 = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
		const GameValue StageIndexEntry5 =
			Runtime.At(PlayerLocations3, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
		Runtime.SetAt(Counters2,
			18,
			int16_t(int16_t(IntMath::Add(PlayerPositionEntry2,
				Runtime.At(StageIndexEntry5,
					IntMath::Add(
						IntMath::ShiftLeft(Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 2), 2))))));
		Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
		DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
	}
}

void GameSessionLogic::RestoreStageResources(Engine& Runtime, GameValue Self)
{
	Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3, 10);
	const GameValue DefeatState2 = Runtime.Field(Self, FieldId::GameSessionDefeatState);
	Runtime.SetAt(DefeatState2, 2, IntMath::Add(Runtime.At(DefeatState2, 2), 1));

	switch (int(Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2)))
	{
		case 2:
		{
			if (Runtime.Field(Runtime.Field(Self, FieldId::GameSessionStageModel), FieldId::StageDataModelIndex) == 45)
			{
				GameSessionLogic::LoadStageResources(Runtime, Self);
			}

			break;
		}
		case 8:
		{
			if (Runtime.Field(Runtime.Field(Self, FieldId::GameSessionStageModel), FieldId::StageDataModelIndex) ==
					45 &&
				Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 17) == 0)
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 17, 1);
				Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), 0), 1, int8_t(0));
				const GameValue EnchantmentValues = Runtime.Field(Self, FieldId::SessionTablesEnchantmentValues);
				const GameValue EquipmentRows = Runtime.Field(Self, FieldId::SessionTablesEquipmentRows);
				Runtime.SetAt(EnchantmentValues,
					0,
					Runtime.At(
						Runtime.At(EquipmentRows,
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), 0), 1)),
						0));
				const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
				const GameValue UpgradeRows = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
				Runtime.SetField(Hero,
					FieldId::StageDataVariantIndex,
					Runtime.At(Runtime.At(UpgradeRows,
								   Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
									   FieldId::BattleActorUpgradeCategory)),
						1));

				for (GameValue Index = 0;
					Index < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataEquipmentImages));
					Index = IntMath::Add(Index, 1))
				{
					const GameValue EquipmentImageEntry =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), 0);
					const GameValue EquipmentImageEntry2 =
						Runtime.At(Runtime.Field(Self, FieldId::ProgressDataEquipmentImages), Index);
					const GameValue EquipmentImageEntry3 =
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), 0);
					const GameValue EquipmentRows2 = Runtime.Field(Self, FieldId::ProgressDataEquipmentRows);
					Runtime.SetAt(EquipmentImageEntry,
						EquipmentImageEntry2,
						Runtime.At(EquipmentImageEntry3,
							Runtime.At(Runtime.At(EquipmentRows2,
										   Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
											   FieldId::StageDataVariantIndex)),
								Index)));
				}

				GameSessionLogic::TriggerEvent(Runtime, Self, 23);
			}

			GameSessionLogic::ResumeMusic(Runtime, Self);
			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue DefeatStateEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2);

	if (DefeatStateEntry >= Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3))
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);

		if (Runtime.Field(Runtime.Field(Self, FieldId::GameSessionStageModel), FieldId::StageDataModelIndex) == 45)
		{
			GameSessionLogic::SetTransition(Runtime, Self, 1, 16, 0);
		}
		else
		{
			GameSessionLogic::ClearOverlay(Runtime, Self);
		}

		Runtime.SetField(Self, FieldId::GameSessionStageModel, 0);
		DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
		DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
		Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
		Runtime.SetField(Self, FieldId::ProgressDataItemEnabled, 0);
	}
}

void GameSessionLogic::TickActiveStage(Engine& Runtime, GameValue Self)
{
	if (Runtime.Field(Self, FieldId::GameSessionMenuOpen) == 0)
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 9) == 1)
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 9, int16_t(0));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 19, int16_t(0));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 20, int16_t(0));
		}

		if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 21) > 0)
		{
			const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
			Runtime.SetAt(Counters, 21, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters, 21), 1))));

			if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 21) == 0)
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 19, int16_t(0));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 20, int16_t(0));
			}

			const GameValue Counters2 = Runtime.Field(Self, FieldId::SessionTablesCounters);
			const GameValue Matches =
				Runtime.Remainder(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 21), 2) != 1;
			const GameValue Index = 20;
			const GameValue EquipmentValueEntry2 = Matches == 0 ? -4 : 4;
			Runtime.SetAt(Counters2, Index, int16_t(EquipmentValueEntry2));
		}

		if (Runtime.Field(Self, FieldId::GameSessionHero) != 0)
		{
			const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);

			if (Runtime.At(EquipmentImages,
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataModelIndex)) != 0)
			{
				GameValue Index = 0;

				while (Index < Runtime.Length(Runtime.Field(
								   Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataItemRows)))
				{
					const GameValue HeroEntry = Runtime.At(
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataItemRows),
						Index);
					GameSessionLogic::UpdateObjectSequence(
						Runtime, Self, HeroEntry, Runtime.Field(Self, FieldId::GameSessionHero));
					Index = IntMath::Add(Index, 1);
				}
			}
		}

		if (Runtime.Field(Self, FieldId::GameSessionEnemies) != 0)
		{
			GameValue EnemieIndex = 0;

			while (EnemieIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionEnemies)))
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex) != 0)
				{
					if (Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
							FieldId::StageDataItemRows) != 0)
					{
						GameValue Index = 0;

						while (Index < Runtime.Length(Runtime.Field(
										   Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
										   FieldId::StageDataItemRows)))
						{
							const GameValue Enemie = Runtime.At(
								Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
									FieldId::StageDataItemRows),
								Index);
							GameSessionLogic::UpdateObjectSequence(Runtime,
								Self,
								Enemie,
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex));
							Index = IntMath::Add(Index, 1);
						}
					}

					if (Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
							FieldId::EnemyActorEnemyActors) != 0)
					{
						for (GameValue RowIndex = 0;
							RowIndex < Runtime.Length(Runtime.Field(
										   Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
										   FieldId::EnemyActorEnemyActors));
							RowIndex = IntMath::Add(RowIndex, 1))
						{
							if (Runtime.Field(
									Runtime.At(
										Runtime.Field(
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
											FieldId::EnemyActorEnemyActors),
										RowIndex),
									FieldId::BattleActorPoseVisible) != 0 &&
								Runtime.Field(
									Runtime.At(
										Runtime.Field(
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
											FieldId::EnemyActorEnemyActors),
										RowIndex),
									FieldId::StageDataItemRows) != 0)
							{
								GameValue Index = 0;

								while (Index < Runtime.Length(Runtime.Field(
												   Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self,
																						   FieldId::GameSessionEnemies),
																				EnemieIndex),
																  FieldId::EnemyActorEnemyActors),
													   RowIndex),
												   FieldId::StageDataItemRows)))
								{
									const GameValue Enemie = Runtime.At(
										Runtime.Field(
											Runtime.At(Runtime.Field(
														   Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies),
															   EnemieIndex),
														   FieldId::EnemyActorEnemyActors),
												RowIndex),
											FieldId::StageDataItemRows),
										Index);
									GameSessionLogic::UpdateObjectSequence(Runtime,
										Self,
										Enemie,
										Runtime.At(
											Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies),
															  EnemieIndex),
												FieldId::EnemyActorEnemyActors),
											RowIndex));
									Index = IntMath::Add(Index, 1);
								}
							}
						}
					}

					if (Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
							FieldId::BattleActorBattleActors) != 0)
					{
						for (GameValue RowIndex2 = 0;
							RowIndex2 < Runtime.Length(Runtime.Field(
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
											FieldId::BattleActorBattleActors));
							RowIndex2 = IntMath::Add(RowIndex2, 1))
						{
							if (Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies),
															 EnemieIndex),
											   FieldId::BattleActorBattleActors),
									RowIndex2) != 0)
							{
								for (GameValue RowIndex3 = 0; RowIndex3 <
									Runtime.Length(Runtime.At(
										Runtime.Field(
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
											FieldId::BattleActorBattleActors),
										RowIndex2));
									RowIndex3 = IntMath::Add(RowIndex3, 1))
								{
									if (Runtime.At(Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self,
																						   FieldId::GameSessionEnemies),
																				EnemieIndex),
																  FieldId::BattleActorBattleActors),
													   RowIndex2),
											RowIndex3) != 0)
									{
										const GameValue Enemie = Runtime.At(
											Runtime.Field(
												Runtime.At(Runtime.At(Runtime.Field(
																		  Runtime.At(Runtime.Field(Self,
																						 FieldId::GameSessionEnemies),
																			  EnemieIndex),
																		  FieldId::BattleActorBattleActors),
															   RowIndex2),
													RowIndex3),
												FieldId::StageDataItemRows),
											0);
										GameSessionLogic::UpdateObjectSequence(Runtime,
											Self,
											Enemie,
											Runtime.At(
												Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self,
																						FieldId::GameSessionEnemies),
																			 EnemieIndex),
															   FieldId::BattleActorBattleActors),
													RowIndex2),
												RowIndex3));
									}
								}
							}
						}
					}
				}

				EnemieIndex = IntMath::Add(EnemieIndex, 1);
			}
		}

		AdvanceHeroPose(Runtime, Self);

		GameSessionLogic::UpdateActorList(Runtime, Self, Runtime.Field(Self, FieldId::GameSessionMapActors));
		GameSessionLogic::UpdateActorList(Runtime, Self, Runtime.Field(Self, FieldId::GameSessionStageActors));
		GameSessionLogic::UpdateActorList(Runtime, Self, Runtime.Field(Self, FieldId::GameSessionEnemyActors));
		const GameValue EnemyActors = Runtime.Field(Self, FieldId::GameSessionEnemyActors);
		const GameValue EquipmentGroups = Runtime.Field(Self, FieldId::SessionTablesEquipmentGroups);
		const GameValue StageIndexEntry =
			Runtime.At(EquipmentGroups, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

		if (Runtime.Length(EnemyActors) > 0 && Runtime.At(EnemyActors, 0) != 0)
		{
			const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);

			if (AnimationLibraryLogic::ProbeActorCollision(Runtime, Self, Hero, Runtime.At(EnemyActors, 0), 2, 0, 0) >=
				3000)
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 84, int16_t(0));
			}
			else
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 84) == 0)
				{
					for (GameValue RowIndex4 = 0; RowIndex4 < Runtime.Length(StageIndexEntry);
						RowIndex4 = IntMath::Add(RowIndex4, 1))
					{
						const GameValue StageIndexCell =
							Runtime.At(Runtime.At(Runtime.At(StageIndexEntry, RowIndex4), 0), 0);

						if (StageIndexCell == Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex) &&
							Runtime.At(Runtime.At(Runtime.At(StageIndexEntry, RowIndex4), 1), 3) == 0)
						{
							Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 84, int16_t(1));
							const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
							Runtime.SetAt(Counters,
								85,
								int16_t(int16_t(IntMath::Subtract(
									Runtime.At(Runtime.At(Runtime.At(StageIndexEntry, RowIndex4), 1), 2), 18))));
							GameSessionLogic::GrantBonus(
								Runtime, Self, Runtime.At(Runtime.At(Runtime.At(StageIndexEntry, RowIndex4), 1), 4));
						}
					}
				}
			}
		}

		const GameValue MapActors = Runtime.Field(Self, FieldId::GameSessionMapActors);

		if (MapActors != 0)
		{
			for (GameValue RowIndex5 = 0; RowIndex5 < Runtime.Length(MapActors); RowIndex5 = IntMath::Add(RowIndex5, 1))
			{
				if (Runtime.At(MapActors, RowIndex5) != 0)
				{
					const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);

					if (AnimationLibraryLogic::ProbeActorCollision(
							Runtime, Self, Hero, Runtime.At(MapActors, RowIndex5), 2, 0, 0) >= 3000)
					{
						if (Runtime.At(
								Runtime.Field(Runtime.At(MapActors, RowIndex5), FieldId::BattleActorFlags), 17) != 0)
						{
							Runtime.SetAt(Runtime.Field(Runtime.At(MapActors, RowIndex5), FieldId::BattleActorFlags),
								17,
								int8_t(0));
						}
					}
					else
					{
						const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
						const GameValue InventoryEntry = Runtime.At(Inventory,
							Runtime.Field(Runtime.At(MapActors, RowIndex5), FieldId::StageDataModelParameter));
						const GameValue InventoryEntry2 =
							Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), 2) == 1 ? 999 : 10;

						if (InventoryEntry < InventoryEntry2)
						{
							GameSessionLogic::TriggerItemEvent(Runtime,
								Self,
								Runtime.Field(Runtime.At(MapActors, RowIndex5), FieldId::StageDataModelParameter));
							const GameValue MapData = Runtime.Field(Self, FieldId::SessionResourcesMapData);
							const GameValue StageIndexEntry2 =
								Runtime.At(MapData, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
							Runtime.SetAt(Runtime.At(StageIndexEntry2,
											  Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex)),
								RowIndex5,
								int8_t(1));
							const GameValue Hero5 = Runtime.Field(
								Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorCombatValues);
							Runtime.SetAt(Hero5,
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
							const GameValue WorldX =
								Runtime.Field(Runtime.At(MapActors, RowIndex5), FieldId::StageDataWorldX);
							const GameValue WorldY =
								Runtime.Field(Runtime.At(MapActors, RowIndex5), FieldId::StageDataWorldY);
							GameSessionLogic::ConfigureStageObject(Runtime,
								Self,
								Hero2,
								HeroEntry,
								59,
								WorldX,
								WorldY,
								Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing),
								26,
								1,
								1,
								-1,
								0,
								1);
							Runtime.SetAt(MapActors, RowIndex5, 0);
						}
						else
						{
							if (Runtime.At(Runtime.Field(Runtime.At(MapActors, RowIndex5), FieldId::BattleActorFlags),
									17) == 0)
							{
								Runtime.SetAt(
									Runtime.Field(Runtime.At(MapActors, RowIndex5), FieldId::BattleActorFlags),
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
										Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 2), 1));
								GameSessionLogic::SpawnActorTrail(Runtime,
									Self,
									Hero2,
									18,
									ModelPlacementEntry2,
									IntMath::Add(
										Runtime.At(Runtime.Field(Self, FieldId::GameSessionModelPlacement), 1), 10));
							}
						}
					}
				}
			}
		}

		const GameValue StageActors = Runtime.Field(Self, FieldId::GameSessionStageActors);

		if (StageActors != 0)
		{
			for (GameValue RowIndex6 = 0; RowIndex6 < Runtime.Length(StageActors);
				RowIndex6 = IntMath::Add(RowIndex6, 1))
			{
				if (Runtime.At(StageActors, RowIndex6) != 0)
				{
					const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);

					if (AnimationLibraryLogic::ProbeActorCollision(
							Runtime, Self, Hero, Runtime.At(StageActors, RowIndex6), 2, 0, 0) >= 3000)
					{
						if (Runtime.At(
								Runtime.Field(Runtime.At(StageActors, RowIndex6), FieldId::BattleActorFlags), 17) != 0)
						{
							Runtime.SetAt(Runtime.Field(Runtime.At(StageActors, RowIndex6), FieldId::BattleActorFlags),
								17,
								int8_t(0));
						}
					}
					else
					{
						if (Runtime.At(
								Runtime.Field(Runtime.At(StageActors, RowIndex6), FieldId::BattleActorFlags), 17) == 0)
						{
							Runtime.SetAt(Runtime.Field(Runtime.At(StageActors, RowIndex6), FieldId::BattleActorFlags),
								17,
								int8_t(1));
							const GameValue UpdateSessionCells =
								Runtime.LoadTable(GameTables::GameSessionTickActiveStageCells);

							if (Runtime.At(UpdateSessionCells,
									IntMath::Subtract(Runtime.Field(Runtime.At(StageActors, RowIndex6),
														  FieldId::StageDataModelParameter),
										29)) == 167)
							{
								const GameValue EquipmentValues =
									Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
								Runtime.SetAt(EquipmentValues, 10, IntMath::Add(Runtime.At(EquipmentValues, 10), 1));
								const GameValue EquipmentValues2 =
									Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
								const GameValue EquipmentValueEntry =
									Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 10);
								const GameValue Matches =
									EquipmentValueEntry < GameSessionLogic::ProgressThreshold(Runtime, Self);
								const GameValue Index = 10;
								const GameValue EquipmentValueEntry2 = Matches == 0
									? 0
									: Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 10);
								Runtime.SetAt(EquipmentValues2, Index, EquipmentValueEntry2);
							}

							GameSessionLogic::TriggerEvent(Runtime,
								Self,
								Runtime.At(UpdateSessionCells,
									IntMath::Subtract(Runtime.Field(Runtime.At(StageActors, RowIndex6),
														  FieldId::StageDataModelParameter),
										29)));
							Runtime.SetAt(StageActors, RowIndex6, 0);
						}
					}
				}
			}
		}

		if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 93) == 0)
		{
			static_cast<void>(GameSessionLogic::CheckActorMovement(
				Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero), 0, 0));
		}
		else
		{
			const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 94);

			if (GameSessionLogic::CheckActorMovement(Runtime,
					Self,
					Hero,
					Counter,
					Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 95)) == 0)
			{
				switch (int(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 93)))
				{
					case 1:
					{
						GameValue RowIndex7 = 0;

						while (RowIndex7 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionMapObjects)))
						{
							if (Runtime.Field(
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), RowIndex7),
									FieldId::StageDataMapObjectType) == 2)
							{
								const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
								Runtime.SetAt(Counters, 48, int16_t(RowIndex7));
								break;
							}
							else
							{
								RowIndex7 = IntMath::Add(RowIndex7, 1);
							}
						}

						const GameValue MapObjects = Runtime.Field(Self, FieldId::GameSessionMapObjects);
						GameSessionLogic::SetObjectAction(Runtime,
							Self,
							Runtime.At(MapObjects, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 48)),
							2,
							1);
						break;
					}
					case 2:
					{
						GameSessionLogic::SetStageCounters(Runtime, Self, 0, 0, 0, 0, 0);
						GameSessionLogic::TriggerEvent(Runtime, Self, 157);
						break;
					}
					case 3:
					{
						GameSessionLogic::SetStageCounters(Runtime, Self, 0, 100, 0, -1, 1);
						GameSessionLogic::TriggerEvent(Runtime, Self, 158);
						break;
					}
					default:
					{
						break;
					}
				}
			}
		}

		GameSessionLogic::UpdateHeroAction(Runtime, Self);
		static_cast<void>(
			GameSessionLogic::ResolveVerticalMotion(Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero)));
		const GameValue Hero3 = Runtime.Field(Self, FieldId::GameSessionHero);
		static_cast<void>(
			GameSessionLogic::RunActorScript(Runtime, Self, Hero3, Runtime.Field(Self, FieldId::GameSessionHero)));
		const GameValue SessionDefaults = Runtime.Field(Self, FieldId::ProgressDataSessionDefaults);

		if (Runtime.Length(Runtime.At(SessionDefaults,
				Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataActionState),
					0))) > 0 &&
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFrameIndex) >= 0)
		{
			const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
			Runtime.SetField(Hero,
				FieldId::StageDataHitState,
				int16_t(IntMath::And(Runtime.Field(Hero, FieldId::StageDataHitState), 3)));
			const GameValue SessionDefaults2 = Runtime.Field(Self, FieldId::ProgressDataSessionDefaults);
			const GameValue HeroEntry2 = Runtime.At(SessionDefaults2,
				Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataActionState), 0));

			if (Runtime.At(HeroEntry2,
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFrameIndex)) <= 0)
			{
				const GameValue SessionDefaults3 = Runtime.Field(Self, FieldId::ProgressDataSessionDefaults);
				const GameValue HeroEntry3 = Runtime.At(SessionDefaults3,
					Runtime.At(
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataActionState),
						0));

				if (Runtime.At(HeroEntry3,
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFrameIndex)) < 0)
				{
					const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
					const GameValue HitState = Runtime.Field(Hero2, FieldId::StageDataHitState);
					const GameValue Facing =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing) == 1 ? 4
																													: 8;
					Runtime.SetField(Hero2, FieldId::StageDataHitState, int16_t(IntMath::Or(HitState, Facing)));
				}
			}
			else
			{
				const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
				const GameValue HitState = Runtime.Field(Hero2, FieldId::StageDataHitState);
				const GameValue Facing =
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing) == 1 ? 8 : 4;
				Runtime.SetField(Hero2, FieldId::StageDataHitState, int16_t(IntMath::Or(HitState, Facing)));
			}

			const GameValue Hero6 =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataMovementSteps);
			const GameValue SessionDefaults4 = Runtime.Field(Self, FieldId::ProgressDataSessionDefaults);
			const GameValue HeroEntry4 = Runtime.At(SessionDefaults4,
				Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataActionState), 0));
			Runtime.SetAt(Hero6,
				0,
				Runtime.AbsoluteInt(Runtime.At(HeroEntry4,
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFrameIndex))));
		}

		static_cast<void>(
			GameSessionLogic::ResolveHorizontalMotion(Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero)));
		GameSessionLogic::UpdateBattleMotion(Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero));
		GameSessionLogic::UpdateActorAnimation(Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero));

		if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 1) == 0)
		{
			GameSessionLogic::UpdateBattleActor(Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero));
			GameSessionLogic::UpdateHero(Runtime, Self);
		}

		if (Runtime.Field(Self, FieldId::GameSessionEnemies) != 0)
		{
			for (GameValue EnemieIndex = 0;
				EnemieIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionEnemies));
				EnemieIndex = IntMath::Add(EnemieIndex, 1))
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex) != 0)
				{
					GameSessionLogic::UpdateEnemyAction(
						Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex));

					if (Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
							FieldId::StageDataActorType) == 20)
					{
						if (Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), 0),
								FieldId::BattleActorPoseVisible) == 0)
						{
							Runtime.SetField(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
								FieldId::BattleActorPoseVisible,
								0);
						}
						else
						{
							const GameValue Enemie = Runtime.At(
								Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
									FieldId::StageDataActionState),
								0);

							if (Enemie !=
								Runtime.At(
									Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), 0),
										FieldId::StageDataActionState),
									0))
							{
								Runtime.SetAt(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies),
																EnemieIndex),
												  FieldId::BattleActorFlags),
									11,
									int8_t(1));
								Runtime.SetField(
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
									FieldId::BattleActorReactionFlag,
									1);
								const GameValue Enemie2 =
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex);
								const GameValue Enemie3 = Runtime.At(
									Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), 0),
										FieldId::StageDataActionState),
									0);
								const GameValue AnimationGroups =
									Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
								const GameValue AnimationTables = Runtime.At(AnimationGroups,
									Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), 0),
										FieldId::StageDataModelIndex));
								const GameValue AnimationTable = Runtime.At(AnimationTables,
									Runtime.At(
										Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), 0),
											FieldId::StageDataActionState),
										0));
								const GameValue AnimationGroups2 =
									Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
								const GameValue AnimationTables2 = Runtime.At(AnimationGroups2,
									Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), 0),
										FieldId::StageDataModelIndex));
								GameSessionLogic::SetObjectAction(Runtime,
									Self,
									Enemie2,
									Enemie3,
									Runtime.At(Runtime.At(AnimationTable,
												   IntMath::Subtract(
													   Runtime.Length(Runtime.At(AnimationTables2,
														   Runtime.At(Runtime.Field(
																		  Runtime.At(Runtime.Field(Self,
																						 FieldId::GameSessionEnemies),
																			  0),
																		  FieldId::StageDataActionState),
															   0))),
													   1)),
										0));
								Runtime.SetField(
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), EnemieIndex),
									FieldId::StageDataRestartAction,
									1);
							}
						}
					}
				}
			}
		}

		GameSessionLogic::UpdateStageObjects(Runtime, Self);

		if (Runtime.Field(Self, FieldId::GameSessionMapObjects) != 0)
		{
			for (GameValue RowIndex7 = 0;
				RowIndex7 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionMapObjects));
				RowIndex7 = IntMath::Add(RowIndex7, 1))
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), RowIndex7) != 0 &&
					Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), RowIndex7),
						FieldId::StageDataModelVariant) == 0)
				{
					GameSessionLogic::UpdateStageObject(
						Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), RowIndex7));
				}
			}

			for (GameValue RowIndex8 = 0;
				RowIndex8 < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionMapObjects));
				RowIndex8 = IntMath::Add(RowIndex8, 1))
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), RowIndex8) != 0)
				{
					const GameValue ReadPoseBounds = AnimationLibraryLogic::ReadPoseBounds(
						Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), RowIndex8));
					const GameValue Hero7 = AnimationLibraryLogic::ReadPoseBounds(
						Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero));

					if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 49) == 0)
					{
						const GameValue ReadPoseBoundEntry = Runtime.At(ReadPoseBounds, 0);
						const GameValue ReadPoseBoundEntry2 = Runtime.At(ReadPoseBounds, 1);
						const GameValue ReadPoseBoundEntry3 = Runtime.At(ReadPoseBounds, 2);
						const GameValue ReadPoseBoundEntry4 = Runtime.At(ReadPoseBounds, 3);
						const GameValue Hero7Entry = Runtime.At(Hero7, 0);
						const GameValue Hero7Entry2 = Runtime.At(Hero7, 1);
						const GameValue Hero7Entry3 = Runtime.At(Hero7, 2);

						if (AnimationLibraryLogic::ClassifyCollision(Runtime,
								ReadPoseBoundEntry,
								ReadPoseBoundEntry2,
								ReadPoseBoundEntry3,
								ReadPoseBoundEntry4,
								Hero7Entry,
								Hero7Entry2,
								Hero7Entry3,
								Runtime.At(Hero7, 3),
								4) < 3000)
						{
							if (Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) == 1)
							{
								const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
								Runtime.SetAt(Counters,
									33,
									int16_t(int16_t(Runtime.Field(
										Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), RowIndex8),
										FieldId::StageDataMapObjectType))));
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 87, int16_t(3));
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 88, int16_t(0));
							}

							const GameValue StageSelection = Runtime.Field(Self, FieldId::ProgressDataStageSelection);
							Runtime.SetAt(StageSelection,
								0,
								int8_t(Runtime.Field(
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), RowIndex8),
									FieldId::StageDataMapObjectType)));
							Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 49, int16_t(1));
							const GameValue Counters2 = Runtime.Field(Self, FieldId::SessionTablesCounters);
							Runtime.SetAt(Counters2, 48, int16_t(RowIndex8));
							const GameValue MapObjectEntry =
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), RowIndex8);
							const GameValue WorldX =
								Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
							const GameValue WorldY =
								Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY);
							GameSessionLogic::ConfigureStageObject(Runtime,
								Self,
								MapObjectEntry,
								0,
								11,
								WorldX,
								IntMath::Add(WorldY, Runtime.Field(Self, FieldId::GameSessionLayerOffset)),
								1,
								32,
								1,
								1,
								-1,
								1,
								0);
							break;
						}
					}
					else
					{
						const GameValue StageSelectionEntry =
							Runtime.At(Runtime.Field(Self, FieldId::ProgressDataStageSelection), 0);

						if (StageSelectionEntry ==
							Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), RowIndex8),
								FieldId::StageDataMapObjectType))
						{
							const GameValue ReadPoseBoundEntry = Runtime.At(ReadPoseBounds, 0);
							const GameValue ReadPoseBoundEntry2 = Runtime.At(ReadPoseBounds, 1);
							const GameValue ReadPoseBoundEntry3 = Runtime.At(ReadPoseBounds, 2);
							const GameValue ReadPoseBoundEntry4 = Runtime.At(ReadPoseBounds, 3);
							const GameValue Hero7Entry = Runtime.At(Hero7, 0);
							const GameValue Hero7Entry2 = Runtime.At(Hero7, 1);
							const GameValue Hero7Entry3 = Runtime.At(Hero7, 2);

							if (AnimationLibraryLogic::ClassifyCollision(Runtime,
									ReadPoseBoundEntry,
									ReadPoseBoundEntry2,
									ReadPoseBoundEntry3,
									ReadPoseBoundEntry4,
									Hero7Entry,
									Hero7Entry2,
									Hero7Entry3,
									Runtime.At(Hero7, 3),
									4) >= 3000)
							{
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 33, int16_t(-1));
								Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 49, int16_t(0));
								const GameValue MapObjectEntry =
									Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), RowIndex8);
								const GameValue WorldX = Runtime.Field(
									Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
								const GameValue WorldY = Runtime.Field(
									Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY);
								GameSessionLogic::ConfigureStageObject(Runtime,
									Self,
									MapObjectEntry,
									0,
									11,
									WorldX,
									IntMath::Add(WorldY, Runtime.Field(Self, FieldId::GameSessionLayerOffset)),
									1,
									32,
									1,
									0,
									-1,
									1,
									0);
							}
						}
					}
				}
			}
		}

		GameSessionLogic::UpdateMovingObjects(Runtime, Self);

		if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22) < 0 ||
			Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22) >= 0 &&
				(Runtime.Field(Self, FieldId::GameSessionEnemies) == 0 ||
					Runtime.Field(Self, FieldId::GameSessionEnemies) != 0 &&
						(Runtime.Length(Runtime.Field(Self, FieldId::GameSessionEnemies)) == 0 ||
							Runtime.Length(Runtime.Field(Self, FieldId::GameSessionEnemies)) > 0 &&
								Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), 0),
									FieldId::BattleActorPoseVisible) == 0)))
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22) >= 0)
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 62) <= 0)
				{
					GameSessionLogic::UpdateCamera(
						Runtime, Self, Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex));
				}
				else
				{
					const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
					Runtime.SetAt(Counters, 62, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters, 62), 1))));
				}
			}
			else
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 4) == 0)
				{
					GameSessionLogic::UpdateCamera(
						Runtime, Self, Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex));
				}
			}
		}

		GameSessionLogic::CheckHeroStatus(Runtime, Self);

		if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 9) == 0)
		{
			if (Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataStateHistory),
					0) != 15)
			{
				const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
				Runtime.SetField(Hero,
					FieldId::StageDataHitState,
					int16_t(IntMath::And(Runtime.Field(Hero, FieldId::StageDataHitState), 3)));
			}

			Runtime.SetAt(
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorFlags), 16, int8_t(0));
		}
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 58) == 0 &&
		Runtime.At(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 0) > 0 &&
		GameSessionLogic::TickOverlay(Runtime, Self) != 0 &&
		Runtime.At(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 5) == 2)
	{
		Runtime.SetField(
			Self, FieldId::AnimationLibraryStageIndex, Runtime.Field(Self, FieldId::AnimationLibrarySelectedStage));
		Runtime.SetField(Self, FieldId::AnimationLibraryLocationIndex, 0);
		const GameValue AttackPatterns = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);

		if (Runtime.Length(Runtime.At(AttackPatterns, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))) > 0)
		{
			GameValue Index = 0;

			while (true)
			{
				const GameValue AttackPatterns2 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);

				if (Index < Runtime.Length(
								Runtime.At(AttackPatterns2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))))
				{
					const GameValue AttackPatterns3 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
					Runtime.SetAt(Runtime.At(Runtime.At(Runtime.At(AttackPatterns3,
															Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)),
												 Index),
									  1),
						6,
						int8_t(0));
					Index = IntMath::Add(Index, 1);
				}
				else
				{
					break;
				}
			}
		}

		DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 35);
		Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
	}

	GameSessionLogic::UpdateDialog(Runtime, Self);

	if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 0) == 0 &&
		Runtime.Field(Self, FieldId::ProgressDataItemEnabled) == 0)
	{
		GameSessionLogic::UpdateStageEvents(Runtime, Self);
	}
}

void GameSessionLogic::TickMenuScreen(Engine& Runtime, GameValue Self)
{
	GameValue NextCounter = 0;

	switch (int(Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 0)))
	{
		case 11:
		{
			GameSessionLogic::UpdateHero(Runtime, Self);
			break;
		}
		case 12:
		{
			break;
		}
		default:
		{
			break;
		}
		case 21:
		{
			const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
			Runtime.SetAt(Counters, 42, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters, 42), 1))));
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 42);
			const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 41);

			if (IntMath::Add(Counter,
					IntMath::Multiply(Counter2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 43))) <=
				80)
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 65, int16_t(220));
				const GameValue Counters2 = Runtime.Field(Self, FieldId::SessionTablesCounters);
				const GameValue MenuTextEntry = IntMath::Add(
					Runtime.TextLength(Runtime.At(
						Runtime.At(
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::SessionResourcesMenuText), 2), 0), 1),
						0)),
					1);
				const GameValue Counter3 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 65);
				Runtime.SetAt(Counters2,
					41,
					int16_t(int16_t(Runtime.Divide(MenuTextEntry,
						Runtime.Divide(Counter3,
							DrawingContextLogic::CharacterWidth(Runtime,
								Runtime.At(Runtime.Static(Kind::DrawingContext, Shared::DrawingContextFonts), 0)))))));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 42, int16_t(295));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 43, int16_t(25));
			}

			break;
		}
		case 30:
		{
			const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
			const GameValue Matches = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 39) <= 0;
			const GameValue Index = 39;

			if (Matches == 0)
			{
				const GameValue Counters2 = Runtime.Field(Self, FieldId::SessionTablesCounters);
				const GameValue ShortValue = int16_t(IntMath::Subtract(Runtime.At(Counters2, 39), 1));
				Runtime.SetAt(Counters2, 39, int16_t(ShortValue));
				NextCounter = ShortValue;
			}
			else
			{
				NextCounter = 0;
			}

			Runtime.SetAt(Counters, Index, int16_t(NextCounter));
			break;
		}
	}
}

void GameSessionLogic::TickTrainingStage(Engine& Runtime, GameValue Self)
{
	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 44) > 0 &&
		Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 47) > 0 &&
		Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 68) == 0)
	{
		GameSessionLogic::HandleStageInput(Runtime, Self);
	}

	static_cast<void>(GameSessionLogic::TickOverlay(Runtime, Self));

	if (Runtime.Field(Self, FieldId::GameSessionStageModel) != 0 &&
		Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) > 0)
	{
		const GameValue MapObjects2 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);

		if (Runtime.At(Runtime.At(MapObjects2, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0)),
				3) == 1)
		{
			GameValue Index = IntMath::Subtract(
				Runtime.Length(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionStageModel), FieldId::StageDataItemRows)),
				1);

			while (Index >= 0)
			{
				const GameValue StageModelEntry = Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionStageModel), FieldId::StageDataItemRows),
					Index);
				GameSessionLogic::UpdateObjectSequence(
					Runtime, Self, StageModelEntry, Runtime.Field(Self, FieldId::GameSessionStageModel));

				if (Runtime.Field(Self, FieldId::GameSessionStageModel) != 0)
				{
					Index = IntMath::Add(Index, -1);
				}
				else
				{
					break;
				}
			}
		}
	}

	GameSessionLogic::UpdateStageEvents(Runtime, Self);
}
