#pragma once
#include "Engine.h"
#include <windows.h>
#include <mmsystem.h>

struct MidiEvent
{
	std::chrono::microseconds Offset;
	DWORD Message;
};

struct MidiScore
{
	std::vector<MidiEvent> Events;
	std::chrono::microseconds Duration{};
};

// Only the desktop thread owns the output handle. No driver callback or long-message buffer.
class MidiPlayer
{
	public:
		MidiPlayer() = default;
		MidiPlayer(const MidiPlayer&) = delete;
		MidiPlayer& operator=(const MidiPlayer&) = delete;
		~MidiPlayer();

		static MidiScore Decode(std::span<const uint8_t> Data);
		bool Play(std::span<const uint8_t> Data, int Loops, bool Suspended);
		void Stop();
		void Suspend(bool Paused);
		void WaitUntil(std::chrono::steady_clock::time_point Deadline);

		static void Exercise(std::span<const uint8_t> Data);

	protected:
		using Clock = std::chrono::steady_clock;
		void Begin(MidiScore Track, int Loops, bool Suspended, Clock::time_point Now);
		bool OpenDevice();
		Clock::time_point Pump(Clock::time_point Now);
		void Silence();

	private:
		HMIDIOUT Device = nullptr;
		MidiScore Score;
		size_t Next = 0;
		int Remaining = 0;
		Clock::time_point Started{};
		Clock::time_point Frozen{};
		bool Paused = false;
};
