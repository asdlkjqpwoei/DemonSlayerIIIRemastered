#include "Logic.h"
#include "SessionInput.h"
#include "IntegerMath.h"

void SessionInput::AdjustPage()
{
	if (Held('4') || Held(-3))
	{
		ClearKeys();
		SetCounter(66, Counter(66) - 1);

		if (Counter(66) < 0)
		{
			SetCounter(66, Counter(67) - 1);
		}
	}
	else if (Held(-4) || Held('6'))
	{
		ClearKeys();
		SetCounter(66, Counter(66) + 1);

		if (Counter(66) >= Counter(67))
		{
			SetCounter(66, 0);
		}
	}
}

void SessionInput::HandleCollection()
{
	if (Layer() == 1)
	{
		AdjustPage();
	}

	if (Confirm())
	{
		ClearKeys();

		if (Layer() == 0)
		{
			SetLayer(1);
			SetCounter(66, 0);
			GameValue Entry = Runtime.At(Field(FieldId::SessionTablesCollectionChoices), Selection());
			GameValue Lines = Runtime.Length(Runtime.At(Field(FieldId::SessionTablesHelpText), Entry));
			GameValue PageSize = Field(FieldId::SessionTablesLinesPerPage);
			SetCounter(67, Runtime.Divide(Lines + PageSize - 1, PageSize));
		}
	}
	else if (Back())
	{
		ClearKeys();

		if (Layer() == 0)
		{
			ResumePlay();
			PlayTrack(0);
			SetField(FieldId::SessionTablesHelpText, 0);
		}
		else if (Layer() == 1)
		{
			SetLayer(0);
		}
	}
}

void SessionInput::HandleInventory()
{
	constexpr int EquipmentPage = 22;
	constexpr int ItemsPage = 23;

	if (PageType() == EquipmentPage && Layer() == 0 && Selection() != Counter(46))
	{
		SetCounter(46, Selection());
		GameValue Equipment = Runtime.At(Field(FieldId::SessionTablesEquipmentOrder), Counter(46));
		GameValue Record = Runtime.At(Field(FieldId::SessionTablesUpgradeRows), Equipment);
		SetEquipmentImages(24, Runtime.At(Record, 1));
		OrderedCall(GameSessionLogic::ConfigureStageObject,
			Runtime,
			{Session,
				Field(FieldId::GameSessionInventoryObject),
				11,
				52,
				Counter(13),
				Counter(14),
				1,
				24,
				1,
				1,
				-1,
				2,
				0});
	}

	if (Confirm())
	{
		ClearKeys();

		if (PageType() == EquipmentPage)
		{
			if (Layer() == 0)
			{
				GameValue Equipment = Runtime.At(Field(FieldId::SessionTablesEquipmentOrder), Selection());
				GameValue Record = Runtime.At(Field(FieldId::SessionTablesUpgradeRows), Equipment);

				if (Runtime.At(Record, 0) > 0)
				{
					bool Equipped = Runtime.Field(Hero(), FieldId::BattleActorUpgradeCategory) == Equipment;

					if (!Equipped)
					{
						GameSessionLogic::EquipItem(Runtime, Session, Equipment);
					}

					SetLayer(3);
					SetField(FieldId::GameSessionDialogState, Equipped);
				}
			}
			else if (Layer() == 3)
			{
				SetLayer(0);
				SetField(FieldId::GameSessionDialogState, 0);
			}
		}
		else if (PageType() == ItemsPage)
		{
			switch (Layer())
			{
				case 0:
				{
					InspectItem();
					break;
				}
				case 2:
				{
					UseSelectedItem();
					break;
				}
				case 3:
				{
					SetLayer(0);
					SetField(FieldId::GameSessionDialogState, 0);
					break;
				}
			}
		}
	}

	if (!Back())
	{
		return;
	}

	Release(-7);
	Release(-11);

	switch (Layer())
	{
		case 0:
		{
			ResumePlay();
			PlayTrack(0);
			SetEquipmentImages(0, Runtime.Field(Hero(), FieldId::StageDataVariantIndex));
			break;
		}
		case 1:
		{
			SetLayer(0);
			break;
		}
		case 2:
		{
			if (PageType() == EquipmentPage)
			{
				SetLayer(1);
			}
			else if (PageType() == ItemsPage)
			{
				SetLayer(0);
			}

			break;
		}
	}
}

void SessionInput::HandleMenu()
{
	GameSessionLogic::NavigateMenu(Runtime, Session);

	const GameValue ActiveScreen = Runtime.At(Field(FieldId::GameSessionScreen), 0);

	if (ActiveScreen == 33 || ActiveScreen == 34)
	{
		OrderedCall(GameSessionLogic::HandleRewardInput,
			Runtime,
			{Session, Field(FieldId::GameSessionMenuActions), Field(FieldId::GameSessionLastKey)});
		GameValue Command = Runtime.At(Field(FieldId::GameSessionDialogSelection), 0);

		if (Command >= 40 && Command <= 46)
		{
			OrderedCall(GameSessionLogic::HandleScoreInput,
				Runtime,
				{Session, Field(FieldId::GameSessionLastKey), Field(FieldId::GameSessionMenuState), Command});
		}
	}
	else
	{
		switch (ActiveScreen)
		{
			case 1:
			{
				if (Counter(73) == 1)
				{
					GameValue Entries =
						Field(Counter(34) > 0 ? FieldId::SessionTablesMainChoices : FieldId::SessionTablesMenuChoices);
					GameSessionLogic::HandleDialogInput(Runtime, Session, Entries);
				}

				break;
			}
			case 3:
			{
				if (HeldAny({-3, '4', -4, '6'}))
				{
					bool Increase = !Held(-3) && !Held('4');
					GameAudioLogic::SetTrackEnabled(Runtime, 1, Increase);
					GameAudioLogic::SaveOptions(Runtime);
					ClearKeys();
				}

				if (Back())
				{
					RestoreMenu();
				}

				break;
			}
			case 4:
			{
				AdjustPage();

				if (Back())
				{
					RestoreMenu();
				}

				break;
			}
			case 5:
			{
				if (Field(FieldId::GameSessionLastKey) == -7)
				{
					RestoreMenu();
				}

				break;
			}
			case 11:
			{
				HandleInventory();
				break;
			}
			case 12:
			{
				GameSessionLogic::HandleMenuKeys(Runtime, Session);
				break;
			}
			case 13:
			{
				GameSessionLogic::HandleMap(Runtime, Session);
				break;
			}
			case 21:
			{
				if (Held('0'))
				{
					Release('0');
					ChangeMode(4);
					ChangeScreen(30);
					SetCounter(39, 40);
				}

				break;
			}
			case 28:
			{
				GameSessionLogic::ProcessMenuSelection(Runtime, Session);
				break;
			}
			case 30:
			{
				if (!Counter(39) && Held('0'))
				{
					Release('0');
					ResumePlay();
					GameSessionLogic::ResumeMusic(Runtime, Session);
				}

				break;
			}
			case 31:
			{
				GameSessionLogic::ApplyReward(Runtime, Session);
				break;
			}
			case 32:
			{
				HandleCollection();
				break;
			}
		}
	}
}

void SessionInput::InspectItem()
{
	GameValue Item = Runtime.At(Field(FieldId::SessionTablesItemOrder), Selection());

	if (Item < 12 || Item > 17 || Runtime.At(Field(FieldId::SessionTablesInventory), Item) <= 0)
	{
		return;
	}

	bool Usable = true;

	if (Item <= 15)
	{
		GameValue Pool = Runtime.Field(Hero(), Item == 15 ? FieldId::BattleActorEnergy : FieldId::BattleActorHealth);
		Usable = Runtime.At(Pool, 0) < Runtime.At(Pool, 1);
	}
	else if (Item == 17)
	{
		Usable = Field(FieldId::AnimationLibraryStageIndex) != 0 && Field(FieldId::AnimationLibraryStageGroup) != 1;
	}

	if (Usable)
	{
		SetLayer(2);
	}
	else
	{
		SetLayer(3);
		SetField(FieldId::GameSessionDialogState, 1);
	}
}

void SessionInput::RestoreHero()
{
	constexpr FieldId::Index Tables[] = {FieldId::AnimationLibraryModelFrames,
		FieldId::AnimationLibraryModelFrameGroups,
		FieldId::AnimationLibraryPoseBounds,
		FieldId::AnimationLibraryAnimationGroups,
		FieldId::AnimationLibraryAttackBounds};

	for (FieldId::Index Id : Tables)
	{
		GameValue Table = Field(Id);
		Runtime.SetAt(Table, 0, Runtime.At(Table, 24));
	}

	GameValue Y = Runtime.Field(Hero(), FieldId::StageDataWorldY);
	const GameValue LayerOffset = IntMath::Subtract(Y, DrawingContextLogic::PassThrough(Runtime, 50));
	Runtime.SetField(Hero(), FieldId::StageDataWorldY, LayerOffset);
	SetCounter(90, 0);
	GameValue Animation = Runtime.At(Runtime.Field(Hero(), FieldId::StageDataItemRows), 19);
	Runtime.SetAt(Animation, 1, 80);
}

void SessionInput::SetEquipmentImages(int Sheet, GameValue Variant)
{
	GameValue Images = Runtime.At(Field(FieldId::GameSessionEquipmentImages), Sheet);
	GameValue Slots = Field(FieldId::ProgressDataEquipmentImages);
	GameValue Sources = Runtime.At(Field(FieldId::ProgressDataEquipmentRows), Variant);

	for (GameValue Index = 0; Index < Runtime.Length(Slots); ++Index)
	{
		Runtime.SetAt(Images, Runtime.At(Slots, Index), Runtime.At(Images, Runtime.At(Sources, Index)));
	}
}

void SessionInput::UseSelectedItem()
{
	GameValue Item = Runtime.At(Field(FieldId::SessionTablesItemOrder), Selection());
	GameSessionLogic::UseItem(Runtime, Session, Item);
	GameValue ItemOrderEntry = Runtime.At(Field(FieldId::SessionTablesItemOrder), Selection());

	if (ItemOrderEntry != 17)
	{
		SetLayer(3);
		SetField(FieldId::GameSessionDialogState, 0);
		return;
	}

	SetLayer(0);
	SetField(FieldId::GameSessionDialogState, 0);
	ResumePlay();
	SetField(FieldId::ProgressDataItemEnabled, 1);

	if (Counter(90) == 1)
	{
		RestoreHero();
	}

	GameSessionLogic::SetTransition(Runtime, Session, 2, 16, 2);
	SetField(FieldId::AnimationLibrarySelectedStage, 1);
}
