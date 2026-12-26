#pragma once
#include "Controls.h"
#include "MidiPlayer.h"
#include "Presentation.h"
#include <windows.h>
#include <set>
#include <xinput.h>

struct TrainerLayout
{
	RECT Box;
	int Tabs;
	int Rows;
	int Step;
	int ValueWidth;
};

struct PadModifier
{
	bool Held = false;
	bool Used = false;
};

class Desktop
{
	public:
		explicit Desktop(bool Automated);
		~Desktop();

		inline const Path& Folder() const { return Directory; }

		inline bool Testing() const { return Test; }

		void Audio(const Bytes* Data, int Loops);
		void Log(const Wide& Message);
		void Present(Engine& Session, int Frame);
		int Run(const Wide& Command);
		void Wait(int Delay);

	protected:
		static LRESULT CALLBACK WindowProc(HWND Window, UINT Event, WPARAM W, LPARAM L);

		void ApplyController(const XINPUT_GAMEPAD& Pad);
		void Capture(const Bitmap& CapturedFrame, int Number);
		void CaptureWindow(int Number = 0);
		void CycleSpeed();
		void Draw(HDC Context);
		void HandleModifier(PadModifier& State, int Source, bool Held, bool FaceDown);
		void Input(Engine& Session);
		void Layout();
		void MeasureDisplay(int Frame);
		void OpenWindow(bool Visible);
		void PollController();
		void Pump();
		void ReadSpeed();
		void ReleaseBuffer();
		void Render(HDC Context, int Width, int Height);
		void ResetTiming();

		void Queue(int Source, int Code, bool IsDown);
		void Route(int Source, bool IsDown);
		void SampleFrame(Engine& Session, int Number);
		void SaveSpeed();
		void Script(Engine& Session, int Frame);
		void TestControls();
		void TestDisplay();
		void TestIntro(Engine& Session, int Frame);
		void TestSpeedPreferences();
		void TestTrainer();
		void ToggleMute();
		void TogglePause();
		void UpdateTitle();

		void AdjustTrainer(int Change);
		void ChangeTrainerPage(int Page);
		void ClickTrainer(int X, int Y);
		void CommitTrainer(int Value);
		void DrawTrainer(HDC Context);
		void HandleTrainer(int Source, int Code);
		void RefreshTrainer();
		void ToggleTrainer();
		TrainerLayout TrainerBounds() const;

	private:
		friend class Engine;
		bool Test;
		Presentation Video;
		int SpeedIndex = 0;
		int RenderScale = 2;
		HDC BufferContext = nullptr;
		HBITMAP BufferBitmap = nullptr;
		HGDIOBJ PreviousBitmap = nullptr;
		SIZE BufferSize{};
		bool Timing = false;
		bool Preview = false;
		bool VerifyDisplay = false;
		bool HighResolutionTimer = false;
		bool RestartClock = true;
		int MotionFrames = 0;
		int PoseFrames = 0;
		int IntermediateFrames = 0;
		int DisplayFrames = 0;
		std::chrono::steady_clock::time_point Refresh;
		std::chrono::steady_clock::time_point TimingStart;
		Path Directory;
		std::ofstream Trace;
		std::ofstream Measurements;
		ULONG_PTR Gdi = 0;
		HWND Window = nullptr;
		HFONT Normal = nullptr;
		HFONT Heading = nullptr;
		Engine* Active = nullptr;
		std::map<int, int> Pressed;
		std::set<int> Previous;
		std::set<int> Pulses;
		RECT Area{};
		Controls Bindings;
		bool Story = false;
		bool Connected = false;
		bool Paused = false;
		bool TrainerOpen = false;
		bool WasPaused = false;
		int TrainerRow = 0;
		TrainerSelection Selection;
		TrainerSheet Sheet;
		Wide TrainerNotice;
		Wide NumberInput;
		bool EditingNumber = false;
		bool Closed = false;
		bool Muted = false;
		bool Dump = false;
		bool IntroTest = false;
		bool CombatTest = false;
		bool HintTest = false;
		bool TitleTest = false;
		bool SeenPixels = false;
		PadModifier BackButton;
		PadModifier Trigger;
		MidiPlayer Music;
		int MaxFrames = 1370;
		int LastFrame = 0;
		int Changes = 0;
		int PixelHash = 0;
		std::map<int, int> Steps;
		std::chrono::steady_clock::time_point Tick;
};
