#include "Logic.h"

// The native checkpoint uses 1,722 of its 2,000 integer cells. Keep all existing offsets and record length.
struct EquipmentSaveLayout
{
	static constexpr int Signature = 0x45515550;
	static constexpr int Version = 1;
	static constexpr int Variants = 10;
	static constexpr int Slots = 30;
	static constexpr int Sockets = 3;
	static constexpr int First = 1772;
	// Version 1 reserved six cells here for retired bonuses. Preserve all weapon offsets.
	static constexpr int Reserved = First + 2;
	static constexpr int Weapons = Reserved + 6;
	static constexpr int Enchantments = Weapons + 4 * Variants;
	static constexpr int End = Enchantments + 2 * Sockets * Slots;
};

static_assert(EquipmentSaveLayout::End == 2000);
static_assert(EquipmentSaveLayout::Variants + 1 == std::size(GameTables::ProgressDataHeroAttributes));
static_assert(EquipmentSaveLayout::Variants + 1 == std::size(GameTables::SessionTablesEquipmentRows));

static const wchar_t* WeaponSpeedName(int Speed)
{
	constexpr const wchar_t* Names[] = {
		DesktopMessages::TrainerFast, DesktopMessages::TrainerMedium, DesktopMessages::TrainerSlow};
	return Names[Speed];
}

static int BonusLimit(int Group)
{
	return Group == 5 ? CombatRules::TrainerLuckLimit : CombatRules::TrainerEnchantmentLimit;
}

static int MinimumRank(Engine& Runtime, GameValue Record)
{
	for (int Socket = 2; Socket >= 0; --Socket)
	{
		if (Runtime.At(Record, 3 + 2 * Socket) > 0)
		{
			return Socket + 2;
		}
	}

	return 1;
}

void Engine::ClearWeaponEdits(GameValue Slot)
{
	SocketEdits.erase(int(Slot));
}

bool Engine::EditEquipment(TrainerField Option, int Slot, int Index, int Value)
{
	const GameValue Session = EditableSession();

	if (!Session)
	{
		return false;
	}

	const GameValue Rows = Field(Session, FieldId::SessionTablesUpgradeRows);

	if (Slot < 0 || Slot >= Length(Rows) || !At(At(Rows, Slot), 0))
	{
		return false;
	}

	const GameValue Weapon = At(Rows, Slot);
	const GameValue Variant = At(Weapon, 1);
	const GameValue Attributes = At(Field(Session, FieldId::ProgressDataHeroAttributes), Variant);
	const GameValue Stats = At(Field(Session, FieldId::SessionTablesEquipmentRows), Variant);
	const GameValue Hero = Field(Session, FieldId::GameSessionHero);

	switch (Option)
	{
		case TrainerField::Power:
		{
			if (Value < 1 || Value > CombatRules::TrainerPowerLimit)
			{
				return false;
			}

			SetAt(Field(Session, FieldId::SessionTablesEnchantmentValues), Slot, Value);
			break;
		}
		case TrainerField::Rank:
		{
			if (Value < MinimumRank(*this, Weapon) || Value > 4)
			{
				return false;
			}

			SetWeaponRank(Session, Slot, Value);
			break;
		}
		case TrainerField::Mastery:
		{
			if (Value < 0 || At(Weapon, 2) >= 4 ||
				Value >= GameSessionLogic::ScaleByColor(*this, Session, Variant, At(Weapon, 2)))
			{
				return false;
			}

			SetAt(Field(Session, FieldId::SessionTablesHudValues), Slot, Value);
			break;
		}
		case TrainerField::Speed:
		{
			if (Value < 0 || Value > 2)
			{
				return false;
			}

			SetAt(Attributes, 0, Value);
			RefreshWeaponText(Session, Variant);
			break;
		}
		case TrainerField::Spell:
		{
			const GameValue State = At(Field(Hero, FieldId::StageDataStateHistory), 0);

			if (Value < 0 || Value > 8 || At(Field(Hero, FieldId::BattleActorReactionOptions), Variant) ||
				(Variant == Field(Hero, FieldId::StageDataVariantIndex) && (State == 13 || State == 22 || State == 23)))
			{
				return false;
			}

			SetWeaponSpell(Session, Variant, Value);
			RefreshWeaponText(Session, Variant);
			break;
		}
		case TrainerField::Critical:
		{
			if (Value < 0 || Value > 100)
			{
				return false;
			}

			SetAt(Stats, 1, Value);
			RefreshWeaponText(Session, Variant);
			break;
		}
		case TrainerField::Multiplier:
		{
			if (Value < 100 || Value > CombatRules::TrainerCriticalLimit)
			{
				return false;
			}

			SetAt(Stats, 2, Value);
			break;
		}
		case TrainerField::Enchantment:
		{
			if (Index < 0 || Index >= 3 || Value < -1 ||
				Value >= Length(Field(Session, FieldId::ProgressDataDialogEvents)))
			{
				return false;
			}

			if (Value >= 0 && At(Weapon, 2) < Index + 2)
			{
				SetWeaponRank(Session, Slot, Index + 2);
			}

			SetAt(Weapon, 3 + Index * 2, Value < 0 ? (At(Weapon, 2) > Index + 1 ? 0 : -1) : 1);
			SetAt(Weapon, 4 + Index * 2, Value);
			SocketEdits[Slot][Index] = {};
			RefreshEnchantments(Session);
			break;
		}
		case TrainerField::Strength:
		{
			if (Index < 0 || Index >= 3 || At(Weapon, 3 + Index * 2) <= 0)
			{
				return false;
			}

			const int Skill = int(At(Weapon, 4 + Index * 2));

			if (Value < 0 || Value > BonusLimit(Skill / 3))
			{
				return false;
			}

			SocketEdits[Slot][Index] = {Skill, Value};
			RefreshEnchantments(Session);
			break;
		}
		default:
		{
			return false;
		}
	}

	return true;
}

bool Engine::GrantItem(int Item, int Quantity)
{
	const GameValue Session = EditableSession();

	if (!Session || Item < 0 || (Item > 8 && Item < 12) || Item > 27 || Quantity <= 0 ||
		Quantity > GameSessionLogic::ItemCapacity(*this, Session, Item))
	{
		return false;
	}

	if (Item < 18)
	{
		GameSessionLogic::UpdateInventoryOrder(*this, Session, Item, Quantity, 0);
		return true;
	}

	// Insert like a shop purchase. A trainer grant has no source boss or random quality roll.
	const GameValue Counters = Field(Session, FieldId::SessionTablesCounters);
	const GameValue Base = At(At(Field(Session, FieldId::SessionTablesEquipmentRows), Item - 18), 0);

	for (int Copy = 0; Copy < Quantity; ++Copy)
	{
		GameSessionLogic::UpdateInventoryOrder(*this, Session, Item, 1, 0);
		SetAt(Field(Session, FieldId::SessionTablesEnchantmentValues), At(Counters, 12), Base);
	}

	if (Item == 21 || Item == 23 || Item == 25)
	{
		GameSessionLogic::TriggerEvent(*this, Session, Item == 21 ? 102 : Item == 23 ? 104 : 109);
	}

	return true;
}

TrainerSheet Engine::InspectTrainer(TrainerSelection& Selection)
{
	using FieldType = TrainerField;
	using Control = TrainerControl;
	TrainerSheet Sheet;
	std::vector<TrainerEntry>& Entries = Sheet.Entries;

	if (Selection.Page == TrainerPage::Combat)
	{
		Sheet.Caption = DesktopMessages::TrainerSubtitle;
		Entries = {{FieldType::Kill, Control::Toggle, DesktopMessages::TrainerKill, {}, Assistance.OneHit},
			{FieldType::Defense, Control::Toggle, DesktopMessages::TrainerDefense, {}, Assistance.Invincible},
			{FieldType::Movement, Control::Rate, DesktopMessages::TrainerRun, {}, Assistance.Movement},
			{FieldType::Attack, Control::Rate, DesktopMessages::TrainerAttack, {}, Assistance.Attack},
			{FieldType::FreeMagic, Control::Toggle, DesktopMessages::TrainerFreeMagic, {}, Assistance.FreeMagic},
			{FieldType::Reset, Control::Button, DesktopMessages::TrainerReset, {}},
			{FieldType::Close, Control::Button, DesktopMessages::TrainerClose, {}}};
		return Sheet;
	}

	const GameValue Session = EditableSession();

	if (!Session)
	{
		Sheet.Caption = DesktopMessages::TrainerUnavailable;
		Entries.push_back({FieldType::Close, Control::Button, DesktopMessages::TrainerClose, {}});
		return Sheet;
	}

	if (Selection.Page == TrainerPage::Grant)
	{
		const int Item = Selection.Item;
		const bool Weapon = Item >= 18;
		const bool Potion = Item >= 3 && Item <= 7;
		const int Owned = int(GameSessionLogic::ItemCount(*this, Session, Item));
		const int Capacity = int(GameSessionLogic::ItemCapacity(*this, Session, Item));
		Selection.Quantity = std::clamp(Selection.Quantity, 1, std::max(1, Capacity));
		Entries = {{FieldType::Category,
					   Control::Choice,
					   DesktopMessages::TrainerKind,
					   Weapon ? DesktopMessages::TrainerWeapon : DesktopMessages::TrainerItem,
					   Weapon,
					   0,
					   1},
			{FieldType::Item,
				Control::Choice,
				DesktopMessages::TrainerName,
				TrainerLabel(Session, 4, Item),
				Item,
				Weapon ? 18 : 0,
				Weapon ? 27 : 17},
			{FieldType::Quantity,
				Capacity > 1 ? Control::Number : Control::Disabled,
				DesktopMessages::TrainerAmount,
				std::to_wstring(Capacity ? Selection.Quantity : 0),
				Selection.Quantity,
				1,
				std::max(1, Capacity)},
			{FieldType::Grant,
				Capacity ? Control::Button : Control::Disabled,
				Capacity ? DesktopMessages::TrainerReceive : DesktopMessages::TrainerFull,
				{}}};

		if (Potion)
		{
			Sheet.Caption = DesktopMessages::TrainerPotionHint;
		}
		else
		{
			Sheet.Caption = Wide(DesktopMessages::TrainerOwned) + L" " + std::to_wstring(Owned) + L"   ·   " +
				DesktopMessages::TrainerCapacity + L" " + std::to_wstring(Capacity) + L"   ·   " +
				DesktopMessages::TrainerSaved;
		}

		return Sheet;
	}

	const GameValue Hero = Field(Session, FieldId::GameSessionHero);
	const int Equipped = int(Field(Hero, FieldId::BattleActorUpgradeCategory));
	const GameValue Order = Field(Session, FieldId::SessionTablesEquipmentOrder);
	const int Count = int(Length(Order));

	if (Selection.Weapon < 0 || Selection.Weapon >= Count)
	{
		Selection.Weapon = int(DrawingContextLogic::FindByte(*this, Equipped, Order));
	}

	const int Slot = int(At(Order, Selection.Weapon));
	const GameValue Weapon = At(Field(Session, FieldId::SessionTablesUpgradeRows), Slot);
	const int Variant = int(At(Weapon, 1));
	const int Rank = int(At(Weapon, 2));
	const Wide SlotLabel =
		Wide(Slot == Equipped ? DesktopMessages::TrainerEquipped : DesktopMessages::TrainerBackpack) + L"  " +
		std::to_wstring(Selection.Weapon + 1) + L"/" + std::to_wstring(Count);
	Entries.push_back({FieldType::Weapon,
		Control::Choice,
		SlotLabel,
		TrainerLabel(Session, 1, Variant),
		Selection.Weapon,
		0,
		Count - 1,
		Slot});

	if (Selection.Page == TrainerPage::Sockets)
	{
		Sheet.Caption = DesktopMessages::TrainerEnchantHint;

		for (int Socket = 0; Socket < 3; ++Socket)
		{
			const int Status = int(At(Weapon, 3 + Socket * 2));
			const int Skill = Status > 0 ? int(At(Weapon, 4 + Socket * 2)) : -1;
			const Wide Label = Wide(DesktopMessages::TrainerSocket) + L" " + std::to_wstring(Socket + 1);
			const Wide Name = Skill >= 0 ? TrainerLabel(Session, 6, Skill)
				: Status < 0             ? DesktopMessages::TrainerLocked
										 : DesktopMessages::TrainerEmpty;
			Entries.push_back({FieldType::Enchantment, Control::Choice, Label, Name, Skill, -1, 17, Socket});
			const int Value = Skill < 0 ? 0 : EnchantmentStrength(Session, Slot, Socket, Skill);
			const Wide Amount =
				Skill < 0 ? DesktopMessages::TrainerNoSkill : std::to_wstring(Value) + (Skill / 3 == 3 ? L"" : L"%");
			Entries.push_back({FieldType::Strength,
				Skill >= 0 ? Control::Number : Control::Disabled,
				DesktopMessages::TrainerStrength,
				Amount,
				Value,
				0,
				BonusLimit(Skill / 3),
				Socket});
		}

		return Sheet;
	}

	const GameValue Stats = At(Field(Session, FieldId::SessionTablesEquipmentRows), Variant);
	const GameValue Attributes = At(Field(Session, FieldId::ProgressDataHeroAttributes), Variant);
	const int Power = int(At(Field(Session, FieldId::SessionTablesEnchantmentValues), Slot));
	const int Mastery = int(At(Field(Session, FieldId::SessionTablesHudValues), Slot));
	const int Limit = int(GameSessionLogic::ScaleByColor(*this, Session, Variant, Rank));
	const int Speed = int(At(Attributes, 0));
	const int Spell = int(At(Attributes, 12));
	const int Chance = int(At(Stats, 1));
	const int Multiplier = int(At(Stats, 2));
	Sheet.Caption = DesktopMessages::TrainerSaved;
	Entries.push_back({FieldType::Power,
		Control::Number,
		DesktopMessages::TrainerPower,
		std::to_wstring(Power),
		Power,
		1,
		CombatRules::TrainerPowerLimit});
	Entries.push_back({FieldType::Rank,
		Control::Number,
		DesktopMessages::TrainerRank,
		std::to_wstring(Rank),
		Rank,
		MinimumRank(*this, Weapon),
		4});
	Entries.push_back({FieldType::Mastery,
		Rank < 4 ? Control::Number : Control::Disabled,
		DesktopMessages::TrainerMastery,
		Rank < 4 ? std::to_wstring(Mastery) + L"/" + std::to_wstring(Limit) : L"MAX",
		Mastery,
		0,
		Limit - 1});
	Entries.push_back(
		{FieldType::Speed, Control::Choice, DesktopMessages::TrainerSpeed, WeaponSpeedName(Speed), Speed, 0, 2});
	Entries.push_back({FieldType::Spell,
		Control::Choice,
		DesktopMessages::TrainerSpell,
		TrainerLabel(Session, 2, Spell),
		Spell,
		0,
		8});
	Entries.push_back({FieldType::Critical,
		Control::Number,
		DesktopMessages::TrainerCritical,
		std::to_wstring(Chance) + L"%",
		Chance,
		0,
		100});
	Entries.push_back({FieldType::Multiplier,
		Control::Number,
		DesktopMessages::TrainerMultiplier,
		std::to_wstring(Multiplier) + L"%",
		Multiplier,
		100,
		CombatRules::TrainerCriticalLimit});
	return Sheet;
}

void Engine::RefreshEnchantments(GameValue Session)
{
	const GameValue Hero = Field(Session, FieldId::GameSessionHero);
	const int Slot = int(Field(Hero, FieldId::BattleActorUpgradeCategory));
	const GameValue Record = At(Field(Session, FieldId::SessionTablesUpgradeRows), Slot);
	const GameValue Totals = Field(Session, FieldId::ProgressDataHitModifiers);

	for (GameValue Group = 0; Group < Length(Totals); ++Group)
	{
		SetAt(Totals, Group, 0);
	}

	for (int Socket = 0; Socket < 3; ++Socket)
	{
		if (At(Record, 3 + 2 * Socket) <= 0)
		{
			continue;
		}

		const int Skill = int(At(Record, 4 + 2 * Socket));
		const int Group = Skill / 3;
		SetAt(Totals, Group, At(Totals, Group) + EnchantmentStrength(Session, Slot, Socket, Skill));
	}
}

void Engine::ReadEquipmentSave(GameValue Session, GameValue Cells, GameValue Used)
{
	using Layout = EquipmentSaveLayout;
	const bool Saved = Cells && Used <= Layout::First && Length(Cells) >= Layout::End &&
		At(Cells, Layout::First) == Layout::Signature && At(Cells, Layout::First + 1) == Layout::Version;
	const GameValue Attributes = Field(Session, FieldId::ProgressDataHeroAttributes);
	const GameValue Stats = Field(Session, FieldId::SessionTablesEquipmentRows);
	const GameValue Rows = Field(Session, FieldId::SessionTablesUpgradeRows);
	SocketEdits.clear();

	// Old checkpoints and a new game must also undo any unsaved edits in the same process.
	for (int Variant = 0; Variant < Layout::Variants; ++Variant)
	{
		const int Offset = Layout::Weapons + Variant * 4;
		const int* Original = GameTables::ProgressDataHeroAttributes[Variant + 1].Numbers;
		const int* OriginalStats = GameTables::SessionTablesEquipmentRows[Variant + 1].Numbers;
		const GameValue Weapon = At(Attributes, Variant);
		const GameValue Values = At(Stats, Variant);
		const GameValue Speed = Saved ? At(Cells, Offset) : -1;
		const GameValue Skill = Saved ? At(Cells, Offset + 1) : -1;
		const GameValue Chance = Saved ? At(Cells, Offset + 2) : -1;
		const GameValue Multiplier = Saved ? At(Cells, Offset + 3) : -1;
		const int Spell = Skill >= 0 && Skill <= 8 ? int(Skill) : -1;
		const GameValue AttackSpeed = Speed >= 0 && Speed <= 2 ? Speed : Original[0];
		const GameValue Critical = Chance >= 0 && Chance <= 100 ? Chance : OriginalStats[1];
		const bool ChangeSpell =
			At(Weapon, 1) != (Spell < 0 ? Original[1] : Spell) || At(Weapon, 12) != (Spell < 0 ? Original[12] : Spell);

		if (ChangeSpell)
		{
			SetWeaponSpell(Session, Variant, Spell);
		}

		if (ChangeSpell || AttackSpeed != At(Weapon, 0) || Critical != At(Values, 1))
		{
			SetAt(Weapon, 0, AttackSpeed);
			SetAt(Values, 1, Critical);
			RefreshWeaponText(Session, Variant);
		}

		SetAt(Values,
			2,
			Multiplier >= 100 && Multiplier <= CombatRules::TrainerCriticalLimit ? Multiplier : OriginalStats[2]);
	}

	if (Saved)
	{
		for (int Slot = 0; Slot < Layout::Slots && Slot < Length(Rows); ++Slot)
		{
			const GameValue Record = At(Rows, Slot);

			if (!At(Record, 0))
			{
				continue;
			}

			for (int Socket = 0; Socket < Layout::Sockets; ++Socket)
			{
				const int Offset = Layout::Enchantments + 2 * (Slot * Layout::Sockets + Socket);
				const GameValue Skill = At(Cells, Offset);
				const GameValue Value = At(Cells, Offset + 1);

				if (Skill >= 0 && Skill < 18 && At(Record, 3 + 2 * Socket) > 0 && At(Record, 4 + 2 * Socket) == Skill &&
					Value >= 0 && Value <= BonusLimit(int(Skill / 3)))
				{
					SocketEdits[Slot][Socket] = {int(Skill), int(Value)};
				}
			}
		}
	}

	RefreshEnchantments(Session);
}

void Engine::WriteEquipmentSave(GameValue Session, GameValue Cells, GameValue Used)
{
	using Layout = EquipmentSaveLayout;
	const GameValue Rows = Field(Session, FieldId::SessionTablesUpgradeRows);

	if (Used > Layout::First || Length(Cells) < Layout::End || Length(Rows) > Layout::Slots)
	{
		throw std::logic_error(Diagnostics::EquipmentSaveLayout);
	}

	SetAt(Cells, Layout::First, Layout::Signature);
	SetAt(Cells, Layout::First + 1, Layout::Version);

	for (int Offset = Layout::Reserved; Offset < Layout::Weapons; ++Offset)
	{
		SetAt(Cells, Offset, 0);
	}

	const GameValue Attributes = Field(Session, FieldId::ProgressDataHeroAttributes);
	const GameValue Stats = Field(Session, FieldId::SessionTablesEquipmentRows);

	for (int Variant = 0; Variant < Layout::Variants; ++Variant)
	{
		const int Offset = Layout::Weapons + Variant * 4;
		const GameValue Weapon = At(Attributes, Variant);
		const GameValue Values = At(Stats, Variant);
		const int* Original = GameTables::ProgressDataHeroAttributes[Variant + 1].Numbers;
		const bool DefaultSpell = At(Weapon, 1) == Original[1] && At(Weapon, 12) == Original[12];
		SetAt(Cells, Offset, At(Weapon, 0));
		SetAt(Cells, Offset + 1, DefaultSpell ? -1 : At(Weapon, 12));
		SetAt(Cells, Offset + 2, At(Values, 1));
		SetAt(Cells, Offset + 3, At(Values, 2));
	}

	// Use the native weapon slot, not its sorted backpack position. Zero is a valid custom strength.
	for (int Slot = 0; Slot < Layout::Slots; ++Slot)
	{
		const std::map<int, std::array<EnchantmentOverride, 3>>::const_iterator Found = SocketEdits.find(Slot);

		for (int Socket = 0; Socket < Layout::Sockets; ++Socket)
		{
			const int Offset = Layout::Enchantments + 2 * (Slot * Layout::Sockets + Socket);
			const EnchantmentOverride Edit = Found == SocketEdits.end() ? EnchantmentOverride{} : Found->second[Socket];
			SetAt(Cells, Offset, Edit.Skill);
			SetAt(Cells, Offset + 1, Edit.Value);
		}
	}
}

GameValue Engine::EditableSession()
{
	const GameValue Session = Canvas ? Field(Canvas, FieldId::GameCanvasSession) : 0;

	if (!Session || !Field(Session, FieldId::GameSessionMode) || !Field(Session, FieldId::GameSessionScreen) ||
		!FinishedIntro() || Field(Session, FieldId::GameSessionMenuOpen) ||
		Field(Session, FieldId::ProgressDataItemEnabled))
	{
		return 0;
	}

	const GameValue Hero = Field(Session, FieldId::GameSessionHero);
	const GameValue Order = Field(Session, FieldId::SessionTablesEquipmentOrder);

	if (!Hero || !Order || !Length(Order) || At(Field(Hero, FieldId::BattleActorHealth), 0) <= 0 ||
		DrawingContextLogic::FindByte(*this, Field(Hero, FieldId::BattleActorUpgradeCategory), Order) < 0)
	{
		return 0;
	}

	return Session;
}

int Engine::EnchantmentStrength(GameValue Session, int Slot, int Socket, int Skill)
{
	const std::map<int, std::array<EnchantmentOverride, 3>>::const_iterator Found = SocketEdits.find(Slot);

	if (Found != SocketEdits.end() && Found->second[Socket].Skill == Skill)
	{
		return Found->second[Socket].Value;
	}

	return int(At(At(Field(Session, FieldId::ProgressDataDialogEvents), Skill), 1));
}

void Engine::RefreshWeaponText(GameValue Session, GameValue Variant)
{
	const GameValue Attributes = At(Field(Session, FieldId::ProgressDataHeroAttributes), Variant);
	const GameValue Stats = At(Field(Session, FieldId::SessionTablesEquipmentRows), Variant);
	const GameValue TextRows = At(At(Field(Session, FieldId::SessionResourcesMenuText), 1), 0);
	const Wide Description = Wide(DesktopMessages::TrainerSpeedPrefix) + WeaponSpeedName(int(At(Attributes, 0))) +
		L"#n" + std::to_wstring(At(Stats, 1)) + DesktopMessages::TrainerCriticalText +
		TrainerLabel(Session, 2, int(At(Attributes, 12)));
	SetAt(At(TextRows, 3), Variant, String(Description));
}

void Engine::SetWeaponRank(GameValue Session, int Slot, int Rank)
{
	const GameValue Record = At(Field(Session, FieldId::SessionTablesUpgradeRows), Slot);
	const GameValue Hero = Field(Session, FieldId::GameSessionHero);

	if (Rank == At(Record, 2))
	{
		return;
	}

	SetAt(Record, 2, Rank);
	SetAt(Field(Session, FieldId::SessionTablesHudValues), Slot, 0);

	for (int Socket = 0; Socket < 3; ++Socket)
	{
		const int Status = 3 + Socket * 2;

		if (At(Record, Status) <= 0)
		{
			SetAt(Record, Status, Socket + 2 <= Rank ? 0 : -1);
			SetAt(Record, Status + 1, -1);
		}
	}

	if (Slot == Field(Hero, FieldId::BattleActorUpgradeCategory))
	{
		SetField(Hero, FieldId::BattleActorUpgradeIndex, Rank);
	}
}

void Engine::SetWeaponSpell(GameValue Session, GameValue Variant, int Spell)
{
	// Read the immutable template, even if the weapon that normally owns the spell was edited.
	const GameValue Attributes = At(Field(Session, FieldId::ProgressDataHeroAttributes), Variant);
	const GameValue Hero = Field(Session, FieldId::GameSessionHero);
	const GameValue Attacks =
		At(Static(Kind::BattleActor, Shared::BattleActorAttackTables), Field(Hero, FieldId::StageDataActorType));

	for (int Source = 1; Source < int(std::size(GameTables::ProgressDataHeroAttributes)); ++Source)
	{
		const int* Template = GameTables::ProgressDataHeroAttributes[Source].Numbers;

		// The starter sword uses a different projectile tier from its displayed spell.
		if (Spell < 0 ? Source != Variant + 1 : Template[12] != Spell || Template[1] != Spell)
		{
			continue;
		}

		const GameValue Capacity = At(At(Attacks, Template[1]), 6);
		const GameValue Actions = Matrix(Kind::ArrayOfShort, {Capacity, 16});

		for (int Column : {1, 2, 3, 4, 5, 12})
		{
			SetAt(Attributes, Column, Template[Column]);
		}

		SetAt(Field(Hero, FieldId::BattleActorActionValues), Variant, Actions);
		SetAt(Field(Hero, FieldId::BattleActorReactionOptions), Variant, 0);
		const int Sheet = GameTables::ProgressDataEquipmentRows[Source].Numbers[1];
		SetAt(At(Field(Session, FieldId::ProgressDataEquipmentRows), Variant), 1, Sheet);

		if (Variant == Field(Hero, FieldId::StageDataVariantIndex))
		{
			const GameValue Images = At(Field(Session, FieldId::GameSessionEquipmentImages), 0);
			SetAt(Images, At(Field(Session, FieldId::ProgressDataEquipmentImages), 1), At(Images, Sheet));
		}

		return;
	}
}

Wide Engine::TrainerLabel(GameValue Session, int Group, int Index)
{
	const GameValue TextRows = At(At(Field(Session, FieldId::SessionResourcesMenuText), 1), 0);
	return ToString(At(At(TextRows, Group), Index));
}
