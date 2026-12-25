#pragma once
#include "Engine.h"

struct TextRow
{
	Wide Text;
	std::vector<GameValue> Colors;
	int Width = 0;
};

class TextLayout
{
	public:
		TextLayout() = delete;

		static void Draw(Engine& Runtime,
			GameValue Graphics,
			GameValue Font,
			const std::vector<TextRow>& Rows,
			int X,
			int Y,
			int Step,
			int CenterWidth = 0);
		static std::vector<TextRow> Wrap(
			Engine& Runtime, GameValue Font, std::wstring_view Text, GameValue Color, int Width);

	protected:
		static bool IsClosing(wchar_t Character);
		static bool IsWord(wchar_t Character);
};
