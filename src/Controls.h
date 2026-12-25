#pragma once
#include "Engine.h"

enum ActionCode : int
{
	Up = -1,
	Down = -2,
	Left = -3,
	Right = -4,
	Attack = -5,
	Confirm = -6,
	Back = -7,
	FastForward = -8,
	Skip = -9,
	Hash = 35,
	Star = 42,
	Digit0 = 48,
	Digit1,
	Digit2,
	Digit3,
	Digit4,
	Digit5,
	Digit6,
	Digit7,
	Digit8,
	Digit9,
	Reward1 = 103,
	Reward2,
	Reward3,
	Reward4,
	Pause = 200,
	Mute,
	GameSpeed = 203,
	OpenTrainer
};

class Controls
{
	public:
		Wide Expand(std::wstring_view Line, bool Controller) const;
		int Lookup(int Source, bool Story) const;

		bool Load(const Path& File);
		void Parse(const std::string& Document);

	protected:
		static int SourceId(Text Token);
		static Text Trim(Text Token);

	private:
		std::map<Wide, std::array<Wide, 2>, std::less<>> Labels;
		std::map<int, int> Normal;
		std::map<int, int> StoryKeys;
};
