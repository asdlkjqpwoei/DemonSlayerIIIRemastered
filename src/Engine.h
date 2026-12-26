#pragma once
#include "Symbols.h"
#include "Config.h"
#include "Tables.h"
#include "Trainer.h"
#include <tuple>
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <deque>
#include <filesystem>
#include <fstream>
#include <initializer_list>
#include <map>
#include <memory>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

using GameValue = int64_t;
using Bytes = std::vector<uint8_t>;
using Text = std::string_view;
using Wide = std::wstring;
using Path = std::filesystem::path;

// Original image atlas, map grid and presentation coordinates share this logical surface.
struct CanvasSize
{
	static constexpr int Width = 240;
	static constexpr int Height = 320;
	static constexpr int CenterX = Width / 2;
	static constexpr int CenterY = Height / 2;
};

class Engine;
class Desktop;
class Presentation;

// Preserve left-to-right evaluation when two arguments may modify shared game state.
template <typename Result, typename... Inputs>
Result OrderedCall(
	Result (*Action)(Engine&, Inputs...), Engine& Runtime, const std::array<GameValue, sizeof...(Inputs)>& Parameters)
{
	return std::apply(Action, std::tuple_cat(std::tie(Runtime), Parameters));
}

struct ClassInfo
{
	Text Name;
	int Parent;
	int Slots;
	void (*Initialize)(Engine&);
	std::vector<int> Interfaces;
	bool ArrayType = false;
	bool ExceptionType = false;
};

struct ResourceInfo
{
	std::wstring_view Name;
	size_t Start;
	size_t Length;
	size_t ArtworkStart = 0;
	size_t ArtworkLength = 0;
};

struct GameInfo
{
	std::span<const ClassInfo> Types;
	std::span<const ResourceInfo> Media;
	int Entry;
	int Statics;
	const wchar_t* Project;
	const wchar_t* Title;
};

extern const GameInfo Game;

struct Fault
{
	GameValue ExceptionHandle;
};

struct Finished
{
};

struct Bitmap
{
	int Width = 0;
	int Height = 0;
	std::vector<uint32_t> Pixels;
	std::shared_ptr<const Bitmap> Artwork;
};

struct BrushState
{
	int X = 0;
	int Y = 0;
	int Right = 0;
	int Bottom = 0;
	uint32_t Color = 0;
	GameValue Font = 0;
};

struct Object
{
	int Type = 0;
	bool Marked = false;
	GameValue Scalar = 0;
	GameValue Link = 0;
	std::vector<GameValue> Data;
	std::vector<GameValue> Keys;
	Wide String;
	std::shared_ptr<Bytes> Buffer;
	size_t Position = 0;
	std::shared_ptr<Bitmap> Picture;
	BrushState Brush;
	int Loop = 1;
};

enum class SpriteMotion
{
	Articulated,
	Attachment,
	Effect,
	Hero,
	Rigid,
	Scenery
};

struct PoseTiming
{
	GameValue Clip = 0;
	int Frame = 0;
	int Elapsed = 0;
	int Hold = 0;
};

struct SpriteAnchor
{
	static constexpr int MaxTravel = Rendering::MaximumSpriteTravel;
	GameValue Actor = 0;
	GameValue Action = 0;
	GameValue Facing = 0;
	GameValue X = 0;
	GameValue Y = 0;
	bool Widget = false;
	SpriteMotion Motion = SpriteMotion::Articulated;
};

class Frame
{
	public:
		Frame(Engine& InOwner, GameValue Receiver, Text Method, std::span<GameValue* const> InRoots = {});
		Frame(Engine& InOwner, Kind::Index ClassType, Text Method, std::span<GameValue* const> InRoots = {});
		Frame(const Frame&) = delete;
		Frame& operator=(const Frame&) = delete;
		~Frame();

		inline Engine& Runtime() const { return Owner; }

		inline void SetAnchor(const SpriteAnchor& Pose) { Anchor = Pose; }

	private:
		friend class Engine;
		Engine& Owner;
		Text Function;
		// Only frames that present a screen need to retain objects across collection.
		std::span<GameValue* const> Roots;
		Frame* Previous;
		SpriteAnchor Anchor;
};

struct RecordFile
{
	int Next = 1;
	std::map<int, Bytes> Rows;
};

struct Glyph
{
	int Width;
	int Height;
	std::vector<uint8_t> Mask;
};

struct CombatSettings
{
	bool OneHit = false;
	bool Invincible = false;
	int Movement = CombatRules::DefaultMovementPercent;
	int Attack = 100;
	bool FreeMagic = false;

	bool operator==(const CombatSettings&) const = default;
};

class Engine
{
	public:
		explicit Engine(Desktop& InHost);

		void Boot();
		bool CanOpenPauseMenu();
		void Exercise();
		void ExerciseCombat();
		void ExerciseCombatSave();
		void ExerciseHints();
		void ExerciseTitle(bool Saved);
		bool FinishedIntro();
		bool InStory();
		void Key(int Code, bool Down);
		void RecordPose(GameValue Actor, const PoseTiming& Timing);
		void UseController(bool Enabled);
		void Validate(bool Strict);
		void WaitForTick(GameValue Started, GameValue Interval);

		void OpenStory(GameValue State);

		inline const CombatSettings& Combat() const { return Assistance; }

		inline GameValue DisplayDevice(GameValue Application) const { return Device; }

		inline GameValue GameTime() const { return Time; }

		inline const Bitmap& Screen() const { return *Surface; }

		inline bool Skipping() const { return SkipStory; }

		void ApplyCombat(const CombatSettings& Settings);
		int HeroFrameTicks(GameValue Hero, GameValue State);
		GameValue MovementDistance(GameValue Hero, GameValue State, GameValue Step);

		void ClearWeaponEdits(GameValue Slot);
		bool EditEquipment(TrainerField Option, int Slot, int Index, int Value);
		bool GrantItem(int Item, int Quantity);
		TrainerSheet InspectTrainer(TrainerSelection& Selection);
		void RefreshEnchantments(GameValue Session);

		void ReadEquipmentSave(GameValue Session, GameValue Cells, GameValue Used);
		void WriteEquipmentSave(GameValue Session, GameValue Cells, GameValue Used);

		GameValue String(const Wide& Content);
		Wide ToString(GameValue Ref);

		GameValue Array(int Type, GameValue Size);
		GameValue At(GameValue Ref, GameValue Offset);
		GameValue Field(GameValue Ref, int Index);
		void Fill(GameValue Array, GameValue Start, std::initializer_list<GameValue> Values);
		GameValue Intern(std::wstring_view Content);
		GameValue Length(GameValue Ref);
		GameValue LoadTable(std::span<const TableNode> Nodes);
		GameValue Matrix(Kind::Index ElementType, std::initializer_list<GameValue> Shape);
		GameValue New(int Type);
		int ObjectKind(GameValue Receiver);
		void SetAt(GameValue Ref, GameValue Offset, GameValue Element);
		void SetField(GameValue Ref, int Index, GameValue Member);
		void SetStatic(int Type, int Index, GameValue Member);
		GameValue Static(int Type, int Index);

		GameValue Divide(GameValue Left, GameValue Right, bool Long = false);
		GameValue Remainder(GameValue Left, GameValue Right, bool Long = false);

		void Check(GameValue Ref, int Type);
		GameValue Div(GameValue Left, GameValue Right, bool Long, bool Modulo);
		bool Is(GameValue Ref, int Type);

		[[noreturn]] void Raise(GameValue Ref);

		GameValue AbsoluteInt(GameValue Number);
		GameValue AppendCharacter(GameValue Builder, GameValue Character);
		GameValue AppendNumber(GameValue Builder, GameValue Number);
		GameValue AppendRecord(GameValue StoreId, GameValue Data, GameValue Offset, GameValue ByteCount);
		GameValue AppendText(GameValue Builder, GameValue Line);
		GameValue ApplicationProperty(GameValue Application, GameValue Key);
		void AttachStream(GameValue Wrapper, GameValue Stream);
		void BindGameLoop(GameValue Thread, GameValue Loop);
		GameValue CharacterAt(GameValue Line, GameValue Index);
		GameValue Characters(GameValue Line);
		void ClosePlayer(GameValue Player);
		GameValue ConcatText(GameValue Line, GameValue Suffix);
		void CopyRange(GameValue SourceList, GameValue From, GameValue DestinationList, GameValue To, GameValue Size);
		GameValue CopyRecord(GameValue StoreId, GameValue RowId, GameValue Output, GameValue Offset);
		GameValue CreatePlayer(GameValue Stream, GameValue ContentType);
		void DecodeBuffer(GameValue Line, GameValue Source);
		void DecodeString(GameValue Line, GameValue Source, GameValue Offset, GameValue Count);
		void DeleteRecord(GameValue StoreId, GameValue RowId);
		GameValue DeleteStore(GameValue StoreName);
		GameValue EncodeString(GameValue Line);
		GameValue EnumerateRecords(GameValue StoreId);
		GameValue EraseText(GameValue Builder, GameValue Start, GameValue End);
		GameValue ExitGame(GameValue Application);
		GameValue FindText(GameValue Line, GameValue Pattern);
		GameValue FinishText(GameValue Builder);
		void InitializeText(GameValue Builder, GameValue Line);
		void LogException(GameValue Exception);
		void LogGameError(GameValue Printer, GameValue Message);
		GameValue LookupMediaClass(GameValue ClassName);
		GameValue NextElement(GameValue Cursor);
		GameValue NextRandomInt(GameValue Generator);
		GameValue ObjectText(GameValue ObjectId);
		void OpenByteOutput(GameValue Stream);
		GameValue OpenRecordStore(GameValue StoreName, GameValue CreateIfMissing);
		GameValue OpenResource(GameValue ClassObject, GameValue ResourceName);
		GameValue ParseInteger(GameValue Literal, GameValue Radix);
		GameValue PlayerControl(GameValue Player, GameValue ControlName);
		GameValue PlayerState(GameValue Player);
		void PrefetchPlayer(GameValue Player);
		void PresentCanvas(GameValue InputCanvas);
		GameValue ReadAvailable(GameValue Stream, GameValue Output);
		uint64_t ReadBigEndian(GameValue Stream, size_t Width);
		GameValue ReadByte(GameValue Reader);
		GameValue ReadInt(GameValue Reader);
		GameValue ReadNextByte(GameValue Stream);
		GameValue ReadRecord(GameValue StoreId, GameValue RowId);
		GameValue ReadShort(GameValue Reader);
		GameValue RecordCount(GameValue StoreId);
		void ReleasePlayer(GameValue Player);
		GameValue ReplaceRecord(
			GameValue StoreId, GameValue RowId, GameValue Data, GameValue Offset, GameValue ByteCount);
		void ResetEnumeration(GameValue Cursor);
		void ResetPlayerTime(GameValue Player, GameValue Position);
		void SeedRandom(GameValue Generator);
		void SetCanvas(GameValue DeviceHandle, GameValue NextCanvas);
		void SetExceptionMessage(GameValue Exception, GameValue Detail);
		void SetLoopCount(GameValue Player, GameValue Count);
		GameValue SetVolumeLevel(GameValue Player, GameValue Volume);
		GameValue SkipBytes(GameValue Stream, GameValue ByteCount);
		void StartGameLoop(GameValue Thread);
		GameValue StartPlayer(GameValue PlayerId);
		Bytes& StreamData(GameValue Stream);
		GameValue Substring(GameValue Line, GameValue First, GameValue End);
		void SuspendPlayer(GameValue PlayerId, GameValue NextState);
		GameValue TextEquals(GameValue Left, GameValue Right);
		GameValue TextLength(GameValue Line);
		GameValue VolumeLevel(GameValue Player);
		void WriteBigEndian(GameValue Stream, GameValue Number, int Width);
		void WriteBuffer(GameValue Writer, GameValue Source);
		void WriteByte(GameValue Writer, GameValue Number);
		GameValue WrittenBytes(GameValue Stream);

		GameValue BitmapHeight(GameValue BitmapHandle);
		GameValue BitmapWidth(GameValue BitmapHandle);
		GameValue BrushColor(GameValue ContextId);
		void ChangeClip(GameValue ContextId,
			GameValue OriginX,
			GameValue OriginY,
			GameValue BoxWidth,
			GameValue BoxHeight,
			bool Reset);
		GameValue CharacterWidth(GameValue Font, GameValue Character);
		GameValue ClipHeight(GameValue Context);
		GameValue ClipWidth(GameValue Context);
		GameValue ClipX(GameValue Context);
		GameValue ClipY(GameValue Context);
		GameValue DecodeBitmap(GameValue Encoded, GameValue Offset, GameValue Size, GameValue ResourceName);
		void DrawImage(
			GameValue ContextId, GameValue BitmapHandle, GameValue AnchorX, GameValue AnchorY, GameValue Alignment);
		void DrawLine(GameValue ContextId, GameValue StartX, GameValue StartY, GameValue EndX, GameValue EndY);
		GameValue DrawRectangle(
			GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight);
		void DrawRegion(GameValue ContextId,
			GameValue BitmapHandle,
			GameValue SourceX,
			GameValue SourceY,
			GameValue Width,
			GameValue Height,
			GameValue Transform,
			GameValue AnchorX,
			GameValue AnchorY,
			GameValue Alignment);
		void DrawRoundedBorder(GameValue ContextId,
			GameValue X,
			GameValue Y,
			GameValue Width,
			GameValue Height,
			GameValue ArcWidth,
			GameValue ArcHeight);
		void DrawTextLine(
			GameValue ContextId, GameValue Caption, GameValue AnchorX, GameValue AnchorY, GameValue Alignment);
		void DrawTextRun(GameValue ContextId,
			std::wstring_view Line,
			GameValue AnchorX,
			GameValue AnchorY,
			GameValue Alignment,
			int MaxWidth = 0);
		void DrawTransformedImage(GameValue ContextId,
			GameValue BitmapHandle,
			GameValue AnchorX,
			GameValue AnchorY,
			GameValue Alignment,
			GameValue Flags);
		void FillPolygon(GameValue ContextId,
			GameValue Horizontal,
			GameValue FirstX,
			GameValue Vertical,
			GameValue FirstY,
			GameValue PointCount,
			GameValue Color);
		GameValue FillRectangle(
			GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight);
		GameValue FontHeight(GameValue Font);
		GameValue MeasureText(GameValue Font, GameValue Caption);
		GameValue OpenBitmapResource(GameValue ResourceName);
		GameValue SelectFont(GameValue Face, GameValue Style, GameValue Size);
		void SetBrushColor(GameValue Context, GameValue Color);
		void SetBrushFont(GameValue Context, GameValue Font);
		void SetBrushRgb(GameValue ContextId, GameValue Red, GameValue Green, GameValue Blue);
		void SetClip(
			GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight);
		Presentation* TrackDraw(Bitmap& Target, const BrushState& State);

	protected:
		GameValue AllocateRows(Kind::Index ElementType, std::span<const GameValue> Shape);
		Object& CheckedArray(GameValue Ref, GameValue Offset);
		GameValue ReadTable(std::span<const TableNode>& Nodes);

		void Init(int Type);
		bool Matches(int Actual, int Target) const;

		void Collect();
		[[noreturn]] void Fail(Kind::Index Error, const Wide& Detail = L"");
		void Mark(GameValue Ref);
		Object& Resolve(GameValue Ref);

		GameValue ByteArray(const Bytes& Source);
		Bytes Copy(GameValue Ref, GameValue Start, GameValue Size);
		bool Equal(GameValue Left, GameValue Right);

		GameValue Resource(Wide Name);

		void AttachArtwork(Bitmap& Image, const Wide& Name);
		std::shared_ptr<Bitmap> Decode(std::span<const uint8_t> Data);
		static void FitGlyph(Glyph& Item, const uint32_t* Pixels, int Stride, int Rows, int Margin);
		const Glyph& FontGlyph(int Height, wchar_t Letter, bool Smooth = false);
		void Present();
		void Store(const Wide& Name, const RecordFile& File);
		void UpdateStory();

		GameValue EditableSession();
		int EnchantmentStrength(GameValue Session, int Slot, int Socket, int Skill);
		void RefreshWeaponText(GameValue Session, GameValue Variant);
		void SetWeaponRank(GameValue Session, int Slot, int Rank);
		void SetWeaponSpell(GameValue Session, GameValue Variant, int Spell);
		Wide TrainerLabel(GameValue Session, int Group, int Index);

		void CheckCoinPrompts(GameValue Session);
		void CheckContact(GameValue Session, GameValue Hero);
		void CheckControls(GameValue Session, GameValue Hero);
		void CheckDrops(GameValue Session, GameValue Hero, GameValue Enemy);
		void CheckEquipment(GameValue Session, GameValue Hero);
		void CheckEquipmentSave(GameValue Session);
		void CheckGlyphs();
		void CheckMagic(GameValue Session, GameValue Hero);
		void CheckMenuExit(GameValue Session);
		void CheckStageExits(GameValue Session);
		void CheckTutorial(GameValue Session, GameValue Font, bool Controller);
		void ExerciseKey(GameValue Session, int Source, int Ticks = 1);
		void WriteTestCheckpoint(GameValue Session);

	private:
		friend class Frame;
		Desktop& Host;
		Frame* Top = nullptr;
		CombatSettings Assistance;
		GameValue TimedHero = 0;
		int AnimationRemainder = 0;
		int MovementRemainder = 0;
		int LastRate = 100;
		std::map<int, std::array<EnchantmentOverride, 3>> SocketEdits;

		std::vector<uint8_t> Ready;
		std::vector<GameValue> Globals;
		std::map<Wide, GameValue, std::less<>> Literals;
		std::vector<std::unique_ptr<Object>> Heap;
		std::vector<size_t> Free;
		std::vector<Object*> Pending;
		std::map<Wide, RecordFile> Stores;
		std::map<int, Glyph> Glyphs;
		std::map<Wide, std::weak_ptr<Bitmap>> Images;
		std::shared_ptr<Bitmap> Surface;
		std::span<const uint8_t> MediaData;
		GameValue Midlet = 0;
		GameValue Canvas = 0;
		GameValue Runner = 0;
		GameValue Device = 0;
		GameValue Output = 0;
		GameValue DefaultFont = 0;
		GameValue Audio = 0;
		GameValue Time = 0;
		int StoryKey = 0;
		int StoryTicks = 0;
		bool ControllerHints = false;
		bool AdvanceHeld = false;
		bool PendingInput = false;
		bool SkipStory = false;
		int FrameNumber = 0;
		int LastFault = 0;
		int Failures = 0;
		size_t Allocated = 0;
		uint64_t Seed = 0;
};
