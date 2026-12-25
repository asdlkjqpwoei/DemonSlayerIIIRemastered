#pragma once
#include "Engine.h"

class ControlHints
{
	public:
		ControlHints() = delete;

		static void DrawHud(Engine& Runtime, GameValue Canvas);
		static bool DrawMenuPart(
			Engine& Runtime, GameValue Canvas, GameValue Sheet, GameValue Region, GameValue Index, int X, int Y);
		static void DrawTutorial(Engine& Runtime, GameValue Canvas, GameValue Pose, int X, int Y);

	protected:
		static void DrawKey(Engine& Runtime, GameValue Canvas, const wchar_t* Token, int CenterX, int CenterY);
		static void DrawLabel(
			Engine& Runtime, GameValue Canvas, const wchar_t* Template, int CenterX, int Top, int Color);
};
