#pragma once
#include "Engine.h"
#include <initializer_list>

// A frame can change the current page, hero, and input array. Resolve them from the session after callbacks.
class SessionInput
{
	public:
		SessionInput(Engine& InRuntime, GameValue InSession);

		void ProcessFrame();

	protected:
		GameValue ActorState() const;
		GameValue Counter(int Index) const;
		GameValue Field(FieldId::Index Id) const;
		bool Flag(int Index) const;
		GameValue Hero() const;
		GameValue Layer() const;
		GameValue Page() const;
		GameValue PageType() const;
		GameValue Selection(int Depth = 0) const;
		void SetCounter(int Index, GameValue Enabled);
		void SetField(FieldId::Index Id, GameValue Enabled);
		void SetFlag(int Index, bool Enabled);
		void SetLayer(GameValue Enabled);

		bool Back() const;
		void ClearKeys();
		bool Confirm() const;
		bool Held(GameValue Key) const;
		bool HeldAny(std::initializer_list<int> Keys) const;
		void Release(GameValue Key);

		void ChangeMode(GameValue Mode);
		void ChangeScreen(GameValue Screen);
		void Dispatch();
		void FinishSoundPrompt(bool Enable);
		void PlayTrack(int Slot);
		void RestoreMenu();
		void ResumePlay();
		void TriggerEvent(GameValue Event);
		void UpdateTimers();

		// Adventure and combat
		void Attack();
		void ChangeAction(int Action);
		void CompleteUpgrade();
		void DismissMessage(GameValue Screen);
		void HandleAdventure();
		void HandleDefeat();
		void HandleMovement();
		void HandlePauseMenu();
		void HandleShortcuts();
		void Interact();
		void Jump(bool Diagonal);
		void LocatePlayer();
		void UseSkill();

		// Menu screens
		void AdjustPage();
		void HandleCollection();
		void HandleInventory();
		void HandleMenu();
		void InspectItem();
		void RestoreHero();
		void SetEquipmentImages(int Sheet, GameValue Variant);
		void UseSelectedItem();

	private:
		Engine& Runtime;
		GameValue Session;
};
