#pragma once
#include "Engine.h"

// A script step borrows the session and both actors for one update.
class ActorScript
{
	public:
		ActorScript(
			Engine& InRuntime, GameValue InSession, GameValue InActor, GameValue InTarget, GameValue InActorType);

		bool Run();

	protected:
		void Advance(int Words);
		void BranchOnAttack();
		void BranchOnCounter();
		void BranchOnDirection();
		void BranchOnSkill();
		void ChooseVariant();
		bool Execute(GameValue Command);
		bool HandleHeroCommand();
		void MoveByDistance();
		void MoveByOffset();
		void MoveOnAxes();
		void MoveRelativeToTarget();
		void MoveToDestination();
		GameValue Offset() const;
		GameValue Operand(int RelativeOffset) const;
		void PlayHeroAction();
		void RestorePosition();
		GameValue Sequence() const;
		void UpdateHeroValue();

	private:
		Engine& Runtime;
		const GameValue Session;
		const GameValue Actor;
		const GameValue Target;
		const GameValue ActorType;
};
