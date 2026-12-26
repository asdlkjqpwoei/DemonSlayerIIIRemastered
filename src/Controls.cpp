#include "Controls.h"
#include <windows.h>
#include <sstream>
#include <set>

Wide Controls::Expand(std::wstring_view Line, bool Controller) const
{
	Wide Result;

	while (!Line.empty())
	{
		const size_t Begin = Line.find(L'{');
		const size_t End = Line.find(L'}', Begin);

		if (End == Wide::npos)
		{
			Result += Line;
			break;
		}

		Result += Line.substr(0, Begin);
		const std::wstring_view Token = Line.substr(Begin + 1, End - Begin - 1);
		const std::wstring_view Action = Token == L"Accept" ? (Controller ? L"Confirm" : L"Attack") : Token;
		std::map<Wide, std::array<Wide, 2>, std::less<>>::const_iterator Found = Labels.find(Action);

		if (Token == L"PauseMenu" && (Found == Labels.end() || Found->second[Controller].empty()))
		{
			Found = Labels.find(L"Confirm");
		}

		if (Token == L"Accept" && Found != Labels.end() && Found->second[Controller].empty())
		{
			const std::wstring_view Alternate = Controller ? L"Attack" : L"Confirm";
			const std::map<Wide, std::array<Wide, 2>, std::less<>>::const_iterator Other = Labels.find(Alternate);

			if (Other != Labels.end() && !Other->second[Controller].empty())
			{
				Found = Other;
			}
		}

		if (Found == Labels.end())
		{
			Result += Line.substr(Begin, End - Begin + 1);
		}
		else
		{
			const std::array<Wide, 2>& Names = Found->second;
			const Wide& Name = Names[Controller].empty() ? Names[!Controller] : Names[Controller];

			Result += Name.empty() ? L"—" : Name;
		}

		Line.remove_prefix(End + 1);
	}

	return Result;
}

int Controls::Lookup(int Source, bool Story) const
{
	if (Story && StoryKeys.contains(Source))
	{
		return StoryKeys.at(Source);
	}

	return Normal.contains(Source) ? Normal.at(Source) : 0;
}

bool Controls::Load(const Path& File)
{
	HRSRC Resource = FindResourceW(nullptr, MAKEINTRESOURCEW(103), RT_RCDATA);
	HGLOBAL Loaded = LoadResource(nullptr, Resource);

	if (!Loaded)
	{
		throw std::runtime_error(Diagnostics::MissingControls);
	}

	std::string Defaults(static_cast<const char*>(LockResource(Loaded)), SizeofResource(nullptr, Resource));
	Parse(Defaults);

	if (!std::filesystem::exists(File))
	{
		std::ofstream Output(File, std::ios::binary);
		return bool(Output << Defaults);
	}

	std::ifstream Input(File, std::ios::binary);

	if (!Input || std::filesystem::file_size(File) > 65536)
	{
		return false;
	}

	std::ostringstream Contents;
	Contents << Input.rdbuf();

	try
	{
		Parse(Contents.str());
		return true;
	}

	catch (const std::invalid_argument&)
	{
		return false;
	}
}

// Accept the flat YAML mapping used by Controls.yaml. Commit only a complete, conflict-free profile.
void Controls::Parse(const std::string& Document)
{
	static const std::map<Text, int> Actions = {{"Attack", Attack},
		{"Confirm", Confirm},
		{"Back", Back},
		{"PauseMenu", PauseMenu},
		{"FastForward", FastForward},
		{"Skip", Skip},
		{"Up", Up},
		{"Down", Down},
		{"Left", Left},
		{"Right", Right},
		{"JumpLeft", JumpLeft},
		{"JumpRight", JumpRight},
		{"Magic", Magic},
		{"ViewMap", ViewMap},
		{"Shop", Shop},
		{"Guide", Guide},
		{"Pause", Pause},
		{"Mute", Mute},
		{"GameSpeed", GameSpeed},
		{"Trainer", OpenTrainer}};
	// Import only actions that still exist. Phone-only rows must not re-enable their alternate keys.
	static const std::map<Text, Text> FormerNames = {{"Digit1", "JumpLeft"},
		{"Digit3", "JumpRight"},
		{"Digit9", "Magic"},
		{"Digit0", "ViewMap"},
		{"Star", "Shop"},
		{"Hash", "Guide"}};
	Controls Parsed;
	std::set<int> Assigned;
	std::istringstream Stream(Document.starts_with("\xEF\xBB\xBF") ? Document.substr(3) : Document);
	std::string Line;

	while (std::getline(Stream, Line))
	{
		Text Row = Trim(Text(Line).substr(0, Line.find('#')));

		if (Row.empty())
		{
			continue;
		}

		size_t Break = Row.find(':');
		Text Name = Trim(Row.substr(0, Break));

		const bool Former = FormerNames.contains(Name);

		if (Former)
		{
			Name = FormerNames.at(Name);
		}
		else if ((Name == "Fullscreen" || Name == "DisplayMode" || Name == "Digit2" || Name == "Digit4" ||
					 Name == "Digit5" || Name == "Digit6" || Name == "Digit7" || Name == "Digit8" ||
					 Name == "Reward1" || Name == "Reward2" || Name == "Reward3" || Name == "Reward4") &&
			Break != Text::npos)
		{
			continue;
		}

		if (Break == Text::npos || !Actions.contains(Name))
		{
			throw std::invalid_argument(Diagnostics::UnknownAction);
		}

		int Action = Actions.at(Name);
		Text List = Trim(Row.substr(Break + 1));

		if (!List.starts_with('[') || !List.ends_with(']') || !Assigned.insert(Action).second)
		{
			throw std::invalid_argument(Diagnostics::ExpectedOneListPerAction);
		}

		const Wide Token(Name.begin(), Name.end());
		std::array<Wide, 2>& Hints = Parsed.Labels[Token];
		std::map<int, int>& Layer = Action == FastForward || Action == Skip ? Parsed.StoryKeys : Parsed.Normal;
		List = Trim(List.substr(1, List.size() - 2));

		while (!List.empty())
		{
			size_t Comma = List.find(',');
			Text Key = Trim(List.substr(0, Comma));
			List = Comma == Text::npos ? Text{} : Trim(List.substr(Comma + 1));

			if (Former &&
				((Action == Magic && Key == "U") || (Action == ViewMap && Key == "I") ||
					(Key.size() == 1 && Key[0] >= '0' && Key[0] <= '9') || Key.starts_with("Num")))
			{
				continue;
			}

			int Source = SourceId(Key);

			if (!Source || !Layer.emplace(Source, Action).second)
			{
				throw std::invalid_argument(Diagnostics::UnknownOrConflictingBinding);
			}

			Wide& Label = Hints[Source >= 400];

			if (Label.empty())
			{
				static const std::map<Text, Wide> Compact = {{"Left", L"←"},
					{"Right", L"→"},
					{"Up", L"↑"},
					{"Down", L"↓"},
					{"LeftBracket", L"["},
					{"RightBracket", L"]"},
					{"Backspace", L"退格"},
					{"LeftUp", L"LS↑"},
					{"LeftDown", L"LS↓"},
					{"LeftLeft", L"LS←"},
					{"LeftRight", L"LS→"},
					{"RightUp", L"RS↑"},
					{"RightDown", L"RS↓"},
					{"RightLeft", L"RS←"},
					{"RightRight", L"RS→"}};
				const Text Physical = Key.starts_with("Pad") ? Key.substr(3) : Key;
				const std::map<Text, Wide>::const_iterator Short = Compact.find(Physical);
				Label = Short == Compact.end() ? Wide(Physical.begin(), Physical.end()) : Short->second;
			}
		}
	}

	// Profiles from before PauseMenu used Esc as a second equipment/back key.
	if (Assigned.insert(PauseMenu).second && Parsed.Lookup(VK_ESCAPE, false) == Back)
	{
		Parsed.Normal[VK_ESCAPE] = PauseMenu;
		Parsed.Labels[L"PauseMenu"][0] = L"Esc";
	}

	if (!Assigned.contains(OpenTrainer) && Parsed.Lookup('K', false) == JumpLeft &&
		Parsed.Lookup('M', false) == JumpRight && !Parsed.Lookup('Q', true) && !Parsed.Lookup('E', true))
	{
		Parsed.Normal['Q'] = JumpLeft;
		Parsed.Normal['E'] = JumpRight;
		Parsed.Normal['K'] = Magic;
		Parsed.Normal['M'] = ViewMap;
		Parsed.Labels[L"JumpLeft"][0] = L"Q";
		Parsed.Labels[L"JumpRight"][0] = L"E";
		Parsed.Labels[L"Magic"][0] = L"K";
		Parsed.Labels[L"ViewMap"][0] = L"M";
	}

	// An explicit empty binding disables the corresponding shortcut.
	if (!Assigned.contains(GameSpeed) || (Parsed.Lookup(VK_F3, false) == GameSpeed && !Assigned.contains(OpenTrainer)))
	{
		if (!Parsed.Lookup('1', true))
		{
			Parsed.Normal.emplace('1', GameSpeed);
		}
	}

	const std::array<std::pair<int, int>, 2> Optional = {{{GameSpeed, VK_F3}, {OpenTrainer, '2'}}};

	for (const std::pair<int, int>& Binding : Optional)
	{
		if (Assigned.insert(Binding.first).second && !Parsed.StoryKeys.contains(Binding.second))
		{
			Parsed.Normal.emplace(Binding.second, Binding.first);
		}
	}

	if (Assigned.size() != Actions.size())
	{
		throw std::invalid_argument(Diagnostics::IncompleteControls);
	}

	*this = std::move(Parsed);
}

int Controls::SourceId(Text Token)
{
	if (Token.size() == 1 && ((Token[0] >= 'A' && Token[0] <= 'Z') || (Token[0] >= '0' && Token[0] <= '9')))
	{
		return Token[0];
	}

	if (Token.size() == 4 && Token.starts_with("Num") && Token[3] >= '0' && Token[3] <= '9')
	{
		return VK_NUMPAD0 + Token[3] - '0';
	}

	for (int Index = 0; Index < 12; ++Index)
	{
		if (Token == "F" + std::to_string(Index + 1))
		{
			return VK_F1 + Index;
		}
	}

	static const std::map<Text, int> Sources = {{"Enter", VK_RETURN},
		{"Esc", VK_ESCAPE},
		{"Space", VK_SPACE},
		{"Tab", VK_TAB},
		{"Backspace", VK_BACK},
		{"Shift", VK_SHIFT},
		{"Ctrl", VK_CONTROL},
		{"Pause", VK_PAUSE},
		{"LeftBracket", VK_OEM_4},
		{"RightBracket", VK_OEM_6},
		{"Up", VK_UP},
		{"Down", VK_DOWN},
		{"Left", VK_LEFT},
		{"Right", VK_RIGHT},
		{"PadUp", 400},
		{"PadDown", 401},
		{"PadLeft", 402},
		{"PadRight", 403},
		{"PadStart", 404},
		{"PadBack", 405},
		{"PadLS", 406},
		{"PadRS", 407},
		{"PadLB", 408},
		{"PadRB", 409},
		{"PadA", 412},
		{"PadB", 413},
		{"PadX", 414},
		{"PadY", 415},
		{"PadLT", 420},
		{"PadRT", 421},
		{"PadLeftUp", 426},
		{"PadLeftDown", 427},
		{"PadLeftLeft", 428},
		{"PadLeftRight", 429},
		{"PadRightUp", 431},
		{"PadRightDown", 432},
		{"PadRightLeft", 433},
		{"PadRightRight", 434},
		{"PadBack+A", 440},
		{"PadBack+B", 441},
		{"PadBack+X", 442},
		{"PadBack+Y", 443},
		{"PadLT+A", 444},
		{"PadLT+B", 445},
		{"PadLT+X", 446},
		{"PadLT+Y", 447}};
	return Sources.contains(Token) ? Sources.at(Token) : 0;
}

Text Controls::Trim(Text Token)
{
	size_t First = Token.find_first_not_of(" \t\r\n");
	return First == Text::npos ? Text{} : Token.substr(First, Token.find_last_not_of(" \t\r\n") - First + 1);
}
