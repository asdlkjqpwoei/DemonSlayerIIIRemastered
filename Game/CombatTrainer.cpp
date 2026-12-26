#include "Logic.h"

void Engine::ApplyCombat(const CombatSettings& Settings)
{
	if (Settings.Movement < CombatRules::TrainerMinimum || Settings.Movement > CombatRules::TrainerMaximum ||
		Settings.Attack < CombatRules::TrainerMinimum || Settings.Attack > CombatRules::TrainerMaximum)
	{
		throw std::invalid_argument(Diagnostics::TrainerFailure);
	}

	if (Settings.Movement != Assistance.Movement)
	{
		MovementRemainder = 0;
	}

	if (Settings.Movement != Assistance.Movement || Settings.Attack != Assistance.Attack)
	{
		AnimationRemainder = 0;
	}

	Assistance = Settings;
}

int Engine::HeroFrameTicks(GameValue Hero, GameValue State)
{
	const bool Running = State == 1 || State == 2;
	const bool Swing =
		State == 11 || State == 12 || State == 16 || State == 18 || State == 19 || State == 20 || State == 21;
	const int Rate = Running ? Assistance.Movement : Swing ? Assistance.Attack : 100;

	if (Hero != TimedHero)
	{
		MovementRemainder = 0;
	}

	if (Hero != TimedHero || Rate != LastRate)
	{
		AnimationRemainder = 0;
		TimedHero = Hero;
		LastRate = Rate;
	}

	AnimationRemainder += Rate;
	const int Ticks = AnimationRemainder / 100;
	AnimationRemainder %= 100;
	return Ticks;
}

GameValue Engine::MovementDistance(GameValue Hero, GameValue State, GameValue Step)
{
	// Movement comes from the unmodified action script. Leave knockback, dodges and vertical physics alone.
	if (Hero != TimedHero || (State != 1 && State != 2 && State != 8 && State != 9 && State != 14) ||
		Assistance.Movement == 100 || Step <= 0)
	{
		return Step;
	}

	const GameValue Distance = Step * Assistance.Movement + MovementRemainder;
	MovementRemainder = int(Distance % 100);
	return Distance / 100;
}
