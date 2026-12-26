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
	// Preserve the action IDs used by recorded input and scripts.
	Guide = 35,
	Shop = 42,
	ViewMap = 48,
	JumpLeft = 49,
	JumpRight = 51,
	Magic = 57,
	Pause = 200,
	Mute,
	GameSpeed = 203,
	OpenTrainer,
	PauseMenu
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
