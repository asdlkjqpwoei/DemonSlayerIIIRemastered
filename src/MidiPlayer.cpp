#include "Config.h"
#include "MidiPlayer.h"
#include <thread>

struct TrackEvent
{
	uint64_t Tick;
	DWORD Message;
	uint32_t Tempo;
};

// The shipped files are standard MIDI format 0 or 1 with ticks per quarter note.
// Chunk lengths are checked before reading. Meta events and SysEx never reach WinMM.
class MidiReader
{
	public:
		explicit MidiReader(std::span<const uint8_t> Content);

		uint32_t Read(size_t Count);
		uint64_t ReadTrack(std::vector<TrackEvent>& Events);
		std::span<const uint8_t> Take(size_t Count);

	protected:
		uint32_t VariableLength();

	private:
		std::span<const uint8_t> BytesLeft;
};

MidiReader::MidiReader(std::span<const uint8_t> Content) : BytesLeft(Content)
{
}

uint32_t MidiReader::Read(size_t Count)
{
	uint32_t DecodedNumber = 0;

	for (uint8_t Byte : Take(Count))
	{
		DecodedNumber = (DecodedNumber << 8) | Byte;
	}

	return DecodedNumber;
}

uint64_t MidiReader::ReadTrack(std::vector<TrackEvent>& Events)
{
	uint64_t Tick = 0;
	uint32_t Status = 0;

	while (!BytesLeft.empty())
	{
		Tick += VariableLength();

		if (Tick > UINT32_MAX || BytesLeft.empty())
		{
			throw std::invalid_argument(Diagnostics::InvalidMidiDeltaTime);
		}

		if (BytesLeft.front() >= 0x80)
		{
			Status = Read(1);
		}

		if (Status == 0xff)
		{
			uint32_t Kind = Read(1);
			uint32_t Length = VariableLength();
			Status = 0;

			if (Kind == 0x51 && Length == 3)
			{
				uint32_t Tempo = Read(3);

				if (Tempo == 0)
				{
					throw std::invalid_argument(Diagnostics::ZeroMidiTempo);
				}

				Events.push_back({Tick, 0, Tempo});
			}
			else
			{
				Take(Length);

				if (Kind == 0x2f)
				{
					return Tick;
				}
			}

			continue;
		}

		if (Status == 0xf0 || Status == 0xf7)
		{
			Take(VariableLength());
			Status = 0;
			continue;
		}

		if (Status < 0x80 || Status >= 0xf0)
		{
			throw std::invalid_argument(Diagnostics::InvalidMidiStatus);
		}

		uint32_t First = Read(1);
		uint32_t Second = (Status & 0xe0) == 0xc0 ? 0 : Read(1);

		if (First > 127 || Second > 127)
		{
			throw std::invalid_argument(Diagnostics::InvalidChannelData);
		}

		Events.push_back({Tick, Status | (First << 8) | (Second << 16), 0});
	}

	throw std::invalid_argument(Diagnostics::MissingEndOfMidiTrack);
}

std::span<const uint8_t> MidiReader::Take(size_t Count)
{
	if (Count > BytesLeft.size())
	{
		throw std::invalid_argument(Diagnostics::TruncatedMidiChunk);
	}

	std::span<const uint8_t> Part = BytesLeft.first(Count);
	BytesLeft = BytesLeft.subspan(Count);
	return Part;
}

uint32_t MidiReader::VariableLength()
{
	uint32_t DecodedNumber = 0;

	for (int Index = 0; Index < 4; ++Index)
	{
		uint32_t Byte = Read(1);
		DecodedNumber = (DecodedNumber << 7) | (Byte & 0x7f);

		if (Byte < 0x80)
		{
			return DecodedNumber;
		}
	}

	throw std::invalid_argument(Diagnostics::InvalidMidiVariableLength);
}

static bool EarlierTick(const TrackEvent& Left, const TrackEvent& Right)
{
	return Left.Tick < Right.Tick;
}

MidiPlayer::~MidiPlayer()
{
	Stop();

	if (Device)
	{
		midiOutClose(Device);
	}
}

MidiScore MidiPlayer::Decode(std::span<const uint8_t> Data)
{
	MidiReader File(Data);

	if (File.Read(4) != 0x4d546864 || File.Read(4) != 6)
	{
		throw std::invalid_argument(Diagnostics::InvalidMidiHeader);
	}

	uint32_t Format = File.Read(2);
	uint32_t Tracks = File.Read(2);
	uint32_t Division = File.Read(2);

	if (Format > 1 || !Tracks || (!Format && Tracks != 1) || !Division || Division >= 0x8000)
	{
		throw std::invalid_argument(Diagnostics::UnsupportedMidiFormat);
	}

	std::vector<TrackEvent> Events;
	uint64_t End = 0;

	for (uint32_t Index = 0; Index < Tracks; ++Index)
	{
		if (File.Read(4) != 0x4d54726b)
		{
			throw std::invalid_argument(Diagnostics::MissingMidiTrack);
		}

		MidiReader Track(File.Take(File.Read(4)));
		End = std::max(End, Track.ReadTrack(Events));
	}

	// Accumulate fractions before dividing so rounding does not drift across many notes.
	std::stable_sort(Events.begin(), Events.end(), EarlierTick);
	uint64_t Tempo = 500000;
	uint64_t Previous = 0;
	uint64_t Elapsed = 0;
	MidiScore Result;

	for (const TrackEvent& Event : Events)
	{
		Elapsed += (Event.Tick - Previous) * Tempo;
		Previous = Event.Tick;

		if (Event.Tempo)
		{
			Tempo = Event.Tempo;
		}
		else
		{
			Result.Events.push_back({std::chrono::microseconds(Elapsed / Division), Event.Message});
		}
	}

	Result.Duration = std::chrono::microseconds((Elapsed + (End - Previous) * Tempo) / Division);

	if (Result.Events.empty() || Result.Duration.count() <= 0 || Result.Duration > std::chrono::hours(24))
	{
		throw std::invalid_argument(Diagnostics::InvalidMidiDuration);
	}

	return Result;
}

bool MidiPlayer::Play(std::span<const uint8_t> Data, int Loops, bool Suspended)
{
	Stop();

	try
	{
		MidiScore Track = Decode(Data);

		if (!OpenDevice())
		{
			return false;
		}

		Begin(std::move(Track), Loops, Suspended, Clock::now());
		return true;
	}

	catch (const std::invalid_argument&)
	{
		return false;
	}
}

void MidiPlayer::Stop()
{
	if (Remaining)
	{
		Silence();
	}

	Remaining = 0;
	Score = {};
}

void MidiPlayer::Suspend(bool Suspended)
{
	if (!Remaining || Suspended == Paused)
	{
		return;
	}

	Paused = Suspended;

	if (Paused)
	{
		Frozen = Clock::now();
		Silence();
	}
	else
	{
		Started += Clock::now() - Frozen;
	}
}

void MidiPlayer::WaitUntil(Clock::time_point Deadline)
{
	for (;;)
	{
		Clock::time_point Now = Clock::now();
		Clock::time_point NextEvent = Pump(Now);

		if (Now >= Deadline)
		{
			return;
		}

		std::this_thread::sleep_until(std::min(Deadline, NextEvent));
	}
}

void MidiPlayer::Exercise(std::span<const uint8_t> Data)
{
	MidiScore Track = Decode(Data);
	MidiPlayer Player;
	Clock::time_point Start = Clock::now();
	Player.Begin(Track, 2, true, Start);
	Player.Pump(Start + Track.Duration);

	if (Player.Next != 0 || Player.Remaining != 2)
	{
		throw std::runtime_error(Diagnostics::PausedMidiAdvanced);
	}

	Player.Suspend(false);
	Start = Player.Started;
	Player.Pump(Start + Track.Duration);

	if (Player.Remaining != 1)
	{
		throw std::runtime_error(Diagnostics::MidiLoopCount);
	}

	Player.Pump(Start + 2 * Track.Duration);

	if (Player.Remaining != 0)
	{
		throw std::runtime_error(Diagnostics::MidiDidNotStop);
	}

	Player.Begin(Track, -1, false, Start);
	Player.Pump(Start + 100 * Track.Duration);

	if (Player.Remaining != -1 || Player.Started != Start + 100 * Track.Duration)
	{
		throw std::runtime_error(Diagnostics::MidiInfiniteLoop);
	}

	Player.Stop();

	try
	{
		Decode(Data.first(Data.size() / 2));
		throw std::runtime_error(Diagnostics::TruncatedMidiAccepted);
	}

	catch (const std::invalid_argument&)
	{
	}
}

void MidiPlayer::Begin(MidiScore Track, int Loops, bool Suspended, Clock::time_point Now)
{
	Score = std::move(Track);
	Started = Now;
	Frozen = Now;
	Paused = Suspended;
	Remaining = Loops > 0 ? Loops : -1;
	Next = 0;
	Pump(Now);
}

bool MidiPlayer::OpenDevice()
{
	if (Device)
	{
		return true;
	}

	// Limit playback to a synthesizer. Do not send game events to an external MIDI port.
	UINT Count = midiOutGetNumDevs();

	for (UINT Index = 0; Index < Count; ++Index)
	{
		MIDIOUTCAPSW Caps{};

		if (midiOutGetDevCapsW(Index, &Caps, sizeof(Caps)) == MMSYSERR_NOERROR && Caps.wTechnology == MOD_SWSYNTH &&
			midiOutOpen(&Device, Index, 0, 0, CALLBACK_NULL) == MMSYSERR_NOERROR)
		{
			return true;
		}
	}

	Device = nullptr;
	return false;
}

MidiPlayer::Clock::time_point MidiPlayer::Pump(Clock::time_point Now)
{
	while (Remaining && !Paused)
	{
		while (Next < Score.Events.size())
		{
			const MidiEvent& Event = Score.Events[Next];
			Clock::time_point Due = Started + Event.Offset;

			if (Due > Now)
			{
				return Due;
			}

			if (Device && midiOutShortMsg(Device, Event.Message) != MMSYSERR_NOERROR)
			{
				Stop();
				return Clock::time_point::max();
			}

			++Next;
		}

		Clock::time_point End = Started + Score.Duration;

		if (End > Now)
		{
			return End;
		}

		Silence();

		if (Remaining > 0)
		{
			--Remaining;
		}

		// After system sleep skip whole missed repetitions instead of replaying them in a burst.
		int64_t Missed = (Now - End) / Score.Duration;

		if (Remaining > 0)
		{
			Remaining -= int(std::min<int64_t>(Remaining, Missed));
		}

		Started = End + Score.Duration * Missed;
		Next = 0;
	}

	return Clock::time_point::max();
}

void MidiPlayer::Silence()
{
	if (Device)
	{
		midiOutReset(Device);
	}
}
