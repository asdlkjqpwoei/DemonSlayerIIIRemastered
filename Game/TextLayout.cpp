#include "TextLayout.h"
#include "Logic.h"

void TextLayout::Draw(Engine& Runtime,
	GameValue Graphics,
	GameValue Font,
	const std::vector<TextRow>& Rows,
	int X,
	int Y,
	int Step,
	int CenterWidth)
{
	Runtime.SetBrushFont(Graphics, Font);
	const GameValue Original = Runtime.BrushColor(Graphics);

	for (const TextRow& Row : Rows)
	{
		int Cursor = X + (CenterWidth ? (CenterWidth - Row.Width) / 2 : 0);
		size_t Begin = 0;

		while (Begin < Row.Text.size())
		{
			size_t End = Begin;
			const GameValue Color = Row.Colors[Begin];
			const int Start = Cursor;

			while (End < Row.Text.size() && Row.Colors[End] == Color)
			{
				Cursor += int(Runtime.CharacterWidth(Font, Row.Text[End]));
				++End;
			}

			Runtime.SetBrushColor(Graphics, Color);
			Runtime.DrawTextRun(Graphics, std::wstring_view(Row.Text).substr(Begin, End - Begin), Start, Y, 20);
			Begin = End;
		}

		Y += Step;
	}

	Runtime.SetBrushColor(Graphics, Original);
}

std::vector<TextRow> TextLayout::Wrap(
	Engine& Runtime, GameValue Font, std::wstring_view Text, GameValue Color, int Width)
{
	const GameValue Palette[] = {Color, RenderColors::Red, RenderColors::Rgb50E9EF};
	GameValue Ink = Color;
	std::vector<TextRow> Rows(1);
	Width = std::max(Width, int(Runtime.FontHeight(Font)));
	size_t Index = 0;

	while (Index < Text.size())
	{
		const wchar_t Letter = Text[Index];

		if (Letter == L'#' && Index + 1 < Text.size())
		{
			const wchar_t Marker = Text[Index + 1];

			if (Marker >= L'0' && Marker <= L'2')
			{
				Ink = Palette[Marker - L'0'];
				Index += 2;
				continue;
			}

			if (Marker == L'n')
			{
				if (!Rows.back().Text.empty())
				{
					Rows.emplace_back();
				}

				Index += 2;
				continue;
			}
		}

		// Keep key names, controller chords, numbers and their closing punctuation together.
		size_t End = Index + 1;
		int RunWidth = int(Runtime.CharacterWidth(Font, Letter));

		while (End < Text.size() && ((IsWord(Letter) && IsWord(Text[End])) || IsClosing(Text[End])))
		{
			const int Next = int(Runtime.CharacterWidth(Font, Text[End]));

			if (RunWidth + Next > Width)
			{
				break;
			}

			RunWidth += Next;
			++End;
		}

		if (Rows.back().Width + RunWidth > Width)
		{
			Rows.emplace_back();
		}

		TextRow& Row = Rows.back();

		if (Letter != L' ' || !Row.Text.empty())
		{
			Row.Text.append(Text.substr(Index, End - Index));
			Row.Colors.insert(Row.Colors.end(), End - Index, Ink);
			Row.Width += RunWidth;
		}

		Index = End;
	}

	if (Rows.back().Text.empty())
	{
		Rows.pop_back();
	}

	return Rows;
}

bool TextLayout::IsClosing(wchar_t Character)
{
	return std::wstring_view(L"，。！？：；、…—】）》,.:;!?%").find(Character) != std::wstring_view::npos;
}

bool TextLayout::IsWord(wchar_t Character)
{
	return (Character >= L'0' && Character <= L'9') || (Character >= L'A' && Character <= L'Z') ||
		(Character >= L'a' && Character <= L'z') || Character == L'+';
}
