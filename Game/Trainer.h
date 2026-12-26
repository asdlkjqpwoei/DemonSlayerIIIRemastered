#pragma once
#include <array>
#include <string>
#include <vector>

enum class TrainerPage
{
	Combat,
	Weapon,
	Sockets,
	Grant,
	Count
};

enum class TrainerField
{
	Kill,
	Defense,
	Movement,
	Attack,
	FreeMagic,
	Reset,
	Close,
	Weapon,
	Power,
	Rank,
	Mastery,
	Speed,
	Spell,
	Critical,
	Multiplier,
	Enchantment,
	Strength,
	Category,
	Item,
	Quantity,
	Grant
};

enum class TrainerControl
{
	Toggle,
	Rate,
	Number,
	Choice,
	Button,
	Disabled
};

struct TrainerEntry
{
	TrainerField Field;
	TrainerControl Control;
	std::wstring Name;
	std::wstring Text;
	int Value = 0;
	int Minimum = 0;
	int Maximum = 0;
	int Index = 0;
};

struct TrainerSelection
{
	TrainerPage Page = TrainerPage::Combat;
	int Weapon = -1;
	int Item = 12;
	int Quantity = 1;
};

struct TrainerSheet
{
	std::wstring Caption;
	std::vector<TrainerEntry> Entries;
};

struct EnchantmentOverride
{
	int Skill = -1;
	int Value = 0;
};
