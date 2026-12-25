#include "Logic.h"
#include "SessionInput.h"
#include "Symbols.h"
#include "IntegerMath.h"

GameValue GameSessionLogic::IsHeld(Engine& Runtime, GameValue Self, GameValue KeyCode)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	GameValue Index = GameSessionLogic::KeyIndex(Runtime, KeyCode);
	GameValue Keys = Runtime.Field(Self, FieldId::GameSessionKeys);
	return Index >= 0 && Runtime.At(Keys, Index) != 0;
}

GameValue GameSessionLogic::KeyIndex(Engine& Runtime, GameValue KeyCode)
{
	Frame Scope(Runtime, Kind::GameSession, __FUNCTION__);
	// Indices match the bit positions used by the combat and inventory update routines.
	static constexpr std::array<int, 21> Keys = {
		-1982, '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', -1, -2, -3, -4, -6, -7, -5, '#', '*', -11};
	std::array<int, 21>::const_iterator Found = std::find(Keys.begin(), Keys.end(), KeyCode);
	return Found == Keys.end() ? -1 : GameValue(Found - Keys.begin());
}

void GameSessionLogic::PressKey(Engine& Runtime, GameValue Session, GameValue KeyCode)
{
	Frame Scope(Runtime, Session, __FUNCTION__);
	Runtime.SetField(Session, FieldId::GameSessionLastKey, KeyCode);
	Runtime.SetField(Session, FieldId::GameSessionKeyTicks, 0);
}

void GameSessionLogic::ProcessInput(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	SessionInput Input(Runtime, Self);
	Input.ProcessFrame();
}

void GameSessionLogic::ReleaseKey(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	Runtime.SetField(Self, FieldId::GameSessionLastKey, 0);
}

void GameSessionLogic::SetKeyState(Engine& Runtime, GameValue Self, GameValue KeyCode, GameValue Pressed)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
	GameValue Index = GameSessionLogic::KeyIndex(Runtime, KeyCode);

	if (Index >= 0)
	{
		GameValue Keys = Runtime.Field(Self, FieldId::GameSessionKeys);
		Runtime.SetAt(Keys, Index, Pressed);
	}
}

SessionInput::SessionInput(Engine& InRuntime, GameValue InSession) : Runtime(InRuntime), Session(InSession)
{
}

void SessionInput::ProcessFrame()
{
	Dispatch();
	// Timers still advance during modal messages, cooldowns and transitions.
	UpdateTimers();
}

GameValue SessionInput::ActorState() const
{
	return Runtime.At(Runtime.Field(Hero(), FieldId::StageDataStateHistory), 0);
}

GameValue SessionInput::Counter(int Index) const
{
	return Runtime.At(Field(FieldId::SessionTablesCounters), Index);
}

GameValue SessionInput::Field(FieldId::Index Id) const
{
	return Runtime.Field(Session, Id);
}

bool SessionInput::Flag(int Index) const
{
	return Runtime.At(Runtime.Field(Hero(), FieldId::BattleActorFlags), Index) != 0;
}

GameValue SessionInput::Hero() const
{
	return Field(FieldId::GameSessionHero);
}

GameValue SessionInput::Layer() const
{
	return Runtime.At(Field(FieldId::GameSessionMenuLayers), Page());
}

GameValue SessionInput::Page() const
{
	return Field(FieldId::GameSessionActivePage);
}

GameValue SessionInput::PageType() const
{
	return Runtime.At(Field(FieldId::SessionTablesMenuPages), Page());
}

GameValue SessionInput::Selection(int Depth) const
{
	GameValue Choices = Runtime.At(Field(FieldId::GameSessionMenuSelections), Page());
	return Runtime.At(Runtime.At(Choices, Depth), 0);
}

void SessionInput::SetCounter(int Index, GameValue Count)
{
	Runtime.SetAt(Field(FieldId::SessionTablesCounters), Index, int16_t(Count));
}

void SessionInput::SetField(FieldId::Index Id, GameValue FieldIndex)
{
	Runtime.SetField(Session, Id, FieldIndex);
}

void SessionInput::SetFlag(int Index, bool Enabled)
{
	Runtime.SetAt(Runtime.Field(Hero(), FieldId::BattleActorFlags), Index, Enabled);
}

void SessionInput::SetLayer(GameValue LayerIndex)
{
	Runtime.SetAt(Field(FieldId::GameSessionMenuLayers), Page(), int8_t(LayerIndex));
}

bool SessionInput::Back() const
{
	return Held(-7) || Held(-11);
}

void SessionInput::ClearKeys()
{
	GameSessionLogic::ClearKeys(Runtime, Session);
}

bool SessionInput::Confirm() const
{
	return Held(-6) || Held(-5) || Held('5');
}

bool SessionInput::Held(GameValue Key) const
{
	return GameSessionLogic::IsHeld(Runtime, Session, Key) == 1;
}

bool SessionInput::HeldAny(std::initializer_list<int> Keys) const
{
	for (int Key : Keys)
	{
		if (Held(Key))
		{
			return true;
		}
	}

	return false;
}

void SessionInput::Release(GameValue Key)
{
	GameSessionLogic::SetKeyState(Runtime, Session, Key, 0);
}

void SessionInput::ChangeMode(GameValue Mode)
{
	DrawingContextLogic::PushState(Runtime, Field(FieldId::GameSessionMode), Mode);
}

void SessionInput::ChangeScreen(GameValue Screen)
{
	DrawingContextLogic::PushByteState(Runtime, Field(FieldId::GameSessionScreen), Screen);
}

void SessionInput::Dispatch()
{
	GameValue Modes = Field(FieldId::GameSessionMode);
	GameValue Mode = Runtime.At(Modes, 0);

	if (Mode == 29)
	{
		if (Held(-7))
		{
			Release(-7);
			Runtime.SetAt(Modes, 0, Field(FieldId::GameSessionReturnMode));
			GameValue Track = Field(FieldId::GameSessionCurrentTrack);

			if (Track >= 0)
			{
				GameSessionLogic::PlayMusic(Runtime, Session, Track, -1);
			}
		}

		return;
	}

	if (Field(FieldId::ProgressDataItemEnabled))
	{
		return;
	}

	if (Counter(44) > 0)
	{
		if (Counter(47) > 0 && !Counter(68))
		{
			GameSessionLogic::HandleStageInput(Runtime, Session);
		}

		return;
	}

	switch (Mode)
	{
		case 4:
		{
			HandleMenu();
			break;
		}
		case 7:
		{
			HandleAdventure();
			break;
		}
		case 27:
		{
			if (Runtime.Field(Field(FieldId::GameSessionStageModel), FieldId::StageDataModelIndex) == 49 &&
				!Counter(74) && Held('0'))
			{
				Release('0');
				GameSessionLogic::BeginScreenTransition(Runtime, Session);
				Runtime.SetAt(Field(FieldId::ProgressDataMessageValues), 0, 0);
			}

			break;
		}
		case 42:
		{
			if (Confirm())
			{
				FinishSoundPrompt(true);
			}

			if (Held(-7))
			{
				FinishSoundPrompt(false);
			}

			break;
		}
	}
}

void SessionInput::FinishSoundPrompt(bool Enable)
{
	ClearKeys();
	(Enable ? GameAudioLogic::RestoreVolume : GameAudioLogic::Mute)(Runtime, 1);
	GameAudioLogic::SaveOptions(Runtime);
	GameValue Intro = Field(FieldId::GameSessionDefeatState);
	Runtime.SetAt(Intro, 0, Runtime.At(Intro, 1));
	GameSessionLogic::LoadAnimationTables(Runtime, Session, 27);
	GameSessionLogic::LoadObjectImages(Runtime, Session, 27);
	GameSessionLogic::PlayMusic(Runtime, Session, 5, -1);
	ChangeMode(27);
	ChangeScreen(0);
	SetField(FieldId::GameSessionMenuOpen, 0);
	SetCounter(74, Counter(34) < 0 ? 1000 : 25);
}

void SessionInput::PlayTrack(int Slot)
{
	GameValue Track = Runtime.At(Runtime.At(Field(FieldId::GameSessionMusicTracks), Slot), 0);
	GameSessionLogic::PlayMusic(Runtime, Session, Track, -1);
}

void SessionInput::RestoreMenu()
{
	ClearKeys();
	ChangeMode(Runtime.At(Field(FieldId::GameSessionMode), 1));
	ChangeScreen(Runtime.At(Field(FieldId::GameSessionScreen), 1));

	if (Runtime.At(Field(FieldId::GameSessionScreen), 0) == 1)
	{
		PlayTrack(0);
	}
}

void SessionInput::ResumePlay()
{
	ChangeMode(7);
	ChangeScreen(0);
	SetField(FieldId::GameSessionMenuOpen, 0);
}

void SessionInput::TriggerEvent(GameValue Event)
{
	GameSessionLogic::TriggerEvent(Runtime, Session, Event);
}

void SessionInput::UpdateTimers()
{
	if (Counter(3) > 0)
	{
		SetCounter(3, Counter(3) - 1);
	}
	else
	{
		GameSessionLogic::UpdateSession(Runtime, Session);
	}

	SetCounter(29, Counter(29) - 1);

	if (Counter(29) <= 0)
	{
		SetField(FieldId::SessionTablesTickMilliseconds, 80);
	}

	GameValue Progress = Field(FieldId::ProgressDataPlayTimeValues);

	if (Runtime.At(Progress, 0) >= Runtime.At(Progress, 2))
	{
		return;
	}

	Runtime.SetAt(Progress, 1, IntMath::Add(Runtime.At(Progress, 1), 1));

	if (Runtime.At(Progress, 1) >= 45000)
	{
		Runtime.SetAt(Progress, 0, IntMath::Add(Runtime.At(Progress, 0), 1));
		Runtime.SetAt(Progress, 1, 0);

		if (Runtime.At(Progress, 0) >= 3)
		{
			TriggerEvent(84);
		}
	}
}
