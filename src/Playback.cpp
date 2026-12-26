#include "Logic.h"
#include "Desktop.h"
#include "Symbols.h"

bool Engine::CanOpenPauseMenu()
{
	const GameValue Session = Canvas ? Field(Canvas, FieldId::GameCanvasSession) : 0;

	if (!Session || !Field(Session, FieldId::GameSessionMode) || !Field(Session, FieldId::GameSessionScreen) ||
		!FinishedIntro())
	{
		return false;
	}

	const GameValue Counters = Field(Session, FieldId::SessionTablesCounters);
	// A modal message uses Back even when the underlying adventure screen is still active.
	return Counters && !At(Counters, 44);
}

bool Engine::FinishedIntro()
{
	GameValue Session = Field(Canvas, FieldId::GameCanvasSession);
	GameValue Mode = Field(Session, FieldId::GameSessionMode);
	GameValue Screen = Field(Session, FieldId::GameSessionScreen);
	return At(Mode, 0) == 7 && At(Screen, 0) == 0;
}

bool Engine::InStory()
{
	if (!Canvas)
	{
		return false;
	}

	GameValue Session = Field(Canvas, FieldId::GameCanvasSession);

	if (!Session)
	{
		return false;
	}

	GameValue Mode = Field(Session, FieldId::GameSessionMode);
	GameValue Page = Field(Session, FieldId::GameSessionScreen);

	if (!Mode || !Page)
	{
		return false;
	}

	bool Narration = At(Mode, 0) == 4 && (At(Page, 0) == 21 || At(Page, 0) == 30);
	return At(Mode, 0) == 27 || Narration;
}

void Engine::Key(int Code, bool Down)
{
	if (Code == FastForward)
	{
		AdvanceHeld = Down;

		if (Down)
		{
			StoryTicks = 0;
		}

		return;
	}

	if (Code == Skip)
	{
		if (Down && InStory())
		{
			SkipStory = true;
			StoryTicks = 0;
		}

		return;
	}

	if (Canvas && Code)
	{
		(Down ? GameCanvasLogic::KeyPressed : GameCanvasLogic::KeyReleased)(*this, Canvas, Code);
	}
}

void Engine::UpdateStory()
{
	if (StoryKey)
	{
		Key(StoryKey, false);
		StoryKey = 0;
	}

	if (!AdvanceHeld && !SkipStory)
	{
		return;
	}

	if (!InStory())
	{
		AdvanceHeld = false;
		SkipStory = false;
		return;
	}

	// The legacy skip key only works on some pages. Advance the dialogue on the remaining pages.
	// Stop as soon as gameplay takes control so no buffered input can trigger a combat action.
	int Period = SkipStory ? 4 : 7;

	if (StoryTicks % Period == 0)
	{
		StoryKey = SkipStory && StoryTicks % 16 == 0 ? ViewMap : Attack;
		Key(StoryKey, true);
	}

	++StoryTicks;
}
