#include "Logic.h"
#include "ControlHints.h"
#include "Symbols.h"
#include "IntegerMath.h"

void GameSessionLogic::BeginScreenTransition(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue EquipmentValues = Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
	Runtime.SetAt(EquipmentValues, 10, IntMath::Add(Runtime.At(EquipmentValues, 10), 1));
	const GameValue EquipmentValues2 = Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
	const GameValue EquipmentValueEntry = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 10);
	const GameValue Matches = EquipmentValueEntry < GameSessionLogic::ProgressThreshold(Runtime, Self);
	const GameValue Index = 10;
	const GameValue EquipmentValueEntry2 =
		Matches == 0 ? 0 : Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 10);
	Runtime.SetAt(EquipmentValues2, Index, EquipmentValueEntry2);
	DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 38);
	GameSessionLogic::StopMusic(Runtime, Self);
	Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
}

GameValue GameSessionLogic::ChooseWeightedIndex(Engine& Runtime, GameValue ChooseWeightedIndexData)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	const GameValue ChooseWeightedIndexResult = -1;
	const GameValue RandomBelow = DrawingContextLogic::RandomBelow(Runtime, 100);
	GameValue ByteIndex = 0;
	GameValue Total = 0;

	while (true)
	{
		if (ByteIndex < Runtime.Length(ChooseWeightedIndexData))
		{
			if (RandomBelow >= Total &&
				RandomBelow < IntMath::Add(Total, Runtime.At(ChooseWeightedIndexData, ByteIndex)))
			{
				break;
			}
			else
			{
				Total = IntMath::Add(Total, Runtime.At(ChooseWeightedIndexData, ByteIndex));
				ByteIndex = IntMath::Add(ByteIndex, 1);
			}
		}
		else
		{
			return ChooseWeightedIndexResult;
		}
	}

	return ByteIndex;
}

void GameSessionLogic::ClearKeys(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self,
		FieldId::GameSessionKeys,
		Runtime.Array(Kind::ArrayOfInt, Runtime.Length(Runtime.Field(Self, FieldId::GameSessionKeys))));
}

void GameSessionLogic::ClearObjectRow(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), Index), 0, int8_t(0));
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), Index), 1, int8_t(0));
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), Index), 2, int8_t(1));
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), Index), 3, int8_t(-1));
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), Index), 4, int8_t(-1));
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), Index), 5, int8_t(-1));
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), Index), 6, int8_t(-1));
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), Index), 7, int8_t(-1));
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesUpgradeRows), Index), 8, int8_t(-1));
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesHudValues), Index, 0);
}

void GameSessionLogic::ClearOverlay(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 0, 0);
}

void GameSessionLogic::ConfigureMapObject(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) <= 0)
	{
		return;
	}

	const GameValue MapObjects = Runtime.Field(Self, FieldId::ProgressDataMapObjects);

	if (Runtime.At(Runtime.At(MapObjects, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0)), 1) !=
		0)
	{
		const GameValue MapObjects2 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);

		if (Runtime.At(Runtime.At(MapObjects2, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0)),
				1) != 7)
		{
			return;
		}
	}

	Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 38, int16_t(0));
	const GameValue ArrowModel = Runtime.Field(Self, FieldId::GameSessionArrowModel);
	const GameValue WorldX = Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		ArrowModel,
		5,
		0,
		WorldX,
		Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY),
		1,
		32,
		1,
		0,
		-1,
		1,
		0);
}

void GameSessionLogic::ConfigureStageMarker(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameSessionLogic::ResetViewCounters(Runtime, Self);

	for (GameValue Index = 0; Index <= 8; Index = IntMath::Add(Index, 1))
	{
		const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
		const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
		GameSessionLogic::ConfigureStageObject(Runtime,
			Self,
			InventoryObject,
			Index,
			Index,
			Counter,
			Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
			1,
			27,
			1,
			1,
			-1,
			2,
			0);
	}

	const GameValue InventoryObject2 = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
	const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		InventoryObject2,
		10,
		60,
		Counter2,
		Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
		1,
		28,
		1,
		1,
		-1,
		2,
		0);
	const GameValue InventoryObject3 = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
	const GameValue Counter3 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		InventoryObject3,
		11,
		52,
		Counter3,
		Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
		1,
		24,
		1,
		1,
		-1,
		2,
		0);
	const GameValue InventoryObject4 = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
	const GameValue Counter4 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		InventoryObject4,
		12,
		10,
		Counter4,
		Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
		1,
		27,
		1,
		1,
		-1,
		2,
		0);
	const GameValue InventoryObject5 = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
	const GameValue Counter5 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		InventoryObject5,
		13,
		11,
		Counter5,
		Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
		1,
		27,
		1,
		1,
		-1,
		2,
		0);
	const GameValue InventoryObject6 = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
	const GameValue Counter6 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		InventoryObject6,
		14,
		12,
		Counter6,
		Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
		1,
		27,
		1,
		1,
		-1,
		2,
		0);
	const GameValue InventoryObject7 = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
	const GameValue Counter7 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		InventoryObject7,
		15,
		13,
		Counter7,
		Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
		1,
		27,
		1,
		1,
		-1,
		2,
		0);
}

void GameSessionLogic::CreateEffectObject(Engine& Runtime, GameValue Self, GameValue EffectIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		Runtime.Field(Self, FieldId::GameSessionArrowModel),
		10,
		76,
		0,
		0,
		1,
		26,
		1,
		EffectIndex,
		-1,
		0,
		0);
	const GameValue ArrowModel = Runtime.Field(Self, FieldId::GameSessionArrowModel);
	const GameValue ActorRoles = Runtime.Field(Self, FieldId::ProgressDataActorRoles);
	const GameValue PlayerLocations = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
	const GameValue StageIndexEntry =
		Runtime.At(PlayerLocations, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
	const GameValue LocationIndexEntry = Runtime.At(ActorRoles,
		IntMath::ShiftLeft(Runtime.At(StageIndexEntry,
							   IntMath::ShiftLeft(Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 2)),
			1));
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		ArrowModel,
		11,
		76,
		IntMath::Multiply(LocationIndexEntry, Runtime.Field(Self, FieldId::AnimationLibraryViewWidth)),
		0,
		1,
		26,
		1,
		EffectIndex,
		-1,
		0,
		0);
}

void GameSessionLogic::DrawObjectParts(
	Engine& Runtime, GameValue Self, GameValue ItemRowEntry, GameValue OffsetX, GameValue OffsetY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(ItemRowEntry, 8) <= 0)
	{
		return;
	}

	const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
	const GameValue EquipmentImages = Runtime.Field(Self, FieldId::GameSessionEquipmentImages);
	const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
	const GameValue ModelFrameGroups = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
	const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	const GameValue PlayerPositionEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
	const GameValue CounterEntry =
		IntMath::Add(PlayerPositionEntry, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19));
	const GameValue PlayerPositionEntry2 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
	const GameValue CounterEntry2 =
		IntMath::Add(PlayerPositionEntry2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20));

	if (Runtime.At(ItemRowEntry, 8) != 1)
	{
		return;
	}

	const GameValue AnimationTables = Runtime.At(AnimationGroups, Runtime.At(ItemRowEntry, 0));

	if (Runtime.Length(Runtime.At(AnimationTables, Runtime.At(ItemRowEntry, 1))) <= 1)
	{
		return;
	}

	const GameValue IntEntry = Runtime.At(ItemRowEntry, 0);
	const GameValue IntEntry2 = Runtime.At(ItemRowEntry, 1);
	const GameValue IntEntry3 = Runtime.At(ItemRowEntry, 2);
	const GameValue AnimationGroupEntry =
		Runtime.At(Runtime.At(Runtime.At(Runtime.At(AnimationGroups, IntEntry), IntEntry2), IntEntry3), 1);
	GameValue NumericOperand = 0;
	GameValue NumericOperand2 = 0;
	GameValue DrawObjectPartsPart = 0;
	GameValue DrawObjectPartsPart2 = CanvasSize::Height;

	if (Runtime.At(ItemRowEntry, 11) == 1)
	{
		NumericOperand = OffsetX;
		NumericOperand2 = OffsetY;
		DrawObjectPartsPart = 30;
		DrawObjectPartsPart2 = 260;
	}
	else
	{
		if (Runtime.At(ItemRowEntry, 11) == 0)
		{
			NumericOperand = IntMath::Add(OffsetX, Runtime.At(ItemRowEntry, 5));
			NumericOperand2 = IntMath::Add(OffsetY, Runtime.At(ItemRowEntry, 6));
			DrawObjectPartsPart = 30;
			DrawObjectPartsPart2 = 260;
		}
		else
		{
			if (Runtime.At(ItemRowEntry, 11) == 2)
			{
				NumericOperand = IntMath::Add(OffsetX, Runtime.At(ItemRowEntry, 5));
				NumericOperand2 = IntMath::Add(OffsetY, Runtime.At(ItemRowEntry, 6));
			}
		}
	}

	if (IntEntry == 32)
	{
		ControlHints::DrawTutorial(Runtime,
			Canvas,
			AnimationGroupEntry,
			int(NumericOperand - CounterEntry),
			int(DrawObjectPartsPart + DrawObjectPartsPart2 + CounterEntry2 - NumericOperand2));
		return;
	}

	Scope.SetAnchor({ItemRowEntry,
		IntEntry2,
		Runtime.At(ItemRowEntry, 7),
		NumericOperand - CounterEntry,
		CounterEntry2 - NumericOperand2,
		IntEntry < 44,
		IntEntry >= 44 ? SpriteMotion::Articulated : SpriteMotion::Effect});
	const GameValue EquipmentImageEntry = Runtime.At(EquipmentImages, IntEntry);
	const GameValue ModelFrameGroupEntry = Runtime.At(Runtime.At(ModelFrameGroups, IntEntry), AnimationGroupEntry);
	const GameValue ModelFrameEntry = Runtime.At(ModelFrames, IntEntry);
	GameCanvasLogic::DrawSpriteParts(Runtime,
		Canvas,
		EquipmentImageEntry,
		ModelFrameGroupEntry,
		NumericOperand,
		NumericOperand2,
		ModelFrameEntry,
		int8_t(Runtime.At(ItemRowEntry, 7)),
		CounterEntry,
		CounterEntry2,
		0,
		DrawObjectPartsPart,
		CanvasSize::Width,
		DrawObjectPartsPart2);
}

void GameSessionLogic::EquipItem(Engine& Runtime, GameValue Self, GameValue ItemIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Hero4 =
		Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);

	if (Runtime.At(Runtime.At(Runtime.At(Hero4,
								  Runtime.Field(
									  Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex)),
					   0),
			0) == 1)
	{
		const GameValue Hero5 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorActionValues);
		Runtime.SetAt(Runtime.At(Runtime.At(Hero5,
									 Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
										 FieldId::StageDataVariantIndex)),
						  0),
			0,
			int16_t(0));
		const GameValue Hero6 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorReactionOptions);
		const GameValue Hero7 =
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex);
		Runtime.SetAt(Hero6, Hero7, int8_t(int8_t(IntMath::Subtract(Runtime.At(Hero6, Hero7), 1))));
		GameSessionLogic::SetKeyState(Runtime, Self, 55, 0);
		GameSessionLogic::SetKeyState(Runtime, Self, 57, 0);
	}

	const GameValue Hero = Runtime.Field(Self, FieldId::GameSessionHero);
	Runtime.SetField(Hero, FieldId::BattleActorUpgradeCategory, int8_t(ItemIndex));
	const GameValue Hero2 = Runtime.Field(Self, FieldId::GameSessionHero);
	const GameValue UpgradeRows = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
	Runtime.SetField(Hero2,
		FieldId::BattleActorUpgradeIndex,
		Runtime.At(
			Runtime.At(UpgradeRows,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory)),
			2));
	const GameValue Hero3 = Runtime.Field(Self, FieldId::GameSessionHero);
	const GameValue UpgradeRows2 = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
	Runtime.SetField(Hero3,
		FieldId::StageDataVariantIndex,
		Runtime.At(
			Runtime.At(UpgradeRows2,
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory)),
			1));

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataEquipmentImages));
		Index = IntMath::Add(Index, 1))
	{
		const GameValue EquipmentImageEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), 0);
		const GameValue EquipmentImageEntry2 =
			Runtime.At(Runtime.Field(Self, FieldId::ProgressDataEquipmentImages), Index);
		const GameValue EquipmentImageEntry3 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), 0);
		const GameValue EquipmentRows = Runtime.Field(Self, FieldId::ProgressDataEquipmentRows);
		Runtime.SetAt(EquipmentImageEntry,
			EquipmentImageEntry2,
			Runtime.At(EquipmentImageEntry3,
				Runtime.At(
					Runtime.At(EquipmentRows,
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex)),
					Index)));
	}
}

void GameSessionLogic::HandleDialogInput(Engine& Runtime, GameValue Self, GameValue HandleDialogInputData)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (GameSessionLogic::IsHeld(Runtime, Self, -6) != 1 && GameSessionLogic::IsHeld(Runtime, Self, -5) != 1 &&
		GameSessionLogic::IsHeld(Runtime, Self, 53) != 1)
	{
		if (GameSessionLogic::IsHeld(Runtime, Self, -7) != 1 && GameSessionLogic::IsHeld(Runtime, Self, -11) != 1)
		{
			return;
		}

		GameSessionLogic::ClearKeys(Runtime, Self);

		if (Runtime.Field(Self, FieldId::GameSessionDialogState) == 1)
		{
			Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
			GameSessionLogic::PlayMusic(Runtime, Self, 5, -1);
			return;
		}

		// Back highlights Exit. Only a separate confirmation can close the game.
		const GameValue Choices = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
		const GameValue Page = Runtime.Field(Self, FieldId::GameSessionActivePage);
		Runtime.SetAt(Runtime.At(Runtime.At(Choices, Page), 0), 0, Runtime.Length(HandleDialogInputData) - 1);
		return;
	}

	const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
	const GameValue MenuSelection = Runtime.At(MenuSelections, Runtime.Field(Self, FieldId::GameSessionActivePage));
	const GameValue MenuLayers = Runtime.Field(Self, FieldId::GameSessionMenuLayers);

	switch (int(Runtime.At(HandleDialogInputData,
		Runtime.At(
			Runtime.At(MenuSelection, Runtime.At(MenuLayers, Runtime.Field(Self, FieldId::GameSessionActivePage))),
			0))))
	{
		case 0:
		{
			if (Runtime.Field(Self, FieldId::GameSessionDialogState) == 0)
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 34) > 0)
				{
					Runtime.SetField(Self, FieldId::GameSessionDialogState, 1);
				}
				else
				{
					const GameValue EquipmentValues = Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
					Runtime.SetAt(EquipmentValues,
						10,
						int16_t(DrawingContextLogic::RandomBelow(
							Runtime, RandomRules::GameSessionHandleDialogInputChoices)));
					Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 16, int16_t(44));
					DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 37);
					Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
				}
			}
			else
			{
				if (Runtime.Field(Self, FieldId::GameSessionDialogState) == 1)
				{
					const GameValue RecordStorage = Runtime.New(Kind::RecordStorage);
					RecordStorageLogic::InitializeRecordStorage(
						Runtime, RecordStorage, Runtime.Field(Self, FieldId::ProgressDataDialogStoreName));
					const GameValue Read = RecordStorageLogic::Read(Runtime, RecordStorage, 1);
					const GameValue Bytes = Runtime.Array(Kind::ArrayOfByte, Runtime.Length(Read));

					Runtime.SetAt(Bytes, 0, int8_t(-1));
					RecordStorageLogic::Write(Runtime, RecordStorage, 1, Bytes, 0, Runtime.Length(Bytes));
					RecordStorageLogic::Close(Runtime, RecordStorage);
					const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
					Runtime.SetAt(Counters, 34, int16_t(int16_t(Runtime.At(Bytes, 0))));
					const GameValue EquipmentValues = Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
					Runtime.SetAt(EquipmentValues,
						10,
						int16_t(DrawingContextLogic::RandomBelow(
							Runtime, RandomRules::GameSessionHandleDialogInputChoices)));
					Runtime.SetField(Self, FieldId::GameSessionDialogObject, 0);
					Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);

					if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 34) < 0)
					{
						Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 16, int16_t(44));
						DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 37);
					}
					else
					{
						DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 32);
					}
				}
			}

			break;
		}
		case 1:
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 34) > 0)
			{
				const GameValue EquipmentValues = Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
				Runtime.SetAt(EquipmentValues,
					10,
					int16_t(
						DrawingContextLogic::RandomBelow(Runtime, RandomRules::GameSessionHandleDialogInputChoices)));
				Runtime.SetField(Self, FieldId::GameSessionDialogObject, 0);
				DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 32);
				Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
			}
			else
			{
				const GameValue EquipmentValues = Runtime.Field(Self, FieldId::SessionTablesEquipmentValues);
				Runtime.SetAt(EquipmentValues,
					10,
					int16_t(
						DrawingContextLogic::RandomBelow(Runtime, RandomRules::GameSessionHandleDialogInputChoices)));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 16, int16_t(44));
				DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 37);
				Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
			}

			break;
		}
		case 2:
		{
			GameSessionLogic::StopMusic(Runtime, Self);
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 66, int16_t(0));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 67, int16_t(2));
			GameSessionLogic::ConfigureStageMarker(Runtime, Self);
			DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 4);
			DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 4);
			break;
		}
		case 3:
		{
			GameSessionLogic::StopMusic(Runtime, Self);
			DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 4);
			DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 5);
			break;
		}
		case 6:
		{
			GameSessionLogic::StopMusic(Runtime, Self);
			DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 4);
			DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 3);
			break;
		}
		case 7:
		{
			GameCanvasLogic::RequestExit(Runtime, Runtime.Field(Self, FieldId::GameSessionCanvas));
			break;
		}
		default:
		{
			break;
		}
	}

	GameSessionLogic::StopMusic(Runtime, Self);
	GameSessionLogic::SetKeyState(Runtime, Self, -6, 0);
	GameSessionLogic::SetKeyState(Runtime, Self, -5, 0);
	GameSessionLogic::SetKeyState(Runtime, Self, 53, 0);
}

void GameSessionLogic::HandleRewardInput(
	Engine& Runtime, GameValue Self, GameValue HandleRewardInputData, GameValue KeyCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (HandleRewardInputData != 0 && Runtime.At(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 0) != 45)
	{
		if (GameSessionLogic::IsHeld(Runtime, Self, -3) == 1 || GameSessionLogic::IsHeld(Runtime, Self, 52) == 1)
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 2) > 0)
			{
				const GameValue DialogSelection2 = Runtime.Field(Self, FieldId::GameSessionDialogSelection);
				Runtime.SetAt(DialogSelection2, 2, IntMath::Subtract(Runtime.At(DialogSelection2, 2), 1));
			}
			else
			{
				const GameValue DialogSelection2 = Runtime.Field(Self, FieldId::GameSessionDialogSelection);
				Runtime.SetAt(DialogSelection2, 2, int8_t(IntMath::Subtract(Runtime.Length(HandleRewardInputData), 1)));
			}

			const GameValue DialogSelection3 = Runtime.Field(Self, FieldId::GameSessionDialogSelection);
			Runtime.SetAt(DialogSelection3,
				0,
				Runtime.At(
					HandleRewardInputData, Runtime.At(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 2)));
			GameSessionLogic::SetKeyState(Runtime, Self, KeyCode, 0);
		}

		if (GameSessionLogic::IsHeld(Runtime, Self, -4) == 1 || GameSessionLogic::IsHeld(Runtime, Self, 54) == 1)
		{
			const GameValue DialogSelectionEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 2);

			if (DialogSelectionEntry < IntMath::Subtract(Runtime.Length(HandleRewardInputData), 1))
			{
				const GameValue DialogSelection2 = Runtime.Field(Self, FieldId::GameSessionDialogSelection);
				Runtime.SetAt(DialogSelection2, 2, IntMath::Add(Runtime.At(DialogSelection2, 2), 1));
			}
			else
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 2, 0);
			}

			const GameValue DialogSelection3 = Runtime.Field(Self, FieldId::GameSessionDialogSelection);
			Runtime.SetAt(DialogSelection3,
				0,
				Runtime.At(
					HandleRewardInputData, Runtime.At(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 2)));
			GameSessionLogic::SetKeyState(Runtime, Self, KeyCode, 0);
		}
	}

	if (HandleRewardInputData != 0 && Runtime.At(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 0) == 45)
	{
		if (GameSessionLogic::IsHeld(Runtime, Self, -3) == 1)
		{
			if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 2) > 0)
			{
				const GameValue DialogSelection2 = Runtime.Field(Self, FieldId::GameSessionDialogSelection);
				Runtime.SetAt(DialogSelection2, 2, IntMath::Subtract(Runtime.At(DialogSelection2, 2), 1));
			}
			else
			{
				const GameValue DialogSelection2 = Runtime.Field(Self, FieldId::GameSessionDialogSelection);
				Runtime.SetAt(DialogSelection2, 2, int8_t(IntMath::Subtract(Runtime.Length(HandleRewardInputData), 1)));
			}

			const GameValue DialogSelection3 = Runtime.Field(Self, FieldId::GameSessionDialogSelection);
			Runtime.SetAt(DialogSelection3,
				0,
				Runtime.At(
					HandleRewardInputData, Runtime.At(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 2)));
			GameSessionLogic::SetKeyState(Runtime, Self, KeyCode, 0);
		}

		if (GameSessionLogic::IsHeld(Runtime, Self, -4) == 1)
		{
			const GameValue DialogSelectionEntry =
				Runtime.At(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 2);

			if (DialogSelectionEntry < IntMath::Subtract(Runtime.Length(HandleRewardInputData), 1))
			{
				const GameValue DialogSelection2 = Runtime.Field(Self, FieldId::GameSessionDialogSelection);
				Runtime.SetAt(DialogSelection2, 2, IntMath::Add(Runtime.At(DialogSelection2, 2), 1));
			}
			else
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 2, 0);
			}

			const GameValue DialogSelection3 = Runtime.Field(Self, FieldId::GameSessionDialogSelection);
			Runtime.SetAt(DialogSelection3,
				0,
				Runtime.At(
					HandleRewardInputData, Runtime.At(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 2)));
			GameSessionLogic::SetKeyState(Runtime, Self, KeyCode, 0);
		}
	}

	const GameValue DialogSelection = Runtime.Field(Self, FieldId::GameSessionDialogSelection);
	Runtime.SetAt(DialogSelection, 1, Runtime.At(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 0));
}

void GameSessionLogic::HandleScoreInput(
	Engine& Runtime, GameValue Self, GameValue KeyCode, GameValue HandleScoreInputCode, GameValue Selection)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Matches = 0;

	switch (int(Selection))
	{
		case 40:
		{
			if (GameSessionLogic::IsHeld(Runtime, Self, -7) == 1)
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 2, 1);
				const GameValue DialogSelection = Runtime.Field(Self, FieldId::GameSessionDialogSelection);
				Runtime.SetAt(
					DialogSelection, 1, Runtime.At(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 0));
				Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 0, 41);
			}

			break;
		}
		case 41:
		{
			if (GameSessionLogic::IsHeld(Runtime, Self, -6) == 1 || GameSessionLogic::IsHeld(Runtime, Self, -5) == 1 ||
				GameSessionLogic::IsHeld(Runtime, Self, 53) == 1)
			{
				Runtime.SetField(
					Self, FieldId::GameSessionScoreText, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
				const GameValue DialogSelection = Runtime.Field(Self, FieldId::GameSessionDialogSelection);
				Runtime.SetAt(
					DialogSelection, 1, Runtime.At(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 0));
				Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 0, 45);
			}

			if (GameSessionLogic::IsHeld(Runtime, Self, -7) == 1)
			{
				Matches = 1;
			}

			break;
		}
		case 43:
		{
			if (GameSessionLogic::IsHeld(Runtime, Self, -6) == 1 || GameSessionLogic::IsHeld(Runtime, Self, -5) == 1 ||
				GameSessionLogic::IsHeld(Runtime, Self, 53) == 1)
			{
				const GameValue Canvas = Runtime.Field(Self, FieldId::GameSessionCanvas);
				GameCanvasLogic::HandleExternalText(
					Runtime, Canvas, Runtime.Intern(GameMessages::SlayerAppInitializeLabel));
				GameSessionLogic::StopMusic(Runtime, Self);
			}

			if (GameSessionLogic::IsHeld(Runtime, Self, -7) == 1)
			{
				Matches = 1;
			}

			break;
		}
		case 44:
		{
			if (GameSessionLogic::IsHeld(Runtime, Self, -7) == 1)
			{
				Matches = 1;
			}

			break;
		}
		case 45:
		{
			if (Runtime.Field(Self, FieldId::GameSessionScoreConfirmed) != 0)
			{
				switch (int(KeyCode))
				{
					case 42:
					{
						if (Runtime.TextLength(Runtime.Field(Self, FieldId::GameSessionScoreText)) <= 1)
						{
							Runtime.SetField(Self,
								FieldId::GameSessionScoreText,
								Runtime.Substring(Runtime.Field(Self, FieldId::GameSessionScoreText), 0, 0));
						}
						else
						{
							const GameValue ScoreText = Runtime.Field(Self, FieldId::GameSessionScoreText);
							Runtime.SetField(Self,
								FieldId::GameSessionScoreText,
								Runtime.Substring(ScoreText,
									0,
									IntMath::Subtract(
										Runtime.TextLength(Runtime.Field(Self, FieldId::GameSessionScoreText)), 1)));
						}

						Runtime.SetField(Self, FieldId::GameSessionLastKey, 0);
						break;
					}
					case 48:
					{
						const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

						const GameValue TextBuilder =
							Runtime.AppendText(TextBuffer, Runtime.Field(Self, FieldId::GameSessionScoreText));
						Runtime.SetField(Self,
							FieldId::GameSessionScoreText,
							Runtime.FinishText(Runtime.AppendText(
								TextBuilder, Runtime.Intern(GameMessages::GameCanvasFormatTimePartLabel))));
						Runtime.SetField(Self, FieldId::GameSessionLastKey, 0);
						break;
					}
					case 49:
					{
						const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

						const GameValue TextBuilder =
							Runtime.AppendText(TextBuffer, Runtime.Field(Self, FieldId::GameSessionScoreText));
						Runtime.SetField(Self,
							FieldId::GameSessionScoreText,
							Runtime.FinishText(Runtime.AppendText(
								TextBuilder, Runtime.Intern(GameMessages::GameSessionHandleScoreInputLabel))));
						Runtime.SetField(Self, FieldId::GameSessionLastKey, 0);
						break;
					}
					case 50:
					{
						const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

						const GameValue TextBuilder =
							Runtime.AppendText(TextBuffer, Runtime.Field(Self, FieldId::GameSessionScoreText));
						Runtime.SetField(Self,
							FieldId::GameSessionScoreText,
							Runtime.FinishText(Runtime.AppendText(
								TextBuilder, Runtime.Intern(GameMessages::GameSessionHandleScoreInputLabel2))));
						Runtime.SetField(Self, FieldId::GameSessionLastKey, 0);
						break;
					}
					case 51:
					{
						const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

						const GameValue TextBuilder =
							Runtime.AppendText(TextBuffer, Runtime.Field(Self, FieldId::GameSessionScoreText));
						Runtime.SetField(Self,
							FieldId::GameSessionScoreText,
							Runtime.FinishText(Runtime.AppendText(
								TextBuilder, Runtime.Intern(GameMessages::GameSessionHandleScoreInputLabel3))));
						Runtime.SetField(Self, FieldId::GameSessionLastKey, 0);
						break;
					}
					case 52:
					{
						const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

						const GameValue TextBuilder =
							Runtime.AppendText(TextBuffer, Runtime.Field(Self, FieldId::GameSessionScoreText));
						Runtime.SetField(Self,
							FieldId::GameSessionScoreText,
							Runtime.FinishText(Runtime.AppendText(
								TextBuilder, Runtime.Intern(GameMessages::GameSessionHandleScoreInputLabel4))));
						Runtime.SetField(Self, FieldId::GameSessionLastKey, 0);
						break;
					}
					case 53:
					{
						const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

						const GameValue TextBuilder =
							Runtime.AppendText(TextBuffer, Runtime.Field(Self, FieldId::GameSessionScoreText));
						Runtime.SetField(Self,
							FieldId::GameSessionScoreText,
							Runtime.FinishText(Runtime.AppendText(
								TextBuilder, Runtime.Intern(GameMessages::GameSessionHandleScoreInputLabel5))));
						Runtime.SetField(Self, FieldId::GameSessionLastKey, 0);
						break;
					}
					case 54:
					{
						const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

						const GameValue TextBuilder =
							Runtime.AppendText(TextBuffer, Runtime.Field(Self, FieldId::GameSessionScoreText));
						Runtime.SetField(Self,
							FieldId::GameSessionScoreText,
							Runtime.FinishText(Runtime.AppendText(
								TextBuilder, Runtime.Intern(GameMessages::GameSessionHandleScoreInputLabel6))));
						Runtime.SetField(Self, FieldId::GameSessionLastKey, 0);
						break;
					}
					case 55:
					{
						const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

						const GameValue TextBuilder =
							Runtime.AppendText(TextBuffer, Runtime.Field(Self, FieldId::GameSessionScoreText));
						Runtime.SetField(Self,
							FieldId::GameSessionScoreText,
							Runtime.FinishText(Runtime.AppendText(
								TextBuilder, Runtime.Intern(GameMessages::GameSessionHandleScoreInputLabel7))));
						Runtime.SetField(Self, FieldId::GameSessionLastKey, 0);
						break;
					}
					case 56:
					{
						const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

						const GameValue TextBuilder =
							Runtime.AppendText(TextBuffer, Runtime.Field(Self, FieldId::GameSessionScoreText));
						Runtime.SetField(Self,
							FieldId::GameSessionScoreText,
							Runtime.FinishText(Runtime.AppendText(
								TextBuilder, Runtime.Intern(GameMessages::GameSessionHandleScoreInputLabel8))));
						Runtime.SetField(Self, FieldId::GameSessionLastKey, 0);
						break;
					}
					case 57:
					{
						const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

						const GameValue TextBuilder =
							Runtime.AppendText(TextBuffer, Runtime.Field(Self, FieldId::GameSessionScoreText));
						Runtime.SetField(Self,
							FieldId::GameSessionScoreText,
							Runtime.FinishText(Runtime.AppendText(
								TextBuilder, Runtime.Intern(GameMessages::GameSessionHandleScoreInputLabel9))));
						Runtime.SetField(Self, FieldId::GameSessionLastKey, 0);
						break;
					}
					default:
					{
						break;
					}
				}

				if (Runtime.TextLength(Runtime.Field(Self, FieldId::GameSessionScoreText)) > 13)
				{
					Runtime.SetField(Self,
						FieldId::GameSessionScoreText,
						Runtime.Substring(Runtime.Field(Self, FieldId::GameSessionScoreText), 0, 13));
				}

				if (GameSessionLogic::IsHeld(Runtime, Self, -6) == 1)
				{
					if (Runtime.TextLength(Runtime.Field(Self, FieldId::GameSessionScoreText)) == 0)
					{
						Runtime.SetField(Self,
							FieldId::GameSessionScoreText,
							Runtime.Intern(GameMessages::GameCanvasFormatTimePartLabel));
					}

					if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 0) == 33 ||
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 0) == 34)
					{
						Runtime.SetField(Self, FieldId::GameSessionScoreEditing, 0);
						const GameValue MenuSelections = Runtime.Field(Self, FieldId::GameSessionMenuSelections);
						Runtime.SetAt(
							MenuSelections, 1, Runtime.At(Runtime.Field(Self, FieldId::GameSessionMenuSelections), 0));
						Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 0, 46);
					}

					Runtime.SetField(Self, FieldId::GameSessionLastKey, 0);
				}

				if (GameSessionLogic::IsHeld(Runtime, Self, -7) == 1)
				{
					const GameValue DialogSelection = Runtime.Field(Self, FieldId::GameSessionDialogSelection);
					Runtime.SetAt(
						DialogSelection, 1, Runtime.At(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 0));
					Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 0, 41);
					Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 2, 0);
				}
			}

			break;
		}
		case 46:
		{
			if (GameSessionLogic::IsHeld(Runtime, Self, -7) == 1)
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 2, 2);
				const GameValue DialogSelection = Runtime.Field(Self, FieldId::GameSessionDialogSelection);
				Runtime.SetAt(
					DialogSelection, 1, Runtime.At(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 0));
				Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 0, 43);
			}

			break;
		}
		default:
		{
			break;
		}
	}

	GameSessionLogic::SetKeyState(Runtime, Self, KeyCode, 0);

	if (Matches == 0)
	{
		return;
	}

	if (HandleScoreInputCode == 0)
	{
		GameSessionLogic::StopMusic(Runtime, Self);
		Runtime.SetField(Self, FieldId::GameSessionLastKey, 0);
		const GameValue Mode = Runtime.Field(Self, FieldId::GameSessionMode);
		DrawingContextLogic::PushState(Runtime, Mode, Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 1));
		const GameValue Screen = Runtime.Field(Self, FieldId::GameSessionScreen);
		DrawingContextLogic::PushByteState(
			Runtime, Screen, Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 1));
		GameSessionLogic::PlayMusic(
			Runtime, Self, Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicTracks), 0), 0), 1);
		return;
	}

	if (HandleScoreInputCode != 1)
	{
		return;
	}

	const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
	const GameValue PlayerPositionEntry =
		Runtime.Divide(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0), 240);
	const GameValue PlayerLocations = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
	const GameValue StageIndexEntry =
		Runtime.At(PlayerLocations, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
	Runtime.SetAt(Counters,
		17,
		int16_t(int16_t(IntMath::Add(PlayerPositionEntry,
			Runtime.At(StageIndexEntry,
				IntMath::Add(IntMath::Multiply(Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 3), 1))))));
	const GameValue Counters2 = Runtime.Field(Self, FieldId::SessionTablesCounters);
	const GameValue PlayerPositionEntry2 =
		Runtime.Divide(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1), 320);
	const GameValue PlayerLocations2 = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
	const GameValue StageIndexEntry2 =
		Runtime.At(PlayerLocations2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
	Runtime.SetAt(Counters2,
		18,
		int16_t(int16_t(IntMath::Add(PlayerPositionEntry2,
			Runtime.At(StageIndexEntry2,
				IntMath::Add(IntMath::Multiply(Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex), 3), 2))))));
	DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 34);
	const GameValue Screen2 = Runtime.Field(Self, FieldId::GameSessionScreen);
	DrawingContextLogic::PushByteState(
		Runtime, Screen2, Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 1));
	GameSessionLogic::PlayMusic(
		Runtime, Self, Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMusicTracks), 0), 0), 1);
}

void GameSessionLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);

	Runtime.SetStatic(Kind::GameSession, Shared::GameSessionCameraPosition, Runtime.Array(Kind::ArrayOfInt, 2));
	Runtime.SetStatic(Kind::GameSession, Shared::GameSessionMovementLimits, Runtime.Array(Kind::ArrayOfInt, 4));
}

void GameSessionLogic::InitializeCounters(Engine& Runtime, GameValue Self, GameValue Configuration)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetAt(Configuration, 0, 0);
	Runtime.SetAt(Configuration, 2, 0);
	Runtime.SetAt(Configuration, 31, 0);
	Runtime.SetAt(Configuration, 32, 0);
	Runtime.SetAt(Configuration, 33, 0);
	Runtime.SetAt(Configuration,
		31,
		Runtime.Divide(IntMath::Multiply(GameSessionLogic::UnlockPercentage(Runtime, Self), 30), 100));
	Runtime.SetAt(
		Configuration, 32, Runtime.Divide(IntMath::Multiply(GameSessionLogic::ProgressScore(Runtime, Self), 30), 100));
	Runtime.SetAt(Configuration,
		33,
		Runtime.Divide(IntMath::Multiply(GameSessionLogic::CompletionPercentage(Runtime, Self), 40), 100));
	const GameValue IntEntry = Runtime.At(Configuration, 31);
	const GameValue AdjustedIntEntry = IntMath::Add(IntEntry, Runtime.At(Configuration, 32));
	Runtime.SetAt(Configuration, 0, IntMath::Add(AdjustedIntEntry, Runtime.At(Configuration, 33)));
	Runtime.SetAt(Configuration, 2, Runtime.At(Configuration, 0));
	const GameValue IntEntry2 = Runtime.At(Configuration, 1);

	if (IntEntry2 < Runtime.At(Configuration, 2))
	{
		Runtime.SetAt(Configuration, 1, Runtime.At(Configuration, 2));
	}

	GameSessionLogic::LoadConfiguration(Runtime, Self);
}

void GameSessionLogic::LoadActorActions(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ActorActionEntry = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesActorActions), Index);
	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder = Runtime.AppendNumber(
		Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathDataAnimateRole)), ActorActionEntry);
	const GameValue OpenResource = DrawingContextLogic::OpenResource(
		Runtime, Runtime.FinishText(Runtime.AppendText(TextBuilder, Runtime.Intern(ResourceNames::PathActMid))));
	const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
	Runtime.SetAt(ModelFrames, Index, DrawingContextLogic::ReadShortRows(Runtime, OpenResource));
	const GameValue ModelFrameGroups = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
	Runtime.SetAt(ModelFrameGroups, Index, DrawingContextLogic::ReadShortTables(Runtime, OpenResource));
	const GameValue PoseBounds = Runtime.Field(Self, FieldId::AnimationLibraryPoseBounds);
	Runtime.SetAt(PoseBounds, Index, DrawingContextLogic::ReadShortRows(Runtime, OpenResource));
	const GameValue AttackBounds = Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
	Runtime.SetAt(AttackBounds, Index, DrawingContextLogic::ReadShortRows(Runtime, OpenResource));
	const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	Runtime.SetAt(AnimationGroups, Index, DrawingContextLogic::ReadShortTables(Runtime, OpenResource));

	try
	{

		return;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::IOException))
		{
			throw;
		}

		return;
	}
}

void GameSessionLogic::LoadAnimationTables(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryModelFrames), Index)) == 0)
	{
		return;
	}

	const GameValue ModelFrames = Runtime.Field(Self, FieldId::AnimationLibraryModelFrames);
	Runtime.SetAt(ModelFrames, Index, Runtime.Array(Kind::ArrayOfObject, 0));
	const GameValue ModelFrameGroups = Runtime.Field(Self, FieldId::AnimationLibraryModelFrameGroups);
	Runtime.SetAt(ModelFrameGroups, Index, Runtime.Array(Kind::ArrayOfObject, 0));
	const GameValue PoseBounds = Runtime.Field(Self, FieldId::AnimationLibraryPoseBounds);
	Runtime.SetAt(PoseBounds, Index, Runtime.Array(Kind::ArrayOfObject, 0));
	const GameValue AttackBounds = Runtime.Field(Self, FieldId::AnimationLibraryAttackBounds);
	Runtime.SetAt(AttackBounds, Index, Runtime.Array(Kind::ArrayOfObject, 0));
	const GameValue AnimationGroups = Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups);
	Runtime.SetAt(AnimationGroups, Index, Runtime.Array(Kind::ArrayOfObject, 0));
}

void GameSessionLogic::LoadObjectImages(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), Index) == 0)
	{
		return;
	}

	if (Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), Index)) <= 0)
	{
		return;
	}

	for (GameValue RowIndex = 0;
		RowIndex < Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), Index));
		RowIndex = IntMath::Add(RowIndex, 1))
	{
		if (Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), Index), RowIndex) != 0)
		{
			Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEquipmentImages), Index), RowIndex, 0);
		}
	}
}

void GameSessionLogic::LoadObjectTables(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Field(Self, FieldId::GameSessionTerrain) == 0)
	{
		const GameValue Throwable = Runtime.New(Kind::Throwable);
		Runtime.SetExceptionMessage(Throwable, Runtime.Intern(GameMessages::GameSessionLoadObjectTablesLabel));
		Runtime.LogException(Throwable);
		return;
	}

	for (GameValue Index = 0; Index < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionTerrain));
		Index = IntMath::Add(Index, 1))
	{
		for (GameValue Index2 = 0;
			Index2 < Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::GameSessionTerrain), Index));
			Index2 = IntMath::Add(Index2, 1))
		{
			for (GameValue Index3 = 0; Index3 <
				Runtime.Length(Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionTerrain), Index), Index2));
				Index3 = IntMath::Add(Index3, 1))
			{
				Runtime.SetAt(Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionTerrain), Index), Index2),
					Index3,
					int16_t(-1));
			}
		}
	}
}

void GameSessionLogic::LoadPackedRoleImages(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionRoleImages), Index) == 0)
	{
		const GameValue RoleImages = Runtime.Field(Self, FieldId::GameSessionRoleImages);
		Runtime.SetAt(RoleImages, Index, Runtime.Array(Kind::ArrayOfObject, 1));
	}

	if (Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionRoleImages), Index), 0) != 0)
	{
		return;
	}

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	const GameValue TextBuilder =
		Runtime.AppendNumber(Runtime.AppendText(TextBuffer, Runtime.Intern(ResourceNames::PathDataSceneScene)), Index);
	const GameValue LoadPackedImage = DrawingContextLogic::LoadPackedImage(
		Runtime, Self, Runtime.FinishText(Runtime.AppendText(TextBuilder, Runtime.Intern(ResourceNames::Path0Mid))));
	Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::GameSessionRoleImages), Index), 0, LoadPackedImage);
}

void GameSessionLogic::LoadStageModel(Engine& Runtime, GameValue Self, GameValue ModelIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameSessionLogic::LoadActorActions(Runtime, Self, ModelIndex);
	GameSessionLogic::LoadRoleImages(Runtime, Self, ModelIndex);
	const GameValue StageData = Runtime.New(Kind::StageData);
	StageDataLogic::InitializeStageData(Runtime, StageData);
	Runtime.SetField(Self, FieldId::GameSessionStageModel, StageData);
	Runtime.SetField(Runtime.Field(Self, FieldId::GameSessionStageModel), FieldId::StageDataModelIndex, ModelIndex);
	const GameValue StageModel = Runtime.Field(Self, FieldId::GameSessionStageModel);
	Runtime.SetField(StageModel, FieldId::StageDataItemRows, Runtime.Matrix(Kind::ArrayOfInt, {10, 12}));
	GameSessionLogic::ResetViewCounters(Runtime, Self);
	const GameValue StageModel2 = Runtime.Field(Self, FieldId::GameSessionStageModel);
	const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		StageModel2,
		0,
		0,
		Counter,
		Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
		1,
		ModelIndex,
		1,
		1,
		-1,
		2,
		0);
	const GameValue StageModel3 = Runtime.Field(Self, FieldId::GameSessionStageModel);
	const GameValue Counter2 = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		StageModel3,
		1,
		1,
		Counter2,
		Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
		1,
		ModelIndex,
		1,
		1,
		-1,
		2,
		0);

	if (ModelIndex == 49)
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 10, int16_t(35));
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 11, int16_t(35));
	}
	else
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 10, int16_t(0));
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 11, int16_t(35));
	}

	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 99, int16_t(0));
	GameSessionLogic::TriggerEvent(Runtime, Self, 159);
}

void GameSessionLogic::OpenStageMenu(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::ProgressDataItemEnabled, 1);
	Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
	DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
	DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
	GameSessionLogic::SetTransition(Runtime, Self, 2, 16, 2);
	Runtime.SetField(Self,
		FieldId::AnimationLibrarySelectedStage,
		Runtime.At(Runtime.Field(Self, FieldId::ProgressDataStageSelection), 0));
}

void GameSessionLogic::ReleaseRoleImages(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::GameSessionRoleImages), Index)) <= 0)
	{
		return;
	}

	for (GameValue RoleImageIndex = 0;
		RoleImageIndex < Runtime.Length(Runtime.At(Runtime.Field(Self, FieldId::GameSessionRoleImages), Index));
		RoleImageIndex = IntMath::Add(RoleImageIndex, 1))
	{
		if (Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::GameSessionRoleImages), Index), RoleImageIndex) != 0)
		{
			Runtime.SetAt(Runtime.At(Runtime.Field(Self, FieldId::GameSessionRoleImages), Index), RoleImageIndex, 0);
		}
	}
}

void GameSessionLogic::ResetMenus(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::GameSessionMenuLayers, Runtime.Array(Kind::ArrayOfByte, 5));
	Runtime.SetField(Self, FieldId::GameSessionActivePage, 0);
	Runtime.SetField(Self, FieldId::GameSessionMenuSelections, Runtime.Matrix(Kind::ArrayOfByte, {5, 4, 3}));
	Runtime.SetField(Self, FieldId::GameSessionDialogState, 0);
}

void GameSessionLogic::ResetViewCounters(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
	const GameValue PlayerPositionEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0);
	Runtime.SetAt(Counters,
		13,
		int16_t(int16_t(
			IntMath::Add(PlayerPositionEntry, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 19)))));
	const GameValue Counters2 = Runtime.Field(Self, FieldId::SessionTablesCounters);
	const GameValue PlayerPositionEntry2 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1);
	Runtime.SetAt(Counters2,
		14,
		int16_t(int16_t(IntMath::Add(
			IntMath::Add(PlayerPositionEntry2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 20)),
			320))));
}

void GameSessionLogic::SetCameraBounds(
	Engine& Runtime, GameValue Self, GameValue, GameValue WorldX, GameValue WorldY, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetAt(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 0, 0);
	const GameValue MovementLimits = Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits);
	const GameValue Matches = WorldX >= IntMath::Subtract(Runtime.Field(Self, FieldId::AnimationLibraryMapWidth),
											LayoutRules::GameSessionSetCameraBoundsMapWidthOffset);
	const GameValue Index = 1;
	const GameValue SetCameraBoundsStep =
		Matches == 0 ? IntMath::Add(WorldX, LayoutRules::GameSessionSetCameraBoundsWorldXOffset) : WorldX;
	Runtime.SetAt(MovementLimits, Index, SetCameraBoundsStep);
	const GameValue MovementLimits2 = Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits);
	const GameValue Matches2 = WorldY >= IntMath::Subtract(Runtime.Field(Self, FieldId::AnimationLibraryMapHeight),
											 LayoutRules::GameSessionSetCameraBoundsMapHeightOffset);
	const GameValue Index2 = 2;
	const GameValue SetCameraBoundsStep2 =
		Matches2 == 0 ? IntMath::Add(WorldY, LayoutRules::GameSessionSetCameraBoundsWorldYOffset) : WorldY;
	Runtime.SetAt(MovementLimits2, Index2, SetCameraBoundsStep2);
	Runtime.SetAt(Runtime.Static(Kind::GameSession, Shared::GameSessionMovementLimits), 3, 0);
}

void GameSessionLogic::SetStageCounter(Engine& Runtime, GameValue Self, GameValue CounterIndex, GameValue Count)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Count == 0)
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 21, int16_t(0));
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 9, int16_t(0));
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 19, int16_t(0));
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 20, int16_t(0));
		return;
	}

	if (CounterIndex != 0)
	{
		if (CounterIndex != 1)
		{
			return;
		}

		if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 21) != 0)
		{
			return;
		}

		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 9, int16_t(1));
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 19, int16_t(0));
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 20, int16_t(1));
		return;
	}

	const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
	Runtime.SetAt(Counters, 21, int16_t(Count));
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 19, int16_t(0));
	const GameValue Counters2 = Runtime.Field(Self, FieldId::SessionTablesCounters);
	const GameValue Matches =
		Runtime.Remainder(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 21), 2) != 1;
	const GameValue Index = 20;
	const GameValue SetStageCounterStep = Matches == 0 ? -4 : 4;
	Runtime.SetAt(Counters2, Index, int16_t(SetStageCounterStep));
}

void GameSessionLogic::SetStageCounters(Engine& Runtime,
	GameValue Self,
	GameValue Enabled,
	GameValue CounterIndex,
	GameValue,
	GameValue FirstCount,
	GameValue SecondCount)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
	Runtime.SetAt(Counters, 94, int16_t(CounterIndex));
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 95, int16_t(0));
	const GameValue Counters2 = Runtime.Field(Self, FieldId::SessionTablesCounters);
	Runtime.SetAt(Counters2, 93, int16_t(FirstCount));
	Runtime.SetField(Self, FieldId::ProgressDataItemEnabled, Enabled);
	const GameValue Counters3 = Runtime.Field(Self, FieldId::SessionTablesCounters);
	Runtime.SetAt(Counters3, 96, int16_t(SecondCount));
}

void GameSessionLogic::SetTransition(
	Engine& Runtime, GameValue Self, GameValue Transition, GameValue Phase, GameValue Ticks)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Phase <= 0)
	{
		return;
	}

	const GameValue OverlayTimers = Runtime.Field(Self, FieldId::GameSessionOverlayTimers);
	Runtime.SetAt(OverlayTimers, 0, int16_t(IntMath::Add(Phase, 1)));

	switch (int(Transition))
	{
		case 0:
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 1, 0);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 2, 255);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 3, 0);
			break;
		}
		case 1:
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 1, 255);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 2, 0);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 3, 0);
			break;
		}
		case 2:
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 1, 0);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 2, 255);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 3, 16777215);
			break;
		}
		case 3:
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 1, 255);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 2, 0);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 3, 16777215);
			break;
		}
		case 4:
		{
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 1, 255);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 2, 255);
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 3, 0);
			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue OverlayTimers2 = Runtime.Field(Self, FieldId::GameSessionOverlayTimers);
	const GameValue OverlayTimer = Runtime.At(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 2);
	const GameValue AdjustedOverlayTimer =
		IntMath::Subtract(OverlayTimer, Runtime.At(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 1));
	Runtime.SetAt(OverlayTimers2,
		4,
		int16_t(Runtime.Divide(
			AdjustedOverlayTimer, Runtime.At(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 0))));
	const GameValue OverlayTimers3 = Runtime.Field(Self, FieldId::GameSessionOverlayTimers);
	Runtime.SetAt(OverlayTimers3, 5, int16_t(Ticks));
}

void GameSessionLogic::SpawnEnemyGroup(
	Engine& Runtime, GameValue Self, GameValue Index, GameValue GroupIndex, GameValue SpawnX, GameValue SpawnY)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.Length(Runtime.Field(Self, FieldId::GameSessionEnemies)) <= 0)
	{
		return;
	}

	if (SpawnY != 10 && SpawnY != 11)
	{
		if (SpawnY == 10)
		{
			return;
		}

		if (SpawnY == 11)
		{
			return;
		}
	}
	else
	{
		const GameValue StageEnemies = Runtime.Field(Self, FieldId::SessionResourcesStageEnemies);
		const GameValue StageIndexEntry =
			Runtime.At(StageEnemies, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

		if (Runtime.At(StageIndexEntry, Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex)) != 0)
		{
			if (SpawnY == 10)
			{
				return;
			}

			if (SpawnY == 11)
			{
				return;
			}
		}
	}

	GameSessionLogic::LoadActorActions(Runtime, Self, SpawnY);
	GameSessionLogic::LoadRoleImages(Runtime, Self, SpawnY);
	const GameValue Enemies = Runtime.Field(Self, FieldId::GameSessionEnemies);
	const GameValue WorldX = Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
	const GameValue TileWidth =
		WorldX >= IntMath::Multiply(GroupIndex, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth)) ? 1 : 2;
	const GameValue TileWidth2 = IntMath::Multiply(GroupIndex, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth));
	const GameValue StageActor = GameSessionLogic::CreateStageActor(Runtime,
		Self,
		SpawnY,
		TileWidth,
		TileWidth2,
		IntMath::Multiply(SpawnX, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight)),
		0,
		0,
		0,
		0,
		0);
	Runtime.Check(StageActor, Kind::EnemyActor);
	Runtime.SetAt(Enemies, Index, StageActor);
	Runtime.SetField(
		Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), Index), FieldId::EnemyActorGroupIndex, GroupIndex);
	Runtime.SetField(
		Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), Index), FieldId::EnemyActorGroupStep, SpawnX);

	if (SpawnY != 10 && SpawnY != 11)
	{
		return;
	}

	const GameValue StageEnemies2 = Runtime.Field(Self, FieldId::SessionResourcesStageEnemies);
	const GameValue StageIndexEntry2 =
		Runtime.At(StageEnemies2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

	if (Runtime.At(StageIndexEntry2, Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex)) != 0)
	{
		return;
	}

	const GameValue Health =
		Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), Index), FieldId::BattleActorHealth);
	Runtime.SetAt(Health,
		1,
		IntMath::Multiply(Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), Index),
										 FieldId::BattleActorHealth),
							  1),
			5));
	const GameValue Health2 =
		Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), Index), FieldId::BattleActorHealth);
	Runtime.SetAt(Health2,
		0,
		Runtime.At(Runtime.Field(
					   Runtime.At(Runtime.Field(Self, FieldId::GameSessionEnemies), Index), FieldId::BattleActorHealth),
			1));
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 4, int16_t(1));
	Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 53, int16_t(0));
	GameSessionLogic::CreateEffectObject(
		Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 4));
}

void GameSessionLogic::SpawnStageEffect(
	Engine& Runtime, GameValue Self, GameValue EffectIndex, GameValue WorldX, GameValue WorldY, GameValue Direction)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
	Runtime.SetAt(Counters,
		81,
		int16_t(GameSessionLogic::ClampShort(
			Runtime, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 81), 4, 2, 21)));
	const GameValue HitObject = Runtime.Field(Self, FieldId::GameSessionHitObject);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		HitObject,
		Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 81),
		0,
		WorldY,
		Direction,
		1,
		26,
		1,
		0,
		-1,
		0,
		1);
	const GameValue HitObject2 = Runtime.Field(Self, FieldId::GameSessionHitObject);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		HitObject2,
		IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 81), 1),
		0,
		WorldY,
		Direction,
		1,
		26,
		1,
		0,
		-1,
		0,
		1);
	const GameValue HitObject3 = Runtime.Field(Self, FieldId::GameSessionHitObject);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		HitObject3,
		IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 81), 2),
		0,
		WorldY,
		Direction,
		1,
		26,
		1,
		0,
		-1,
		0,
		1);
	const GameValue HitObject4 = Runtime.Field(Self, FieldId::GameSessionHitObject);
	GameSessionLogic::ConfigureStageObject(Runtime,
		Self,
		HitObject4,
		IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 81), 3),
		0,
		WorldY,
		Direction,
		1,
		26,
		1,
		0,
		-1,
		0,
		1);
	const GameValue DigitCount = DrawingContextLogic::DigitCount(Runtime, WorldX);

	if (EffectIndex == 0)
	{
		const GameValue AdjustedWorldY = IntMath::Subtract(WorldY, IntMath::Multiply(DigitCount, 1));

		for (GameValue Index = 0; Index < DigitCount; Index = IntMath::Add(Index, 1))
		{
			const GameValue Remainder = Runtime.Remainder(WorldX,
				DrawingContextLogic::DecimalPlace(Runtime, IntMath::Subtract(IntMath::Add(DigitCount, 1), Index)));
			const GameValue ScaledRemainder = Runtime.Divide(
				Remainder, DrawingContextLogic::DecimalPlace(Runtime, IntMath::Subtract(DigitCount, Index)));
			const GameValue HitObject5 = Runtime.Field(Self, FieldId::GameSessionHitObject);
			const GameValue AdjustedIndex =
				IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 81), Index);
			const GameValue AdjustedScaledRemainder = IntMath::Add(ScaledRemainder, 0);
			GameSessionLogic::ConfigureStageObject(Runtime,
				Self,
				HitObject5,
				AdjustedIndex,
				AdjustedScaledRemainder,
				IntMath::Add(AdjustedWorldY, IntMath::Multiply(Index, 7)),
				Direction,
				1,
				26,
				1,
				1,
				-1,
				0,
				1);
		}
	}

	if (EffectIndex != 1)
	{
		return;
	}

	const GameValue AdjustedWorldY2 = IntMath::Subtract(WorldY, IntMath::Multiply(DigitCount, 3));

	for (GameValue Index2 = 0; Index2 < DigitCount; Index2 = IntMath::Add(Index2, 1))
	{
		const GameValue Remainder = Runtime.Remainder(
			WorldX, DrawingContextLogic::DecimalPlace(Runtime, IntMath::Subtract(IntMath::Add(DigitCount, 1), Index2)));
		const GameValue ScaledRemainder = Runtime.Divide(
			Remainder, DrawingContextLogic::DecimalPlace(Runtime, IntMath::Subtract(DigitCount, Index2)));
		const GameValue HitObject5 = Runtime.Field(Self, FieldId::GameSessionHitObject);
		const GameValue AdjustedIndex =
			IntMath::Add(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 81), Index2);
		const GameValue AdjustedScaledRemainder = IntMath::Add(ScaledRemainder, 10);
		GameSessionLogic::ConfigureStageObject(Runtime,
			Self,
			HitObject5,
			AdjustedIndex,
			AdjustedScaledRemainder,
			IntMath::Add(AdjustedWorldY2, IntMath::Multiply(Index2, 14)),
			Direction,
			1,
			26,
			1,
			1,
			-1,
			0,
			1);
	}
}

bool GameSessionLogic::TickOverlay(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 0) > 0)
	{
		const GameValue OverlayTimers = Runtime.Field(Self, FieldId::GameSessionOverlayTimers);
		const GameValue OverlayTimer = Runtime.At(OverlayTimers, 1);
		Runtime.SetAt(OverlayTimers,
			1,
			IntMath::Add(OverlayTimer, Runtime.At(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 4)));
		const GameValue OverlayTimers2 = Runtime.Field(Self, FieldId::GameSessionOverlayTimers);
		Runtime.SetAt(OverlayTimers2, 0, IntMath::Subtract(Runtime.At(OverlayTimers2, 0), 1));
	}

	return Runtime.At(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 0) <= 0;
}

void GameSessionLogic::TriggerEvent(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMapObjects), Index), 0) == 0)
	{
		return;
	}

	if (Index >= 70 && Index <= 87 || Index >= 94 && Index <= 115)
	{
		if (Index < 70 || Index > 87)
		{
			if (Index < 94)
			{
				return;
			}

			if (Index > 115)
			{
				return;
			}

			const GameValue ProgressFlags = Runtime.Field(Self, FieldId::ProgressDataProgressFlags);

			if (Runtime.At(Runtime.At(ProgressFlags, IntMath::Subtract(Index, 94)), 1) != 0)
			{
				return;
			}

			const GameValue ProgressFlags2 = Runtime.Field(Self, FieldId::ProgressDataProgressFlags);
			Runtime.SetAt(Runtime.At(ProgressFlags2, IntMath::Subtract(Index, 94)), 1, int8_t(1));
			Runtime.SetField(Self,
				FieldId::SessionTablesEventValues,
				GameSessionLogic::InsertNumber(
					Runtime, Self, Runtime.Field(Self, FieldId::SessionTablesEventValues), Index, 1, 1));

			if (Runtime.Field(Self, FieldId::GameSessionMapObjects) == 0)
			{
				return;
			}

			if (Runtime.Length(Runtime.Field(Self, FieldId::GameSessionMapObjects)) <= 0)
			{
				return;
			}

			for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionMapObjects));
				RowIndex = IntMath::Add(RowIndex, 1))
			{
				const GameValue MapObjectEntry =
					Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), RowIndex),
						FieldId::StageDataMapObjectType);

				if (MapObjectEntry == IntMath::Subtract(Index, 94) &&
					Runtime.At(Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), RowIndex),
								   FieldId::StageDataActionState),
						0) == 0)
				{
					GameSessionLogic::SetObjectAction(
						Runtime, Self, Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapObjects), RowIndex), 1, 0);
				}
			}

			return;
		}

		const GameValue DialogEvents = Runtime.Field(Self, FieldId::ProgressDataDialogEvents);

		if (Runtime.At(Runtime.At(DialogEvents, IntMath::Subtract(Index, 70)), 0) != 0)
		{
			return;
		}

		const GameValue DialogEvents2 = Runtime.Field(Self, FieldId::ProgressDataDialogEvents);
		Runtime.SetAt(Runtime.At(DialogEvents2, IntMath::Subtract(Index, 70)), 0, int16_t(1));
	}

	Runtime.SetField(Self,
		FieldId::SessionTablesEventValues,
		GameSessionLogic::InsertNumber(
			Runtime, Self, Runtime.Field(Self, FieldId::SessionTablesEventValues), Index, 1, 1));
}

void GameSessionLogic::TriggerItemEvent(Engine& Runtime, GameValue Self, GameValue ItemIndex)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameSessionLogic::UpdateInventoryOrder(Runtime, Self, ItemIndex, 1, 0);

	if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 0) != 0)
	{
		return;
	}

	if (ItemIndex >= 4 && ItemIndex <= 7)
	{
		GameSessionLogic::TriggerEvent(Runtime, Self, IntMath::Add(88, IntMath::Subtract(ItemIndex, 4)));
	}
	else
	{
		if (ItemIndex >= 18 && ItemIndex <= 27)
		{
			const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
			const GameValue AttackPatterns = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
			const GameValue StageIndexEntry =
				Runtime.At(AttackPatterns, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

			if (Runtime.At(Counters,
					Runtime.At(Runtime.At(Runtime.At(StageIndexEntry,
											  Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
								   1),
						16)) > 8)
			{
				const GameValue Counters2 = Runtime.Field(Self, FieldId::SessionTablesCounters);
				const GameValue AttackPatterns2 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
				const GameValue StageIndexEntry2 =
					Runtime.At(AttackPatterns2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
				Runtime.SetAt(Counters2,
					Runtime.At(Runtime.At(Runtime.At(StageIndexEntry2,
											  Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
								   1),
						16),
					int16_t(8));
			}

			const GameValue EnchantmentValues = Runtime.Field(Self, FieldId::SessionTablesEnchantmentValues);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 12);
			const GameValue EquipmentRows = Runtime.Field(Self, FieldId::SessionTablesEquipmentRows);
			const GameValue UpgradeRows = Runtime.Field(Self, FieldId::SessionTablesUpgradeRows);
			const GameValue Counter2 = Runtime.At(
				Runtime.At(EquipmentRows,
					Runtime.At(
						Runtime.At(UpgradeRows, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 12)),
						1)),
				0);
			const GameValue Counters3 = Runtime.Field(Self, FieldId::SessionTablesCounters);
			const GameValue AttackPatterns3 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
			const GameValue StageIndexEntry3 =
				Runtime.At(AttackPatterns3, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			Runtime.SetAt(EnchantmentValues,
				Counter,
				Runtime.Divide(
					IntMath::Multiply(Counter2,
						IntMath::Add(80,
							IntMath::Multiply(5,
								Runtime.At(Counters3,
									Runtime.At(
										Runtime.At(
											Runtime.At(StageIndexEntry3,
												Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
											1),
										16))))),
					100));
			const GameValue Counters4 = Runtime.Field(Self, FieldId::SessionTablesCounters);
			const GameValue AttackPatterns4 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
			const GameValue StageIndexEntry4 =
				Runtime.At(AttackPatterns4, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
			const GameValue Counter3 = Runtime.At(
				Runtime.At(
					Runtime.At(StageIndexEntry4, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
					1),
				16);
			Runtime.SetAt(Counters4, Counter3, int16_t(int16_t(IntMath::Add(Runtime.At(Counters4, Counter3), 1))));
			GameSessionLogic::TriggerEvent(Runtime, Self, IntMath::Add(116, IntMath::Subtract(ItemIndex, 18)));
		}
	}

	if (ItemIndex == 21)
	{
		GameSessionLogic::TriggerEvent(Runtime, Self, 102);
		return;
	}

	if (ItemIndex == 23)
	{
		GameSessionLogic::TriggerEvent(Runtime, Self, 104);
		return;
	}

	if (ItemIndex != 25)
	{
		return;
	}

	GameSessionLogic::TriggerEvent(Runtime, Self, 109);
}

void GameSessionLogic::UpdateAnimationGroup(Engine& Runtime,
	GameValue Self,
	GameValue Playback,
	GameValue GroupIndex,
	GameValue OffsetX,
	GameValue OffsetY,
	GameValue Facing,
	GameValue ModelIndex,
	GameValue PlaybackMode,
	GameValue LoopCount,
	GameValue OverrideFrame,
	GameValue FrameStep,
	GameValue LastFrameDuration)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Count = Runtime.Length(
		Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups), ModelIndex), GroupIndex));
	Runtime.SetAt(Playback, 0, ModelIndex);
	Runtime.SetAt(Playback, 1, GroupIndex);
	Runtime.SetAt(Playback, 2, 0);
	Runtime.SetAt(Playback, 3, 0);
	Runtime.SetAt(Playback, 8, LoopCount);
	Runtime.SetAt(Playback, 4, 0);
	Runtime.SetAt(Playback, 5, OffsetX);
	Runtime.SetAt(Playback, 6, OffsetY);
	Runtime.SetAt(Playback, 7, Facing);
	Runtime.SetAt(Playback, 9, PlaybackMode);
	Runtime.SetAt(Playback, 10, OverrideFrame);
	Runtime.SetAt(Playback, 11, FrameStep);

	if (LastFrameDuration < 0)
	{
		return;
	}

	const GameValue AnimationTables =
		Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryAnimationGroups), ModelIndex), GroupIndex);
	const GameValue AnimationTable = Runtime.At(AnimationTables, IntMath::Subtract(Count, 1));
	Runtime.SetAt(AnimationTable, 0, int16_t(LastFrameDuration));
}

void GameSessionLogic::UpdateCamera(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue WorldX = Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
	const GameValue ScaledWorldX = Runtime.Divide(WorldX, Runtime.Field(Self, FieldId::AnimationLibraryViewWidth));
	const GameValue WorldY = Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY);
	const GameValue ScaledWorldY = Runtime.Divide(WorldY, Runtime.Field(Self, FieldId::AnimationLibraryViewHeight));
	GameValue UpdateCameraSelection = 0;
	GameValue UpdateCameraSelection2 = 0;
	GameValue UpdateCameraSelection3 = 0;
	GameValue UpdateCameraSelection4 = 0;
	GameValue Index2 = 0;

	GameValue IntegerOperand = 0;

	while (true)
	{
		const GameValue CameraBounds = Runtime.Field(Self, FieldId::ProgressDataCameraBounds);

		if (Index2 >= Runtime.Length(Runtime.At(
						  Runtime.At(CameraBounds, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)), Index)))
		{
			return;
		}
		else
		{
			const GameValue CameraBounds2 = Runtime.Field(Self, FieldId::ProgressDataCameraBounds);

			if (Runtime.At(
					Runtime.At(
						Runtime.At(CameraBounds2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)), Index),
					Index2) == ScaledWorldX)
			{
				const GameValue CameraBounds3 = Runtime.Field(Self, FieldId::ProgressDataCameraBounds);
				const GameValue StageIndexEntry = Runtime.At(
					Runtime.At(CameraBounds3, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)), Index);

				if (Runtime.At(StageIndexEntry, IntMath::Add(Index2, 1)) == ScaledWorldY)
				{
					GameValue Index3 = 0;

					while (Index3 < 4)
					{
						const GameValue CameraBounds4 = Runtime.Field(Self, FieldId::ProgressDataCameraBounds);
						const GameValue StageIndexEntry2 = Runtime.At(
							Runtime.At(CameraBounds4, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)), Index);
						const GameValue UpdateCameraEntry = Runtime.At(StageIndexEntry2, IntMath::Add(Index2, 2));
						const GameValue Bits = IntMath::And(UpdateCameraEntry, IntMath::ShiftLeft(1, Index3));

						switch (int(Bits))
						{
							case 1:
							{
								const GameValue ScaledWorldX2 = IntMath::Multiply(
									ScaledWorldX, Runtime.Field(Self, FieldId::AnimationLibraryViewWidth));
								UpdateCameraSelection = IntMath::Add(
									ScaledWorldX2, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth));
								const GameValue AdjustedScaledWorldY = IntMath::Add(ScaledWorldY, 1);
								const GameValue ViewHeight = IntMath::Multiply(
									AdjustedScaledWorldY, Runtime.Field(Self, FieldId::AnimationLibraryViewHeight));
								UpdateCameraSelection2 =
									IntMath::Add(ViewHeight, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight));
								const GameValue ViewWidth = Runtime.Field(Self, FieldId::AnimationLibraryViewWidth);
								UpdateCameraSelection3 = IntMath::Subtract(ViewWidth,
									IntMath::ShiftLeft(Runtime.Field(Self, FieldId::AnimationLibraryTileWidth), 1));
								UpdateCameraSelection4 = 4;
								break;
							}
							case 2:
							{
								const GameValue ScaledWorldX2 = IntMath::Multiply(
									ScaledWorldX, Runtime.Field(Self, FieldId::AnimationLibraryViewWidth));
								UpdateCameraSelection = IntMath::Add(
									ScaledWorldX2, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth));
								const GameValue ScaledWorldY2 = IntMath::Multiply(
									ScaledWorldY, Runtime.Field(Self, FieldId::AnimationLibraryViewHeight));
								UpdateCameraSelection2 = IntMath::Subtract(
									ScaledWorldY2, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight));
								const GameValue ViewWidth = Runtime.Field(Self, FieldId::AnimationLibraryViewWidth);
								UpdateCameraSelection3 = IntMath::Subtract(ViewWidth,
									IntMath::ShiftLeft(Runtime.Field(Self, FieldId::AnimationLibraryTileWidth), 1));
								UpdateCameraSelection4 = 24;
								break;
							}
							case 4:
							{
								UpdateCameraSelection = IntMath::Multiply(
									ScaledWorldX, Runtime.Field(Self, FieldId::AnimationLibraryViewWidth));
								const GameValue AdjustedScaledWorldY = IntMath::Add(ScaledWorldY, 1);
								const GameValue ViewHeight = IntMath::Multiply(
									AdjustedScaledWorldY, Runtime.Field(Self, FieldId::AnimationLibraryViewHeight));
								UpdateCameraSelection2 = IntMath::Subtract(
									ViewHeight, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight));
								UpdateCameraSelection3 = 4;
								const GameValue ViewHeight2 = Runtime.Field(Self, FieldId::AnimationLibraryViewHeight);
								UpdateCameraSelection4 = IntMath::Subtract(
									ViewHeight2, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight));
								break;
							}
							case 8:
							{
								const GameValue AdjustedScaledWorldX = IntMath::Add(ScaledWorldX, 1);
								UpdateCameraSelection =
									IntMath::Subtract(IntMath::Multiply(AdjustedScaledWorldX,
														  Runtime.Field(Self, FieldId::AnimationLibraryViewWidth)),
										4);
								const GameValue AdjustedScaledWorldY = IntMath::Add(ScaledWorldY, 1);
								const GameValue ViewHeight = IntMath::Multiply(
									AdjustedScaledWorldY, Runtime.Field(Self, FieldId::AnimationLibraryViewHeight));
								UpdateCameraSelection2 = IntMath::Subtract(
									ViewHeight, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight));
								UpdateCameraSelection3 = 4;
								const GameValue ViewHeight2 = Runtime.Field(Self, FieldId::AnimationLibraryViewHeight);
								UpdateCameraSelection4 = IntMath::Subtract(
									ViewHeight2, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight));
								break;
							}
							default:
							{
								break;
							}
						}

						const GameValue ReadPoseBounds = AnimationLibraryLogic::ReadPoseBounds(
							Runtime, Self, Runtime.Field(Self, FieldId::GameSessionHero));
						const GameValue PlayerLocations = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
						const GameValue StageIndexEntry3 =
							Runtime.At(PlayerLocations, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
						GameValue Index4 = IntMath::Add(
							Runtime.At(StageIndexEntry3, IntMath::Add(IntMath::ShiftLeft(Index, 2), 1)), ScaledWorldX);
						const GameValue PlayerLocations2 = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
						const GameValue StageIndexEntry4 =
							Runtime.At(PlayerLocations2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
						GameValue Index5 = IntMath::Add(
							Runtime.At(StageIndexEntry4, IntMath::Add(IntMath::ShiftLeft(Index, 2), 2)), ScaledWorldY);
						const GameValue ReadPoseBoundEntry = Runtime.At(ReadPoseBounds, 0);
						const GameValue ReadPoseBoundEntry2 = Runtime.At(ReadPoseBounds, 1);
						const GameValue ReadPoseBoundEntry3 = Runtime.At(ReadPoseBounds, 2);

						if (AnimationLibraryLogic::ClassifyCollision(Runtime,
								UpdateCameraSelection,
								UpdateCameraSelection2,
								UpdateCameraSelection3,
								UpdateCameraSelection4,
								ReadPoseBoundEntry,
								ReadPoseBoundEntry2,
								ReadPoseBoundEntry3,
								Runtime.At(ReadPoseBounds, 3),
								Bits) < 3000)
						{
							switch (int(Bits))
							{
								case 1:
								{
									Index5 = IntMath::Add(Index5, 1);
									break;
								}
								case 2:
								{
									Index5 = IntMath::Add(Index5, -1);
									break;
								}
								case 4:
								{
									Index4 = IntMath::Add(Index4, -1);
									break;
								}
								case 8:
								{
									Index4 = IntMath::Add(Index4, 1);
									break;
								}
								default:
								{
									break;
								}
							}

							GameValue Index6 = 0;

							while (true)
							{
								const GameValue PlayerLocations10 =
									Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);

								if (Index6 >= Runtime.Length(Runtime.At(PlayerLocations10,
												  Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))))
								{
									IntegerOperand = -1;
								}
								else
								{
									const GameValue PlayerLocations11 =
										Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
									const GameValue StageIndexEntry5 = Runtime.At(
										PlayerLocations11, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

									if (Index4 >= Runtime.At(StageIndexEntry5, IntMath::Add(Index6, 1)))
									{
										const GameValue PlayerLocations3 =
											Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
										const GameValue StageIndexEntry6 = Runtime.At(
											PlayerLocations3, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
										const GameValue UpdateCameraEntry2 =
											Runtime.At(StageIndexEntry6, IntMath::Add(Index6, 1));
										const GameValue ActorRoles =
											Runtime.Field(Self, FieldId::ProgressDataActorRoles);
										const GameValue PlayerLocations4 =
											Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);

										if (Index4 <
											IntMath::Add(UpdateCameraEntry2,
												Runtime.At(ActorRoles,
													IntMath::ShiftLeft(
														Runtime.At(Runtime.At(PlayerLocations4,
																	   Runtime.Field(
																		   Self, FieldId::AnimationLibraryStageIndex)),
															Index6),
														1))))
										{
											const GameValue PlayerLocations5 =
												Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
											const GameValue StageIndexEntry7 = Runtime.At(PlayerLocations5,
												Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

											if (Index5 >= Runtime.At(StageIndexEntry7, IntMath::Add(Index6, 2)))
											{
												const GameValue PlayerLocations6 =
													Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
												const GameValue StageIndexEntry8 = Runtime.At(PlayerLocations6,
													Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
												const GameValue UpdateCameraEntry3 =
													Runtime.At(StageIndexEntry8, IntMath::Add(Index6, 2));
												const GameValue ActorRoles2 =
													Runtime.Field(Self, FieldId::ProgressDataActorRoles);
												const GameValue PlayerLocations7 =
													Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);

												if (Index5 <
													IntMath::Add(UpdateCameraEntry3,
														Runtime.At(ActorRoles2,
															IntMath::Add(
																IntMath::ShiftLeft(
																	Runtime.At(
																		Runtime.At(PlayerLocations7,
																			Runtime.Field(Self,
																				FieldId::AnimationLibraryStageIndex)),
																		Index6),
																	1),
																1))))
												{
													switch (int(Bits))
													{
														case 1:
														{
															const GameValue CameraPosition = Runtime.Static(
																Kind::GameSession, Shared::GameSessionCameraPosition);
															const GameValue WorldX2 = Runtime.Field(
																Runtime.Field(Self, FieldId::GameSessionHero),
																FieldId::StageDataWorldX);
															const GameValue ScaledWorldX2 = Runtime.Divide(WorldX2,
																Runtime.Field(
																	Self, FieldId::AnimationLibraryViewWidth));
															const GameValue ScaledWorldX3 =
																IntMath::Multiply(ScaledWorldX2,
																	Runtime.Field(
																		Self, FieldId::AnimationLibraryViewWidth));
															const GameValue AdjustedScaledWorldX = IntMath::Add(
																ScaledWorldX3,
																Runtime.Divide(Runtime.Field(Self,
																				   FieldId::AnimationLibraryViewWidth),
																	2));
															const GameValue PlayerLocations12 = Runtime.Field(
																Self, FieldId::ProgressDataPlayerLocations);
															const GameValue StageIndexEntry9 =
																Runtime.At(PlayerLocations12,
																	Runtime.Field(
																		Self, FieldId::AnimationLibraryStageIndex));
															const GameValue UpdateCameraEntry4 =
																Runtime.At(StageIndexEntry9, IntMath::Add(Index6, 1));
															const GameValue PlayerLocations13 = Runtime.Field(
																Self, FieldId::ProgressDataPlayerLocations);
															const GameValue StageIndexEntry10 =
																Runtime.At(PlayerLocations13,
																	Runtime.Field(
																		Self, FieldId::AnimationLibraryStageIndex));
															const GameValue UpdateCameraStep =
																IntMath::Subtract(UpdateCameraEntry4,
																	Runtime.At(StageIndexEntry10,
																		IntMath::Add(IntMath::ShiftLeft(Index, 2), 1)));
															Runtime.SetAt(CameraPosition,
																0,
																IntMath::Subtract(AdjustedScaledWorldX,
																	IntMath::Multiply(UpdateCameraStep,
																		Runtime.Field(Self,
																			FieldId::AnimationLibraryViewWidth))));
															Runtime.SetAt(Runtime.Static(Kind::GameSession,
																			  Shared::GameSessionCameraPosition),
																1,
																20);
															break;
														}
														case 2:
														{
															const GameValue CameraPosition = Runtime.Static(
																Kind::GameSession, Shared::GameSessionCameraPosition);
															const GameValue WorldX2 = Runtime.Field(
																Runtime.Field(Self, FieldId::GameSessionHero),
																FieldId::StageDataWorldX);
															const GameValue ScaledWorldX2 = Runtime.Divide(WorldX2,
																Runtime.Field(
																	Self, FieldId::AnimationLibraryViewWidth));
															const GameValue ScaledWorldX3 =
																IntMath::Multiply(ScaledWorldX2,
																	Runtime.Field(
																		Self, FieldId::AnimationLibraryViewWidth));
															const GameValue AdjustedScaledWorldX = IntMath::Add(
																ScaledWorldX3,
																Runtime.Divide(Runtime.Field(Self,
																				   FieldId::AnimationLibraryViewWidth),
																	2));
															const GameValue PlayerLocations12 = Runtime.Field(
																Self, FieldId::ProgressDataPlayerLocations);
															const GameValue StageIndexEntry9 =
																Runtime.At(PlayerLocations12,
																	Runtime.Field(
																		Self, FieldId::AnimationLibraryStageIndex));
															const GameValue UpdateCameraEntry4 =
																Runtime.At(StageIndexEntry9, IntMath::Add(Index6, 1));
															const GameValue PlayerLocations13 = Runtime.Field(
																Self, FieldId::ProgressDataPlayerLocations);
															const GameValue StageIndexEntry10 =
																Runtime.At(PlayerLocations13,
																	Runtime.Field(
																		Self, FieldId::AnimationLibraryStageIndex));
															const GameValue UpdateCameraStep =
																IntMath::Subtract(UpdateCameraEntry4,
																	Runtime.At(StageIndexEntry10,
																		IntMath::Add(IntMath::ShiftLeft(Index, 2), 1)));
															Runtime.SetAt(CameraPosition,
																0,
																IntMath::Subtract(AdjustedScaledWorldX,
																	IntMath::Multiply(UpdateCameraStep,
																		Runtime.Field(Self,
																			FieldId::AnimationLibraryViewWidth))));
															const GameValue CameraPosition2 = Runtime.Static(
																Kind::GameSession, Shared::GameSessionCameraPosition);
															const GameValue ActorRoles3 =
																Runtime.Field(Self, FieldId::ProgressDataActorRoles);
															const GameValue PlayerLocations14 = Runtime.Field(
																Self, FieldId::ProgressDataPlayerLocations);
															const GameValue StageIndexEntry11 = Runtime.At(ActorRoles3,
																IntMath::Add(
																	IntMath::ShiftLeft(
																		Runtime.At(
																			Runtime.At(PlayerLocations14,
																				Runtime.Field(Self,
																					FieldId::
																						AnimationLibraryStageIndex)),
																			Index6),
																		1),
																	1));
															Runtime.SetAt(CameraPosition2,
																1,
																IntMath::Subtract(
																	IntMath::Multiply(StageIndexEntry11,
																		Runtime.Field(
																			Self, FieldId::AnimationLibraryViewHeight)),
																	25));
															break;
														}
														case 4:
														{
															const GameValue CameraPosition = Runtime.Static(
																Kind::GameSession, Shared::GameSessionCameraPosition);
															const GameValue ActorRoles3 =
																Runtime.Field(Self, FieldId::ProgressDataActorRoles);
															const GameValue PlayerLocations12 = Runtime.Field(
																Self, FieldId::ProgressDataPlayerLocations);
															const GameValue StageIndexEntry11 = Runtime.At(ActorRoles3,
																IntMath::ShiftLeft(
																	Runtime.At(
																		Runtime.At(PlayerLocations12,
																			Runtime.Field(Self,
																				FieldId::AnimationLibraryStageIndex)),
																		Index6),
																	1));
															Runtime.SetAt(CameraPosition,
																0,
																IntMath::Subtract(
																	IntMath::Multiply(StageIndexEntry11,
																		Runtime.Field(
																			Self, FieldId::AnimationLibraryViewWidth)),
																	20));
															const GameValue CameraPosition2 = Runtime.Static(
																Kind::GameSession, Shared::GameSessionCameraPosition);
															const GameValue WorldY2 = Runtime.Field(
																Runtime.Field(Self, FieldId::GameSessionHero),
																FieldId::StageDataWorldY);
															const GameValue PlayerLocations13 = Runtime.Field(
																Self, FieldId::ProgressDataPlayerLocations);
															const GameValue StageIndexEntry9 =
																Runtime.At(PlayerLocations13,
																	Runtime.Field(
																		Self, FieldId::AnimationLibraryStageIndex));
															const GameValue UpdateCameraEntry4 =
																Runtime.At(StageIndexEntry9, IntMath::Add(Index6, 2));
															const GameValue PlayerLocations14 = Runtime.Field(
																Self, FieldId::ProgressDataPlayerLocations);
															const GameValue StageIndexEntry10 =
																Runtime.At(PlayerLocations14,
																	Runtime.Field(
																		Self, FieldId::AnimationLibraryStageIndex));
															const GameValue UpdateCameraStep =
																IntMath::Subtract(UpdateCameraEntry4,
																	Runtime.At(StageIndexEntry10,
																		IntMath::Add(IntMath::ShiftLeft(Index, 2), 2)));
															Runtime.SetAt(CameraPosition2,
																1,
																IntMath::Subtract(WorldY2,
																	IntMath::Multiply(UpdateCameraStep,
																		Runtime.Field(Self,
																			FieldId::AnimationLibraryViewHeight))));
															break;
														}
														case 8:
														{
															Runtime.SetAt(Runtime.Static(Kind::GameSession,
																			  Shared::GameSessionCameraPosition),
																0,
																14);
															const GameValue CameraPosition = Runtime.Static(
																Kind::GameSession, Shared::GameSessionCameraPosition);
															const GameValue WorldY2 = Runtime.Field(
																Runtime.Field(Self, FieldId::GameSessionHero),
																FieldId::StageDataWorldY);
															const GameValue PlayerLocations12 = Runtime.Field(
																Self, FieldId::ProgressDataPlayerLocations);
															const GameValue StageIndexEntry9 =
																Runtime.At(PlayerLocations12,
																	Runtime.Field(
																		Self, FieldId::AnimationLibraryStageIndex));
															const GameValue UpdateCameraEntry4 =
																Runtime.At(StageIndexEntry9, IntMath::Add(Index6, 2));
															const GameValue PlayerLocations13 = Runtime.Field(
																Self, FieldId::ProgressDataPlayerLocations);
															const GameValue StageIndexEntry10 =
																Runtime.At(PlayerLocations13,
																	Runtime.Field(
																		Self, FieldId::AnimationLibraryStageIndex));
															const GameValue UpdateCameraStep =
																IntMath::Subtract(UpdateCameraEntry4,
																	Runtime.At(StageIndexEntry10,
																		IntMath::Add(IntMath::ShiftLeft(Index, 2), 2)));
															Runtime.SetAt(CameraPosition,
																1,
																IntMath::Subtract(WorldY2,
																	IntMath::Multiply(UpdateCameraStep,
																		Runtime.Field(Self,
																			FieldId::AnimationLibraryViewHeight))));
															break;
														}
														default:
														{
															break;
														}
													}

													IntegerOperand = Runtime.Divide(Index6, 4);
													break;
												}
											}
										}
									}

									Index6 = IntMath::Add(Index6, 4);
									continue;
								}

								break;
							}

							Runtime.SetField(Self, FieldId::AnimationLibraryCameraLocation, IntegerOperand);

							if ((Bits == 1 || Bits == 2 ||
									(Bits == 4 &&
											Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
												FieldId::StageDataFacing) == 2 ||
										Bits == 8 &&
											Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
												FieldId::StageDataFacing) == 1) &&
										(Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														FieldId::StageDataStateHistory),
											 0) == 1 ||
											Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														   FieldId::StageDataStateHistory),
												0) == 2 ||
											Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
														   FieldId::StageDataStateHistory),
												0) == 8)) &&
								Runtime.Field(Self, FieldId::AnimationLibraryCameraLocation) >= 0)
							{
								if (Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) != 0 ||
									Runtime.Field(Self, FieldId::AnimationLibraryCameraLocation) != 24)
								{
									if ((Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) != 3 || Index != 2) &&
										(Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) != 7 || Index != 2) &&
										(Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) != 9 || Index != 2) &&
										(Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) != 11 ||
											Index != 2) &&
										(Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) != 13 ||
											Index != 6) &&
										(Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) != 16 ||
											Index != 6) &&
										(Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) != 18 ||
											Index != 6) &&
										(Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) != 21 || Index != 6))
									{
										GameSessionLogic::InitializeCounters(
											Runtime, Self, Runtime.Field(Self, FieldId::GameSessionConfiguration));
										Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 1);
										const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
										const GameValue PlayerPositionEntry = Runtime.Divide(
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0),
											CanvasSize::Width);
										const GameValue PlayerLocations10 =
											Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
										const GameValue StageIndexEntry5 = Runtime.At(PlayerLocations10,
											Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
										Runtime.SetAt(Counters,
											17,
											int16_t(int16_t(IntMath::Add(PlayerPositionEntry,
												Runtime.At(StageIndexEntry5,
													IntMath::Add(IntMath::ShiftLeft(Index, 2), 1))))));
										const GameValue Counters2 = Runtime.Field(Self, FieldId::SessionTablesCounters);
										const GameValue PlayerPositionEntry2 = Runtime.Divide(
											Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1),
											CanvasSize::Height);
										const GameValue PlayerLocations11 =
											Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
										const GameValue StageIndexEntry6 = Runtime.At(PlayerLocations11,
											Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
										Runtime.SetAt(Counters2,
											18,
											int16_t(int16_t(IntMath::Add(PlayerPositionEntry2,
												Runtime.At(StageIndexEntry6,
													IntMath::Add(IntMath::ShiftLeft(Index, 2), 2))))));
										DrawingContextLogic::PushState(
											Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 34);
										return;
									}

									GameSessionLogic::ClearKeys(Runtime, Self);
									Runtime.SetField(Self, FieldId::GameSessionMenuState, 1);
									GameSessionLogic::InitializeCounters(
										Runtime, Self, Runtime.Field(Self, FieldId::GameSessionConfiguration));
									DrawingContextLogic::PushState(
										Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 4);
									DrawingContextLogic::PushByteState(
										Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 34);
									Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 0, 41);
									Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDialogSelection), 2, 0);
								}
								else
								{
									Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 16, int16_t(45));
									const GameValue StageRecords =
										Runtime.Field(Self, FieldId::ProgressDataStageRecords);
									const GameValue StageIndexEntry12 = Runtime.At(
										StageRecords, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
									Runtime.SetAt(StageIndexEntry12,
										Runtime.Field(Self, FieldId::AnimationLibraryCameraLocation),
										int8_t(1));
									GameValue Index7 = 0;
									GameValue Index8 = 0;

									while (true)
									{
										const GameValue StageRecords2 =
											Runtime.Field(Self, FieldId::ProgressDataStageRecords);

										if (Index8 < Runtime.Length(Runtime.At(StageRecords2,
														 Runtime.Field(Self, FieldId::AnimationLibraryStageIndex))))
										{
											const GameValue StageRecords3 =
												Runtime.Field(Self, FieldId::ProgressDataStageRecords);

											if (Runtime.At(
													Runtime.At(StageRecords3,
														Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)),
													Index8) == 1)
											{
												Index7 = IntMath::Add(Index7, 1);
											}

											Index8 = IntMath::Add(Index8, 1);
										}
										else
										{
											break;
										}
									}

									const GameValue RewardClaims =
										Runtime.Field(Self, FieldId::ProgressDataRewardClaims);
									const GameValue StageIndex =
										Runtime.Field(Self, FieldId::AnimationLibraryStageIndex);
									const GameValue ScaledIndex = IntMath::Multiply(Index7, 100);
									const GameValue StageRecords4 =
										Runtime.Field(Self, FieldId::ProgressDataStageRecords);
									Runtime.SetAt(RewardClaims,
										StageIndex,
										int8_t(int8_t(Runtime.Divide(ScaledIndex,
											Runtime.Length(Runtime.At(StageRecords4,
												Runtime.Field(Self, FieldId::AnimationLibraryStageIndex)))))));
									DrawingContextLogic::PushState(
										Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 37);
									Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
								}
							}
						}

						Index3 = IntMath::Add(Index3, 1);
					}
				}
			}

			Index2 = IntMath::Add(Index2, 3);
		}
	}

	GameSessionLogic::InitializeCounters(Runtime, Self, Runtime.Field(Self, FieldId::GameSessionConfiguration));
	Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 1);
	const GameValue Counters3 = Runtime.Field(Self, FieldId::SessionTablesCounters);
	const GameValue PlayerPositionEntry3 =
		Runtime.Divide(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0), CanvasSize::Width);
	const GameValue PlayerLocations8 = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
	const GameValue StageIndexEntry13 =
		Runtime.At(PlayerLocations8, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
	Runtime.SetAt(Counters3,
		17,
		int16_t(int16_t(IntMath::Add(
			PlayerPositionEntry3, Runtime.At(StageIndexEntry13, IntMath::Add(IntMath::ShiftLeft(Index, 2), 1))))));
	const GameValue Counters4 = Runtime.Field(Self, FieldId::SessionTablesCounters);
	const GameValue PlayerPositionEntry4 =
		Runtime.Divide(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1), CanvasSize::Height);
	const GameValue PlayerLocations9 = Runtime.Field(Self, FieldId::ProgressDataPlayerLocations);
	const GameValue StageIndexEntry14 =
		Runtime.At(PlayerLocations9, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
	Runtime.SetAt(Counters4,
		18,
		int16_t(int16_t(IntMath::Add(
			PlayerPositionEntry4, Runtime.At(StageIndexEntry14, IntMath::Add(IntMath::ShiftLeft(Index, 2), 2))))));
	DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 34);
}

void GameSessionLogic::UpdateCameraMode(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const int StageVariant = int(Runtime.Field(Self, FieldId::AnimationLibraryStageVariant));

	if (StageVariant == 0)
	{
		const GameValue LayerIndiceEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), 0);
		Runtime.SetAt(LayerIndiceEntry,
			0,
			Runtime.Divide(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0), 2));
		const GameValue LayerIndiceEntry2 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), 1);
		Runtime.SetAt(LayerIndiceEntry2,
			0,
			Runtime.Divide(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0), 2));
		const GameValue LayerIndiceEntry3 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), 0);
		Runtime.SetAt(LayerIndiceEntry3,
			1,
			Runtime.Divide(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1), 2));
		const GameValue LayerIndiceEntry4 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), 1);
		Runtime.SetAt(LayerIndiceEntry4,
			1,
			Runtime.Divide(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1), 2));
		return;
	}
	else if (StageVariant == 1 || StageVariant == 2 || StageVariant == 3 || StageVariant == 4 || StageVariant == 5)
	{
		const GameValue LayerIndiceEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), 0);
		Runtime.SetAt(LayerIndiceEntry,
			0,
			Runtime.Divide(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0), 4));
		const GameValue LayerIndiceEntry2 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), 0);
		Runtime.SetAt(LayerIndiceEntry2, 1, Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1));
		const GameValue LayerIndiceEntry3 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), 1);
		Runtime.SetAt(LayerIndiceEntry3,
			0,
			Runtime.Divide(Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0), 2));
		const GameValue LayerIndiceEntry4 = Runtime.At(Runtime.Field(Self, FieldId::GameSessionLayerIndices), 1);
		Runtime.SetAt(LayerIndiceEntry4, 1, Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1));
		return;
	}

	return;
}

void GameSessionLogic::UpdateDialog(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	switch (int(Runtime.At(Runtime.Field(Self, FieldId::GameSessionScreen), 0)))
	{
		case 14:
		{
			if (Runtime.Field(Self, FieldId::GameSessionDialogState) != 0)
			{
				if (Runtime.Field(Self, FieldId::GameSessionDialogState) != 1)
				{
					return;
				}

				const GameValue DefeatState = Runtime.Field(Self, FieldId::GameSessionDefeatState);
				Runtime.SetAt(DefeatState, 2, IntMath::Add(Runtime.At(DefeatState, 2), 1));

				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2) < 8)
				{
					return;
				}

				Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 35, int16_t(1));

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
								1,
								1);
						}
					}
				}

				Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
				DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
				DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
				return;
			}

			const GameValue DefeatState2 = Runtime.Field(Self, FieldId::GameSessionDefeatState);
			Runtime.SetAt(DefeatState2, 2, IntMath::Add(Runtime.At(DefeatState2, 2), 1));
			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3, 2);

			switch (int(Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2)))
			{
				case 2:
				{
					const GameValue Health =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth);
					Runtime.SetAt(Health,
						0,
						Runtime.At(
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth),
							1));
					const GameValue Energy =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy);
					Runtime.SetAt(Energy,
						0,
						Runtime.At(
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy),
							1));
					const GameValue UpdateDialogCells = Runtime.Array(Kind::ArrayOfInt, 2000);

					const GameValue Bytes = Runtime.Array(
						Kind::ArrayOfByte, IntMath::Add(IntMath::ShiftLeft(Runtime.Length(UpdateDialogCells), 2), 1));
					Runtime.SetAt(Bytes, 0, int8_t(1));
					const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
					Runtime.SetAt(Counters, 34, int16_t(int16_t(Runtime.At(Bytes, 0))));
					Runtime.SetAt(UpdateDialogCells, 0, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));
					Runtime.SetAt(UpdateDialogCells, 1, Runtime.Field(Self, FieldId::AnimationLibraryLocationIndex));
					const GameValue WriteByteGroups = GameSessionLogic::WriteByteGroups(
						Runtime, UpdateDialogCells, 2, Runtime.Field(Self, FieldId::SessionTablesAttackPatterns), 0);
					const GameValue WriteByteGroups2 = GameSessionLogic::WriteByteGroups(Runtime,
						UpdateDialogCells,
						WriteByteGroups,
						Runtime.Field(Self, FieldId::SessionTablesAttackPatterns),
						6);
					GameValue WriteByteRows = GameSessionLogic::WriteByteRows(Runtime,
						UpdateDialogCells,
						WriteByteGroups2,
						Runtime.Field(Self, FieldId::SessionTablesUpgradeRows));

					for (GameValue Index = 0;
						Index < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesHudValues));
						Index = IntMath::Add(Index, 1))
					{
						const GameValue WriteByteRows2 = WriteByteRows;
						WriteByteRows = IntMath::Add(WriteByteRows, 1);
						Runtime.SetAt(UpdateDialogCells,
							WriteByteRows2,
							Runtime.At(Runtime.Field(Self, FieldId::SessionTablesHudValues), Index));
					}

					for (GameValue Index2 = 0;
						Index2 < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEnchantmentValues));
						Index2 = IntMath::Add(Index2, 1))
					{
						const GameValue WriteByteRows2 = WriteByteRows;
						WriteByteRows = IntMath::Add(WriteByteRows, 1);
						Runtime.SetAt(UpdateDialogCells,
							WriteByteRows2,
							Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEnchantmentValues), Index2));
					}

					for (GameValue Index3 = 0;
						Index3 < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues));
						Index3 = IntMath::Add(Index3, 1))
					{
						const GameValue WriteByteRows2 = WriteByteRows;
						WriteByteRows = IntMath::Add(WriteByteRows, 1);
						Runtime.SetAt(UpdateDialogCells,
							WriteByteRows2,
							Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), Index3));
					}

					const GameValue UpgradeRowCount = Runtime.Field(Self, FieldId::SessionTablesUpgradeRowCount);
					const GameValue WriteSlotValues = GameSessionLogic::WriteSlotValues(Runtime,
						UpdateDialogCells,
						WriteByteRows,
						UpgradeRowCount,
						Runtime.Field(Self, FieldId::SessionTablesEquipmentOrder));
					const GameValue DialogValue = Runtime.Field(Self, FieldId::SessionTablesDialogValue);
					const GameValue WriteSlotValues2 = GameSessionLogic::WriteSlotValues(Runtime,
						UpdateDialogCells,
						WriteSlotValues,
						DialogValue,
						Runtime.Field(Self, FieldId::SessionTablesItemOrder));
					const GameValue DialogChoice = Runtime.Field(Self, FieldId::SessionTablesDialogChoice);
					const GameValue WriteSlotValues3 = GameSessionLogic::WriteSlotValues(Runtime,
						UpdateDialogCells,
						WriteSlotValues2,
						DialogChoice,
						Runtime.Field(Self, FieldId::SessionTablesItemChanges));
					const GameValue DialogOption = Runtime.Field(Self, FieldId::SessionTablesDialogOption);
					GameValue WriteSlotValues4 = GameSessionLogic::WriteSlotValues(Runtime,
						UpdateDialogCells,
						WriteSlotValues3,
						DialogOption,
						Runtime.Field(Self, FieldId::SessionTablesStatChanges));

					for (GameValue InventoryIndex = 0;
						InventoryIndex < Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesInventory));
						InventoryIndex = IntMath::Add(InventoryIndex, 1))
					{
						const GameValue WriteSlotValues5 = WriteSlotValues4;
						WriteSlotValues4 = IntMath::Add(WriteSlotValues4, 1);
						Runtime.SetAt(UpdateDialogCells,
							WriteSlotValues5,
							Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), InventoryIndex));
					}

					const GameValue WriteSlotValues6 = WriteSlotValues4;
					const GameValue Index4 = IntMath::Add(WriteSlotValues4, 1);
					Runtime.SetAt(UpdateDialogCells,
						WriteSlotValues6,
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX));

					const GameValue Index6 = IntMath::Add(Index4, 1);
					Runtime.SetAt(UpdateDialogCells,
						Index4,
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY));

					const GameValue Index8 = IntMath::Add(Index6, 1);
					Runtime.SetAt(UpdateDialogCells,
						Index6,
						Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero),
									   FieldId::BattleActorProgressValues),
							0));

					const GameValue Index10 = IntMath::Add(Index8, 1);
					Runtime.SetAt(UpdateDialogCells,
						Index8,
						Runtime.At(Runtime.Field(
									   Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorAttackValues),
							0));

					const GameValue Index12 = IntMath::Add(Index10, 1);
					Runtime.SetAt(UpdateDialogCells,
						Index10,
						Runtime.At(
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHitValues),
							0));

					const GameValue Index14 = IntMath::Add(Index12, 1);
					Runtime.SetAt(UpdateDialogCells,
						Index12,
						Runtime.Field(
							Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeCategory));

					const GameValue Index16 = IntMath::Add(Index14, 1);
					Runtime.SetAt(UpdateDialogCells,
						Index14,
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorUpgradeIndex));

					const GameValue Index18 = IntMath::Add(Index16, 1);
					Runtime.SetAt(UpdateDialogCells,
						Index16,
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataVariantIndex));

					const GameValue Index20 = IntMath::Add(Index18, 1);
					Runtime.SetAt(UpdateDialogCells,
						Index18,
						Runtime.At(
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth),
							1));

					const GameValue Index22 = IntMath::Add(Index20, 1);
					Runtime.SetAt(UpdateDialogCells,
						Index20,
						Runtime.At(
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy),
							1));

					const GameValue Index24 = IntMath::Add(Index22, 1);
					Runtime.SetAt(UpdateDialogCells,
						Index22,
						Runtime.At(
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHudValues),
							0));

					const GameValue Index26 = IntMath::Add(Index24, 1);
					Runtime.SetAt(UpdateDialogCells,
						Index24,
						Runtime.At(
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::HeroStatsWallet), 0));

					const GameValue Index28 = IntMath::Add(Index26, 1);
					Runtime.SetAt(UpdateDialogCells,
						Index26,
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 0));

					const GameValue Index30 = IntMath::Add(Index28, 1);
					Runtime.SetAt(UpdateDialogCells,
						Index28,
						Runtime.At(Runtime.Field(Self, FieldId::GameSessionPlayerPosition), 1));

					const GameValue Index32 = IntMath::Add(Index30, 1);
					Runtime.SetAt(UpdateDialogCells,
						Index30,
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataFacing));
					const GameValue ActorModels = Runtime.Field(Self, FieldId::ProgressDataActorModels);
					GameValue Index33 = Index32;

					for (GameValue RowIndex2 = 12; RowIndex2 <= 19; RowIndex2 = IntMath::Add(RowIndex2, 1))
					{
						const GameValue Index34 = Index33;
						Index33 = IntMath::Add(Index33, 1);
						Runtime.SetAt(UpdateDialogCells,
							Index34,
							Runtime.At(Runtime.At(Runtime.At(ActorModels, RowIndex2), 1), 0));
					}

					const GameValue MapData = Runtime.Field(Self, FieldId::SessionResourcesMapData);
					GameValue Index35 = Index33;

					for (GameValue RowIndex3 = 0; RowIndex3 < Runtime.Length(MapData);
						RowIndex3 = IntMath::Add(RowIndex3, 1))
					{
						if (Runtime.Length(Runtime.At(MapData, RowIndex3)) > 0)
						{
							GameValue Index34 = 0;

							while (Index34 < Runtime.Length(Runtime.At(MapData, RowIndex3)))
							{
								if (Runtime.Length(Runtime.At(Runtime.At(MapData, RowIndex3), Index34)) > 0)
								{
									GameValue Index36 = 0;

									while (
										Index36 < Runtime.Length(Runtime.At(Runtime.At(MapData, RowIndex3), Index34)))
									{
										const GameValue Index37 = Index35;
										Index35 = IntMath::Add(Index35, 1);
										Runtime.SetAt(UpdateDialogCells,
											Index37,
											Runtime.At(Runtime.At(Runtime.At(MapData, RowIndex3), Index34), Index36));
										Index36 = IntMath::Add(Index36, 1);
									}
								}

								Index34 = IntMath::Add(Index34, 1);
							}
						}
					}

					const GameValue StageEnemies = Runtime.Field(Self, FieldId::SessionResourcesStageEnemies);

					for (GameValue RowIndex4 = 0; RowIndex4 < Runtime.Length(StageEnemies);
						RowIndex4 = IntMath::Add(RowIndex4, 1))
					{
						if (Runtime.Length(Runtime.At(StageEnemies, RowIndex4)) > 0)
						{
							GameValue Index34 = 0;

							while (Index34 < Runtime.Length(Runtime.At(StageEnemies, RowIndex4)))
							{
								const GameValue Index36 = Index35;
								Index35 = IntMath::Add(Index35, 1);
								Runtime.SetAt(UpdateDialogCells,
									Index36,
									Runtime.At(Runtime.At(StageEnemies, RowIndex4), Index34));
								Index34 = IntMath::Add(Index34, 1);
							}
						}
					}

					GameValue Index38 = Index35;

					for (GameValue Index39 = 0;
						Index39 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataStageRecords));
						Index39 = IntMath::Add(Index39, 1))
					{
						GameValue Index34 = 0;

						while (!(Index34 >= Runtime.Length(Runtime.At(
												Runtime.Field(Self, FieldId::ProgressDataStageRecords), Index39))))
						{
							const GameValue Index36 = Index38;
							Index38 = IntMath::Add(Index38, 1);
							Runtime.SetAt(UpdateDialogCells,
								Index36,
								Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataStageRecords), Index39),
									Index34));
							Index34 = IntMath::Add(Index34, 1);
						}
					}

					for (GameValue Index40 = 70; Index40 <= 115; Index40 = IntMath::Add(Index40, 1))
					{
						const GameValue Index34 = Index38;
						Index38 = IntMath::Add(Index38, 1);
						Runtime.SetAt(UpdateDialogCells,
							Index34,
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMapObjects), Index40), 0));
					}

					for (GameValue Index41 = 0;
						Index41 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataDialogEvents));
						Index41 = IntMath::Add(Index41, 1))
					{
						const GameValue Index34 = Index38;
						Index38 = IntMath::Add(Index38, 1);
						Runtime.SetAt(UpdateDialogCells,
							Index34,
							Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataDialogEvents), Index41), 0));
					}

					for (GameValue Index42 = 0;
						Index42 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataPlayTimeValues));
						Index42 = IntMath::Add(Index42, 1))
					{
						const GameValue Index34 = Index38;
						Index38 = IntMath::Add(Index38, 1);
						Runtime.SetAt(UpdateDialogCells,
							Index34,
							Runtime.At(Runtime.Field(Self, FieldId::ProgressDataPlayTimeValues), Index42));
					}

					for (GameValue Index43 = 0;
						Index43 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataRewardThresholds));
						Index43 = IntMath::Add(Index43, 1))
					{
						const GameValue Index34 = Index38;
						Index38 = IntMath::Add(Index38, 1);
						Runtime.SetAt(UpdateDialogCells,
							Index34,
							Runtime.At(Runtime.Field(Self, FieldId::ProgressDataRewardThresholds), Index43));
					}

					for (GameValue Index44 = 0;
						Index44 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataProgressFlags));
						Index44 = IntMath::Add(Index44, 1))
					{
						GameValue Index34 = 0;

						while (!(Index34 >= Runtime.Length(Runtime.At(
												Runtime.Field(Self, FieldId::ProgressDataProgressFlags), Index44))))
						{
							const GameValue Index36 = Index38;
							Index38 = IntMath::Add(Index38, 1);
							Runtime.SetAt(UpdateDialogCells,
								Index36,
								Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::ProgressDataProgressFlags), Index44),
									Index34));
							Index34 = IntMath::Add(Index34, 1);
						}
					}

					for (GameValue Index45 = 0;
						Index45 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataRewardClaims));
						Index45 = IntMath::Add(Index45, 1))
					{
						const GameValue Index34 = Index38;
						Index38 = IntMath::Add(Index38, 1);
						Runtime.SetAt(UpdateDialogCells,
							Index34,
							Runtime.At(Runtime.Field(Self, FieldId::ProgressDataRewardClaims), Index45));
					}

					for (GameValue Index46 = 0;
						Index46 < Runtime.Length(Runtime.Field(Self, FieldId::ProgressDataRewardStatus));
						Index46 = IntMath::Add(Index46, 1))
					{
						const GameValue Index34 = Index38;
						Index38 = IntMath::Add(Index38, 1);
						Runtime.SetAt(UpdateDialogCells,
							Index34,
							Runtime.At(Runtime.Field(Self, FieldId::ProgressDataRewardStatus), Index46));
					}

					static_cast<void>(GameSessionLogic::WriteGroupColumnThree(Runtime,
						UpdateDialogCells,
						Index38,
						Runtime.Field(Self, FieldId::SessionTablesEquipmentGroups)));
					GameValue Index47 = 1;
					Runtime.SetAt(Bytes, 0, int8_t(1));

					for (GameValue NumberIndex = 0; NumberIndex < Runtime.Length(UpdateDialogCells);
						NumberIndex = IntMath::Add(NumberIndex, 1))
					{
						const GameValue EncodeNumber =
							DrawingContextLogic::EncodeNumber(Runtime, Runtime.At(UpdateDialogCells, NumberIndex), 4);

						for (GameValue EncodeNumberIndex = 0; EncodeNumberIndex < Runtime.Length(EncodeNumber);
							EncodeNumberIndex = IntMath::Add(EncodeNumberIndex, 1))
						{
							const GameValue Index34 = Index47;
							Index47 = IntMath::Add(Index47, 1);
							Runtime.SetAt(Bytes, Index34, int8_t(Runtime.At(EncodeNumber, EncodeNumberIndex)));
						}
					}

					const GameValue RecordStorage = Runtime.New(Kind::RecordStorage);
					RecordStorageLogic::InitializeRecordStorage(
						Runtime, RecordStorage, Runtime.Field(Self, FieldId::ProgressDataDialogStoreName));

					if (RecordStorageLogic::Count(Runtime, RecordStorage) == 0)
					{
						RecordStorageLogic::Append(Runtime, RecordStorage, Bytes, 0, Runtime.Length(Bytes));
					}
					else
					{
						RecordStorageLogic::Write(Runtime, RecordStorage, 1, Bytes, 0, Runtime.Length(Bytes));
					}

					RecordStorageLogic::Close(Runtime, RecordStorage);
					const GameValue Health2 =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth);
					Runtime.SetAt(Health2,
						0,
						Runtime.At(
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth),
							1));
					const GameValue Energy2 =
						Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy);
					Runtime.SetAt(Energy2,
						0,
						Runtime.At(
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy),
							1));
					break;
				}
				default:
				{
					break;
				}
			}

			const GameValue DefeatStateEntry = Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2);

			if (DefeatStateEntry < Runtime.At(Runtime.Field(Self, FieldId::GameSessionDefeatState), 3))
			{
				return;
			}

			Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
			Runtime.SetField(Self, FieldId::GameSessionDialogState, 1);
			return;
		}
		case 22:
		{
			const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
			Runtime.SetAt(Counters, 64, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters, 64), 1))));

			if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 64) > 0)
			{
				return;
			}

			Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);

			if (Runtime.Field(Self, FieldId::AnimationLibraryStageIndex) != 21 ||
				Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 18) != 0)
			{
				Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 0);
				DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
				DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
				return;
			}

			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 18, 1);
			DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 4);
			DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 21);
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 65, int16_t(220));
			const GameValue Counters2 = Runtime.Field(Self, FieldId::SessionTablesCounters);
			const GameValue DialogText =
				IntMath::Add(Runtime.TextLength(Runtime.Field(Self, FieldId::SessionResourcesDialogText)), 1);
			const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 65);
			Runtime.SetAt(Counters2,
				41,
				int16_t(int16_t(Runtime.Divide(DialogText,
					Runtime.Divide(Counter,
						DrawingContextLogic::CharacterWidth(Runtime,
							Runtime.At(Runtime.Static(Kind::DrawingContext, Shared::DrawingContextFonts), 0)))))));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 42, int16_t(295));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 43, int16_t(25));
			GameSessionLogic::PlayMusic(Runtime, Self, 6, -1);
			return;
		}
		default:
		{
			return;
		}
	}
}

void GameSessionLogic::UpdateStageEvents(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) > 0)
	{
		const GameValue MapObjects4 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);

		switch (int(Runtime.At(
			Runtime.At(MapObjects4, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0)), 1)))
		{
			case 0:
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 0) == 7 &&
					Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 38) > 0)
				{
					const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
					Runtime.SetAt(Counters, 38, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters, 38), 1))));

					if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 38) <= 0)
					{
						Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
						const GameValue ArrowModel = Runtime.Field(Self, FieldId::GameSessionArrowModel);
						const GameValue WorldX =
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
						GameSessionLogic::ConfigureStageObject(Runtime,
							Self,
							ArrowModel,
							5,
							0,
							WorldX,
							Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY),
							1,
							32,
							1,
							0,
							-1,
							1,
							0);
					}
				}

				break;
			}
			case 1:
			{
				break;
			}
			default:
			{
				break;
			}
			case 7:
			{
				if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 0) == 7 &&
					Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 38) > 0)
				{
					const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
					Runtime.SetAt(Counters, 38, int16_t(int16_t(IntMath::Subtract(Runtime.At(Counters, 38), 1))));

					if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 38) <= 0)
					{
						Runtime.SetAt(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0, 0);
					}
				}

				break;
			}
		}
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 0) >= 32 &&
		Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 0) <= 42)
	{
		return;
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) != 0)
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0) <= 0)
		{
			return;
		}

		const GameValue MapObjects4 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);

		if (Runtime.At(Runtime.At(MapObjects4, Runtime.At(Runtime.Field(Self, FieldId::ProgressDataMessageValues), 0)),
				3) < 57)
		{
			return;
		}
	}

	if (Runtime.Field(Self, FieldId::SessionTablesEventValues) == 0 ||
		Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEventValues)) <= 0)
	{
		if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 0) == 7 &&
			Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22) >= 0)
		{
			const GameValue AttackPatterns = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
			const GameValue StageIndexEntry =
				Runtime.At(AttackPatterns, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

			if (Runtime.At(Runtime.At(Runtime.At(StageIndexEntry,
										  Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
							   1),
					1) == 15)
			{
				const GameValue AttackPatterns2 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
				const GameValue StageIndexEntry2 =
					Runtime.At(AttackPatterns2, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

				if (Runtime.At(Runtime.At(Runtime.At(StageIndexEntry2,
											  Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
								   1),
						6) == 1 &&
					Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 20) == 0)
				{
					Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 16, int16_t(46));
					DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 37);
					Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
					Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 20, 1);

					if (Runtime.Field(Self, FieldId::GameSessionMapDecorations) == 0)
					{
						return;
					}

					if (Runtime.Length(Runtime.Field(Self, FieldId::GameSessionMapDecorations)) <= 0)
					{
						return;
					}

					for (GameValue RowIndex = 0;
						RowIndex < Runtime.Length(Runtime.Field(Self, FieldId::GameSessionMapDecorations));
						RowIndex = IntMath::Add(RowIndex, 1))
					{
						if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex) != 0 &&
							Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex),
								FieldId::StageDataModelIndex) == 41 &&
							Runtime.Field(Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex),
								FieldId::StageDataLayerVisible) == 0)
						{
							Runtime.SetField(
								Runtime.At(Runtime.Field(Self, FieldId::GameSessionMapDecorations), RowIndex),
								FieldId::StageDataLayerVisible,
								1);
						}
					}

					return;
				}
			}
		}

		if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 0) != 7)
		{
			return;
		}

		if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22) < 0)
		{
			return;
		}

		const GameValue AttackPatterns3 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
		const GameValue StageIndexEntry3 =
			Runtime.At(AttackPatterns3, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

		if (Runtime.At(Runtime.At(Runtime.At(StageIndexEntry3,
									  Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
						   1),
				1) != 18)
		{
			return;
		}

		const GameValue AttackPatterns4 = Runtime.Field(Self, FieldId::SessionTablesAttackPatterns);
		const GameValue StageIndexEntry4 =
			Runtime.At(AttackPatterns4, Runtime.Field(Self, FieldId::AnimationLibraryStageIndex));

		if (Runtime.At(Runtime.At(Runtime.At(StageIndexEntry4,
									  Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 22)),
						   1),
				6) != 1)
		{
			return;
		}

		if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 21) != 0)
		{
			return;
		}

		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 16, int16_t(47));
		DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 37);
		Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionDefeatState), 2, 0);
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesEquipmentValues), 21, 1);
		return;
	}

	while (Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEventValues)) > 0)
	{
		const GameValue MapObjects4 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);

		if (Runtime.At(
				Runtime.At(MapObjects4, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEventValues), 0)), 0) != 0)
		{
			break;
		}
		else
		{
			const GameValue EventValues = Runtime.Field(Self, FieldId::SessionTablesEventValues);
			Runtime.SetField(Self,
				FieldId::SessionTablesEventValues,
				GameSessionLogic::InsertNumber(Runtime,
					Self,
					EventValues,
					Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEventValues), 0),
					0,
					0));
		}
	}

	const GameValue Count = Runtime.Length(Runtime.Field(Self, FieldId::SessionTablesEventValues)) > 0;

	if (Count == 0)
	{
		return;
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::GameSessionMode), 0) != 27)
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::GameSessionOverlayTimers), 0, 0);
	}

	const GameValue MapObjects = Runtime.Field(Self, FieldId::ProgressDataMapObjects);

	if (Runtime.At(Runtime.At(MapObjects, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEventValues), 0)), 0) >
		0)
	{
		const GameValue MapObjects4 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);
		const GameValue EventValueEntry =
			Runtime.At(MapObjects4, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEventValues), 0));
		Runtime.SetAt(EventValueEntry, 0, int8_t(int8_t(IntMath::Subtract(Runtime.At(EventValueEntry, 0), 1))));
	}

	const GameValue MapObjects2 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);

	const int EventCode = int(
		Runtime.At(Runtime.At(MapObjects2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEventValues), 0)), 1));

	if (EventCode == 2 || EventCode == 3 || EventCode == 4 || EventCode == 5 || EventCode == 6)
	{
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(1));
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 43, int16_t(0));
		const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
		const GameValue MenuText = Runtime.Field(Self, FieldId::SessionResourcesMenuText);
		const GameValue MapObjects4 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);
		const GameValue MenuTextEntry = Runtime.At(MenuText,
			IntMath::Add(
				IntMath::Subtract(Runtime.At(Runtime.At(MapObjects4,
												 Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEventValues), 0)),
									  1),
					2),
				4));
		const GameValue MapObjects3 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);
		const GameValue EventValueEntry3 = Runtime.At(MenuTextEntry,
			Runtime.At(
				Runtime.At(MapObjects3, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEventValues), 0)), 2));
		const GameValue CounterEntry = IntMath::Add(
			Runtime.TextLength(Runtime.At(
				Runtime.At(EventValueEntry3, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 43)), 0)),
			1);
		Runtime.SetAt(Counters,
			40,
			int16_t(int16_t(Runtime.Divide(CounterEntry,
				Runtime.Divide(220,
					DrawingContextLogic::CharacterWidth(
						Runtime, Runtime.At(Runtime.Static(Kind::DrawingContext, Shared::DrawingContextFonts), 0)))))));
		Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 47, int16_t(0));
		GameSessionLogic::ConfigureStageMarker(Runtime, Self);
		const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
		const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
		GameSessionLogic::ConfigureStageObject(Runtime,
			Self,
			InventoryObject,
			9,
			9,
			Counter,
			Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
			1,
			27,
			1,
			1,
			-1,
			2,
			1);
	}
	else
	{
		switch (EventCode)
		{
			case 0:
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 40, int16_t(1));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 38, int16_t(100));
				const GameValue ArrowModel = Runtime.Field(Self, FieldId::GameSessionArrowModel);
				const GameValue EventValueEntry2 =
					IntMath::Subtract(Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEventValues), 0), 12);
				const GameValue WorldX =
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldX);
				GameSessionLogic::ConfigureStageObject(Runtime,
					Self,
					ArrowModel,
					5,
					EventValueEntry2,
					WorldX,
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::StageDataWorldY),
					1,
					32,
					1,
					1,
					-1,
					1,
					0);
				break;
			}
			case 1:
			{
				Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 1);
				DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
				DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(1));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 43, int16_t(0));
				const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
				const GameValue MenuTextEntry = Runtime.At(Runtime.Field(Self, FieldId::SessionResourcesMenuText), 2);
				const GameValue MapObjects4 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);
				const GameValue EventValueEntry3 = Runtime.At(MenuTextEntry,
					Runtime.At(
						Runtime.At(MapObjects4, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEventValues), 0)),
						2));
				const GameValue CounterEntry = IntMath::Add(
					Runtime.TextLength(
						Runtime.At(Runtime.At(EventValueEntry3,
									   Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 43)),
							0)),
					1);
				Runtime.SetAt(Counters,
					40,
					int16_t(int16_t(Runtime.Divide(CounterEntry,
						Runtime.Divide(220,
							DrawingContextLogic::CharacterWidth(Runtime,
								Runtime.At(Runtime.Static(Kind::DrawingContext, Shared::DrawingContextFonts), 0)))))));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 47, int16_t(0));
				GameSessionLogic::ConfigureStageMarker(Runtime, Self);
				const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
				const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
				GameSessionLogic::ConfigureStageObject(Runtime,
					Self,
					InventoryObject,
					9,
					9,
					Counter,
					Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
					1,
					27,
					1,
					1,
					-1,
					2,
					1);
				break;
			}
			case 7:
			{
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 40, int16_t(1));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 38, int16_t(20));
				break;
			}
			case 8:
			{
				Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 1);
				DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
				DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(1));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 43, int16_t(0));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 40, int16_t(1));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 47, int16_t(0));
				GameSessionLogic::ConfigureStageMarker(Runtime, Self);
				const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
				const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
				GameSessionLogic::ConfigureStageObject(Runtime,
					Self,
					InventoryObject,
					9,
					9,
					Counter,
					Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
					1,
					27,
					1,
					1,
					-1,
					2,
					1);
				break;
			}
			case 9:
			{
				Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 1);
				DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
				DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 47, int16_t(1));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(1));
				break;
			}
			case 11:
			{
				GameSessionLogic::ResetMenus(Runtime, Self);
				Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 1);
				DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
				DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 22);
				break;
			}
			case 12:
			{
				GameSessionLogic::ConfigureStageMarker(Runtime, Self);
				GameSessionLogic::ResetMenus(Runtime, Self);
				Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 1);
				DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 23);
				break;
			}
			case 13:
			{
				GameSessionLogic::ConfigureStageMarker(Runtime, Self);
				GameSessionLogic::ResetMenus(Runtime, Self);
				Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 1);
				DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 24);
				break;
			}
			case 15:
			{
				Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 1);
				DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
				DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(1));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 43, int16_t(0));
				const GameValue Counters = Runtime.Field(Self, FieldId::SessionTablesCounters);
				const GameValue MenuTextEntry = Runtime.At(Runtime.Field(Self, FieldId::SessionResourcesMenuText), 3);
				const GameValue MapObjects4 = Runtime.Field(Self, FieldId::ProgressDataMapObjects);
				const GameValue EventValueEntry3 = Runtime.At(MenuTextEntry,
					Runtime.At(
						Runtime.At(MapObjects4, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEventValues), 0)),
						2));
				const GameValue CounterEntry = IntMath::Add(
					Runtime.TextLength(
						Runtime.At(Runtime.At(EventValueEntry3,
									   Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 43)),
							0)),
					1);
				Runtime.SetAt(Counters,
					40,
					int16_t(int16_t(Runtime.Divide(CounterEntry,
						Runtime.Divide(220,
							DrawingContextLogic::CharacterWidth(Runtime,
								Runtime.At(Runtime.Static(Kind::DrawingContext, Shared::DrawingContextFonts), 0)))))));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 47, int16_t(0));
				GameSessionLogic::ConfigureStageMarker(Runtime, Self);
				const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
				const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
				GameSessionLogic::ConfigureStageObject(Runtime,
					Self,
					InventoryObject,
					9,
					9,
					Counter,
					Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
					1,
					27,
					1,
					1,
					-1,
					2,
					1);
				break;
			}
			case 16:
			{
				Runtime.SetField(Self, FieldId::GameSessionMenuOpen, 1);
				DrawingContextLogic::PushState(Runtime, Runtime.Field(Self, FieldId::GameSessionMode), 7);
				DrawingContextLogic::PushByteState(Runtime, Runtime.Field(Self, FieldId::GameSessionScreen), 0);
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 44, int16_t(1));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 43, int16_t(0));
				Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 47, int16_t(0));
				GameSessionLogic::ConfigureStageMarker(Runtime, Self);
				const GameValue InventoryObject = Runtime.Field(Self, FieldId::GameSessionInventoryObject);
				const GameValue Counter = Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 13);
				GameSessionLogic::ConfigureStageObject(Runtime,
					Self,
					InventoryObject,
					9,
					9,
					Counter,
					Runtime.At(Runtime.Field(Self, FieldId::SessionTablesCounters), 14),
					1,
					27,
					1,
					1,
					-1,
					2,
					1);
				break;
			}
			default:
			{
				break;
			}
		}
	}

	GameSessionLogic::ClearKeys(Runtime, Self);
	const GameValue MessageValues = Runtime.Field(Self, FieldId::ProgressDataMessageValues);
	Runtime.SetAt(MessageValues, 0, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEventValues), 0));
	const GameValue EventValues2 = Runtime.Field(Self, FieldId::SessionTablesEventValues);
	Runtime.SetField(Self,
		FieldId::SessionTablesEventValues,
		GameSessionLogic::InsertNumber(
			Runtime, Self, EventValues2, Runtime.At(Runtime.Field(Self, FieldId::SessionTablesEventValues), 0), 0, 0));
	GameSessionLogic::ConfigureStageMarker(Runtime, Self);
}

void GameSessionLogic::UseItem(Engine& Runtime, GameValue Self, GameValue Index)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), Index) <= 0)
	{
		return;
	}

	switch (int(Index))
	{
		case 12:
		{
			const GameValue Health =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth);
			Runtime.SetAt(Health, 0, IntMath::Add(Runtime.At(Health, 0), 100));
			const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
			Runtime.SetAt(Inventory, Index, IntMath::Subtract(Runtime.At(Inventory, Index), 1));
			break;
		}
		case 13:
		{
			const GameValue Health =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth);
			Runtime.SetAt(Health, 0, IntMath::Add(Runtime.At(Health, 0), 300));
			const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
			Runtime.SetAt(Inventory, Index, IntMath::Subtract(Runtime.At(Inventory, Index), 1));
			break;
		}
		case 14:
		{
			const GameValue Health =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth);
			Runtime.SetAt(Health, 0, IntMath::Add(Runtime.At(Health, 0), 600));
			const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
			Runtime.SetAt(Inventory, Index, IntMath::Subtract(Runtime.At(Inventory, Index), 1));
			break;
		}
		case 15:
		{
			const GameValue Energy =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy);
			Runtime.SetAt(Energy, 0, IntMath::Add(Runtime.At(Energy, 0), 200));
			const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
			Runtime.SetAt(Inventory, Index, IntMath::Subtract(Runtime.At(Inventory, Index), 1));
			break;
		}
		case 16:
		{
			const GameValue Energy =
				Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy);
			Runtime.SetAt(Energy,
				0,
				Runtime.At(
					Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy), 1));
			Runtime.SetAt(Runtime.Field(Self, FieldId::SessionTablesCounters), 6, int16_t(375));
			const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
			Runtime.SetAt(Inventory, Index, IntMath::Subtract(Runtime.At(Inventory, Index), 1));
			break;
		}
		case 17:
		{
			const GameValue Inventory = Runtime.Field(Self, FieldId::SessionTablesInventory);
			Runtime.SetAt(Inventory, Index, IntMath::Subtract(Runtime.At(Inventory, Index), 1));
			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue HeroEntry =
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth), 0);

	if (HeroEntry >
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth), 1))
	{
		const GameValue Health =
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth);
		Runtime.SetAt(Health,
			0,
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorHealth), 1));
	}

	const GameValue HeroEntry2 =
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy), 0);

	if (HeroEntry2 >
		Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy), 1))
	{
		const GameValue Energy =
			Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy);
		Runtime.SetAt(Energy,
			0,
			Runtime.At(Runtime.Field(Runtime.Field(Self, FieldId::GameSessionHero), FieldId::BattleActorEnergy), 1));
	}

	if (Runtime.At(Runtime.Field(Self, FieldId::SessionTablesInventory), Index) != 0)
	{
		return;
	}

	Runtime.SetField(Self,
		FieldId::SessionTablesItemChanges,
		GameSessionLogic::InsertByte(
			Runtime, Self, Runtime.Field(Self, FieldId::SessionTablesItemChanges), Index, 0, 0));
}
