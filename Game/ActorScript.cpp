#include "Logic.h"
#include "ActorScript.h"
#include "IntegerMath.h"
#include "Symbols.h"

ActorScript::ActorScript(
	Engine& InRuntime, GameValue InSession, GameValue InActor, GameValue InTarget, GameValue InActorType)
	: Runtime(InRuntime), Session(InSession), Actor(InActor), Target(InTarget), ActorType(InActorType)
{
}

bool ActorScript::Run()
{
	// Keep the original end-of-sequence test and the inactive cursor sentinel.
	const GameValue Position = Offset();

	if (Position > Runtime.Length(Sequence()) || Position < 0)
	{
		return false;
	}

	GameValue Command = Operand(0);

	while (Execute(Command))
	{
		// A command can change state. Resolve the sequence again before reading the next word.
		Command = Operand(0);

		if (Command >= 0)
		{
			const GameValue LastFrameValue = Operand(1);
			GameSessionLogic::SetObjectAction(Runtime, Session, Actor, Command, LastFrameValue);
			Advance(2);
			break;
		}

		if (Command == -2)
		{
			Runtime.SetField(Actor, FieldId::StageDataScriptOffset, -1);
			break;
		}

		if (Command == -1)
		{
			break;
		}
	}

	return true;
}

void ActorScript::Advance(int Words)
{
	Runtime.SetField(Actor, FieldId::StageDataScriptOffset, IntMath::Add(Offset(), Words));
}

void ActorScript::BranchOnAttack()
{
	if (GameSessionLogic::IsHeld(Runtime, Session, 53) != 1 && GameSessionLogic::IsHeld(Runtime, Session, -5) != 1)
	{
		GameSessionLogic::SetActorState(Runtime, Actor, Operand(2), 0);
		Runtime.SetField(Actor, FieldId::StageDataRestartAction, 1);
	}
	else
	{
		GameSessionLogic::SetActorState(Runtime, Actor, Operand(1), 0);
		Runtime.SetField(Actor, FieldId::StageDataRestartAction, 1);
	}
}

void ActorScript::BranchOnCounter()
{
	if (Runtime.At(Runtime.Field(Actor, FieldId::StageDataStateHistory), 0) != 12 &&
			Runtime.At(Runtime.Field(Actor, FieldId::StageDataStateHistory), 0) != 19 ||
		Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 56) != 1)
	{
		Advance(1);

		if (Runtime.At(Runtime.Field(Actor, FieldId::BattleActorFlags), 5) != 0)
		{
			Advance(1);
		}

		GameSessionLogic::SetActorState(Runtime, Actor, Operand(0), 0);
	}
	else
	{
		Runtime.SetAt(Runtime.Field(Session, FieldId::SessionTablesCounters), 56, int16_t(0));
		GameSessionLogic::SetActorState(Runtime, Actor, 11, 0);
		Runtime.SetField(Actor, FieldId::StageDataRestartAction, 1);
	}
}

void ActorScript::BranchOnDirection()
{
	if (Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 0) != 0 ||
		(GameSessionLogic::IsHeld(Runtime, Session, 52) != 1 && GameSessionLogic::IsHeld(Runtime, Session, -3) != 1 ||
			Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::StageDataFacing) != 1) &&
			(GameSessionLogic::IsHeld(Runtime, Session, 54) != 1 &&
					GameSessionLogic::IsHeld(Runtime, Session, -4) != 1 ||
				Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::StageDataFacing) != 2))
	{
		Runtime.SetAt(Runtime.Field(Session, FieldId::SessionTablesCounters), 0, int16_t(0));
		GameSessionLogic::SetActorState(Runtime, Actor, Operand(2), 0);
		Runtime.SetField(Actor, FieldId::StageDataRestartAction, 1);
	}
	else
	{
		GameSessionLogic::SetActorState(Runtime, Actor, Operand(1), 0);
		Runtime.SetField(Actor, FieldId::StageDataRestartAction, 1);
		const GameValue Counters = Runtime.Field(Session, FieldId::SessionTablesCounters);
		Runtime.SetAt(Counters, 0, int16_t(int16_t(IntMath::Add(Runtime.At(Counters, 0), 1))));
	}
}

void ActorScript::BranchOnSkill()
{
	if (GameSessionLogic::IsHeld(Runtime, Session, 57) != 1 && GameSessionLogic::IsHeld(Runtime, Session, 55) != 1)
	{
		GameSessionLogic::SetActorState(Runtime, Actor, Operand(2), 0);
		Runtime.SetField(Actor, FieldId::StageDataRestartAction, 1);
	}
	else
	{
		if (Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 6) <= 0)
		{
			if (Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 6) != 0)
			{
				GameSessionLogic::SetActorState(Runtime, Actor, Operand(2), 0);
				Runtime.SetField(Actor, FieldId::StageDataRestartAction, 1);
			}
			else
			{
				const GameValue HeroEntry = Runtime.At(
					Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::BattleActorEnergy), 0);
				const GameValue HeroAttributes2 = Runtime.Field(Session, FieldId::ProgressDataHeroAttributes);

				if (IntMath::Subtract(HeroEntry,
						GameSessionLogic::TierPercent(Runtime,
							Runtime.At(Runtime.At(HeroAttributes2,
										   Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero),
											   FieldId::StageDataVariantIndex)),
								12))) < 0)
				{
					GameSessionLogic::SetActorState(Runtime, Actor, Operand(2), 0);
					Runtime.SetField(Actor, FieldId::StageDataRestartAction, 1);
				}
				else
				{
					if (Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 6) == 0 &&
						Runtime.Field(Session, FieldId::AnimationLibraryStageIndex) != 0)
					{
						const GameValue Energy =
							Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::BattleActorEnergy);
						const GameValue EnergyEntry = Runtime.At(Energy, 0);
						const GameValue HeroAttributes = Runtime.Field(Session, FieldId::ProgressDataHeroAttributes);
						Runtime.SetAt(Energy,
							0,
							IntMath::Subtract(EnergyEntry,
								GameSessionLogic::TierPercent(Runtime,
									Runtime.At(Runtime.At(HeroAttributes,
												   Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero),
													   FieldId::StageDataVariantIndex)),
										12))));
					}

					GameSessionLogic::SetActorState(Runtime, Actor, Operand(1), 0);
					Runtime.SetField(Actor, FieldId::StageDataRestartAction, 1);
				}
			}
		}
		else
		{
			if (Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 6) == 0 &&
				Runtime.Field(Session, FieldId::AnimationLibraryStageIndex) != 0)
			{
				const GameValue Energy =
					Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::BattleActorEnergy);
				const GameValue EnergyEntry = Runtime.At(Energy, 0);
				const GameValue HeroAttributes2 = Runtime.Field(Session, FieldId::ProgressDataHeroAttributes);
				Runtime.SetAt(Energy,
					0,
					IntMath::Subtract(EnergyEntry,
						GameSessionLogic::TierPercent(Runtime,
							Runtime.At(Runtime.At(HeroAttributes2,
										   Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero),
											   FieldId::StageDataVariantIndex)),
								12))));
			}

			GameSessionLogic::SetActorState(Runtime, Actor, Operand(1), 0);
			Runtime.SetField(Actor, FieldId::StageDataRestartAction, 1);
		}
	}
}

void ActorScript::ChooseVariant()
{
	GameValue Variant = 0;

	if (Operand(1) >= 0)
	{
		Variant = Operand(1);
	}
	else
	{
		if (DrawingContextLogic::RandomBelow(Runtime, 2) == 0)
		{
			Variant = 1;
		}
		else
		{
			const GameValue ScriptVariant = int8_t(Runtime.Field(Session, FieldId::AnimationLibraryScriptVariant));
			Variant = ScriptVariant;
		}
	}

	Runtime.SetField(Actor, FieldId::StageDataMotionVariant, Variant);
	Advance(2);
}

// True continues decoding. False yields until the next update.
bool ActorScript::Execute(GameValue Command)
{
	switch (int(Command))
	{
		case -2:
		{
			Runtime.SetField(Actor, FieldId::StageDataScriptOffset, -1);
			return false;
		}
		case -3:
		{
			const GameValue Facing = Runtime.Field(Actor, FieldId::StageDataFacing);
			const GameValue WorldX = Runtime.Field(Target, FieldId::StageDataWorldX);
			const GameValue WorldX3 = WorldX > Runtime.Field(Actor, FieldId::StageDataWorldX) ? 1 : 2;

			if (Facing != WorldX3)
			{
				const GameValue WorldX2 = Runtime.Field(Target, FieldId::StageDataWorldX);
				const GameValue Facing2 = WorldX2 > Runtime.Field(Actor, FieldId::StageDataWorldX) ? 1 : 2;
				Runtime.SetField(Actor, FieldId::StageDataFacing, Facing2);
			}

			Advance(1);
			return true;
		}
		case -4:
		{
			return HandleHeroCommand();
		}
		case -5:
		{
			const GameValue Facing = Runtime.Field(Target, FieldId::StageDataFacing) == 2 ? 1 : 2;
			Runtime.SetField(Actor, FieldId::StageDataFacing, Facing);
			Advance(1);
			return true;
		}
		case -6:
		{
			Runtime.SetField(Actor, FieldId::BattleActorScriptCondition, int8_t(Operand(1)));
			Advance(2);
			return true;
		}
		case -9:
		{
			MoveByOffset();
			return true;
		}
		case -10:
		{
			const GameValue CurrentSequence = Sequence();
			const GameValue NextOffset = IntMath::Add(Offset(), 1);
			Runtime.SetField(Actor, FieldId::StageDataScriptOffset, NextOffset);
			Runtime.SetField(Actor, FieldId::StageDataScriptDelay, Runtime.At(CurrentSequence, NextOffset));
			Advance(1);
			return false;
		}
		case -12:
		{
			Advance(1);
			return true;
		}
		case -13:
		{
			if (Operand(1) >= 0)
			{
				const GameValue MovementSteps2 = Runtime.Field(Actor, FieldId::StageDataMovementSteps);
				Runtime.SetAt(MovementSteps2, 0, int8_t(Operand(1)));

				if (Runtime.At(Runtime.Field(Actor, FieldId::StageDataMovementSteps), 0) > 2)
				{
					const GameValue MovementSteps = Runtime.Field(Actor, FieldId::StageDataMovementSteps);
					Runtime.SetAt(MovementSteps,
						0,
						DrawingContextLogic::PassThrough(
							Runtime, Runtime.At(Runtime.Field(Actor, FieldId::StageDataMovementSteps), 0)));
				}
			}
			else
			{
				const GameValue MovementSteps2 = Runtime.Field(Actor, FieldId::StageDataMovementSteps);
				Runtime.SetAt(
					MovementSteps2, 0, int8_t(Runtime.Field(Session, FieldId::AnimationLibraryScriptVariant)));
			}

			Advance(2);
			return true;
		}
		case -14:
		{
			const GameValue MovementSteps2 = Runtime.Field(Actor, FieldId::StageDataMovementSteps);
			Runtime.SetAt(MovementSteps2, 0, GameSessionLogic::HeroMotionValue(Runtime, Session));
			Advance(1);
			return true;
		}
		case -15:
		{
			if (Runtime.Field(Session, FieldId::AnimationLibraryStageVariant) == 1)
			{
				Advance(1);
			}
			else
			{
				Advance(5);
			}

			return true;
		}
		case -16:
		{
			if (Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 90) != 1 &&
					Runtime.Field(Actor, FieldId::BattleActorVerticalVelocity) <= 0 ||
				Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 90) == 1 &&
					Runtime.Field(Actor, FieldId::BattleActorVerticalVelocity) >= 0)
			{
				Advance(1);
				return true;
			}

			return false;
		}
		case -18:
		{
			if (Runtime.At(Runtime.Field(Actor, FieldId::BattleActorFlags), 5) != 0)
			{
				if (Runtime.At(Runtime.Field(Actor, FieldId::BattleActorFlags), 15) != 0)
				{
					Runtime.SetAt(Runtime.Field(Actor, FieldId::BattleActorFlags), 15, int8_t(0));
					Advance(3);
				}
				else
				{
					if (Runtime.Field(Actor, FieldId::StageDataHitState) == 0)
					{
						Advance(1);
					}
					else
					{
						Advance(5);
					}
				}

				return true;
			}

			return false;
		}
		case -19:
		{
			Runtime.SetField(Actor, FieldId::StageDataRestartAction, 1);
			Advance(1);
			return true;
		}
		case -23:
		{
			Advance(2);
			return true;
		}
		case -24:
		{
			PlayHeroAction();
			return false;
		}
		case -25:
		{
			BranchOnDirection();
			return true;
		}
		case -26:
		{
			BranchOnAttack();
			return true;
		}
		case -27:
		{
			Advance(1);
			return true;
		}
		case -28:
		{
			UpdateHeroValue();
			return true;
		}
		case -30:
		{
			BranchOnCounter();
			return true;
		}
		case -31:
		{
			Advance(1);

			if (IntMath::And(
					Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::StageDataHitState), 12) !=
					8 &&
				IntMath::And(
					Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::StageDataHitState), 12) !=
					4)
			{
				Advance(1);
			}

			GameSessionLogic::SetActorState(Runtime, Actor, Operand(0), 0);
			return true;
		}
		case -32:
		{
			const GameValue Counters = Runtime.Field(Session, FieldId::SessionTablesCounters);
			Runtime.SetAt(Counters, 21, int16_t(Operand(1)));
			Advance(2);
			return true;
		}
		case -35:
		{
			Runtime.SetField(Actor, FieldId::StageDataFacing, int8_t(Operand(1)));
			Advance(2);
			return true;
		}
		case -36:
		{
			if (Runtime.Field(Actor, FieldId::StageDataHitState) != 0 ||
				Runtime.Field(Actor, FieldId::BattleActorScriptCondition) != -1)
			{
				return false;
			}

			Advance(1);
			return true;
		}
		case -38:
		{
			if (Runtime.At(Runtime.Field(Actor, FieldId::BattleActorFlags), 9) == 0)
			{
				if (Runtime.At(Runtime.Field(Actor, FieldId::BattleActorFlags), 5) != 0)
				{
					Advance(1);
				}
				else
				{
					Advance(3);
				}

				return true;
			}

			return false;
		}
		case -39:
		{
			MoveToDestination();
			return true;
		}
		case -40:
		{
			Runtime.SetAt(Runtime.Field(Actor, FieldId::StageDataActionState), 0, int8_t(0));
			Runtime.SetField(Actor, FieldId::StageDataFrameIndex, 0);
			const GameValue AttackPatterns = Runtime.Field(Session, FieldId::SessionTablesAttackPatterns);
			const GameValue StageIndexEntry =
				Runtime.At(AttackPatterns, Runtime.Field(Session, FieldId::AnimationLibraryStageIndex));
			const GameValue Counter = Runtime.At(
				Runtime.At(
					Runtime.At(StageIndexEntry, Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 22)),
					1),
				2);
			const GameValue Counter2 = Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 24);
			const GameValue AttackPatterns2 = Runtime.Field(Session, FieldId::SessionTablesAttackPatterns);
			const GameValue StageIndexEntry2 =
				Runtime.At(AttackPatterns2, Runtime.Field(Session, FieldId::AnimationLibraryStageIndex));
			Runtime.SetField(Actor,
				FieldId::StageDataScriptDelay,
				IntMath::Subtract(Counter,
					IntMath::Multiply(Counter2,
						Runtime.At(
							Runtime.At(Runtime.At(StageIndexEntry2,
										   Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 22)),
								1),
							3))));
			Advance(1);
			return true;
		}
		case -41:
		{
			if (Runtime.Field(Actor, FieldId::StageDataScriptDelay) > 0)
			{
				return false;
			}

			Advance(1);
			return true;
		}
		case -42:
		{
			const GameValue Counters = Runtime.Field(Session, FieldId::SessionTablesCounters);
			Runtime.SetAt(Counters, 30, int16_t(int16_t(Runtime.Field(Target, FieldId::StageDataWorldX))));
			const GameValue Counters2 = Runtime.Field(Session, FieldId::SessionTablesCounters);
			Runtime.SetAt(Counters2, 31, int16_t(int16_t(Runtime.Field(Target, FieldId::StageDataWorldY))));
			Advance(1);
			return true;
		}
		case -43:
		{
			RestorePosition();
			return true;
		}
		case -44:
		{
			MoveRelativeToTarget();
			return true;
		}
		case -45:
		{
			const GameValue Counters = Runtime.Field(Session, FieldId::SessionTablesCounters);
			Runtime.SetAt(Counters, 25, int16_t(int16_t(Runtime.Field(Actor, FieldId::StageDataFacing))));
			Advance(1);
			return true;
		}
		case -46:
		{
			if (Runtime.At(Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::BattleActorFlags),
					16) != 0)
			{
				GameSessionLogic::SetActorState(Runtime, Actor, 17, 6);
			}
			else
			{
				Advance(1);
			}

			return true;
		}
		case -47:
		{
			MoveByDistance();
			return true;
		}
		case -49:
		{
			const GameValue CombatValues = Runtime.Field(Actor, FieldId::BattleActorCombatValues);
			const GameValue ScriptValues = Runtime.Field(Session, FieldId::ProgressDataScriptValues);
			const GameValue ExecuteEntry = Runtime.At(ScriptValues, IntMath::Subtract(ActorType, 12));
			const GameValue StateHistoryEntry =
				Runtime.At(ExecuteEntry, Runtime.At(Runtime.Field(Actor, FieldId::StageDataStateHistory), 0));
			Runtime.SetAt(CombatValues,
				9,
				int16_t(Runtime.At(
					StateHistoryEntry, Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 72))));
			const GameValue Counters = Runtime.Field(Session, FieldId::SessionTablesCounters);
			Runtime.SetAt(Counters, 72, int16_t(int16_t(IntMath::Add(Runtime.At(Counters, 72), 1))));
			Advance(1);
			return true;
		}
		case -50:
		{
			const GameValue Facing = Runtime.Field(Actor, FieldId::StageDataFacing) == 1 ? 2 : 1;
			Runtime.SetField(Actor, FieldId::StageDataFacing, Facing);
			Advance(1);
			return true;
		}
		case -52:
		{
			BranchOnSkill();
			return true;
		}
		case -53:
		{
			const GameValue Argument2 = Operand(2);
			const GameValue RandomBelow =
				DrawingContextLogic::RandomBelow(Runtime, IntMath::Add(IntMath::Subtract(Argument2, Operand(1)), 1));
			Runtime.SetField(Session, FieldId::AnimationLibraryScriptVariant, IntMath::Add(RandomBelow, Operand(1)));
			Advance(3);
			return true;
		}
		case -54:
		{
			ChooseVariant();
			return true;
		}
		case -55:
		{
			MoveOnAxes();
			return true;
		}
		case -56:
		{
			const GameValue Argument1 = Operand(1);
			const GameValue CounterEntry =
				IntMath::Add(Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 24), 1);
			Runtime.SetField(Session,
				FieldId::AnimationLibraryScriptVariant,
				IntMath::Add(Argument1, IntMath::Multiply(CounterEntry, Operand(2))));
			Advance(3);
			return true;
		}
		case -57:
		{
			const GameValue Counters = Runtime.Field(Session, FieldId::SessionTablesCounters);
			Runtime.SetAt(Counters, 26, int16_t(int16_t(Runtime.Field(Target, FieldId::StageDataFacing))));
			Advance(1);
			return true;
		}
		case -58:
		{
			const GameValue WorldX = Runtime.Field(Actor, FieldId::StageDataWorldX);
			const GameValue Facing =
				WorldX > Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 30) ? 2 : 1;
			Runtime.SetField(Actor, FieldId::StageDataFacing, Facing);
			Advance(1);
			return true;
		}
		default:
		{
			return true;
		}
	}
}

bool ActorScript::HandleHeroCommand()
{
	if (GameSessionLogic::IsHeld(Runtime, Session, 57) == 1 || GameSessionLogic::IsHeld(Runtime, Session, 55) == 1)
	{
		return false;
	}

	const GameValue Hero2 =
		Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::BattleActorActionValues);

	if (Runtime.At(Runtime.At(Runtime.At(Hero2,
								  Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero),
									  FieldId::StageDataVariantIndex)),
					   0),
			0) > 0)
	{
		const GameValue Hero3 =
			Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::BattleActorReactionOptions);
		const GameValue Hero5 =
			Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::StageDataVariantIndex);
		Runtime.SetAt(Hero3, Hero5, int8_t(int8_t(IntMath::Subtract(Runtime.At(Hero3, Hero5), 1))));
		const GameValue Hero4 =
			Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::BattleActorActionValues);
		Runtime.SetAt(Runtime.At(Runtime.At(Hero4,
									 Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero),
										 FieldId::StageDataVariantIndex)),
						  0),
			0,
			int16_t(0));
		const GameValue Hero = Runtime.Field(Session, FieldId::GameSessionHero);
		const GameValue Argument1 = Operand(1);
		GameSessionLogic::SetObjectAction(Runtime, Session, Hero, Argument1, Operand(2));
		Advance(3);
	}

	return true;
}

void ActorScript::MoveByDistance()
{
	GameValue Total = 0;
	GameValue Amount = 0;
	GameValue DestinationX = 0;
	GameValue DestinationY = 0;
	const GameValue MovementStepEntry = Runtime.At(Runtime.Field(Actor, FieldId::StageDataMovementSteps), 0);
	const GameValue AttackPatterns = Runtime.Field(Session, FieldId::SessionTablesAttackPatterns);
	const GameValue StageIndexEntry =
		Runtime.At(AttackPatterns, Runtime.Field(Session, FieldId::AnimationLibraryStageIndex));
	const GameValue Counter = Runtime.At(
		Runtime.At(
			Runtime.At(StageIndexEntry, Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 22)), 1),
		2);
	const GameValue Counter2 = Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 24);
	const GameValue AttackPatterns2 = Runtime.Field(Session, FieldId::SessionTablesAttackPatterns);
	const GameValue StageIndexEntry2 =
		Runtime.At(AttackPatterns2, Runtime.Field(Session, FieldId::AnimationLibraryStageIndex));
	const GameValue CounterEntry = IntMath::Multiply(MovementStepEntry,
		IntMath::Subtract(Counter,
			IntMath::Multiply(Counter2,
				Runtime.At(Runtime.At(Runtime.At(StageIndexEntry2,
										  Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 22)),
							   1),
					3))));
	Runtime.SetField(Actor, FieldId::StageDataMotionStartX, Runtime.Field(Actor, FieldId::StageDataWorldX));
	Runtime.SetField(Actor, FieldId::StageDataMotionStartY, Runtime.Field(Actor, FieldId::StageDataWorldY));

	switch (int(Operand(1)))
	{
		case 0:
		{
			if (Runtime.Field(Actor, FieldId::StageDataFacing) == 1)
			{
				Total = IntMath::Add(Runtime.Field(Actor, FieldId::StageDataWorldX), CounterEntry);
			}
			else
			{
				Total = IntMath::Subtract(Runtime.Field(Actor, FieldId::StageDataWorldX), CounterEntry);
			}

			DestinationX = Total;
			DestinationY = Runtime.Field(Actor, FieldId::StageDataWorldY);
			break;
		}
		case 1:
		{
			if (Runtime.Field(Actor, FieldId::StageDataFacing) == 1)
			{
				Amount = IntMath::Subtract(Runtime.Field(Actor, FieldId::StageDataWorldX), CounterEntry);
			}
			else
			{
				Amount = IntMath::Add(Runtime.Field(Actor, FieldId::StageDataWorldX), CounterEntry);
			}

			DestinationX = Amount;
			DestinationY = Runtime.Field(Actor, FieldId::StageDataWorldY);
			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue MotionCoordinates = Runtime.Field(Actor, FieldId::BattleActorMotionCoordinates);
	const GameValue WorldX = Runtime.Field(Actor, FieldId::StageDataWorldX);
	BattleActorLogic::SetCoordinatePairs(
		Runtime, MotionCoordinates, WorldX, Runtime.Field(Actor, FieldId::StageDataWorldY), DestinationX, DestinationY);
	Advance(2);
}

void ActorScript::MoveByOffset()
{
	GameValue HorizontalOffset = 0;
	const GameValue WorldX = Runtime.Field(Target, FieldId::StageDataWorldX);
	const GameValue AdjustedWorldX = IntMath::Subtract(WorldX, Runtime.Field(Actor, FieldId::StageDataWorldX));
	const GameValue WorldY = Runtime.Field(Target, FieldId::StageDataWorldY);
	const GameValue AdjustedWorldY = IntMath::Add(WorldY, DrawingContextLogic::PassThrough(Runtime, 20));
	const GameValue AdjustedWorldY2 = IntMath::Subtract(AdjustedWorldY, Runtime.Field(Actor, FieldId::StageDataWorldY));
	Runtime.SetField(Actor, FieldId::StageDataMotionStartX, Runtime.Field(Actor, FieldId::StageDataWorldX));
	Runtime.SetField(Actor, FieldId::StageDataMotionStartY, Runtime.Field(Actor, FieldId::StageDataWorldY));
	const GameValue Argument2 = Operand(2);
	GameValue DeltaX = 0;
	GameValue DeltaY = 0;

	if (Operand(1) == 1)
	{
		const GameValue Movement =
			GameSessionLogic::ComputeMovement(Runtime, AdjustedWorldX, AdjustedWorldY2, Argument2);
		DeltaX = Runtime.At(Movement, 0);
		DeltaY = Runtime.At(Movement, 1);
	}
	else
	{
		if (Operand(1) == 2)
		{
			DeltaX = Operand(2);
			DeltaY = 0;
		}
		else
		{
			if (Operand(1) == 3)
			{
				DeltaX = 0;
				DeltaY = Operand(2);
			}
			else
			{
				if (Operand(1) == 4)
				{
					const GameValue Movement = GameSessionLogic::ComputeMovement(Runtime, AdjustedWorldX, 0, Argument2);
					DeltaX = Runtime.At(Movement, 0);
					DeltaY = Runtime.At(Movement, 1);
				}
				else
				{
					if (Operand(1) == 5)
					{
						const GameValue Movement =
							GameSessionLogic::ComputeMovement(Runtime, 0, AdjustedWorldY2, Argument2);
						DeltaX = Runtime.At(Movement, 0);
						DeltaY = Runtime.At(Movement, 1);
					}
					else
					{
						if (Operand(1) != 6)
						{
							if (Operand(1) == 7)
							{
								const GameValue Counter =
									Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 30);
								const GameValue AdjustedCounter =
									IntMath::Subtract(Counter, Runtime.Field(Actor, FieldId::StageDataWorldX));
								const GameValue Counter2 =
									Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 31);
								const GameValue AdjustedCounter2 =
									IntMath::Add(Counter2, DrawingContextLogic::PassThrough(Runtime, 60));
								const GameValue AdjustedCounter3 =
									IntMath::Subtract(AdjustedCounter2, Runtime.Field(Actor, FieldId::StageDataWorldY));
								Runtime.SetField(Actor,
									FieldId::StageDataMotionStartX,
									Runtime.Field(Actor, FieldId::StageDataWorldX));
								Runtime.SetField(Actor,
									FieldId::StageDataMotionStartY,
									Runtime.Field(Actor, FieldId::StageDataWorldY));
								const GameValue Movement = GameSessionLogic::ComputeMovement(
									Runtime, AdjustedCounter, AdjustedCounter3, Argument2);
								DeltaX = Runtime.At(Movement, 0);
								DeltaY = Runtime.At(Movement, 1);
							}
							else
							{
								if (Operand(1) == 8)
								{
									const GameValue WorldX2 = Runtime.Field(Target, FieldId::StageDataWorldX);
									const GameValue AdjustedWorldX2 =
										IntMath::Subtract(WorldX2, Runtime.Field(Actor, FieldId::StageDataWorldX));
									const GameValue WorldY2 = Runtime.Field(Target, FieldId::StageDataWorldY);
									const GameValue AdjustedWorldY3 =
										IntMath::Add(WorldY2, DrawingContextLogic::PassThrough(Runtime, 110));
									const GameValue AdjustedWorldY4 = IntMath::Subtract(
										AdjustedWorldY3, Runtime.Field(Actor, FieldId::StageDataWorldY));
									const GameValue Movement = GameSessionLogic::ComputeMovement(
										Runtime, AdjustedWorldX2, AdjustedWorldY4, Argument2);
									DeltaX = Runtime.At(Movement, 0);
									DeltaY = Runtime.At(Movement, 1);
								}
							}
						}
						else
						{
							if (Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 25) == 1)
							{
								HorizontalOffset = Operand(2);
							}
							else
							{
								HorizontalOffset = IntMath::Subtract(0, Operand(2));
							}

							DeltaX = HorizontalOffset;
							DeltaY = 0;
						}
					}
				}
			}
		}
	}

	if (Operand(1) != 1)
	{
		if (Operand(1) != 2)
		{
			if (Operand(1) != 4)
			{
				if ((Operand(1) == 6) && (DeltaX == 0))
				{
					DeltaX = DrawingContextLogic::RandomBelow(Runtime, RandomRules::ActorScriptMoveByOffsetChoices);
				}
			}
			else
			{
				if (DeltaX == 0)
				{
					DeltaX = DrawingContextLogic::RandomBelow(Runtime, RandomRules::ActorScriptMoveByOffsetChoices);
				}
			}
		}
		else
		{
			if (DeltaX == 0)
			{
				DeltaX = DrawingContextLogic::RandomBelow(Runtime, RandomRules::ActorScriptMoveByOffsetChoices);
			}
		}
	}
	else
	{
		if (DeltaX == 0)
		{
			DeltaX = DrawingContextLogic::RandomBelow(Runtime, RandomRules::ActorScriptMoveByOffsetChoices);
		}
	}

	if (Operand(1) != 1)
	{
		if (Operand(1) != 3)
		{
			if ((Operand(1) == 5) && (DeltaY == 0))
			{
				DeltaY = DrawingContextLogic::RandomBelow(Runtime, RandomRules::ActorScriptMoveByOffsetChoicesStep2);
			}
		}
		else
		{
			if (DeltaY == 0)
			{
				DeltaY = DrawingContextLogic::RandomBelow(Runtime, RandomRules::ActorScriptMoveByOffsetChoicesStep2);
			}
		}
	}
	else
	{
		if (DeltaY == 0)
		{
			DeltaY = DrawingContextLogic::RandomBelow(Runtime, RandomRules::ActorScriptMoveByOffsetChoicesStep2);
		}
	}

	const GameValue MotionCoordinates = Runtime.Field(Actor, FieldId::BattleActorMotionCoordinates);
	const GameValue WorldX3 = Runtime.Field(Actor, FieldId::StageDataWorldX);
	const GameValue WorldY3 = Runtime.Field(Actor, FieldId::StageDataWorldY);
	const GameValue DestinationX = IntMath::Add(Runtime.Field(Actor, FieldId::StageDataWorldX), DeltaX);
	BattleActorLogic::SetCoordinatePairs(Runtime,
		MotionCoordinates,
		WorldX3,
		WorldY3,
		DestinationX,
		IntMath::Add(Runtime.Field(Actor, FieldId::StageDataWorldY), DeltaY));
	Advance(3);
}

void ActorScript::MoveOnAxes()
{
	GameValue Amount4 = 0;
	GameValue Amount6 = 0;
	const GameValue Argument1 = Operand(1);
	const GameValue Argument2 = Operand(2);
	Runtime.SetField(Actor, FieldId::StageDataMotionStartX, Runtime.Field(Actor, FieldId::StageDataWorldX));
	Runtime.SetField(Actor, FieldId::StageDataMotionStartY, Runtime.Field(Actor, FieldId::StageDataWorldY));
	const GameValue WorldX = Runtime.Field(Target, FieldId::StageDataWorldX);

	if (WorldX > Runtime.Field(Actor, FieldId::StageDataWorldX))
	{
		Amount4 = IntMath::Subtract(Runtime.Field(Actor, FieldId::StageDataWorldX), Argument1);
	}
	else
	{
		Amount4 = IntMath::Add(Runtime.Field(Actor, FieldId::StageDataWorldX), Argument1);
	}

	const GameValue Amount5 = Amount4;
	const GameValue WorldY = Runtime.Field(Target, FieldId::StageDataWorldY);

	if (WorldY > Runtime.Field(Actor, FieldId::StageDataWorldY))
	{
		Amount6 = IntMath::Subtract(Runtime.Field(Actor, FieldId::StageDataWorldY), Argument2);
	}
	else
	{
		Amount6 = IntMath::Add(Runtime.Field(Actor, FieldId::StageDataWorldY), Argument2);
	}

	const GameValue Amount7 = Amount6;
	const GameValue MotionCoordinates = Runtime.Field(Actor, FieldId::BattleActorMotionCoordinates);
	const GameValue WorldX2 = Runtime.Field(Actor, FieldId::StageDataWorldX);
	BattleActorLogic::SetCoordinatePairs(
		Runtime, MotionCoordinates, WorldX2, Runtime.Field(Actor, FieldId::StageDataWorldY), Amount5, Amount7);
	Advance(3);
}

void ActorScript::MoveRelativeToTarget()
{
	GameValue Amount2 = 0;
	GameValue Total2 = 0;
	GameValue Amount3 = 0;
	GameValue DestinationX = 0;
	GameValue DestinationY = 0;
	const GameValue Argument2 = Operand(2);
	const GameValue Argument3 = Operand(3);
	Runtime.SetField(Actor, FieldId::StageDataMotionStartX, Runtime.Field(Actor, FieldId::StageDataWorldX));
	Runtime.SetField(Actor, FieldId::StageDataMotionStartY, Runtime.Field(Actor, FieldId::StageDataWorldY));

	switch (int(Operand(1)))
	{
		case 0:
		{
			if (Runtime.Field(Actor, FieldId::StageDataFacing) == 1)
			{
				Amount2 = IntMath::Subtract(Runtime.Field(Target, FieldId::StageDataWorldX), Argument2);
			}
			else
			{
				Amount2 = IntMath::Add(Runtime.Field(Target, FieldId::StageDataWorldX), Argument2);
			}

			DestinationX = Amount2;
			DestinationY = Runtime.Field(Target, FieldId::StageDataWorldY);
			break;
		}
		case 1:
		{
			break;
		}
		default:
		{
			break;
		}
		case 2:
		{
			if (Runtime.Field(Actor, FieldId::StageDataFacing) == 1)
			{
				Total2 = IntMath::Add(Runtime.Field(Actor, FieldId::StageDataWorldX), Argument2);
			}
			else
			{
				Total2 = IntMath::Subtract(Runtime.Field(Actor, FieldId::StageDataWorldX), Argument2);
			}

			DestinationX = Total2;
			DestinationY = IntMath::Add(Runtime.Field(Actor, FieldId::StageDataWorldY), Argument3);
			break;
		}
		case 3:
		{
			if (Runtime.Field(Actor, FieldId::StageDataFacing) == 1)
			{
				Amount3 = IntMath::Subtract(Runtime.Field(Actor, FieldId::StageDataWorldX), Argument2);
			}
			else
			{
				Amount3 = IntMath::Add(Runtime.Field(Actor, FieldId::StageDataWorldX), Argument2);
			}

			DestinationX = Amount3;
			DestinationY = IntMath::Add(Runtime.Field(Actor, FieldId::StageDataWorldY), Argument3);
			break;
		}
	}

	const GameValue MotionCoordinates = Runtime.Field(Actor, FieldId::BattleActorMotionCoordinates);
	const GameValue WorldX = Runtime.Field(Actor, FieldId::StageDataWorldX);
	BattleActorLogic::SetCoordinatePairs(
		Runtime, MotionCoordinates, WorldX, Runtime.Field(Actor, FieldId::StageDataWorldY), DestinationX, DestinationY);
	Advance(4);
}

void ActorScript::MoveToDestination()
{
	GameValue DestinationMode = 0;
	GameValue Total3 = 0;
	GameValue Amount8 = 0;
	GameValue Total4 = 0;
	GameValue Amount9 = 0;
	GameValue Total5 = 0;
	GameValue Amount10 = 0;
	GameValue Total6 = 0;
	GameValue DestinationX = 0;
	GameValue DestinationY = 0;
	const GameValue PassThrough = DrawingContextLogic::PassThrough(Runtime, Operand(2));
	const GameValue PassThrough2 = DrawingContextLogic::PassThrough(Runtime, Operand(3));
	Runtime.SetField(Actor, FieldId::StageDataMotionStartX, Runtime.Field(Actor, FieldId::StageDataWorldX));
	Runtime.SetField(Actor, FieldId::StageDataMotionStartY, Runtime.Field(Actor, FieldId::StageDataWorldY));

	if (Operand(1) >= 0)
	{
		DestinationMode = Operand(1);
	}
	else
	{
		DestinationMode = Runtime.Field(Session, FieldId::AnimationLibraryScriptVariant);
	}

	switch (int(DestinationMode))
	{
		case 0:
		{
			if (Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::StageDataFacing) == 1)
			{
				Total3 = IntMath::Add(Runtime.Field(Target, FieldId::StageDataWorldX), PassThrough);
			}
			else
			{
				Total3 = IntMath::Subtract(Runtime.Field(Target, FieldId::StageDataWorldX), PassThrough);
			}

			DestinationX = Total3;
			DestinationY = Runtime.Field(Target, FieldId::StageDataWorldY);
			break;
		}
		case 1:
		{
			if (Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::StageDataFacing) == 1)
			{
				Amount8 = IntMath::Subtract(Runtime.Field(Target, FieldId::StageDataWorldX), PassThrough);
			}
			else
			{
				Amount8 = IntMath::Add(Runtime.Field(Target, FieldId::StageDataWorldX), PassThrough);
			}

			DestinationX = Amount8;
			DestinationY = Runtime.Field(Target, FieldId::StageDataWorldY);
			break;
		}
		case 2:
		{
			if (Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::StageDataFacing) == 1)
			{
				Total4 = IntMath::Add(Runtime.Field(Target, FieldId::StageDataWorldX), PassThrough);
			}
			else
			{
				Total4 = IntMath::Subtract(Runtime.Field(Target, FieldId::StageDataWorldX), PassThrough);
			}

			DestinationX = Total4;
			DestinationY = IntMath::Add(Runtime.Field(Target, FieldId::StageDataWorldY), PassThrough2);
			break;
		}
		case 3:
		{
			if (Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::StageDataFacing) == 1)
			{
				Amount9 = IntMath::Subtract(Runtime.Field(Target, FieldId::StageDataWorldX), PassThrough);
			}
			else
			{
				Amount9 = IntMath::Add(Runtime.Field(Target, FieldId::StageDataWorldX), PassThrough);
			}

			DestinationX = Amount9;
			DestinationY = IntMath::Add(Runtime.Field(Target, FieldId::StageDataWorldY), PassThrough2);
			break;
		}
		case 4:
		{
			if (Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::StageDataFacing) == 1)
			{
				Total5 = IntMath::Add(Runtime.Field(Target, FieldId::StageDataWorldX), PassThrough);
			}
			else
			{
				Total5 = IntMath::Subtract(Runtime.Field(Target, FieldId::StageDataWorldX), PassThrough);
			}

			DestinationX = Total5;
			DestinationY = Runtime.Field(Actor, FieldId::StageDataWorldY);
			break;
		}
		case 5:
		{
			if (Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::StageDataFacing) == 1)
			{
				Amount10 = IntMath::Subtract(Runtime.Field(Target, FieldId::StageDataWorldX), PassThrough);
			}
			else
			{
				Amount10 = IntMath::Add(Runtime.Field(Target, FieldId::StageDataWorldX), PassThrough);
			}

			DestinationX = Amount10;
			DestinationY = Runtime.Field(Actor, FieldId::StageDataWorldY);
			break;
		}
		case 6:
		{
			DestinationX = Runtime.Field(Actor, FieldId::StageDataWorldX);
			DestinationY = Runtime.Field(Target, FieldId::StageDataWorldY);
			break;
		}
		case 7:
		{
			const GameValue WorldX = Runtime.Field(Actor, FieldId::StageDataWorldX);

			if (WorldX < Runtime.Field(Target, FieldId::StageDataWorldX))
			{
				Total6 = IntMath::Add(Runtime.Field(Actor, FieldId::StageDataWorldX), PassThrough);
			}
			else
			{
				Total6 = IntMath::Subtract(Runtime.Field(Actor, FieldId::StageDataWorldX), PassThrough);
			}

			DestinationX = Total6;
			DestinationY = Runtime.Field(Actor, FieldId::StageDataWorldY);
			break;
		}
		case 8:
		{
			DestinationX = Runtime.Field(Actor, FieldId::StageDataWorldX);
			DestinationY = IntMath::Subtract(Runtime.Field(Actor, FieldId::StageDataWorldY), PassThrough2);
			break;
		}
		case 9:
		{
			DestinationX = IntMath::Subtract(Runtime.Field(Target, FieldId::StageDataWorldX), PassThrough);
			DestinationY = IntMath::Add(Runtime.Field(Target, FieldId::StageDataWorldY), PassThrough2);
			break;
		}
		case 10:
		{
			DestinationX = IntMath::Add(Runtime.Field(Target, FieldId::StageDataWorldX), PassThrough);
			DestinationY = IntMath::Add(Runtime.Field(Target, FieldId::StageDataWorldY), PassThrough2);
			break;
		}
		case 11:
		{
			DestinationX = IntMath::Subtract(Runtime.Field(Target, FieldId::StageDataWorldX), PassThrough);
			DestinationY = Runtime.Field(Target, FieldId::StageDataWorldY);
			break;
		}
		case 12:
		{
			DestinationX = IntMath::Add(Runtime.Field(Target, FieldId::StageDataWorldX), PassThrough);
			DestinationY = Runtime.Field(Target, FieldId::StageDataWorldY);
			break;
		}
		case 13:
		{
			const GameValue WorldX = Runtime.Field(Target, FieldId::StageDataWorldX);
			DestinationX = IntMath::Subtract(WorldX, Runtime.Divide(IntMath::Multiply(PassThrough, 3), 2));
			DestinationY = Runtime.Field(Target, FieldId::StageDataWorldY);
			break;
		}
		case 14:
		{
			const GameValue WorldX = Runtime.Field(Target, FieldId::StageDataWorldX);
			DestinationX = IntMath::Add(WorldX, Runtime.Divide(IntMath::Multiply(PassThrough, 3), 2));
			DestinationY = Runtime.Field(Target, FieldId::StageDataWorldY);
			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue WorldX2 = Runtime.Field(Actor, FieldId::StageDataWorldX) < DestinationX ? 1 : 2;
	Runtime.SetField(Actor, FieldId::StageDataFacing, WorldX2);
	const GameValue MotionCoordinates = Runtime.Field(Actor, FieldId::BattleActorMotionCoordinates);
	const GameValue WorldX3 = Runtime.Field(Actor, FieldId::StageDataWorldX);
	BattleActorLogic::SetCoordinatePairs(Runtime,
		MotionCoordinates,
		WorldX3,
		Runtime.Field(Actor, FieldId::StageDataWorldY),
		DestinationX,
		DestinationY);
	Advance(4);
}

GameValue ActorScript::Offset() const
{
	return Runtime.Field(Actor, FieldId::StageDataScriptOffset);
}

GameValue ActorScript::Operand(int RelativeOffset) const
{
	return Runtime.At(Sequence(), IntMath::Add(Offset(), RelativeOffset));
}

void ActorScript::PlayHeroAction()
{
	GameValue Animation = -1;

	switch (int(Runtime.At(Runtime.Field(Actor, FieldId::StageDataStateHistory), 0)))
	{
		case 11:
		{
			const GameValue HeroAttributes = Runtime.Field(Session, FieldId::ProgressDataHeroAttributes);

			switch (int(Runtime.At(
				Runtime.At(HeroAttributes,
					Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::StageDataVariantIndex)),
				0)))
			{
				case 0:
				{
					Animation = 17;
					break;
				}
				case 1:
				{
					Animation = 18;
					break;
				}
				case 2:
				{
					Animation = 19;
					break;
				}
				default:
				{
					break;
				}
			}

			break;
		}
		case 12:
		{
			Animation = 20;
			break;
		}
		case 16:
		{
			Animation = 31;
			break;
		}
		case 18:
		{
			const GameValue HeroAttributes = Runtime.Field(Session, FieldId::ProgressDataHeroAttributes);

			switch (int(Runtime.At(
				Runtime.At(HeroAttributes,
					Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::StageDataVariantIndex)),
				0)))
			{
				case 0:
				{
					Animation = 21;
					break;
				}
				case 1:
				{
					Animation = 22;
					break;
				}
				case 2:
				{
					Animation = 23;
					break;
				}
				default:
				{
					break;
				}
			}

			break;
		}
		case 19:
		{
			Animation = 24;
			break;
		}
		case 20:
		{
			const GameValue HeroAttributes = Runtime.Field(Session, FieldId::ProgressDataHeroAttributes);

			switch (int(Runtime.At(
				Runtime.At(HeroAttributes,
					Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::StageDataVariantIndex)),
				0)))
			{
				case 0:
				{
					Animation = 25;
					break;
				}
				case 1:
				{
					Animation = 26;
					break;
				}
				case 2:
				{
					Animation = 27;
					break;
				}
				default:
				{
					break;
				}
			}

			break;
		}
		case 21:
		{
			Animation = 28;
			break;
		}
		default:
		{
			break;
		}
	}

	GameSessionLogic::SetObjectAction(Runtime, Session, Actor, Animation, 1);
	Advance(1);
}

void ActorScript::RestorePosition()
{
	if (Operand(1) >= 0)
	{
		const GameValue PassThrough = DrawingContextLogic::PassThrough(Runtime, 80);

		switch (int(Operand(1)))
		{
			case 0:
			{
				const GameValue Counter = Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 30);
				Runtime.SetField(Actor,
					FieldId::StageDataWorldX,
					IntMath::Add(Counter, DrawingContextLogic::RandomRemainder(Runtime, 100)));
				const GameValue Counter2 = Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 31);
				Runtime.SetField(Actor,
					FieldId::StageDataWorldY,
					IntMath::Add(Counter2,
						DrawingContextLogic::RandomBelow(Runtime, RandomRules::ActorScriptRestorePositionChoices)));
				break;
			}
			case 1:
			{
				Runtime.SetField(Actor,
					FieldId::StageDataWorldX,
					IntMath::Subtract(
						Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 30), PassThrough));
				Runtime.SetField(Actor,
					FieldId::StageDataWorldY,
					Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 31));
				break;
			}
			case 2:
			{
				Runtime.SetField(Actor,
					FieldId::StageDataWorldX,
					IntMath::Add(Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 30), PassThrough));
				Runtime.SetField(Actor,
					FieldId::StageDataWorldY,
					Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 31));
				break;
			}
			case 3:
			{
				Runtime.SetField(Actor,
					FieldId::StageDataWorldX,
					Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 30));
				Runtime.SetField(Actor,
					FieldId::StageDataWorldY,
					IntMath::Add(Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 31), PassThrough));
				break;
			}
			default:
			{
				break;
			}
		}
	}
	else
	{
		switch (int(Runtime.Field(Session, FieldId::AnimationLibraryScriptVariant)))
		{
			case 1:
			{
				const GameValue Counter = Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 30);
				const GameValue DirectionSigns =
					Runtime.Static(Kind::DrawingContext, Shared::DrawingContextDirectionSigns);
				const GameValue CounterEntry =
					Runtime.At(DirectionSigns, Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 26));
				Runtime.SetField(Actor,
					FieldId::StageDataWorldX,
					IntMath::Add(Counter, IntMath::Multiply(CounterEntry, Operand(2))));
				Runtime.SetField(Actor,
					FieldId::StageDataWorldY,
					Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 31));
				break;
			}
			case 2:
			{
				const GameValue Counter = Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 30);
				const GameValue DirectionSigns =
					Runtime.Static(Kind::DrawingContext, Shared::DrawingContextDirectionSigns);
				const GameValue CounterEntry =
					Runtime.At(DirectionSigns, Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 26));
				Runtime.SetField(Actor,
					FieldId::StageDataWorldX,
					IntMath::Subtract(Counter, IntMath::Multiply(CounterEntry, Operand(2))));
				Runtime.SetField(Actor,
					FieldId::StageDataWorldY,
					Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 31));
				break;
			}
			default:
			{
				break;
			}
		}
	}

	Advance(2);
}

GameValue ActorScript::Sequence() const
{
	const GameValue Scripts = Runtime.At(Runtime.Field(Session, FieldId::SessionTablesActionScripts), ActorType);
	const GameValue State = Runtime.At(Runtime.Field(Actor, FieldId::StageDataStateHistory), 0);
	return Runtime.At(Scripts, State);
}

void ActorScript::UpdateHeroValue()
{
	if (Runtime.Field(Actor, FieldId::StageDataModelIndex) == 0)
	{
		if (Operand(1) == 21)
		{
			const GameValue Hero = Runtime.Field(Session, FieldId::GameSessionHero);
			const GameValue ActorStats = Runtime.Field(Session, FieldId::SessionTablesActorStats);
			BattleActorLogic::ReadActorStats(Runtime,
				Hero,
				ActorStats,
				Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 90),
				6,
				0);
			const GameValue Hero2 = Runtime.Field(Session, FieldId::GameSessionHero);
			Runtime.SetField(Hero2,
				FieldId::StageDataHitState,
				int16_t(IntMath::Or(Runtime.Field(Hero2, FieldId::StageDataHitState), 1)));
			Runtime.SetAt(Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::BattleActorFlags),
				4,
				int8_t(1));
			Runtime.SetAt(Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::BattleActorFlags),
				5,
				int8_t(0));
		}
		else
		{
			if (Operand(1) == 25)
			{
				const GameValue Hero = Runtime.Field(Session, FieldId::GameSessionHero);
				const GameValue ActorStats = Runtime.Field(Session, FieldId::SessionTablesActorStats);
				BattleActorLogic::ReadActorStats(Runtime,
					Hero,
					ActorStats,
					Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 90),
					6,
					0);
				const GameValue Hero2 = Runtime.Field(Session, FieldId::GameSessionHero);
				Runtime.SetField(Hero2,
					FieldId::StageDataHitState,
					int16_t(IntMath::Or(Runtime.Field(Hero2, FieldId::StageDataHitState), 1)));
				Runtime.SetAt(
					Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::BattleActorFlags),
					4,
					int8_t(1));
				Runtime.SetAt(
					Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::BattleActorFlags),
					5,
					int8_t(0));
			}
		}
	}
	else
	{
		if (Operand(1) == 25)
		{
			const GameValue Hero = Runtime.Field(Session, FieldId::GameSessionHero);
			const GameValue ActorStats = Runtime.Field(Session, FieldId::SessionTablesActorStats);
			BattleActorLogic::ReadActorStats(Runtime,
				Hero,
				ActorStats,
				Runtime.At(Runtime.Field(Session, FieldId::SessionTablesCounters), 90),
				6,
				0);
			const GameValue Hero2 = Runtime.Field(Session, FieldId::GameSessionHero);
			Runtime.SetField(Hero2,
				FieldId::StageDataHitState,
				int16_t(IntMath::Or(Runtime.Field(Hero2, FieldId::StageDataHitState), 1)));
			Runtime.SetAt(Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::BattleActorFlags),
				4,
				int8_t(1));
			Runtime.SetAt(Runtime.Field(Runtime.Field(Session, FieldId::GameSessionHero), FieldId::BattleActorFlags),
				5,
				int8_t(0));
		}
	}

	GameSessionLogic::SetActorState(Runtime, Actor, Operand(1), 0);
}
