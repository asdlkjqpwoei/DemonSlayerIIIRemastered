#include "Logic.h"
#include "SessionInput.h"
#include "IntegerMath.h"
#include <algorithm>
#include <array>

void SessionInput::Attack()
{
	bool Pressed = Held('5') || Held(-5);
	GameValue State = ActorState();

	if (State == 12 || State == 19)
	{
		SetCounter(56, Pressed);
	}

	SetCounter(57, Pressed);

	if (!Pressed)
	{
		return;
	}

	// Interaction prompts consume the attack before it reaches the combo state.
	if (Counter(37) == 1 || Counter(28) == 1 || Counter(49) == 1)
	{
		Release('5');
		Release(-5);

		if (Counter(37) == 1)
		{
			TriggerEvent(27);
		}
		else if (Counter(28) == 1)
		{
			TriggerEvent(29);
		}
		else
		{
			Interact();
		}

		return;
	}

	constexpr std::array<int, 10> Ready = {0, 1, 2, 3, 7, 8, 9, 10, 14, 17};

	if (std::ranges::find(Ready, State) != Ready.end())
	{
		ChangeAction(Flag(5) ? 11 : 16);
		Runtime.SetField(Hero(), FieldId::StageDataRestartAction, 1);
	}
	else if (Flag(5) && (State == 12 || State == 19))
	{
		ChangeAction(State == 12 ? 18 : 20);
	}
}

void SessionInput::ChangeAction(int Action)
{
	GameSessionLogic::SetActorState(Runtime, Hero(), Action, 0);
}

void SessionInput::CompleteUpgrade()
{
	ClearKeys();
	GameSessionLogic::ResetMenus(Runtime, Session);
	GameSessionLogic::ConfigureStageMarker(Runtime, Session);
	GameCanvasLogic::LayoutMenuText(Runtime, Field(FieldId::GameSessionCanvas));
	SetLayer(1);
	SetField(FieldId::GameSessionDialogState, 0);
	GameValue Rank = Runtime.Field(Hero(), FieldId::BattleActorUpgradeIndex);

	if (Rank >= 2 && Rank <= 4)
	{
		GameValue Equipment = Runtime.Field(Hero(), FieldId::BattleActorUpgradeCategory);
		GameValue Record = Runtime.At(Field(FieldId::SessionTablesUpgradeRows), Equipment);
		Runtime.SetAt(Record, Rank * 2 - 1, 0);
		GameValue InitialChoices = Runtime.At(Runtime.At(Field(FieldId::GameSessionMenuSelections), 0), 0);
		Runtime.SetAt(InitialChoices, 0, Rank - 2);
		Runtime.SetAt(InitialChoices, 1, Rank - 2);
		Runtime.SetAt(InitialChoices, 2, 0);
	}

	SetCounter(32, 0);
	GameSessionLogic::StopMusic(Runtime, Session);
	SetField(FieldId::GameSessionMenuOpen, 1);
	ChangeMode(4);
	ChangeScreen(28);
}

void SessionInput::DismissMessage(GameValue Screen)
{
	ClearKeys();
	ResumePlay();
	Runtime.SetAt(Field(FieldId::ProgressDataMessageValues), 0, 0);
	GameValue Enemies = Field(FieldId::GameSessionEnemies);

	if (Screen != 25 || !Enemies)
	{
		return;
	}

	GameValue Model = Runtime.Field(Runtime.At(Enemies, 0), FieldId::StageDataModelIndex);

	if (Model >= 14 && Model <= 16)
	{
		constexpr int Events[] = {8, 10, 15};
		GameValue Record = Runtime.At(Field(FieldId::ProgressDataProgressFlags), Events[Model - 14]);

		if (!Runtime.At(Record, 1))
		{
			TriggerEvent(127);
		}
	}
}

void SessionInput::HandleAdventure()
{
	GameValue Screen = Runtime.At(Field(FieldId::GameSessionScreen), 0);

	if (Screen == 23 || Screen == 25)
	{
		if (Confirm() || Held(-7))
		{
			DismissMessage(Screen);
		}
	}
	else
	{
		switch (Screen)
		{
			case 0:
			{
				if (Counter(58))
				{
					return;
				}

				HandleShortcuts();

				if (!Field(FieldId::GameSessionMenuOpen) && !Flag(9))
				{
					UseSkill();
					Attack();
					HandleMovement();
				}

				break;
			}
			case 2:
			{
				HandlePauseMenu();
				break;
			}
			case 13:
			{
				GameSessionLogic::HandleMap(Runtime, Session);
				break;
			}
			case 19:
			{
				HandleDefeat();
				break;
			}
			case 24:
			{
				if (Confirm() || Held(-7))
				{
					CompleteUpgrade();
				}

				break;
			}
		}
	}
}

void SessionInput::HandleDefeat()
{
	GameValue State = Field(FieldId::GameSessionDialogState);

	if (State == 0)
	{
		if (Confirm())
		{
			ClearKeys();
			SetField(FieldId::GameSessionMenuOpen, 0);
			ChangeMode(32);
			Runtime.SetAt(Field(FieldId::GameSessionDefeatState), 2, 0);
			GameSessionLogic::StopMusic(Runtime, Session);
		}

		if (Held(-7))
		{
			ClearKeys();
			GameSessionLogic::BeginScreenTransition(Runtime, Session);
		}

		return;
	}

	if (State != 1)
	{
		return;
	}

	if (Confirm())
	{
		ClearKeys();
		GameValue Inventory = Field(FieldId::SessionTablesInventory);
		Runtime.SetAt(Inventory, 8, IntMath::Subtract(Runtime.At(Inventory, 8), 1));
		GameValue Health = Runtime.Field(Hero(), FieldId::BattleActorHealth);
		GameValue Energy = Runtime.Field(Hero(), FieldId::BattleActorEnergy);
		Runtime.SetAt(Health, 0, Runtime.At(Health, 1));
		Runtime.SetAt(Energy, 0, Runtime.At(Energy, 1));
		SetFlag(1, false);
		Runtime.SetField(Hero(), FieldId::StageDataRestartAction, 1);
		ChangeAction(0);
		Runtime.SetAt(Field(FieldId::SessionTablesDefeatOptions), 0, 10);
		GameValue Facing = Runtime.Field(Hero(), FieldId::StageDataFacing);
		OrderedCall(GameSessionLogic::ConfigureStageObject,
			Runtime,
			{Session, Hero(), 19, Counter(90) == 1 ? 81 : 80, 0, 0, Facing, 26, 1, 1, -1, 1, 0});
		Runtime.SetAt(Runtime.Field(Hero(), FieldId::BattleActorCombatValues), 0, 2);
		ResumePlay();
		PlayTrack(1);
	}

	if (Held(-7))
	{
		SetField(FieldId::GameSessionDialogState, 0);
		Release(-7);
		GameValue Status = Runtime.At(Field(FieldId::SessionTablesRewardRows), 0);

		if (Runtime.At(Status, 3) >= Runtime.At(Status, 2))
		{
			GameSessionLogic::GrantBonus(Runtime, Session, 3);
		}
	}
}

void SessionInput::HandleMovement()
{
	if (Held('2') || Held(-1))
	{
		Release('2');
		Release(-1);
		Jump(false);
	}

	if (Held('1') || Held('3'))
	{
		Jump(true);
		GameValue Direction = Runtime.Field(Hero(), FieldId::StageDataMovementState);
		Runtime.SetField(Hero(), FieldId::StageDataMovementState, (Direction & 3) | (Held('3') ? 8 : 4));
		Release('1');
		Release('3');
	}

	if (Held(-2) || Held('8'))
	{
		SetFlag(16, true);
		Release(-2);
		Release('8');
	}

	if (ActorState() == 15 && Flag(5))
	{
		return;
	}

	bool Left = Held('4') || Held(-3);

	if (Left || Held('6') || Held(-4))
	{
		GameValue Direction = Runtime.Field(Hero(), FieldId::StageDataHitState);
		Runtime.SetField(Hero(), FieldId::StageDataHitState, (Direction & 3) | (Left ? 4 : 8));

		if (Flag(14))
		{
			SetFlag(14, false);
		}
	}
}

void SessionInput::HandlePauseMenu()
{
	GameSessionLogic::NavigateMenu(Runtime, Session);

	if (Confirm())
	{
		GameValue Command = Runtime.At(Field(FieldId::SessionTablesPauseChoices), Selection(int(Layer())));

		switch (Command)
		{
			case 2:
			{
				GameSessionLogic::StopMusic(Runtime, Session);
				SetCounter(66, 0);
				SetCounter(67, 2);
				GameSessionLogic::ConfigureStageMarker(Runtime, Session);
				ChangeMode(4);
				ChangeScreen(4);
				break;
			}
			case 6:
			{
				GameSessionLogic::StopMusic(Runtime, Session);
				ChangeMode(4);
				ChangeScreen(3);
				break;
			}
			case 20:
			{
				GameSessionLogic::BeginScreenTransition(Runtime, Session);
				break;
			}
			case 26:
			{
				ChangeScreen(0);
				PlayTrack(0);
				SetField(FieldId::GameSessionMenuOpen, 0);
				break;
			}
			case 30:
			{
				PlayTrack(0);
				SetField(FieldId::GameSessionMenuOpen, 1);
				ChangeMode(7);
				ChangeScreen(13);
				GameSessionLogic::ConfigureStageMarker(Runtime, Session);
				LocatePlayer();
				break;
			}
			case 31:
			{
				GameValue Status = Runtime.At(Field(FieldId::SessionTablesRewardRows), 0);

				if (Runtime.At(Status, 3) >= Runtime.At(Status, 2))
				{
					GameSessionLogic::GrantBonus(Runtime, Session, 0);
				}

				break;
			}
			case 33:
			{
				if (Runtime.At(Field(FieldId::SessionTablesInventory), 0) == 1)
				{
					GameSessionLogic::OpenMenuPage(Runtime, Session);
				}

				break;
			}
		}

		ClearKeys();
	}

	if (Back())
	{
		ChangeScreen(0);
		PlayTrack(0);
		SetField(FieldId::GameSessionMenuOpen, 0);
		ClearKeys();
	}
}

void SessionInput::HandleShortcuts()
{
	if (Held(-6))
	{
		Release(-6);
		GameSessionLogic::ConfigureMapObject(Runtime, Session);
		SetField(FieldId::GameSessionMenuOpen, 1);
		ChangeScreen(2);
		GameSessionLogic::ConfigureStageMarker(Runtime, Session);
		GameSessionLogic::ResetMenus(Runtime, Session);
		GameSessionLogic::StopMusic(Runtime, Session);
		Runtime.SetAt(Runtime.At(Runtime.At(Field(FieldId::GameSessionMenuSelections), 0), 0), 0, 4);
	}

	if (Held('0'))
	{
		Release('0');
		GameSessionLogic::ConfigureStageMarker(Runtime, Session);
		LocatePlayer();
		GameSessionLogic::ConfigureMapObject(Runtime, Session);
		SetField(FieldId::GameSessionMenuOpen, 1);
		ChangeMode(7);
		ChangeScreen(13);
	}

	if (Held(-7))
	{
		Release(-7);
		GameSessionLogic::ConfigureMapObject(Runtime, Session);
		GameSessionLogic::StopMusic(Runtime, Session);
		GameSessionLogic::ResetMenus(Runtime, Session);
		GameSessionLogic::ConfigureStageMarker(Runtime, Session);
		SetField(FieldId::GameSessionMenuOpen, 1);
		ChangeMode(4);
		ChangeScreen(11);
		Runtime.SetAt(Field(FieldId::GameSessionOverlayTimers), 0, 0);
	}

	if (Runtime.At(Field(FieldId::SessionTablesInventory), 0) == 1 && Held('*'))
	{
		Release('*');
		GameSessionLogic::OpenMenuPage(Runtime, Session);
	}

	if (Held('#'))
	{
		Release('#');
		GameValue Status = Runtime.At(Field(FieldId::SessionTablesRewardRows), 0);

		if (Runtime.At(Status, 3) >= Runtime.At(Status, 2))
		{
			GameSessionLogic::GrantBonus(Runtime, Session, 0);
		}
	}
}

void SessionInput::Interact()
{
	GameValue Region = Field(FieldId::AnimationLibraryStageIndex);

	if (Region == 1)
	{
		GameValue Status = Runtime.At(Field(FieldId::SessionTablesRewardRows), 0);

		if (Runtime.At(Status, 2) > Runtime.At(Status, 3))
		{
			GameSessionLogic::GrantBonus(Runtime, Session, 0);
			return;
		}
	}

	GameValue Target = Runtime.At(Field(FieldId::ProgressDataStageSelection), 0);
	GameValue Records = Field(FieldId::ProgressDataProgressFlags);
	GameValue Record = Runtime.At(Records, Target);

	if (!Runtime.At(Record, 0))
	{
		TriggerEvent(!Runtime.At(Record, 1) ? 48 + Target : 31);
		return;
	}

	if (Target == 2 && Counter(97) == 1)
	{
		SetCounter(97, 0);
	}

	if (Target == 1)
	{
		constexpr int Destinations[] = {
			-1, -1, 3, -1, 5, 7, -1, -1, 9, -1, 11, -1, 13, -1, -1, 16, -1, 18, -1, -1, 21, -1};

		if (Region >= 0 && Region < 22)
		{
			int Destination = Destinations[Region];

			if (Destination >= 0 && !Runtime.At(Runtime.At(Records, Destination), 1))
			{
				GameValue Route = Runtime.At(Runtime.At(Field(FieldId::SessionTablesInteractionData), 1), Region);

				if (Field(FieldId::AnimationLibraryLocationIndex) == Runtime.At(Route, Runtime.Length(Route) - 1))
				{
					TriggerEvent(94 + Destination);
				}
			}
		}

		TriggerEvent(128);
	}
	else if (Target == 6 || Target == 14 || Target == 19)
	{
		GameValue Cost = Target == 6 ? 1000 : Target == 14 ? 10000 : 30000;
		Runtime.SetAt(Runtime.Field(Hero(), FieldId::HeroStatsWallet), 1, Cost);
		TriggerEvent(160);
	}
	else
	{
		TriggerEvent(129);
	}
}

void SessionInput::Jump(bool Diagonal)
{
	GameValue State = ActorState();
	bool Airborne = Flag(4);
	bool CanRepeat = !Flag(6) || Field(FieldId::AnimationLibraryStageVariant) == 2;

	if (Airborne && CanRepeat && (State == 8 || State == 9 || (!Diagonal && State == 14)))
	{
		SetFlag(14, Diagonal);
		SetFlag(6, true);
		OrderedCall(BattleActorLogic::ReadActorStats,
			Runtime,
			{Hero(), Field(FieldId::SessionTablesActorStats), Counter(90), 0, 0});

		// The vertical jump updates the animation first. The diagonal jump sets its action first.
		if (Diagonal)
		{
			ChangeAction(14);
			GameSessionLogic::SetObjectAction(Runtime, Session, Hero(), 14, 0);
			Runtime.SetField(Hero(), FieldId::StageDataRestartAction, 1);
		}
		else
		{
			Runtime.SetField(
				Hero(), FieldId::StageDataHitState, int16_t(Runtime.Field(Hero(), FieldId::StageDataHitState) | 1));
			Runtime.SetField(Hero(), FieldId::StageDataRestartAction, 1);
			GameSessionLogic::SetObjectAction(Runtime, Session, Hero(), 14, 0);
			ChangeAction(14);
		}

		return;
	}

	if (Airborne || !Flag(5) || Flag(9))
	{
		return;
	}

	constexpr std::array<int, 7> Common = {0, 1, 2, 3, 10, 15, 17};
	constexpr std::array<int, 6> Vertical = {7, 11, 12, 13, 18, 19};

	if (std::ranges::find(Common, State) == Common.end() &&
		(Diagonal || std::ranges::find(Vertical, State) == Vertical.end()))
	{
		return;
	}

	Runtime.SetField(
		Hero(), FieldId::StageDataHitState, int16_t(Runtime.Field(Hero(), FieldId::StageDataHitState) | 1));
	SetFlag(4, true);
	SetFlag(5, false);

	if (Diagonal)
	{
		SetFlag(14, true);
	}

	OrderedCall(BattleActorLogic::ReadActorStats,
		Runtime,
		{Hero(), Field(FieldId::SessionTablesActorStats), Counter(90), 0, 0});

	if (!Diagonal)
	{
		Runtime.SetField(Hero(), FieldId::StageDataRestartAction, 1);
	}

	ChangeAction(8);
	GameSessionLogic::SetObjectAction(Runtime, Session, Hero(), 9, 1);

	if (Diagonal)
	{
		Runtime.SetField(Hero(), FieldId::StageDataRestartAction, 1);
	}
}

void SessionInput::LocatePlayer()
{
	GameValue Position = Field(FieldId::GameSessionPlayerPosition);
	GameValue Region = Field(FieldId::AnimationLibraryStageIndex);
	GameValue Offset = Runtime.At(Field(FieldId::ProgressDataPlayerLocations), Region);
	GameValue Room = Field(FieldId::AnimationLibraryLocationIndex) * 4;
	SetCounter(17, Runtime.At(Position, 0) / 240 + Runtime.At(Offset, Room + 1));
	SetCounter(18, Runtime.At(Position, 1) / 320 + Runtime.At(Offset, Room + 2));
}

void SessionInput::UseSkill()
{
	if (!Held('9') && !Held('7'))
	{
		return;
	}

	constexpr std::array<int, 9> Ready = {0, 1, 2, 3, 7, 10, 12, 17, 19};

	if (std::ranges::find(Ready, ActorState()) == Ready.end() || Counter(6) < 0)
	{
		return;
	}

	GameValue Variant = Runtime.Field(Hero(), FieldId::StageDataVariantIndex);
	GameValue Skill = Runtime.At(Field(FieldId::ProgressDataHeroAttributes), Variant);

	if (Counter(6) == 0)
	{
		GameValue Energy = Runtime.Field(Hero(), FieldId::BattleActorEnergy);
		GameValue Cost = GameSessionLogic::TierPercent(Runtime, Runtime.At(Skill, 12));

		if (Runtime.At(Energy, 0) < Cost)
		{
			return;
		}

		if (Field(FieldId::AnimationLibraryStageIndex))
		{
			Runtime.SetAt(Energy, 0, IntMath::Subtract(Runtime.At(Energy, 0), Cost));
		}
	}

	switch (Runtime.At(Skill, 4))
	{
		case 0:
		{
			ChangeAction(13);
			break;
		}
		case 1:
		{
			Release('7');
			Release('9');
			ChangeAction(22);
			break;
		}
		case 2:
		{
			ChangeAction(23);
			break;
		}
	}
}
