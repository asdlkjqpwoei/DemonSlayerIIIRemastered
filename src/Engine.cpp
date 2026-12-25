#include "Logic.h"
#include "Desktop.h"
#include <limits>

static constexpr GameValue ObjectTag = 0x5D32000000000000LL;
static constexpr GameValue ReferenceMask = 0x00000000FFFFFFFFLL;

Frame::Frame(Engine& InOwner, GameValue Receiver, Text Method, std::span<GameValue* const> InRoots)
	: Owner(InOwner), Function(Method), Roots(InRoots), Previous(Owner.Top)
{
	Owner.Resolve(Receiver);
	Owner.Top = this;
}

Frame::Frame(Engine& InOwner, Kind::Index ClassType, Text Method, std::span<GameValue* const> InRoots)
	: Owner(InOwner), Function(Method), Roots(InRoots), Previous(Owner.Top)
{
	Owner.Init(ClassType);
	Owner.Top = this;
}

Frame::~Frame()
{
	Owner.Top = Previous;
}

Engine::Engine(Desktop& InHost)
	: Host(InHost), Ready(Game.Types.size()), Globals(Game.Statics),
	  Surface(std::make_shared<Bitmap>(CanvasSize::Width, CanvasSize::Height, std::vector<uint32_t>(240 * 320)))
{
	HRSRC ResourceId = FindResourceW(nullptr, MAKEINTRESOURCEW(101), RT_RCDATA);
	HGLOBAL Data = LoadResource(nullptr, ResourceId);

	if (!Data)
	{
		throw std::runtime_error(Diagnostics::MissingMedia);
	}

	MediaData = {static_cast<const uint8_t*>(LockResource(Data)), SizeofResource(nullptr, ResourceId)};

	for (const ResourceInfo& Item : Game.Media)
	{
		if (Item.Start > MediaData.size() || Item.Length > MediaData.size() - Item.Start ||
			Item.ArtworkStart > MediaData.size() || Item.ArtworkLength > MediaData.size() - Item.ArtworkStart)
		{
			throw std::runtime_error(Diagnostics::InvalidMediaBounds);
		}
	}

	Time = Host.Testing()
		? 1700000000000LL
		: std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch())
			  .count();
	Seed = Time;
	Device = New(Kind::Display);
	DefaultFont = New(Kind::Font);
	Resolve(DefaultFont).Scalar = 14;
	Output = New(Kind::Graphics);
	Resolve(Output).Picture = Surface;

	Globals[Shared::SystemPrintStreamOut] = New(Kind::PrintStream);
}

void Engine::Boot()
{
	Midlet = New(Game.Entry);
	SlayerAppLogic::InitializeSlayerApp(*this, Midlet);
	SlayerAppLogic::StartApp(*this, Midlet);

	if (!Canvas || !Runner)
	{
		throw std::runtime_error(Diagnostics::CanvasOrLoopDidNotInitialize);
	}

	try
	{
		GameCanvasLogic::Run(*this, Runner);
	}

	catch (const Finished&)
	{
		SlayerAppLogic::DestroyApp(*this, Midlet, 1);
	}
}

void Engine::Exercise()
{
	GameValue ArrayId = Array(Kind::ArrayOfByte, 4);
	SetAt(ArrayId, 0, -1);
	SetAt(ArrayId, 3, 77);
	GameValue StoreName = String(L"unit");
	GameValue File = OpenRecordStore(StoreName, 1);
	GameValue Index = AppendRecord(File, ArrayId, 0, 4);
	Stores.clear();
	File = OpenRecordStore(StoreName, 1);
	GameValue Row = ReadRecord(File, Index);

	if (At(Row, 0) != -1 || At(Row, 3) != 77 || Length(Row) != 4 || Div(INT32_MIN, -1, false, false) != INT32_MIN)
	{
		throw std::runtime_error(Diagnostics::RecordRoundtripOrArithmeticFailed);
	}

	bool Caught = false;
	try
	{
		At(Row, -1);
	}

	catch (const Fault& Error)
	{
		Caught = Is(Error.ExceptionHandle, Kind::Exception);
	}

	if (!Caught)
	{
		throw std::runtime_error(Diagnostics::BoundsCheckFailed);
	}

	Resolve(Output).Brush = {0, 0, CanvasSize::Width, CanvasSize::Height, 0, DefaultFont};
	SetBrushColor(Output, 0x4090cd);
	FillRectangle(Output, 4, 3, 2, 2);

	if ((Surface->Pixels[724] & 0xffffff) != 0x4090cd || Surface->Pixels[726] != 0)
	{
		throw std::runtime_error(Diagnostics::RasterBoundsFailed);
	}

	if (Resource(L"/../outside") || Resource(L"/META-INF/MANIFEST.MF") || Resource(L"/cpid.txt"))
	{
		throw std::runtime_error(Diagnostics::UnexpectedResource);
	}

	int Scores = 0;

	for (const ResourceInfo& Item : Game.Media)
	{
		std::span<const uint8_t> Data = MediaData.subspan(Item.Start, Item.Length);

		if (Data.size() >= 4 && Data[0] == 'M' && Data[1] == 'T' && Data[2] == 'h' && Data[3] == 'd')
		{
			MidiPlayer::Exercise(Data);
			++Scores;
		}
	}

	if (Scores != 10)
	{
		throw std::runtime_error(Diagnostics::UnexpectedMidiCoverage);
	}

	Host.Log(L"PASS MIDI tracks " + std::to_wstring(Scores));
	Collect();
}

void Engine::RecordPose(GameValue Actor, const PoseTiming& Timing)
{
	Host.Video.RecordPose(Actor, Timing);
}

void Engine::Reward(int Action)
{
	if (Action != 3 || !Canvas)
	{
		return;
	}

	const GameValue Session = Field(Canvas, FieldId::GameCanvasSession);

	if (!Session)
	{
		return;
	}

	const GameValue Progress = Field(Session, FieldId::GameSessionMode);

	if (Progress && Length(Progress) > 0 && At(Progress, 0) == 7)
	{
		GameSessionLogic::GrantBonus(*this, Session, 1);
	}
}

void Engine::UseController(bool Enabled)
{
	if (ControllerHints == Enabled)
	{
		return;
	}

	ControllerHints = Enabled;

	for (const std::pair<const Wide, GameValue>& Entry : Literals)
	{
		if (Entry.first.find(L'{') != Wide::npos)
		{
			Resolve(Entry.second).String = Host.Bindings.Expand(Entry.first, Enabled);
		}
	}
}

void Engine::Validate(bool Strict)
{
	bool Ok = true;

	GameValue State = Field(Canvas, FieldId::GameCanvasSession);
	GameValue Access = Field(State, FieldId::SessionTablesRewardRows);
	GameValue Progress = Field(State, FieldId::GameSessionMode);
	GameValue Player = Field(State, FieldId::GameSessionHero);
	GameValue Money = Player ? Field(Player, FieldId::HeroStatsWallet) : 0;

	if (Access && Progress && Money)
	{
		Host.Log(L"Mode " + std::to_wstring(At(Progress, 0)) + L" coins " + std::to_wstring(At(Money, 0)) + L" story " +
			std::to_wstring(At(At(Access, 0), 3)) + L" level " + std::to_wstring(At(At(Access, 7), 3)));
		Ok = At(At(Access, 0), 3) == 1 && At(At(Access, 7), 3) == 1 &&
			At(Money, 0) >= RewardRules::SmallPurse + RewardRules::LargePurse + RewardRules::StageCoinPickup;

		if (Strict)
		{
			Stores.clear();
			GameSessionLogic::SaveGame(*this, State);
			GameSessionLogic::LoadGame(*this, State);
			GameValue Loaded = Field(Field(State, FieldId::GameSessionHero), FieldId::HeroStatsWallet);
			Host.Log(L"Restored balance " + std::to_wstring(At(Loaded, 0)));
			Ok =
				Ok && At(Loaded, 0) == RewardRules::SmallPurse + RewardRules::LargePurse + RewardRules::StageCoinPickup;
		}
	}
	else
	{
		Ok = false;
	}

	if (Strict)
	{
		Host.Log(L"Checks " + std::to_wstring(Ok) + L" unexpected faults " + std::to_wstring(Failures));
	}

	if (Strict && (!Ok || Failures))
	{
		throw std::runtime_error(Diagnostics::GameplayOrOfflineContentCheckFailed);
	}
}

// Presentation may already have advanced the game clock. Never spin on a virtual timestamp.
void Engine::WaitForTick(GameValue Started, GameValue Interval)
{
	GameValue Remaining = Interval - (Time - Started);

	if (Remaining > 0)
	{
		int Delay = int(std::min<GameValue>(Remaining, 1000));
		Host.Wait(Delay);
		Time += Delay;
	}

	// Sample after the last refresh so input during the wait reaches the next logic tick.
	if (PendingInput)
	{
		PendingInput = false;

		if (!Host.Testing())
		{
			Host.Pump();
			Host.Input(*this);
		}
		else if (Host.IntroTest)
		{
			Host.Input(*this);
		}

		UpdateStory();
	}
}

void Engine::OpenStory(GameValue State)
{
	GameValue Rows = Field(State, FieldId::SessionTablesRewardRows);

	for (int Row : {0, 7})
	{
		GameValue Entry = At(Rows, Row);
		SetAt(Entry, 3, At(Entry, 2));
	}
}

GameValue Engine::String(const Wide& Content)
{
	GameValue Ref = New(Kind::String);
	Resolve(Ref).String = Content;
	return Ref;
}

Wide Engine::ToString(GameValue Ref)
{
	if (!Ref)
	{
		return L"null";
	}

	const Object& Item = Resolve(Ref);

	if (Item.Type == Kind::Integer || Item.Type == Kind::Short)
	{
		return std::to_wstring(Item.Scalar);
	}

	return Item.String;
}

GameValue Engine::Array(int Type, GameValue Size)
{
	if (Size < 0 || Size > 8388608)
	{
		Fail(Kind::ArrayIndexOutOfBoundsException);
	}

	GameValue Ref = New(Type);
	Resolve(Ref).Data.resize(size_t(Size));
	Allocated += size_t(Size) * sizeof(GameValue);
	return Ref;
}

GameValue Engine::At(GameValue Ref, GameValue Offset)
{
	return CheckedArray(Ref, Offset).Data[size_t(Offset)];
}

GameValue Engine::Field(GameValue Ref, int Index)
{
	return Resolve(Ref).Data.at(Index);
}

void Engine::Fill(GameValue Array, GameValue Start, std::initializer_list<GameValue> Values)
{
	for (GameValue Element : Values)
	{
		SetAt(Array, Start++, Element);
	}
}

GameValue Engine::Intern(std::wstring_view Content)
{
	std::map<Wide, GameValue, std::less<>>::const_iterator Found = Literals.find(Content);

	if (Found != Literals.end())
	{
		return Found->second;
	}

	Wide Key(Content);
	GameValue Ref = String(Key.find(L'{') == Wide::npos ? Key : Host.Bindings.Expand(Key, ControllerHints));
	Literals.emplace(std::move(Key), Ref);
	return Ref;
}

GameValue Engine::Length(GameValue Ref)
{
	return GameValue(Resolve(Ref).Data.size());
}

GameValue Engine::LoadTable(std::span<const TableNode> Nodes)
{
	const GameValue Root = ReadTable(Nodes);

	if (!Nodes.empty())
	{
		throw std::runtime_error(Diagnostics::TrailingGameTableData);
	}

	return Root;
}

GameValue Engine::Matrix(Kind::Index ElementType, std::initializer_list<GameValue> Shape)
{
	return AllocateRows(ElementType, Shape);
}

GameValue Engine::New(int Type)
{
	Init(Type);
	size_t Index;

	if (Free.empty())
	{
		Index = Heap.size();
		Heap.push_back(nullptr);
	}
	else
	{
		Index = Free.back();
		Host.Video.Forget(ObjectTag | GameValue(Index));
		Free.pop_back();
	}

	Heap[Index] = std::make_unique<Object>();
	Heap[Index]->Type = Type;
	Heap[Index]->Data.resize(Game.Types[Type].Slots);
	Allocated += sizeof(Object) + Heap[Index]->Data.size() * sizeof(GameValue);
	return ObjectTag | GameValue(Index);
}

int Engine::ObjectKind(GameValue Receiver)
{
	return Resolve(Receiver).Type;
}

void Engine::SetAt(GameValue Ref, GameValue Offset, GameValue Element)
{
	CheckedArray(Ref, Offset).Data[size_t(Offset)] = Element;
}

void Engine::SetField(GameValue Ref, int Index, GameValue Member)
{
	Resolve(Ref).Data.at(Index) = Member;
}

void Engine::SetStatic(int Type, int Index, GameValue Member)
{
	Init(Type);
	Globals.at(Index) = Member;
}

GameValue Engine::Static(int Type, int Index)
{
	Init(Type);
	return Globals.at(Index);
}

GameValue Engine::Divide(GameValue Left, GameValue Right, bool Long)
{
	return Div(Left, Right, Long, false);
}

GameValue Engine::Remainder(GameValue Left, GameValue Right, bool Long)
{
	return Div(Left, Right, Long, true);
}

void Engine::Check(GameValue Ref, int Type)
{
	if (Ref && !Is(Ref, Type))
	{
		Fail(Kind::ClassCastException);
	}
}

GameValue Engine::Div(GameValue Left, GameValue Right, bool Long, bool Modulo)
{
	if (!Right)
	{
		Fail(Kind::ArithmeticException);
	}

	if (Right == -1 && Left == (Long ? INT64_MIN : INT32_MIN))
	{
		return Modulo ? 0 : Left;
	}

	return Modulo ? Left % Right : Left / Right;
}

bool Engine::Is(GameValue Ref, int Type)
{
	return Ref && Matches(Resolve(Ref).Type, Type);
}

void Engine::Raise(GameValue Ref)
{
	if (!Ref)
	{
		Fail(Kind::NullPointerException);
	}

	throw Fault{Ref};
}

GameValue Engine::AllocateRows(Kind::Index ElementType, std::span<const GameValue> Shape)
{
	if (Shape.empty())
	{
		Fail(Kind::IllegalArgumentException);
	}

	if (Shape.size() == 1)
	{
		return Array(ElementType, Shape.front());
	}

	const GameValue Rows = Array(Kind::ArrayOfObject, Shape.front());

	for (GameValue& Row : Resolve(Rows).Data)
	{
		Row = AllocateRows(ElementType, Shape.subspan(1));
	}

	return Rows;
}

Object& Engine::CheckedArray(GameValue Ref, GameValue Offset)
{
	Object& Item = Resolve(Ref);

	if (uint64_t(Offset) >= Item.Data.size())
	{
		Fail(Kind::ArrayIndexOutOfBoundsException, std::to_wstring(Offset) + L"/" + std::to_wstring(Item.Data.size()));
	}

	return Item;
}

GameValue Engine::ReadTable(std::span<const TableNode>& Nodes)
{
	if (Nodes.empty())
	{
		throw std::runtime_error(Diagnostics::IncompleteGameTable);
	}

	const TableNode& Node = Nodes.front();
	Nodes = Nodes.subspan(1);

	if (Node.Type == Kind::None)
	{
		return 0;
	}

	if (Node.Type == Kind::String)
	{
		return Intern(Node.Label);
	}

	// Each instance owns its mutable rows, including empty child rows.
	const GameValue Result = Array(Node.Type, Node.Count);

	if (Node.Type == Kind::ArrayOfObject)
	{
		for (int Index = 0; Index < Node.Count; ++Index)
		{
			SetAt(Result, Index, ReadTable(Nodes));
		}
	}
	else if (Node.Numbers)
	{
		std::copy_n(Node.Numbers, Node.Count, Resolve(Result).Data.begin());
	}

	return Result;
}

void Engine::Init(int Type)
{
	if (!Type || Ready[Type])
	{
		return;
	}

	Ready[Type] = 1;
	const ClassInfo& Info = Game.Types[Type];
	Init(Info.Parent);

	if (Info.Initialize)
	{
		Info.Initialize(*this);
	}
}

bool Engine::Matches(int Actual, int Target) const
{
	if (Target == Kind::Object || Actual == Target)
	{
		return true;
	}

	if (Game.Types[Actual].ArrayType && Game.Types[Target].ArrayType)
	{
		return true;
	}

	if (Target == Kind::Throwable || Target == Kind::Exception)
	{
		return Game.Types[Actual].ExceptionType;
	}

	if (Target == Kind::IOException && Actual == Kind::EOFException)
	{
		return true;
	}

	if (Target == Kind::VolumeControl && Actual == Kind::Player)
	{
		return true;
	}

	for (int I = Actual; I; I = Game.Types[I].Parent)
	{
		if (I == Target)
		{
			return true;
		}

		for (int Contract : Game.Types[I].Interfaces)
		{
			if (Matches(Contract, Target))
			{
				return true;
			}
		}
	}

	return false;
}

void Engine::Collect()
{
	for (GameValue Ref : {Midlet, Canvas, Runner, Device, Output, DefaultFont, Audio})
	{
		Mark(Ref);
	}

	for (GameValue Ref : Globals)
	{
		Mark(Ref);
	}

	for (const std::pair<const Wide, GameValue>& Literal : Literals)
	{
		Mark(Literal.second);
	}

	for (Frame* Current = Top; Current; Current = Current->Previous)
	{
		for (const GameValue* Root : Current->Roots)
		{
			Mark(*Root);
		}
	}

	while (!Pending.empty())
	{
		Object* Item = Pending.back();
		Pending.pop_back();
		Mark(Item->Link);
		Mark(Item->Brush.Font);

		for (GameValue Ref : Item->Keys)
		{
			Mark(Ref);
		}

		for (GameValue Ref : Item->Data)
		{
			Mark(Ref);
		}
	}

	for (size_t I = 0; I < Heap.size(); ++I)
	{
		if (Heap[I] && !Heap[I]->Marked)
		{
			Heap[I].reset();
			Free.push_back(I);
		}
		else if (Heap[I])
		{
			Heap[I]->Marked = false;
		}
	}

	Allocated = 0;
}

void Engine::Fail(Kind::Index Error, const Wide& Detail)
{
	GameValue Exception = New(Error);
	const Text ErrorName = Game.Types[Error].Name;
	Wide Message = Wide(ErrorName.begin(), ErrorName.end()) + L" " + Detail;
	Resolve(Exception).String = Message;

	if (Error != Kind::IOException && Error != Kind::EOFException && Error != Kind::RecordStoreException &&
		Error != Kind::RecordStoreNotFoundException && Error != Kind::ClassNotFoundException)
	{
		++Failures;
	}

	if (++LastFault < 40 && (Host.Testing() || Failures))
	{
		for (Frame* Position = Top; Position; Position = Position->Previous)
		{
			Text Method = Position->Function;
			Message += L" " + Wide(Method.begin(), Method.end());
		}

		Host.Log(Message);
	}

	if (LastFault > 1024)
	{
		throw std::runtime_error(Diagnostics::RepeatedGameExceptions);
	}

	throw Fault{Exception};
}

void Engine::Mark(GameValue Ref)
{
	if ((Ref & ~ReferenceMask) == ObjectTag)
	{
		size_t Index = size_t(Ref & ReferenceMask);

		if (Index < Heap.size() && Heap[Index] && !Heap[Index]->Marked)
		{
			Heap[Index]->Marked = true;
			Pending.push_back(Heap[Index].get());
		}
	}
}

Object& Engine::Resolve(GameValue Ref)
{
	if (!Ref)
	{
		Fail(Kind::NullPointerException);
	}

	size_t Index = size_t(Ref & ReferenceMask);

	if ((Ref & ~ReferenceMask) != ObjectTag || Index >= Heap.size() || !Heap[Index])
	{
		throw std::runtime_error(Diagnostics::InvalidObjectHandle);
	}

	return *Heap[Index];
}

GameValue Engine::ByteArray(const Bytes& Source)
{
	GameValue Ref = Array(Kind::ArrayOfByte, GameValue(Source.size()));
	std::vector<GameValue>& Target = Resolve(Ref).Data;

	for (size_t I = 0; I < Source.size(); ++I)
	{
		Target[I] = int8_t(Source[I]);
	}

	return Ref;
}

Bytes Engine::Copy(GameValue Ref, GameValue Start, GameValue Size)
{
	const std::vector<GameValue>& Values = Resolve(Ref).Data;

	if (Start < 0 || Size < 0 || Start > GameValue(Values.size()) || Size > GameValue(Values.size()) - Start)
	{
		Fail(Kind::ArrayIndexOutOfBoundsException);
	}

	Bytes Result(static_cast<size_t>(Size));

	for (size_t I = 0; I < Result.size(); ++I)
	{
		Result[I] = uint8_t(Values[size_t(Start) + I]);
	}

	return Result;
}

bool Engine::Equal(GameValue Left, GameValue Right)
{
	if (Left == Right)
	{
		return true;
	}

	if (!Left || !Right || Resolve(Left).Type != Resolve(Right).Type)
	{
		return false;
	}

	if (ObjectKind(Left) == Kind::String)
	{
		return Resolve(Left).String == Resolve(Right).String;
	}

	return (ObjectKind(Left) == Kind::Integer || ObjectKind(Left) == Kind::Short) &&
		Resolve(Left).Scalar == Resolve(Right).Scalar;
}

GameValue Engine::Resource(Wide Name)
{
	if (!Name.starts_with(L"/"))
	{
		Name.insert(0, 1, L'/');
	}

	for (const ResourceInfo& File : Game.Media)
	{
		if (File.Name == Name)
		{
			GameValue Ref = New(Kind::InputStream);
			std::span<const uint8_t> Slice = MediaData.subspan(File.Start, File.Length);
			Resolve(Ref).Buffer = std::make_shared<Bytes>(Slice.begin(), Slice.end());
			Resolve(Ref).String = Name;
			return Ref;
		}
	}

	if (Host.Testing())
	{
		Host.Log(DesktopMessages::EngineNotice + Name);
	}

	return 0;
}

void Engine::Present()
{
	Object& Context = Resolve(Output);
	Context.Brush = {0, 0, CanvasSize::Width, CanvasSize::Height, 0, DefaultFont};

	const GameValue Session = Field(Canvas, FieldId::GameCanvasSession);
	const GameValue GameMode = At(Field(Session, FieldId::GameSessionMode), 0);
	const GameValue ScreenId = At(Field(Session, FieldId::GameSessionScreen), 0);
	const GameValue Scene = GameMode * 65536 + ScreenId * 256 + Field(Session, FieldId::AnimationLibraryLocationIndex);
	Host.Video.Begin(*Surface, Host.RenderScale, Scene);

	try
	{
		GameCanvasLogic::Paint(*this, Canvas, Output);
	}

	catch (...)
	{
		Host.Video.Reset();
		throw;
	}

	Host.Video.End(*Surface);

	if (Allocated > 2 * 1024 * 1024 || FrameNumber % 90 == 0)
	{
		Collect();
	}

	if (FrameNumber % 60 == 0)
	{
		LastFault = 0;
	}

	Host.Present(*this, ++FrameNumber);
	PendingInput = true;
}
