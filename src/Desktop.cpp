#include "Desktop.h"
#include <objidl.h>
#include <gdiplus.h>
#include <xinput.h>
#include <sstream>
#include <cstdlib>
#include <mmsystem.h>

static constexpr std::array<int, 4> SpeedPercent = {DisplayRules::NormalSpeedPercent,
	DisplayRules::ModerateSpeedPercent,
	DisplayRules::FastSpeedPercent,
	DisplayRules::DoubleSpeedPercent};

static constexpr int ClientWidth = 480;
static constexpr int ClientHeight = 640;

static Wide FromUtf8(const char* Message)
{
	int Size = MultiByteToWideChar(CP_UTF8, 0, Message, -1, nullptr, 0);
	Wide Result(Size, L'\0');

	if (Size)
	{
		MultiByteToWideChar(CP_UTF8, 0, Message, -1, Result.data(), Size);
	}

	if (!Result.empty())
	{
		Result.pop_back();
	}

	return Result;
}

static void PanelFill(HDC Context, const RECT& Bounds, COLORREF Color)
{
	SetDCBrushColor(Context, Color);
	FillRect(Context, &Bounds, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
}

static void PanelText(
	HDC Context, const RECT& Bounds, const wchar_t* Caption, HFONT Font, COLORREF Color, UINT Align = DT_CENTER)
{
	RECT Copy = Bounds;
	SelectObject(Context, Font);
	SetTextColor(Context, Color);
	DrawTextW(Context, Caption, -1, &Copy, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | Align);
}

static HFONT PanelFont(int Height, int Weight)
{
	return CreateFontW(-Height,
		0,
		0,
		0,
		Weight,
		FALSE,
		FALSE,
		FALSE,
		DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS,
		CLEARTYPE_QUALITY,
		DEFAULT_PITCH,
		DesktopMessages::InterfaceFont);
}

static Path ExtendedPath(const Path& Location)
{
	const Wide Normal = std::filesystem::absolute(Location).lexically_normal().wstring();

	if (Normal.starts_with(L"\\\\?\\") || Normal.starts_with(L"\\\\.\\"))
	{
		return Normal;
	}

	if (Normal.starts_with(L"\\\\"))
	{
		return L"\\\\?\\UNC\\" + Normal.substr(2);
	}

	return L"\\\\?\\" + Normal;
}

static Path ExecutablePath()
{
	Wide Name(MAX_PATH, L'\0');

	while (true)
	{
		const DWORD Length = GetModuleFileNameW(nullptr, Name.data(), static_cast<DWORD>(Name.size()));

		if (!Length)
		{
			throw std::runtime_error(Diagnostics::ExecutablePathUnavailable);
		}

		if (Length < Name.size())
		{
			Name.resize(Length);
			return ExtendedPath(Name);
		}

		Name.resize(Name.size() * 2);
	}
}

static Path StorageDirectory(bool Automated)
{
	if (!Automated)
	{
		return ExecutablePath().parent_path();
	}

	return ExtendedPath(std::filesystem::current_path() /
		(Wide(Game.Project) + L"-Test-" + std::to_wstring(GetCurrentProcessId()) + L"-" +
			std::to_wstring(GetTickCount64())));
}

Desktop::Desktop(bool Automated) : Test(Automated), Directory(StorageDirectory(Automated))
{
	if (Test)
	{
		std::filesystem::create_directories(Directory);
	}

	Trace.open(Directory / L"Runtime.log", std::ios::binary | std::ios::trunc);
	Gdiplus::GdiplusStartupInput Options;

	if (Gdiplus::GdiplusStartup(&Gdi, &Options, nullptr) != Gdiplus::Ok)
	{
		throw std::runtime_error(Diagnostics::GdiStartupFailed);
	}

	if (!Bindings.Load(Directory / L"Controls.yaml"))
	{
		Log(DesktopMessages::DesktopNotice);
	}

	if (!Test)
	{
		ReadSpeed();
		HighResolutionTimer = timeBeginPeriod(1) == TIMERR_NOERROR;
	}

	Tick = std::chrono::steady_clock::now();
}

Desktop::~Desktop()
{
	ReleaseBuffer();
	Audio(nullptr, 0);

	if (Window)
	{
		DestroyWindow(Window);
	}

	if (Normal)
	{
		DeleteObject(Normal);
	}

	if (Heading)
	{
		DeleteObject(Heading);
	}

	if (HighResolutionTimer)
	{
		timeEndPeriod(1);
	}

	Gdiplus::GdiplusShutdown(Gdi);
}

void Desktop::Audio(const Bytes* Data, int Loops)
{
	if (Test)
	{
		return;
	}

	if (!Data)
	{
		Music.Stop();
	}
	else if (!Music.Play(*Data, Loops, Muted || Paused))
	{
		Log(DesktopMessages::DesktopNotice2);
	}
}

void Desktop::Log(const Wide& Message)
{
	int Size = WideCharToMultiByte(CP_UTF8, 0, Message.data(), int(Message.size()), nullptr, 0, nullptr, nullptr);
	std::string Buffer(Size, ' ');

	if (Size)
	{
		WideCharToMultiByte(CP_UTF8, 0, Message.data(), int(Message.size()), Buffer.data(), Size, nullptr, nullptr);
	}

	Trace << LastFrame << " " << Buffer << std::endl;
}

void Desktop::Present(Engine& Session, int Frame)
{
	LastFrame = Frame;
	Story = Session.InStory();

	if (Test)
	{
		if (Preview || VerifyDisplay)
		{
			MeasureDisplay(Frame);
		}

		if (!Timing && Measurements.is_open() && Frame > 1)
		{
			SampleFrame(Session, Frame);
		}

		Script(Session, Frame);

		if (!Timing && Measurements.is_open())
		{
			Tick = std::chrono::steady_clock::now();
		}

		return;
	}

	Pump();
}

int Desktop::Run(const Wide& Command)
{
	Engine Session(*this);
	Active = &Session;
	try
	{
		if (Command == L"--test")
		{
			// Check the real location without writing any test records beside the executable.
			const Path Portable = StorageDirectory(false);
			const Path Program = ExecutablePath();

			if (!std::filesystem::equivalent(Portable / Program.filename(), Program) ||
				std::filesystem::equivalent(Directory, Portable))
			{
				throw std::runtime_error(Diagnostics::UnexpectedStorageDirectory);
			}

			Log(L"PASS executable-relative storage and isolated test directory");
			Session.Exercise();
			OpenWindow(false);
			TestControls();
			Log(L"PASS native");
			return 0;
		}

		if (Test)
		{
			std::wistringstream Options(Command);
			Wide Action;
			Options >> Action;

			Timing = Action == L"--pace" || Action == L"--pace4";
			Preview = Action == L"--preview" || Action == L"--preview4";
			RenderScale = Action == L"--pace4" || Action == L"--preview4" ? 4 : 2;
			VerifyDisplay = Action == L"--display";

			if (!Timing && !Preview && !VerifyDisplay && Action != L"--smoke" && Action != L"--profile" &&
				Action != L"--probe" && Action != L"--intro" && Action != L"--combat" && Action != L"--menus" &&
				Action != L"--hints")
			{
				return 2;
			}

			if (VerifyDisplay)
			{
				TestDisplay();
			}

			if (Timing)
			{
				OpenWindow(false);
				MaxFrames = 220;
				HighResolutionTimer = timeBeginPeriod(1) == TIMERR_NOERROR;
				Measurements.open(Directory / L"Presentation.csv");

				if (!Measurements)
				{
					throw std::runtime_error(Diagnostics::UnableToWritePresentationTiming);
				}

				Measurements << "DisplayFrame,GameFrame,ElapsedUs,Motion\n";
			}

			if (Action == L"--profile")
			{
				OpenWindow(false);
				Measurements.open(Directory / L"Frames.csv");

				if (!Measurements)
				{
					throw std::runtime_error(Diagnostics::UnableToWriteFrameSamples);
				}

				Measurements << "Frame,GameMs,SimulationAndPaintUs,WindowDrawUs\n";
			}

			Dump = Action == L"--probe" || Preview;
			IntroTest = Action == L"--intro";
			CombatTest = Action == L"--combat";
			TitleTest = Action == L"--menus";
			HintTest = Action == L"--hints";

			if (HintTest)
			{
				MaxFrames = 1100;
			}

			if (CombatTest || TitleTest)
			{
				OpenWindow(false);
				MaxFrames = CombatTest ? 1100 : 270;
			}

			if (IntroTest)
			{
				MaxFrames = 1100;
				Steps = {{20, VK_RETURN},
					{50, VK_RETURN},
					{75, VK_RETURN},
					{100, VK_RETURN},
					{125, VK_RETURN},
					{145, VK_RETURN},
					{165, VK_RETURN},
					{185, VK_RETURN},
					{220, VK_ESCAPE},
					{240, VK_RETURN},
					{260, VK_RETURN},
					{285, VK_RETURN},
					{310, VK_RETURN},
					{318, 'J'},
					{320, 408},
					{338, 'L'},
					{340, 409}};
			}
			else if (Dump || (Timing && Command != Action))
			{
				if (!(Options >> MaxFrames) || MaxFrames <= 0 || (Timing && MaxFrames < 120))
				{
					return 2;
				}

				Path Fixture = ExtendedPath(std::filesystem::current_path() / L"Fixture");

				if (std::filesystem::is_directory(Fixture))
				{
					for (const std::filesystem::directory_entry& File : std::filesystem::directory_iterator(Fixture))
					{
						if (File.is_regular_file() && File.path().extension() == L".rms")
						{
							std::filesystem::copy_file(File.path(), Directory / File.path().filename());
						}
					}
				}

				int Frame, Code;

				while (Options >> std::ws && !Options.eof())
				{
					if (!(Options >> Frame >> Code) || Frame <= 0 || Frame > MaxFrames)
					{
						return 2;
					}

					Steps[Frame] = Code;
				}
			}
			else
			{
				Steps = {{20, -6},
					{50, -5},
					{75, -6},
					{100, -5},
					{125, -6},
					{145, -5},
					{165, -6},
					{185, -5},
					{220, -7},
					{240, -6},
					{260, -5},
					{285, -6},
					{310, -6},
					{330, -5},
					{350, -7},
					{370, -6},
					{390, -5},
					{410, -5},
					{430, -6},
					{450, -6},
					{470, -5},
					{490, -4},
					{520, -5},
					{540, -6},
					{570, -5},
					{590, -6},
					{610, -7},
					{640, -7},
					{670, -7},
					{1160, 103},
					{1180, -2},
					{1200, -6},
					{1220, -5}};

				for (int I = 0; I < 32; ++I)
				{
					Steps[684 + 14 * I] = (I % 3 == 2) ? -7 : -5;
				}

				if (TitleTest)
				{
					Steps.erase(Steps.lower_bound(220), Steps.end());
				}
			}
		}
		else
		{
			OpenWindow(true);
		}

		Session.Boot();

		if (CombatTest && LastFrame == MaxFrames)
		{
			TitleTest = true;
			MaxFrames = 420;
			Steps.erase(Steps.lower_bound(220), Steps.end());
			LastFrame = 0;
			Video.Reset();
			Engine Reloaded(*this);
			Active = &Reloaded;
			Reloaded.Boot();
			Active = &Session;
		}

		if (Test)
		{
			Log(L"frames " + std::to_wstring(LastFrame) + L" changes " + std::to_wstring(Changes));

			if (LastFrame < MaxFrames || (!IntroTest && (!SeenPixels || Changes < 2)))
			{
				return 3;
			}

			if (VerifyDisplay || Preview)
			{
				Log(L"Motion frames " + std::to_wstring(MotionFrames) + L" distinct midpoints " +
					std::to_wstring(IntermediateFrames) + L" pose frames " + std::to_wstring(PoseFrames));
			}

			if (Timing && DisplayFrames < 100)
			{
				throw std::runtime_error(Diagnostics::InsufficientPresentationSamples);
			}

			Log(L"PASS game");
		}
	}

	catch (const Fault&)
	{
		Log(L"Unhandled game exception");

		if (!Test)
		{
			MessageBoxW(Window, DesktopMessages::DesktopNotice3, Game.Title, MB_OK | MB_ICONERROR);
		}

		return 2;
	}

	catch (const std::exception& Error)
	{
		Log(FromUtf8(Error.what()));

		if (!Test)
		{
			MessageBoxW(Window, FromUtf8(Error.what()).c_str(), Game.Title, MB_OK | MB_ICONERROR);
		}

		return 1;
	}

	return 0;
}

void Desktop::Wait(int Delay)
{
	using Clock = std::chrono::steady_clock;
	constexpr std::chrono::nanoseconds FrameTime(16666667);

	if (Test && (!Timing || LastFrame < MaxFrames - 120))
	{
		return;
	}

	if (Story && Active && Active->Skipping())
	{
		Delay = 1;
	}
	else if (Story && Previous.contains(FastForward))
	{
		Delay = std::max(1, Delay / 4);
	}

	if (RestartClock)
	{
		ResetTiming();
	}

	const Clock::duration Interval = std::chrono::microseconds(int64_t(Delay) * 100000 / SpeedPercent[SpeedIndex]);
	const Clock::time_point Start = Tick;
	Tick += Interval;

	// Refresh deadlines are independent of the native logic step and the story speed multiplier.
	while (Refresh < Tick)
	{
		Music.WaitUntil(Refresh);

		if (!Test)
		{
			Pump();

			if (RestartClock)
			{
				ResetTiming();
				return;
			}
		}

		const double Phase = std::chrono::duration<double>(Refresh - Start + FrameTime).count() /
			std::chrono::duration<double>(Interval).count();
		Video.Compose(Phase);

		if (Timing)
		{
			HDC Context = GetDC(Window);
			Draw(Context);
			GdiFlush();
			ReleaseDC(Window, Context);
			const Clock::time_point Now = Clock::now();

			if (!DisplayFrames)
			{
				TimingStart = Now;
			}

			++DisplayFrames;
			Measurements << DisplayFrames << ',' << LastFrame << ','
						 << std::chrono::duration_cast<std::chrono::microseconds>(Now - TimingStart).count() << ','
						 << Video.HasMotion() << '\n';
		}
		else
		{
			InvalidateRect(Window, nullptr, FALSE);
			UpdateWindow(Window);
		}

		Refresh += FrameTime;

		if (Refresh + FrameTime < Clock::now())
		{
			Refresh = Clock::now();
		}
	}

	Music.WaitUntil(Tick);

	if (Clock::now() - Tick > std::max(Interval, Clock::duration(FrameTime)))
	{
		ResetTiming();
	}
}

LRESULT CALLBACK Desktop::WindowProc(HWND Handle, UINT Event, WPARAM W, LPARAM L)
{
	if (Event == WM_NCCREATE)
	{
		Desktop* Owner = static_cast<Desktop*>(reinterpret_cast<CREATESTRUCTW*>(L)->lpCreateParams);
		SetWindowLongPtrW(Handle, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(Owner));
		Owner->Window = Handle;
	}

	Desktop* Owner = reinterpret_cast<Desktop*>(GetWindowLongPtrW(Handle, GWLP_USERDATA));

	if (!Owner)
	{
		return DefWindowProcW(Handle, Event, W, L);
	}

	if (Event == WM_SYSKEYDOWN || Event == WM_SYSKEYUP)
	{
		if (W != VK_F10 || (L & (1LL << 29)))
		{
			return DefWindowProcW(Handle, Event, W, L);
		}

		Owner->Route(int(W), Event == WM_SYSKEYDOWN);
		return 0;
	}
	else if (Event == WM_KEYDOWN || Event == WM_KEYUP)
	{
		if (Event == WM_KEYDOWN && (L & (1LL << 30)))
		{
			return 0;
		}

		Owner->Route(int(W), Event == WM_KEYDOWN);
		return 0;
	}
	else if (Event == WM_LBUTTONDOWN || Event == WM_RBUTTONDOWN)
	{
		if (Owner->TrainerOpen)
		{
			if (Event == WM_RBUTTONDOWN)
			{
				Owner->ToggleTrainer();
			}
			else
			{
				Owner->ClickTrainer(short(LOWORD(L)), short(HIWORD(L)));
			}

			return 0;
		}

		SetCapture(Handle);
		Owner->Queue(Event == WM_LBUTTONDOWN ? 300 : 301, Event == WM_LBUTTONDOWN ? Confirm : Back, true);
		return 0;
	}
	else if (Event == WM_LBUTTONUP || Event == WM_RBUTTONUP)
	{
		Owner->Queue(Event == WM_LBUTTONUP ? 300 : 301, 0, false);

		if (!Owner->Pressed.contains(300) && !Owner->Pressed.contains(301) && GetCapture() == Handle)
		{
			ReleaseCapture();
		}

		return 0;
	}

	switch (Event)
	{
		case WM_SETCURSOR:
		{
			if (LOWORD(L) == HTCLIENT)
			{
				SetCursor(Owner->TrainerOpen ? LoadCursorW(nullptr, IDC_ARROW) : nullptr);
				return TRUE;
			}

			return DefWindowProcW(Handle, Event, W, L);
		}
		case WM_GETMINMAXINFO:
		{
			reinterpret_cast<MINMAXINFO*>(L)->ptMinTrackSize = {256, 360};
			return 0;
		}
		case WM_CLOSE:
		{
			Owner->Closed = true;
			return 0;
		}
		case WM_SIZE:
		{
			Owner->Layout();
			return 0;
		}
		case WM_ERASEBKGND:
		{
			return 1;
		}
		case WM_PAINT:
		{
			PAINTSTRUCT State{};
			HDC Context = BeginPaint(Handle, &State);
			Owner->Draw(Context);
			EndPaint(Handle, &State);
			return 0;
		}
		case WM_KILLFOCUS:
		{
			Owner->BackButton = {};
			Owner->Trigger = {};
			Owner->Pressed.clear();
			Owner->Pulses.clear();

			if (Owner->TrainerOpen)
			{
				Owner->WasPaused = true;
			}

			if (!Owner->Paused)
			{
				Owner->TogglePause();
			}

			return 0;
		}
		case WM_CAPTURECHANGED:
		{
			Owner->Queue(300, 0, false);
			Owner->Queue(301, 0, false);
			return 0;
		}
		default:
		{
			return DefWindowProcW(Handle, Event, W, L);
		}
	}
}

void Desktop::ApplyController(const XINPUT_GAMEPAD& Pad)
{
	WORD Buttons = Connected ? Pad.wButtons : 0;

	bool BackHeld = (Buttons & XINPUT_GAMEPAD_BACK) != 0;
	bool TriggerHeld = Connected && Pad.bLeftTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD;
	bool FaceDown = (Buttons & (XINPUT_GAMEPAD_A | XINPUT_GAMEPAD_B | XINPUT_GAMEPAD_X | XINPUT_GAMEPAD_Y)) != 0;
	HandleModifier(BackButton, 405, BackHeld, FaceDown);
	HandleModifier(Trigger, 420, TriggerHeld, FaceDown);

	for (int Index = 0; Index < 16; ++Index)
	{
		if (Index == 5)
		{
			continue;
		}

		bool Held = (Buttons & (1 << Index)) != 0;
		int Source = 400 + Index;
		// Keep the physical face button as the latch key, even if the modifier is released first.
		int Binding = Source;

		if (Index >= 12 && (TriggerHeld || BackHeld))
		{
			Binding = (TriggerHeld ? 444 : 440) + Index - 12;
		}

		Queue(Source, Bindings.Lookup(Binding, Story), Held);
	}

	Route(421, Connected && Pad.bRightTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD);
	Route(426, Connected && Pad.sThumbLY > 16000);
	Route(427, Connected && Pad.sThumbLY < -16000);
	Route(428, Connected && Pad.sThumbLX < -16000);
	Route(429, Connected && Pad.sThumbLX > 16000);
	Route(431, Connected && Pad.sThumbRY > 16000);
	Route(432, Connected && Pad.sThumbRY < -16000);
	Route(433, Connected && Pad.sThumbRX < -16000);
	Route(434, Connected && Pad.sThumbRX > 16000);
}

void Desktop::Capture(const Bitmap& CapturedFrame, int Number)
{
	BITMAPFILEHEADER Header{};
	Header.bfType = 0x4D42;
	Header.bfOffBits = sizeof(Header) + sizeof(BITMAPINFOHEADER);
	Header.bfSize = Header.bfOffBits + DWORD(CapturedFrame.Pixels.size() * 4);
	BITMAPINFOHEADER Info{sizeof(Info), CapturedFrame.Width, -CapturedFrame.Height, 1, 32, BI_RGB};
	std::ofstream File(Directory / (std::to_wstring(Number) + L".bmp"), std::ios::binary);
	File.write(reinterpret_cast<const char*>(&Header), sizeof(Header));
	File.write(reinterpret_cast<const char*>(&Info), sizeof(Info));
	File.write(reinterpret_cast<const char*>(CapturedFrame.Pixels.data()), CapturedFrame.Pixels.size() * 4);
}

void Desktop::CaptureWindow()
{
	const int Width = 240 * RenderScale;
	const int Height = 320 * RenderScale;
	Bitmap Snapshot{Width, Height, std::vector<uint32_t>(size_t(Width) * Height)};
	BITMAPINFO Info{};
	Info.bmiHeader = {sizeof(BITMAPINFOHEADER), Width, -Height, 1, 32, BI_RGB};
	void* Data = nullptr;
	HDC Buffer = CreateCompatibleDC(nullptr);
	HBITMAP Full = CreateDIBSection(Buffer, &Info, DIB_RGB_COLORS, &Data, nullptr, 0);
	HGDIOBJ Original = Buffer && Full ? SelectObject(Buffer, Full) : nullptr;

	if (Original && Data)
	{
		Render(Buffer, Width, Height);
		GdiFlush();
		std::copy_n(static_cast<const uint32_t*>(Data), Snapshot.Pixels.size(), Snapshot.Pixels.data());
		SelectObject(Buffer, Original);
	}

	DeleteObject(Full);
	DeleteDC(Buffer);

	if (!Original || !Data)
	{
		throw std::runtime_error(Diagnostics::ProfilingDrawFailed);
	}

	Capture(Snapshot, 0);
}

void Desktop::CycleSpeed()
{
	SpeedIndex = (SpeedIndex + 1) % int(SpeedPercent.size());
	RestartClock = true;

	if (!Test)
	{
		SaveSpeed();
	}

	UpdateTitle();
}

void Desktop::Draw(HDC Context)
{
	RECT Client{};
	GetClientRect(Window, &Client);

	if (!Client.right || !Client.bottom)
	{
		return;
	}

	// A single opaque DIB transfer needs no staging surface. Keep one for the pause overlay and letterbox.
	if (!Paused && Area.left == 0 && Area.top == 0 && Area.right == Client.right && Area.bottom == Client.bottom)
	{
		Render(Context, Client.right, Client.bottom);
		return;
	}

	if (BufferSize.cx != Client.right || BufferSize.cy != Client.bottom)
	{
		ReleaseBuffer();
		BufferContext = CreateCompatibleDC(Context);
		BufferBitmap = CreateCompatibleBitmap(Context, Client.right, Client.bottom);
		PreviousBitmap = BufferContext && BufferBitmap ? SelectObject(BufferContext, BufferBitmap) : nullptr;

		if (!PreviousBitmap)
		{
			ReleaseBuffer();
			Render(Context, Client.right, Client.bottom);
			return;
		}

		BufferSize = {Client.right, Client.bottom};
	}

	Render(BufferContext, Client.right, Client.bottom);
	BitBlt(Context, 0, 0, Client.right, Client.bottom, BufferContext, 0, 0, SRCCOPY);
}

void Desktop::HandleModifier(PadModifier& State, int Source, bool Held, bool FaceDown)
{
	if (State.Held && !Held && Connected && !State.Used)
	{
		Route(Source, true);
		Route(Source, false);
	}

	State.Held = Held;
	State.Used = Held && (State.Used || FaceDown);
}

void Desktop::Input(Engine& Session)
{
	std::set<int> Current;

	if (!Paused)
	{
		Current.swap(Pulses);

		for (int Code : Current)
		{
			Previous.erase(Code);
		}

		for (const std::pair<const int, int>& Key : Pressed)
		{
			if (Key.second && (Story || (Key.second != FastForward && Key.second != Skip)))
			{
				Current.insert(Key.second);
			}
		}
	}

	for (int Code : Previous)
	{
		if (Code < 100 && !Current.contains(Code))
		{
			Session.Key(Code, false);
		}
	}

	for (int Code : Current)
	{
		if (!Previous.contains(Code))
		{
			if (Code >= 100 && Code < 200)
			{
				Session.Reward(Code - 100);
				UpdateTitle();
			}
			else if (Code < 100)
			{
				Session.Key(Code, true);
			}
		}
	}

	Previous.swap(Current);
}

void Desktop::Layout()
{
	RECT Client{0, 0, 240 * RenderScale, 320 * RenderScale};

	if (Window)
	{
		GetClientRect(Window, &Client);
	}

	// Fit the entire 3:4 canvas. Leave equal bars on opposite sides when resized.
	int Unit = std::min(int(Client.right) / 3, int(Client.bottom) / 4);
	int X = (Client.right - Unit * 3) / 2;
	int Y = (Client.bottom - Unit * 4) / 2;
	Area = {X, Y, X + Unit * 3, Y + Unit * 4};

	if (Window && Unit > 0)
	{
		RenderScale = Unit * 3 > ClientWidth ? 4 : 2;
	}

	if (!Normal)
	{
		Normal = PanelFont(15, FW_MEDIUM);
		Heading = PanelFont(19, FW_BOLD);
	}
}

void Desktop::MeasureDisplay(int Frame)
{
	if (!Video.IsReady())
	{
		throw std::runtime_error(Diagnostics::MissingRecordedCanvas);
	}

	if (Video.HasMotion())
	{
		++MotionFrames;
		PoseFrames += Video.HasPoseMotion() ? 1 : 0;
		Video.Compose(0);
		const std::vector<uint32_t> Start = Video.FrameImage().Pixels;
		Video.Compose(0.5);
		const std::vector<uint32_t> Middle = Video.FrameImage().Pixels;
		Video.Compose(1.0);

		if (Middle != Start && Middle != Video.FrameImage().Pixels)
		{
			++IntermediateFrames;

			if (Preview && (IntermediateFrames == 1 || IntermediateFrames % 30 == 0))
			{
				Capture({Video.FrameImage().Width, Video.FrameImage().Height, Start}, 300000 + Frame);
				Capture({Video.FrameImage().Width, Video.FrameImage().Height, Middle}, 400000 + Frame);
				Capture(Video.FrameImage(), 500000 + Frame);
			}
		}
	}
	else
	{
		Video.Compose(1.0);
	}

	const Bitmap& Image = Video.FrameImage();

	if (Video.Scale() != RenderScale || Image.Width != CanvasSize::Width * RenderScale ||
		Image.Height != CanvasSize::Height * RenderScale || Image.Pixels.size() != size_t(Image.Width) * Image.Height)
	{
		throw std::runtime_error(Diagnostics::InvalidHdCanvas);
	}

	if (Preview && (Frame == 1 || Frame % 100 == 0 || Frame == MaxFrames || Steps.contains(Frame)))
	{
		Capture(Image, 200000 + Frame);
	}
}

void Desktop::OpenWindow(bool Visible)
{
	WNDCLASSW Class{};
	Class.lpfnWndProc = WindowProc;
	Class.hInstance = GetModuleHandleW(nullptr);
	Class.hCursor = nullptr;
	Class.lpszClassName = L"OfflineMidletWindow";
	Class.hIcon = LoadIconW(Class.hInstance, MAKEINTRESOURCEW(102));
	RegisterClassW(&Class);
	RECT Size{0, 0, CanvasSize::Width * RenderScale, CanvasSize::Height * RenderScale};
	AdjustWindowRect(&Size, WS_OVERLAPPEDWINDOW, FALSE);
	Window = CreateWindowW(Class.lpszClassName,
		Game.Title,
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		Size.right - Size.left,
		Size.bottom - Size.top,
		nullptr,
		nullptr,
		Class.hInstance,
		this);

	if (!Window)
	{
		throw std::runtime_error(Diagnostics::WindowCreationFailed);
	}

	Layout();
	UpdateTitle();

	if (Visible)
	{
		ShowWindow(Window, SW_SHOW);
	}
}

void Desktop::PollController()
{
	XINPUT_STATE State{};
	Connected = false;

	if (GetForegroundWindow() == Window)
	{
		for (DWORD Index = 0; Index < 4; ++Index)
		{
			if (XInputGetState(Index, &State) == ERROR_SUCCESS)
			{
				Connected = true;
				break;
			}
		}
	}

	ApplyController(State.Gamepad);
}

void Desktop::Pump()
{
	do
	{
		MSG Message{};

		while (PeekMessageW(&Message, nullptr, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&Message);
			DispatchMessageW(&Message);
		}

		if (Closed)
		{
			throw Finished{};
		}

		PollController();

		if (Paused)
		{
			if (Active && !Previous.empty())
			{
				Input(*Active);
			}

			Video.Compose(1.0);
			InvalidateRect(Window, nullptr, FALSE);
			UpdateWindow(Window);
			Sleep(20);
		}
	} while (Paused);
}

void Desktop::ReadSpeed()
{
	const Path Settings = Directory / L"Display.yaml";
	std::ifstream InputFile(Settings);

	if (!InputFile)
	{
		return;
	}

	int Percent = 0;
	bool HasSpeed = false;
	std::string Row;

	while (std::getline(InputFile, Row))
	{
		std::istringstream Entry(Row.substr(0, Row.find('#')));
		std::string Key;

		// Ignore the retired field in older profiles, even when its value is obsolete.
		if (!(Entry >> Key) || Key == "Mode:")
		{
			continue;
		}

		if (Key != "Speed:" || HasSpeed)
		{
			Log(DesktopMessages::DesktopNotice5);
			return;
		}

		std::string Extra;

		if (!(Entry >> Percent) || Entry >> Extra)
		{
			Log(DesktopMessages::DesktopNotice4);
			return;
		}

		HasSpeed = true;
	}

	const int Index = int(std::find(SpeedPercent.begin(), SpeedPercent.end(), Percent) - SpeedPercent.begin());

	if (!HasSpeed || Index == int(SpeedPercent.size()))
	{
		Log(DesktopMessages::DesktopNotice6);
		return;
	}

	SpeedIndex = Index;
}

void Desktop::ReleaseBuffer()
{
	if (PreviousBitmap)
	{
		SelectObject(BufferContext, PreviousBitmap);
		PreviousBitmap = nullptr;
	}

	if (BufferBitmap)
	{
		DeleteObject(BufferBitmap);
		BufferBitmap = nullptr;
	}

	if (BufferContext)
	{
		DeleteDC(BufferContext);
		BufferContext = nullptr;
	}

	BufferSize = {};
}

void Desktop::Render(HDC Context, int Width, int Height)
{
	constexpr COLORREF Dark = RGB(12, 13, 16);

	if (Area.left || Area.top || Area.right != Width || Area.bottom != Height)
	{
		PanelFill(Context, {0, 0, Width, Height}, Dark);
	}

	const Bitmap& CapturedFrame = Video.FrameImage();

	if (!Video.IsReady() || CapturedFrame.Pixels.empty())
	{
		PanelFill(Context, Area, Dark);
	}
	else
	{
		BITMAPINFO Info{};
		Info.bmiHeader = {sizeof(BITMAPINFOHEADER), CapturedFrame.Width, -CapturedFrame.Height, 1, 32, BI_RGB};
		SetStretchBltMode(Context, COLORONCOLOR);
		StretchDIBits(Context,
			Area.left,
			Area.top,
			Area.right - Area.left,
			Area.bottom - Area.top,
			0,
			0,
			CapturedFrame.Width,
			CapturedFrame.Height,
			CapturedFrame.Pixels.data(),
			&Info,
			DIB_RGB_COLORS,
			SRCCOPY);
	}

	if (TrainerOpen)
	{
		DrawTrainer(Context);
	}
	else if (Paused)
	{
		constexpr COLORREF Gold = RGB(252, 197, 116);
		constexpr COLORREF Paper = RGB(241, 238, 229);
		SetBkMode(Context, TRANSPARENT);
		int Center = (Area.top + Area.bottom) / 2;
		const bool ShowKeys = Bindings.Lookup('1', Story) == GameSpeed && Bindings.Lookup('2', Story) == OpenTrainer &&
			Area.right - Area.left >= 300;
		PanelFill(Context, {Area.left, Center - 44, Area.right, Center + (ShowKeys ? 72 : 44)}, Dark);
		PanelText(Context, {Area.left, Center - 34, Area.right, Center}, DesktopMessages::PauseTitle, Heading, Gold);
		PanelText(Context, {Area.left, Center, Area.right, Center + 34}, DesktopMessages::ResumeHint, Normal, Paper);

		if (ShowKeys)
		{
			PanelText(Context,
				{Area.left, Center + 32, Area.right, Center + 61},
				DesktopMessages::PauseShortcuts,
				Normal,
				Gold);
		}
	}
}

void Desktop::ResetTiming()
{
	Tick = std::chrono::steady_clock::now();
	Refresh = Tick;
	RestartClock = false;
}

void Desktop::Queue(int Source, int Code, bool IsDown)
{
	if (!IsDown)
	{
		Pressed.erase(Source);
		return;
	}

	// Latch until release. A held bumper must never fire a shortcut when a cutscene ends.
	if ((!Code && !TrainerOpen) || Pressed.contains(Source))
	{
		return;
	}

	if (Active && Code && !TrainerOpen && Code != OpenTrainer)
	{
		Active->UseController(Source >= 400);
	}

	if (Code == OpenTrainer || TrainerOpen)
	{
		Pressed.emplace(Source, 0);
		HandleTrainer(Source, Code);
		return;
	}

	if (Code == GameSpeed)
	{
		Pressed.emplace(Source, 0);
		CycleSpeed();
		return;
	}

	if (Code == Pause || Code == Mute || Paused)
	{
		Pressed.emplace(Source, 0);

		if (Code == Mute)
		{
			ToggleMute();
		}
		else if (Code == Pause || Code == Confirm || Code == Back || Code == Attack)
		{
			TogglePause();
		}

		return;
	}

	bool AlreadyHeld = false;

	for (const std::pair<const int, int>& Entry : Pressed)
	{
		if (Entry.second == Code)
		{
			AlreadyHeld = true;
			break;
		}
	}

	Pressed.emplace(Source, Code);

	if (!AlreadyHeld)
	{
		Pulses.insert(Code);
	}
}

void Desktop::Route(int Source, bool IsDown)
{
	Queue(Source, Bindings.Lookup(Source, Story && !Paused), IsDown);
}

// The profiling replay excludes scripted input, file I/O, audio and sleeps. The window stays hidden.
void Desktop::SampleFrame(Engine& Session, int Number)
{
	using Clock = std::chrono::steady_clock;
	Video.Compose(1.0);
	Clock::time_point Painted = Clock::now();
	HDC Context = GetDC(Window);

	if (!Context)
	{
		throw std::runtime_error(Diagnostics::ProfilingDrawFailed);
	}

	Draw(Context);
	GdiFlush();
	ReleaseDC(Window, Context);
	Clock::time_point Drawn = Clock::now();
	Measurements << Number << ',' << Session.GameTime() << ','
				 << std::chrono::duration_cast<std::chrono::microseconds>(Painted - Tick).count() << ','
				 << std::chrono::duration_cast<std::chrono::microseconds>(Drawn - Painted).count() << '\n';
}

void Desktop::SaveSpeed()
{
	const Path File = Directory / L"Display.yaml";
	const Path Temporary = Directory / (L"Display-" + std::to_wstring(GetCurrentProcessId()) + L".tmp");
	std::ofstream Data(Temporary);
	Data << "Speed: " << SpeedPercent[SpeedIndex] << '\n';
	Data.close();

	if (!Data || !MoveFileExW(Temporary.c_str(), File.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
	{
		DeleteFileW(Temporary.c_str());
		Log(DesktopMessages::DesktopNotice7);
	}
}

void Desktop::Script(Engine& Session, int Frame)
{
	if (IntroTest)
	{
		TestIntro(Session, Frame);
		return;
	}

	const Bitmap& CapturedFrame = Session.Screen();
	uint32_t Hash = 0;

	for (size_t Index = 0; Index < CapturedFrame.Pixels.size(); Index += 11)
	{
		uint32_t Pixel = CapturedFrame.Pixels[Index] & 0xffffff;
		SeenPixels |= Pixel != 0;
		Hash = (Hash * 16777619) ^ Pixel;
	}

	if (PixelHash != int(Hash))
	{
		++Changes;
	}

	PixelHash = int(Hash);

	if (Dump && (Frame == 1 || Frame % 10 == 0 || Frame == MaxFrames || Steps.contains(Frame)))
	{
		Capture(CapturedFrame, Frame);
	}

	if (HintTest && Frame == MaxFrames)
	{
		Session.ExerciseHints();
		throw Finished{};
	}

	if (TitleTest && Frame == 270)
	{
		Session.ExerciseTitle(CombatTest);
	}

	if (Frame == MaxFrames && (CombatTest || TitleTest))
	{
		if (!TitleTest)
		{
			Video.Compose(1.0);
			TestTrainer();
			Session.ExerciseCombat();
		}
		else if (CombatTest && !Session.FinishedIntro())
		{
			throw std::runtime_error(Diagnostics::IntroDidNotEndCleanlyInGameplay);
		}

		throw Finished{};
	}

	if (Steps.contains(Frame - 2) && Steps.at(Frame - 2) < 100)
	{
		Session.Key(Steps.at(Frame - 2), false);
	}

	if (Steps.contains(Frame))
	{
		int Code = Steps.at(Frame);

		if (Code >= 100)
		{
			Session.Reward(Code - 100);
			UpdateTitle();
		}
		else
		{
			Session.Key(Code, true);
		}
	}

	if (Frame >= MaxFrames)
	{
		if (Dump)
		{
			if (!Preview)
			{
				Video.Compose(1.0);
			}

			Layout();
			CaptureWindow();
		}

		Session.Validate(!Dump && !Timing);
		throw Finished{};
	}
}

void Desktop::TestControls()
{
	SendMessageW(Window, WM_SYSKEYDOWN, VK_F10, 0);
	SendMessageW(Window, WM_SYSKEYUP, VK_F10, 0);
	SendMessageW(Window, WM_KEYDOWN, VK_PAUSE, 0);
	SendMessageW(Window, WM_KEYUP, VK_PAUSE, 0);

	if (Paused || Bindings.Lookup(VK_F10, false) || Bindings.Lookup(VK_PAUSE, false))
	{
		throw std::runtime_error(Diagnostics::UnexpectedOldPauseBinding);
	}

	SendMessageW(Window, WM_KEYDOWN, VK_OEM_4, 0);
	SendMessageW(Window, WM_KEYUP, VK_OEM_4, 0);

	if (!Paused)
	{
		throw std::runtime_error(Diagnostics::PauseBinding);
	}

	SendMessageW(Window, WM_KEYDOWN, VK_ESCAPE, 0);
	SendMessageW(Window, WM_KEYUP, VK_ESCAPE, 0);

	if (Paused || !Pulses.empty())
	{
		throw std::runtime_error(Diagnostics::PauseResumeLeakedAKey);
	}

	SendMessageW(Window, WM_KEYDOWN, VK_OEM_6, 0);
	SendMessageW(Window, WM_KEYUP, VK_OEM_6, 0);

	if (!Muted || !Pulses.empty())
	{
		throw std::runtime_error(Diagnostics::MuteBinding);
	}

	SendMessageW(Window, WM_KEYDOWN, VK_OEM_6, 0);
	SendMessageW(Window, WM_KEYUP, VK_OEM_6, 0);

	for (int Position : {0, 1, 300, ClientWidth})
	{
		LPARAM Point = MAKELPARAM(Position, Position / 2);
		SendMessageW(Window, WM_MOUSEMOVE, 0, Point);
		SendMessageW(Window, WM_LBUTTONDOWN, MK_LBUTTON, Point);
		SendMessageW(Window, WM_LBUTTONUP, 0, Point);
		SendMessageW(Window, WM_RBUTTONDOWN, MK_RBUTTON, Point);
		SendMessageW(Window, WM_RBUTTONUP, 0, Point);

		if (Pulses != std::set<int>{Confirm, Back} || !Pressed.empty())
		{
			throw std::runtime_error(Diagnostics::PointerLocationAffectedActions);
		}

		Pulses.clear();
	}

	for (int Key :
		std::array<int, 15>{'K', 'M', 'N', 'Q', 'E', VK_RETURN, 'J', VK_ESCAPE, 'L', 'U', 'I', 'O', 'P', VK_F1, VK_F2})
	{
		SendMessageW(Window, WM_KEYDOWN, Key, 0);
		SendMessageW(Window, WM_KEYUP, Key, 0);
	}

	if (Pulses != std::set<int>{Attack, Confirm, Back, Digit1, Digit3, Digit7, Digit9, Digit0, Star, Hash} || Muted ||
		Bindings.Lookup('K', false) != Digit9 || Bindings.Lookup('M', false) != Digit0 ||
		Bindings.Lookup('Q', false) != Digit1 || Bindings.Lookup('E', false) != Digit3 ||
		Bindings.Lookup('W', false) != Up || Bindings.Lookup('S', false) != Down ||
		Bindings.Lookup('A', false) != Left || Bindings.Lookup('D', false) != Right ||
		Bindings.Lookup('J', false) != Attack || Bindings.Lookup('1', false) != GameSpeed ||
		Bindings.Lookup('2', false) != OpenTrainer || Bindings.Lookup('3', false) ||
		Bindings.Lookup('N', false) != Digit7 || Bindings.Lookup('7', false) || Bindings.Lookup(VK_NUMPAD7, false) ||
		Bindings.Lookup(VK_NUMPAD1, false) || Bindings.Lookup(VK_NUMPAD3, false) || Paused || !Pressed.empty() ||
		Bindings.Lookup('J', true) != FastForward || Bindings.Lookup('L', true) != Skip ||
		Bindings.Lookup('L', false) != Back || Bindings.Lookup(VK_ESCAPE, false) != Back)
	{
		throw std::runtime_error(Diagnostics::KeyboardMapping);
	}

	Pulses.clear();
	Connected = true;
	XINPUT_GAMEPAD Pad{};
	Pad.wButtons = XINPUT_GAMEPAD_A | XINPUT_GAMEPAD_B | XINPUT_GAMEPAD_X | XINPUT_GAMEPAD_Y |
		XINPUT_GAMEPAD_LEFT_SHOULDER | XINPUT_GAMEPAD_RIGHT_SHOULDER;
	Pad.bRightTrigger = 180;
	ApplyController(Pad);
	ApplyController({});

	if (Pulses != std::set<int>{Attack, Confirm, Back, Digit1, Digit3, Digit7} || !Pressed.empty())
	{
		throw std::runtime_error(Diagnostics::ControllerMapping);
	}

	Pulses.clear();
	constexpr WORD Faces[] = {XINPUT_GAMEPAD_X, XINPUT_GAMEPAD_Y, XINPUT_GAMEPAD_A, XINPUT_GAMEPAD_B};
	constexpr int Actions[] = {Digit9, Digit0, Star, Hash};

	for (int Index = 0; Index < 4; ++Index)
	{
		Pad = {};
		Pad.bLeftTrigger = 200;
		ApplyController(Pad);
		Pad.wButtons = Faces[Index];
		ApplyController(Pad);
		Pad.bLeftTrigger = 0;
		ApplyController(Pad);
		ApplyController({});

		if (Pulses != std::set<int>{Actions[Index]} || !Pressed.empty())
		{
			throw std::runtime_error(Diagnostics::TriggerChordLeakedAFaceButton);
		}

		Pulses.clear();
	}

	Pad = {};
	Pad.bLeftTrigger = 190;
	Pad.wButtons = XINPUT_GAMEPAD_A;
	ApplyController(Pad);
	Pad.wButtons = 0;
	ApplyController(Pad);
	Pad.wButtons = XINPUT_GAMEPAD_B;
	ApplyController(Pad);
	ApplyController({});

	if (Pulses != std::set<int>{Star, Hash} || !Pressed.empty())
	{
		throw std::runtime_error(Diagnostics::MultipleActionsOnOneTriggerHold);
	}

	Pulses.clear();
	Story = true;
	Pad = {};
	Pad.wButtons = XINPUT_GAMEPAD_LEFT_SHOULDER | XINPUT_GAMEPAD_RIGHT_SHOULDER;
	ApplyController(Pad);
	Story = false;
	ApplyController(Pad);
	ApplyController({});

	if (Pulses != std::set<int>{FastForward, Skip} || !Pressed.empty())
	{
		throw std::runtime_error(Diagnostics::CutsceneBindingsLeakedIntoGameplay);
	}

	Pulses.clear();
	Pad.wButtons = XINPUT_GAMEPAD_LEFT_SHOULDER;
	ApplyController(Pad);
	ApplyController({});
	Pad.wButtons = XINPUT_GAMEPAD_BACK;
	ApplyController(Pad);
	ApplyController({});

	if (Pulses != std::set<int>{Digit7} || Bindings.Lookup(405, false) || !Pressed.empty())
	{
		throw std::runtime_error(Diagnostics::LeftShoulderDidNotReturnToDigit7AfterTheCutscene);
	}

	Pulses.clear();
	ApplyController(Pad);
	Pad.wButtons |= XINPUT_GAMEPAD_A;
	ApplyController(Pad);
	ApplyController({});

	if (Pulses != std::set<int>{Reward1})
	{
		throw std::runtime_error(Diagnostics::ControllerChord);
	}

	Pulses.clear();
	Connected = false;
	std::ifstream File(Directory / L"Controls.yaml", std::ios::binary);
	std::ostringstream Profile;
	Profile << File.rdbuf();
	std::string Edited = Profile.str();
	Edited.replace(Edited.find(Diagnostics::JPadrt), 10, Diagnostics::ZPadrt);
	Controls Custom;
	Custom.Parse(Edited);

	if (Custom.Lookup('Z', false) != Attack || Custom.Lookup('J', false) || Custom.Lookup('J', true) != FastForward)
	{
		throw std::runtime_error(Diagnostics::CustomProfile);
	}

	Edited.replace(Edited.find(Diagnostics::ZPadrt), 10, Diagnostics::LPadrt);

	try
	{
		Custom.Parse(Edited);
		throw std::runtime_error(Diagnostics::ConflictingBindingAccepted);
	}

	catch (const std::invalid_argument&)
	{
		if (Custom.Lookup('Z', false) != Attack)
		{
			throw std::runtime_error(Diagnostics::BadProfileCorruptedTheCurrentMapping);
		}
	}

	if (Area.left != 0 || Area.top != 0 || Area.right != ClientWidth || Area.bottom != ClientHeight)
	{
		throw std::runtime_error(Diagnostics::GameMustFillTheInitialClientArea);
	}

	SetWindowPos(Window, nullptr, 0, 0, 560, 590, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
	RedrawWindow(Window, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
	Layout();

	if (4 * (Area.right - Area.left) != 3 * (Area.bottom - Area.top))
	{
		throw std::runtime_error(Diagnostics::ResizeDistortedTheCanvas);
	}
}

void Desktop::TestDisplay()
{
	if (Bindings.Lookup(VK_F2, false) || Bindings.Lookup(VK_F2, true) || Bindings.Lookup(VK_F3, false) != GameSpeed ||
		Bindings.Lookup(VK_F11, false) || Bindings.Lookup('2', false) != OpenTrainer)
	{
		throw std::runtime_error(Diagnostics::UnexpectedShortcut);
	}

	Controls Legacy;
	std::ifstream Defaults(Directory / L"Controls.yaml");
	std::ostringstream Contents;
	Contents << Defaults.rdbuf();
	const std::string Document = Contents.str();
	const std::string Existing = Document.substr(0, Document.find("GameSpeed:"));
	std::string OldLayout = Existing;
	OldLayout.replace(OldLayout.find("Q, PadX"), 1, "K");
	OldLayout.replace(OldLayout.find("E, PadY"), 1, "M");
	OldLayout.insert(OldLayout.find("Num2,"), "2, ");
	OldLayout.erase(OldLayout.find("K, U,"), 3);
	OldLayout.erase(OldLayout.find("M, I,"), 3);
	Legacy.Parse(OldLayout + "GameSpeed: [F3]\nFullscreen: [F11]\n");

	if (Legacy.Lookup(VK_F2, false) || Legacy.Lookup(VK_F11, true) || Legacy.Lookup('2', false) != OpenTrainer ||
		Legacy.Lookup('1', false) != GameSpeed || Legacy.Lookup('K', false) != Digit9 ||
		Legacy.Lookup('M', false) != Digit0 || Legacy.Lookup('Q', false) != Digit1 ||
		Legacy.Lookup('E', false) != Digit3 ||
		Legacy.Expand(L"{Digit1} {Digit3} {Digit9} {Digit0}", false) != L"Q E K M" ||
		Legacy.Expand(L"{FastForward} {Skip}", true) != L"LB RB")
	{
		throw std::runtime_error(Diagnostics::LegacyControlProfileLostDefaults);
	}

	Legacy.Parse(Document + "DisplayMode: [F2]\n");

	if (Legacy.Lookup(VK_F2, false) || Legacy.Lookup(VK_F2, true) || Legacy.Lookup('J', false) != Attack)
	{
		throw std::runtime_error(Diagnostics::LegacyControlProfileLostDefaults);
	}

	Legacy.Parse(Existing + "DisplayMode: [F4]\nGameSpeed: [F1]\n");

	if (Legacy.Lookup(VK_F3, false) || Legacy.Lookup(VK_F4, false) || Legacy.Lookup(VK_F1, false) != GameSpeed)
	{
		throw std::runtime_error(Diagnostics::OverwroteCustomSpeedBinding);
	}

	OpenWindow(false);
	TestSpeedPreferences();
	RECT Bounds{};
	GetWindowRect(Window, &Bounds);
	Route(VK_F11, true);
	Route(VK_F11, false);

	RECT Restored{};
	GetWindowRect(Window, &Restored);

	if (IsWindowVisible(Window) || !EqualRect(&Bounds, &Restored) || (GetWindowLongPtrW(Window, GWL_STYLE) & WS_POPUP))
	{
		throw std::runtime_error(Diagnostics::WindowMode);
	}

	Presentation Sample;
	Bitmap Canvas{240, 320, std::vector<uint32_t>(240 * 320, 0xff050506)};
	const std::array<uint32_t, 4> Sheet = {0xffff4400, 0xffff4400, 0xff227733, 0};
	Sample.Begin(Canvas);
	Sample.Track({5, 2, 1, 10, 10});
	Sample.DrawSpriteRegion(10, 10, 2, 2, Sheet);
	Sample.End(Canvas);
	Sample.Begin(Canvas);
	Sample.Track({5, 2, 1, 14, 10});
	Sample.DrawSpriteRegion(14, 10, 2, 2, Sheet);
	Sample.Track({});
	Sample.Solid(13, 10, 1, 1, 0xff0066ff);
	Sample.End(Canvas);
	Sample.Compose(0.5);
	const Bitmap& Half = Sample.FrameImage();

	if (Half.Width != 480 || Half.Height != 640 || Half.Pixels[20 * 480 + 24] != Sheet[0] ||
		Half.Pixels[20 * 480 + 26] != 0xff0066ff || Half.Pixels[20 * 480 + 28] != 0xff050506)
	{
		throw std::runtime_error(Diagnostics::IncorrectSpritePositionOrOverlayOrdering);
	}

	Sample.Begin(Canvas);
	Sample.Track({5, 3, 1, 16, 10});
	Sample.DrawSpriteRegion(16, 10, 2, 2, Sheet);
	Sample.End(Canvas);

	if (Sample.HasMotion())
	{
		throw std::runtime_error(Diagnostics::ChangedActionMustResetMotion);
	}

	Sample.Forget(5);
	Sample.Begin(Canvas);
	Sample.Track({5, 3, 1, 18, 10});
	Sample.DrawSpriteRegion(18, 10, 2, 2, Sheet);
	Sample.End(Canvas);

	if (Sample.HasMotion())
	{
		throw std::runtime_error(Diagnostics::RecycledActorInheritedMotion);
	}

	Sample.Reset();
	const SpriteRegion Sleeve{30, 2, 8, 2, 2, 0};

	for (int X : {10, 14})
	{
		Sample.Begin(Canvas);
		Sample.Track({5, 3, 1, 8, 8});
		Sample.DrawSpriteRegion(X, 10, 2, 2, Sheet, Sleeve);
		Sample.End(Canvas);
	}

	Sample.Compose(0.5);

	if (!Sample.HasPoseMotion() || Sample.FrameImage().Pixels[20 * 480 + 24] != Sheet[0])
	{
		throw std::runtime_error(Diagnostics::StationaryActorLostMovingPart);
	}

	Sample.Begin(Canvas);
	Sample.Track({5, 3, 1, 8, 8});
	Sample.DrawSpriteRegion(16, 10, 2, 2, Sheet, {30, 2, 8, 2, 2, 2});
	Sample.End(Canvas);

	if (Sample.HasMotion())
	{
		throw std::runtime_error(Diagnostics::NewSpriteTransformInheritedMotion);
	}

	Sample.Begin(Canvas, 4, 1);
	Sample.Track({5, 3, 1, 12, 8});
	Sample.DrawSpriteRegion(12, 10, 2, 2, Sheet);
	Sample.End(Canvas);
	Sample.Compose(1.0);
	const Bitmap& Large = Sample.FrameImage();

	if (Sample.HasMotion() || Large.Width != 960 || Large.Height != 1280 || Large.Pixels[40 * 960 + 48] != Sheet[0] ||
		Large.Pixels[47 * 960 + 55] != 0xff050506)
	{
		throw std::runtime_error(Diagnostics::IncorrectSpritePositionOrOverlayOrdering);
	}

	// The inner corner must be antialiased at both window sizes.
	constexpr uint32_t Light = 0xffffffff;
	constexpr uint32_t Dark = 0xff000000;
	constexpr std::array<uint32_t, 9> Corner = {Light, Light, Dark, Light, Dark, Dark, Dark, Dark, Dark};

	for (int Scale : {2, 4})
	{
		Sample.Begin(Canvas, Scale);
		Sample.DrawSpriteRegion(0, 0, 3, 3, Corner);
		Sample.End(Canvas);
		Sample.Compose(1.0);
		const Bitmap& Image = Sample.FrameImage();
		const uint32_t Edge = Image.Pixels[size_t(Scale) * Image.Width + Scale];

		if (Edge == Light || Edge == Dark)
		{
			throw std::runtime_error(Diagnostics::InvalidHdCanvas);
		}
	}

	Log(L"PASS HD only, inactive F2, legacy profiles, speed, 2x/4x filtering, poses, action cuts and recycled actors");
}

void Desktop::TestIntro(Engine& Session, int Frame)
{
	XINPUT_GAMEPAD Pad{};
	Connected = true;

	if (Steps.contains(Frame))
	{
		int Source = Steps.at(Frame);

		if (Source == 408 || Source == 409 || Source == 'J' || Source == 'L')
		{
			int Expected = Source == 408 || Source == 'J' ? FastForward : Skip;

			if (!Story || Bindings.Lookup(Source, Story) != Expected)
			{
				throw std::runtime_error(Diagnostics::StoryControlsDidNotActivate);
			}
		}

		if (Source == 408 || Source == 409)
		{
			Pad.wButtons = Source == 408 ? XINPUT_GAMEPAD_LEFT_SHOULDER : XINPUT_GAMEPAD_RIGHT_SHOULDER;
		}
		else
		{
			Route(Source, true);
			Route(Source, false);
		}
	}

	ApplyController(Pad);

	if (Frame == MaxFrames)
	{
		if (Story || Session.Skipping() || !Session.FinishedIntro() || !Previous.empty())
		{
			throw std::runtime_error(Diagnostics::IntroDidNotEndCleanlyInGameplay);
		}

		Log(L"PASS story controls and return to gameplay");
		throw Finished{};
	}
}

void Desktop::TestSpeedPreferences()
{
	const Path Settings = Directory / L"Display.yaml";

	for (int OldMode : {0, 1, 2})
	{
		std::ofstream Old(Settings);
		Old << "Mode: " << OldMode << "\nSpeed: " << SpeedPercent[2] << '\n';
		Old.close();
		SpeedIndex = 0;
		ReadSpeed();

		if (SpeedIndex != 2)
		{
			throw std::runtime_error(Diagnostics::PresentationPreferencesOrKeyLatch);
		}
	}

	SpeedIndex = 0;
	SendMessageW(Window, WM_KEYDOWN, VK_F2, 0);
	SendMessageW(Window, WM_KEYDOWN, VK_F2, 1LL << 30);
	SendMessageW(Window, WM_KEYUP, VK_F2, 0);
	wchar_t Caption[256]{};
	GetWindowTextW(Window, Caption, int(std::size(Caption)));

	if (SpeedIndex || !Pulses.empty() || !Pressed.empty() ||
		std::wstring_view(Caption).find(DesktopMessages::EnhancedMode) == Wide::npos)
	{
		throw std::runtime_error(Diagnostics::UnexpectedShortcut);
	}

	Route(VK_F3, true);
	Route(VK_F3, true);
	Route(VK_F3, false);
	SaveSpeed();
	SpeedIndex = 0;
	ReadSpeed();
	std::ifstream Saved(Settings);
	std::string Line;
	std::getline(Saved, Line);

	if (SpeedIndex != 1 || Line != "Speed: " + std::to_string(SpeedPercent[1]) ||
		Saved.peek() != std::char_traits<char>::eof() || !Pulses.empty() || !Pressed.empty())
	{
		throw std::runtime_error(Diagnostics::PresentationPreferencesOrKeyLatch);
	}

	for (int Index = 1; Index < int(SpeedPercent.size()); ++Index)
	{
		Route('1', true);
		Route('1', false);
	}

	if (SpeedIndex)
	{
		throw std::runtime_error(Diagnostics::SpeedCycle);
	}
}

void Desktop::ToggleMute()
{
	Muted = !Muted;

	Music.Suspend(Muted || Paused);
	UpdateTitle();
}

void Desktop::TogglePause()
{
	Paused = !Paused;
	RestartClock = true;
	Pulses.clear();
	Music.Suspend(Muted || Paused);
}

void Desktop::UpdateTitle()
{
	if (!Window)
	{
		return;
	}

	Wide Title = Game.Title;
	Title += DesktopMessages::EnhancedMode;
	Title += L"  ·  " + std::to_wstring(SpeedPercent[SpeedIndex]) + L"%";

	if (Muted)
	{
		Title += DesktopMessages::Muted;
	}

	if (Active && Active->Combat() != CombatSettings{})
	{
		Title += DesktopMessages::TrainerBadge;
	}
	else if (Bindings.Lookup('2', false) == OpenTrainer)
	{
		Title += DesktopMessages::TrainerShortcut;
	}

	SetWindowTextW(Window, Title.c_str());
}

void Desktop::AdjustTrainer(int Change)
{
	CombatSettings Next = Active->Combat();

	if (TrainerRow == 0)
	{
		Next.OneHit = Change ? Change > 0 : !Next.OneHit;
	}
	else if (TrainerRow == 1)
	{
		Next.Invincible = Change ? Change > 0 : !Next.Invincible;
	}
	else if (TrainerRow == 2 || TrainerRow == 3)
	{
		int& Percent = TrainerRow == 2 ? Next.Movement : Next.Attack;
		Percent = Change
			? std::clamp(
				  Percent + Change * CombatRules::TrainerStep, CombatRules::TrainerMinimum, CombatRules::TrainerMaximum)
			: 100;
	}
	else if (TrainerRow == 4)
	{
		Next = {};
	}
	else
	{
		ToggleTrainer();
		return;
	}

	Active->ApplyCombat(Next);
	UpdateTitle();
	InvalidateRect(Window, nullptr, FALSE);
}

void Desktop::ClickTrainer(int X, int Y)
{
	const RECT Box = TrainerBounds();

	if (!PtInRect(&Box, {X, Y}))
	{
		return;
	}

	const int Step = (Box.bottom - Box.top - 106) / 5;
	const int Offset = Y - Box.top - 68;

	if (Step <= 0 || Offset < 0 || Offset >= 5 * Step)
	{
		return;
	}

	TrainerRow = Offset / Step;

	if (TrainerRow == 4)
	{
		TrainerRow += X >= (Box.left + Box.right) / 2;
	}
	else if (TrainerRow >= 2)
	{
		if (X >= Box.right - 46 || (X >= Box.right - 151 && X < Box.right - 105))
		{
			AdjustTrainer(X >= Box.right - 46 ? 1 : -1);
		}

		return;
	}

	AdjustTrainer(0);
}

void Desktop::DrawTrainer(HDC Context)
{
	constexpr COLORREF Ink = RGB(18, 20, 29);
	constexpr COLORREF Paper = RGB(248, 244, 228);
	constexpr COLORREF Gold = RGB(249, 197, 106);
	constexpr COLORREF Jade = RGB(117, 230, 186);
	constexpr COLORREF Dim = RGB(180, 185, 197);
	constexpr COLORREF Focus = RGB(68, 49, 43);
	constexpr COLORREF Tile = RGB(34, 38, 51);
	const RECT Box = TrainerBounds();
	const int LeftEdge = Box.left;
	const int RightEdge = Box.right;
	const int TopEdge = Box.top;
	const int Width = RightEdge - LeftEdge;
	const int Step = (Box.bottom - Box.top - 106) / 5;
	const CombatSettings& Values = Active->Combat();
	const wchar_t* Names[] = {DesktopMessages::TrainerKill,
		DesktopMessages::TrainerDefense,
		DesktopMessages::TrainerRun,
		DesktopMessages::TrainerAttack};
	const int Saved = SaveDC(Context);
	SetBkMode(Context, TRANSPARENT);
	PanelFill(Context, Box, Ink);
	PanelFill(Context, {LeftEdge, TopEdge, RightEdge, TopEdge + 3}, Gold);
	PanelText(Context,
		{LeftEdge + 14, TopEdge + 6, RightEdge, TopEdge + 41},
		DesktopMessages::TrainerTitle,
		Heading,
		Gold,
		DT_LEFT);
	PanelText(Context,
		{LeftEdge + 14, TopEdge + 39, RightEdge, TopEdge + 59},
		DesktopMessages::TrainerSubtitle,
		Normal,
		Dim,
		DT_LEFT);

	for (int Index = 0; Index < 4; ++Index)
	{
		const int Y = TopEdge + 68 + Step * Index;
		const int BottomEdge = Y + Step - 5;
		const bool Selected = Index == TrainerRow;
		PanelFill(Context, {LeftEdge + 8, Y, RightEdge - 8, BottomEdge}, Selected ? Focus : Tile);

		if (Selected)
		{
			PanelFill(Context, {LeftEdge + 8, Y, LeftEdge + 11, BottomEdge}, Gold);
		}

		PanelText(Context, {LeftEdge + 16, Y, RightEdge, BottomEdge}, Names[Index], Normal, Paper, DT_LEFT);

		if (Index < 2)
		{
			const bool Enabled = Index ? Values.Invincible : Values.OneHit;
			PanelText(Context,
				{RightEdge - 86, Y, RightEdge - 13, BottomEdge},
				Enabled ? DesktopMessages::TrainerOn : DesktopMessages::TrainerOff,
				Normal,
				Enabled ? Jade : Dim);
		}
		else
		{
			const int Percent = Index == 2 ? Values.Movement : Values.Attack;
			const Wide Value = std::to_wstring(Percent) + L"%";
			PanelText(Context, {RightEdge - 151, Y, RightEdge - 105, BottomEdge}, L"−", Heading, Gold);
			PanelText(Context,
				{RightEdge - 105, Y, RightEdge - 46, BottomEdge},
				Value.c_str(),
				Normal,
				Percent == 100 ? Paper : Jade);
			PanelText(Context, {RightEdge - 46, Y, RightEdge - 8, BottomEdge}, L"+", Heading, Gold);
		}
	}

	const int Buttons = TopEdge + 68 + 4 * Step;

	for (int Index = 0; Index < 2; ++Index)
	{
		const bool Selected = TrainerRow == 4 + Index;
		const RECT Button{
			LeftEdge + 8 + Index * Width / 2, Buttons, LeftEdge + (Index + 1) * Width / 2 - 8, Buttons + Step - 3};
		PanelFill(Context, Button, Selected ? Gold : Tile);
		PanelText(Context,
			Button,
			Index ? DesktopMessages::TrainerClose : DesktopMessages::TrainerReset,
			Normal,
			Selected ? Ink : Paper);
	}

	PanelText(
		Context, {LeftEdge, Box.bottom - 36, RightEdge, Box.bottom - 3}, DesktopMessages::TrainerHint, Normal, Dim);
	RestoreDC(Context, Saved);
}

void Desktop::HandleTrainer(int Source, int Code)
{
	if (Code == OpenTrainer || Source == VK_ESCAPE || Code == Back || Code == Pause)
	{
		ToggleTrainer();
	}
	else if (Code == Up || Code == Down)
	{
		TrainerRow = (TrainerRow + (Code == Up ? 5 : 1)) % 6;
	}
	else if (Code == Left || Code == Right)
	{
		if (TrainerRow >= 4)
		{
			TrainerRow = Code == Left ? 4 : 5;
		}
		else
		{
			AdjustTrainer(Code == Left ? -1 : 1);
		}
	}
	else if (Code == Confirm || Code == Attack || Source == VK_SPACE)
	{
		AdjustTrainer(0);
	}
}

void Desktop::ToggleTrainer()
{
	if (!TrainerOpen)
	{
		WasPaused = Paused;
		TrainerRow = 0;
	}

	TrainerOpen = !TrainerOpen;
	Pulses.clear();

	for (std::pair<const int, int>& Entry : Pressed)
	{
		Entry.second = 0;
	}

	if (Paused != (TrainerOpen || WasPaused))
	{
		TogglePause();
	}

	SetCursor(TrainerOpen ? LoadCursorW(nullptr, IDC_ARROW) : nullptr);
	RestartClock = true;
	InvalidateRect(Window, nullptr, FALSE);
}

RECT Desktop::TrainerBounds() const
{
	const int Width = std::min(428, int(Area.right - Area.left) - 8);
	const int Height = std::min(432, int(Area.bottom - Area.top) - 12);
	const int X = (Area.left + Area.right - Width) / 2;
	const int Y = (Area.top + Area.bottom - Height) / 2;
	return {X, Y, X + Width, Y + Height};
}

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR Arguments, int)
{
	Wide Command = Arguments;
	const bool Automated = !Command.empty();
	try
	{
		SetProcessDPIAware();
		Desktop Host(Automated);
		return Host.Run(Command);
	}

	catch (const std::exception& Error)
	{
		if (!Automated)
		{
			MessageBoxW(nullptr, FromUtf8(Error.what()).c_str(), Game.Title, MB_OK | MB_ICONERROR);
		}

		return 4;
	}
}
