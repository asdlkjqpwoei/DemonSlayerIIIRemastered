#include "Desktop.h"
#include <objidl.h>
#include <gdiplus.h>
#include <cmath>
#include <functional>
#include <cstring>

static int Advance(wchar_t Letter, int Height)
{
	return Letter < 128 ? Height / 2 : Height;
}

static void Anchor(int& X, int& Y, int Flags, int Width, int Height)
{
	X -= (Flags & 8) ? Width : (Flags & 1) ? Width / 2 : 0;
	Y -= (Flags & 32) ? Height : (Flags & 2) ? Height / 2 : (Flags & 64) ? Height - 2 : 0;
}

static uint32_t Merge(uint32_t Output, uint32_t Input)
{
	uint32_t Alpha = Input >> 24;

	if (Alpha == 255)
	{
		return Input;
	}

	if (!Alpha)
	{
		return Output;
	}

	uint32_t RedBlue = (((Input & 0xff00ff) * Alpha + (Output & 0xff00ff) * (256 - Alpha)) >> 8) & 0xff00ff;
	uint32_t Green = (((Input & 0xff00) * Alpha + (Output & 0xff00) * (256 - Alpha)) >> 8) & 0xff00;
	return 0xff000000 | RedBlue | Green;
}

static void Put(Presentation* Display, Bitmap& Target, const BrushState& State, int X, int Y, uint32_t Color)
{
	if (X >= State.X && X < State.Right && Y >= State.Y && Y < State.Bottom)
	{
		uint32_t& Dest = Target.Pixels[size_t(Y) * Target.Width + X];
		Dest = Merge(Dest, Color);
	}

	if (Display)
	{
		const BrushState Sample = Display->SampleBounds();

		if (X >= Sample.X && X < Sample.Right && Y >= Sample.Y && Y < Sample.Bottom)
		{
			Display->Solid(X, Y, 1, 1, Color);
		}
	}
}

static void Segment(
	Presentation* Display, Bitmap& Target, const BrushState& State, int X, int Y, int EndX, int EndY, uint32_t Color)
{
	int DX = std::abs(EndX - X), DY = -std::abs(EndY - Y);
	int StepX = X < EndX ? 1 : -1, StepY = Y < EndY ? 1 : -1;
	int Error = DX + DY;

	for (int Limit = 0; Limit < 65536; ++Limit)
	{
		Put(Display, Target, State, X, Y, Color);

		if (X == EndX && Y == EndY)
		{
			break;
		}

		int Double = 2 * Error;

		if (Double >= DY)
		{
			Error += DY;
			X += StepX;
		}

		if (Double <= DX)
		{
			Error += DX;
			Y += StepY;
		}
	}
}

static void Blit(Presentation& Video,
	Presentation* Display,
	Bitmap& Target,
	const BrushState& Clip,
	const Bitmap& Source,
	GameValue Texture,
	int SX,
	int SY,
	int W,
	int H,
	int Rotation,
	int X,
	int Y,
	int Flags)
{
	int DW = (Rotation & 4) ? H : W;
	int DH = (Rotation & 4) ? W : H;
	Anchor(X, Y, Flags, DW, DH);

	if (Video.Recording(Source))
	{
		Video.Place(X, Y);
	}

	const BrushState Sample = Display ? Display->SampleBounds() : Clip;
	const bool Cached = Display && Texture && W > 0 && H > 0 && int64_t(W) * H <= 512 * 512;
	const BrushState& Read = Cached ? Clip : Sample;
	const int Top = std::max(Y, Read.Y), Left = std::max(X, Read.X);
	const int Right = std::min(X + DW, Read.Right), Bottom = std::min(Y + DH, Read.Bottom);

	if (Cached && X < Sample.Right && X + DW > Sample.X && Y < Sample.Bottom && Y + DH > Sample.Y)
	{
		Display->DrawTexture(X, Y, Source, {Texture, SX, SY, W, H, Rotation});
	}

	if (Right <= Left || Bottom <= Top)
	{
		return;
	}

	std::vector<uint32_t> Patch;

	if (Display && !Cached)
	{
		Patch.resize(size_t(Right - Left) * (Bottom - Top));
	}

	for (int Row = Top; Row < Bottom; ++Row)
	{
		uint32_t* Dest =
			Row >= Clip.Y && Row < Clip.Bottom ? Target.Pixels.data() + size_t(Row) * Target.Width : nullptr;

		for (int Col = Left; Col < Right; ++Col)
		{
			const int U = (Rotation & 4) ? Row - Y : Col - X;
			const int V = (Rotation & 4) ? Col - X : Row - Y;
			const int SourceX = SX + ((Rotation & 2) ? W - 1 - U : U);
			const int SourceY = SY + ((Rotation & 1) ? H - 1 - V : V);

			if (SourceX >= 0 && SourceX < Source.Width && SourceY >= 0 && SourceY < Source.Height)
			{
				const uint32_t Pixel = Source.Pixels[size_t(SourceY) * Source.Width + SourceX];

				if (Dest && Col >= Clip.X && Col < Clip.Right)
				{
					Dest[Col] = Merge(Dest[Col], Pixel);
				}

				if (!Patch.empty())
				{
					Patch[size_t(Row - Top) * (Right - Left) + Col - Left] = Pixel;
				}
			}
		}
	}

	if (!Patch.empty())
	{
		const bool Whole = Left == X && Top == Y && Right - Left == DW && Bottom - Top == DH;
		const SpriteRegion Region{Whole ? Texture : 0, SX, SY, W, H, Rotation};
		Display->DrawSpriteRegion(Left, Top, Right - Left, Bottom - Top, Patch, Region);
	}
}

GameValue Engine::BitmapHeight(GameValue BitmapHandle)
{
	return Resolve(BitmapHandle).Picture->Height;
}

GameValue Engine::BitmapWidth(GameValue BitmapHandle)
{
	return Resolve(BitmapHandle).Picture->Width;
}

GameValue Engine::BrushColor(GameValue ContextId)
{
	return Resolve(ContextId).Brush.Color;
}

void Engine::ChangeClip(
	GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight, bool Reset)
{
	Object& Context = Resolve(ContextId);
	Bitmap& Target = *Context.Picture;
	BrushState& State = Context.Brush;
	TrackDraw(Target, State);
	const int X = int(OriginX), Y = int(OriginY), Width = int(BoxWidth), Height = int(BoxHeight);
	State.X = std::clamp(X, Reset ? 0 : State.X, Reset ? Target.Width : State.Right);
	State.Y = std::clamp(Y, Reset ? 0 : State.Y, Reset ? Target.Height : State.Bottom);
	State.Right = std::clamp(X + Width, State.X, Reset ? Target.Width : State.Right);
	State.Bottom = std::clamp(Y + Height, State.Y, Reset ? Target.Height : State.Bottom);
}

GameValue Engine::CharacterWidth(GameValue Font, GameValue Character)
{
	const int Height = int(FontHeight(Font));
	return Advance(wchar_t(Character), Height);
}

GameValue Engine::ClipHeight(GameValue Context)
{
	const BrushState& State = Resolve(Context).Brush;
	return State.Bottom - State.Y;
}

GameValue Engine::ClipWidth(GameValue Context)
{
	const BrushState& State = Resolve(Context).Brush;
	return State.Right - State.X;
}

GameValue Engine::ClipX(GameValue Context)
{
	const BrushState& State = Resolve(Context).Brush;
	return State.X;
}

GameValue Engine::ClipY(GameValue Context)
{
	const BrushState& State = Resolve(Context).Brush;
	return State.Y;
}

GameValue Engine::DecodeBitmap(GameValue Encoded, GameValue Offset, GameValue Size, GameValue ResourceName)
{
	GameValue Ref = New(Kind::Image);
	Object& BitmapObject = Resolve(Ref);
	BitmapObject.Picture = Decode(Copy(Encoded, Offset, Size));
	AttachArtwork(*BitmapObject.Picture, ToString(ResourceName));
	return Ref;
}

void Engine::DrawImage(
	GameValue ContextId, GameValue BitmapHandle, GameValue AnchorX, GameValue AnchorY, GameValue Alignment)
{
	DrawTransformedImage(ContextId, BitmapHandle, AnchorX, AnchorY, Alignment, 0);
}

void Engine::DrawLine(GameValue ContextId, GameValue StartX, GameValue StartY, GameValue EndX, GameValue EndY)
{
	Object& Context = Resolve(ContextId);
	Bitmap& Target = *Context.Picture;
	BrushState& State = Context.Brush;
	Presentation* Display = TrackDraw(Target, State);
	const uint32_t Color = State.Color | 0xff000000;
	Segment(Display, Target, State, int(StartX), int(StartY), int(EndX), int(EndY), Color);
}

GameValue Engine::DrawRectangle(
	GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight)
{
	Object& Context = Resolve(ContextId);
	Bitmap& Target = *Context.Picture;
	BrushState& State = Context.Brush;
	Presentation* Display = TrackDraw(Target, State);
	const uint32_t Color = State.Color | 0xff000000;
	const int X = int(OriginX), Y = int(OriginY), Width = int(BoxWidth), Height = int(BoxHeight);
	Segment(Display, Target, State, X, Y, X + Width, Y, Color);
	Segment(Display, Target, State, X, Y + Height, X + Width, Y + Height, Color);
	Segment(Display, Target, State, X, Y, X, Y + Height, Color);
	Segment(Display, Target, State, X + Width, Y, X + Width, Y + Height, Color);
	return 0;
}

void Engine::DrawRegion(GameValue ContextId,
	GameValue BitmapHandle,
	GameValue SourceX,
	GameValue SourceY,
	GameValue Width,
	GameValue Height,
	GameValue Transform,
	GameValue AnchorX,
	GameValue AnchorY,
	GameValue Alignment)
{
	Object& Context = Resolve(ContextId);
	Bitmap& Target = *Context.Picture;
	BrushState& State = Context.Brush;
	Presentation* Display = TrackDraw(Target, State);
	const Bitmap& Source = *Resolve(BitmapHandle).Picture;
	Blit(Host.Video,
		Display,
		Target,
		State,
		Source,
		BitmapHandle,
		int(SourceX),
		int(SourceY),
		int(Width),
		int(Height),
		int(Transform),
		int(AnchorX),
		int(AnchorY),
		int(Alignment));
}

void Engine::DrawRoundedBorder(GameValue ContextId,
	GameValue X,
	GameValue Y,
	GameValue Width,
	GameValue Height,
	GameValue ArcWidth,
	GameValue ArcHeight)
{
	DrawRectangle(ContextId, X, Y, Width, Height);
}

void Engine::DrawTextLine(
	GameValue ContextId, GameValue Caption, GameValue AnchorX, GameValue AnchorY, GameValue Alignment)
{
	DrawTextRun(ContextId, ToString(Caption), AnchorX, AnchorY, Alignment);
}

void Engine::DrawTextRun(GameValue ContextId,
	std::wstring_view Line,
	GameValue AnchorX,
	GameValue AnchorY,
	GameValue Alignment,
	int MaxWidth)
{
	Object& Context = Resolve(ContextId);
	Bitmap& Target = *Context.Picture;
	BrushState& State = Context.Brush;
	Presentation* Display = TrackDraw(Target, State);
	const int LineHeight = int(Resolve(State.Font).Scalar);
	int Height = LineHeight;
	int X = int(AnchorX);
	int Y = int(AnchorY);
	int Units = 0;

	for (wchar_t Letter : Line)
	{
		Units += Letter < 128 ? 1 : 2;
	}

	if (MaxWidth > 0 && Units * Height / 2 > MaxWidth)
	{
		Height = std::max(8, 2 * (MaxWidth / Units));
		Y += (LineHeight - Height) / 2;
	}

	const int Width = Units * Height / 2;

	Anchor(X, Y, int(Alignment), Width, Height);

	for (wchar_t Letter : Line)
	{
		if (X >= State.Right)
		{
			break;
		}

		if (X + Height >= State.X && Letter > L' ')
		{
			const Glyph& Symbol = FontGlyph(Height, Letter);

			if (Display)
			{
				Display->Letter(X, Y, FontGlyph(Height * Display->Scale(), Letter, true), State.Color);
			}

			for (int Row = 0; Row < Symbol.Height; ++Row)
			{
				for (int Col = 0; Col < Symbol.Width; ++Col)
				{
					uint8_t Coverage = Symbol.Mask[size_t(Row) * Symbol.Width + Col];

					if (Coverage)
					{
						Put(nullptr, Target, State, X + Col, Y + Row, State.Color | (uint32_t(Coverage) << 24));
					}
				}
			}
		}

		X += Advance(Letter, Height);
	}
}

void Engine::DrawTransformedImage(GameValue ContextId,
	GameValue BitmapHandle,
	GameValue AnchorX,
	GameValue AnchorY,
	GameValue Alignment,
	GameValue Flags)
{
	Object& Context = Resolve(ContextId);
	Bitmap& Target = *Context.Picture;
	BrushState& State = Context.Brush;
	Presentation* Display = TrackDraw(Target, State);
	const Bitmap& Source = *Resolve(BitmapHandle).Picture;
	const int Mode = int(Flags);
	int Rotation = (Mode & 0xfff) == 90 ? 6 : (Mode & 0xfff) == 180 ? 3 : (Mode & 0xfff) == 270 ? 5 : 0;

	if (Mode & 8192)
	{
		Rotation ^= 2;
	}

	if (Mode & 16384)
	{
		Rotation ^= 1;
	}

	Blit(Host.Video,
		Display,
		Target,
		State,
		Source,
		BitmapHandle,
		0,
		0,
		Source.Width,
		Source.Height,
		Rotation,
		int(AnchorX),
		int(AnchorY),
		int(Alignment));
}

void Engine::FillPolygon(GameValue ContextId,
	GameValue Horizontal,
	GameValue FirstX,
	GameValue Vertical,
	GameValue FirstY,
	GameValue PointCount,
	GameValue Color)
{
	Object& Context = Resolve(ContextId);
	Bitmap& Target = *Context.Picture;
	BrushState& State = Context.Brush;
	Presentation* Display = TrackDraw(Target, State);
	int Count = int(PointCount);

	for (int Row = State.Y; Row < State.Bottom; ++Row)
	{
		std::vector<int> Cross;

		for (int I = 0; I < Count; ++I)
		{
			int J = (I + 1) % Count;
			int Y1 = int(At(Vertical, FirstY + I)), Y2 = int(At(Vertical, FirstY + J));

			if ((Y1 <= Row) == (Y2 <= Row))
			{
				continue;
			}

			int X1 = int(At(Horizontal, FirstX + I)), X2 = int(At(Horizontal, FirstX + J));
			Cross.push_back(X1 + (X2 - X1) * (Row - Y1) / (Y2 - Y1));
		}

		std::sort(Cross.begin(), Cross.end());

		for (size_t I = 1; I < Cross.size(); I += 2)
		{
			for (int Col = std::max(State.X, Cross[I - 1]); Col < std::min(State.Right, Cross[I]); ++Col)
			{
				Put(Display, Target, State, Col, Row, uint32_t(Color));
			}
		}
	}
}

GameValue Engine::FillRectangle(
	GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight)
{
	Object& Context = Resolve(ContextId);
	Bitmap& Target = *Context.Picture;
	BrushState& State = Context.Brush;
	Presentation* Display = TrackDraw(Target, State);
	const uint32_t Color = State.Color | 0xff000000;
	const int X = int(OriginX), Y = int(OriginY), Width = int(BoxWidth), Height = int(BoxHeight);
	int Left = std::max(X, State.X), Right = std::min(X + Width, State.Right);

	if (Left >= Right)
	{
		return 0;
	}

	for (int Row = std::max(State.Y, Y); Row < std::min(State.Bottom, Y + Height); ++Row)
	{

		std::fill_n(Target.Pixels.begin() + size_t(Row) * Target.Width + Left, Right - Left, Color);

		if (Display)
		{
			Display->Solid(Left, Row, Right - Left, 1, Color);
		}
	}

	return 0;
}

GameValue Engine::FontHeight(GameValue Font)
{
	return Resolve(Font).Scalar;
}

GameValue Engine::MeasureText(GameValue Font, GameValue Caption)
{
	const int Height = int(FontHeight(Font));
	int Width = 0;

	for (wchar_t Letter : ToString(Caption))
	{
		Width += Advance(Letter, Height);
	}

	return Width;
}

GameValue Engine::OpenBitmapResource(GameValue ResourceName)
{
	GameValue Ref = New(Kind::Image);
	Object& BitmapObject = Resolve(Ref);
	Wide Name = ToString(ResourceName);
	BitmapObject.Picture = Images[Name].lock();

	if (!BitmapObject.Picture)
	{
		GameValue Stream = Resource(Name);

		if (!Stream)
		{
			Fail(Kind::IOException, Name);
		}

		BitmapObject.Picture = Decode(*Resolve(Stream).Buffer);
		AttachArtwork(*BitmapObject.Picture, Name);
		Images[Name] = BitmapObject.Picture;
	}

	return Ref;
}

GameValue Engine::SelectFont(GameValue Face, GameValue Style, GameValue Size)
{
	GameValue Font = New(Kind::Font);
	Resolve(Font).Scalar = Size == 8 ? 12 : Size == 16 ? 18 : 14;
	return Font;
}

void Engine::SetBrushColor(GameValue Context, GameValue Color)
{
	Resolve(Context).Brush.Color = uint32_t(Color) & 0xffffff;
}

void Engine::SetBrushFont(GameValue Context, GameValue Font)
{
	Resolve(Context).Brush.Font = Font ? Font : DefaultFont;
}

void Engine::SetBrushRgb(GameValue ContextId, GameValue Red, GameValue Green, GameValue Blue)
{
	Resolve(ContextId).Brush.Color = (uint32_t(Red) << 16) | (uint32_t(Green) << 8) | uint32_t(Blue);
}

void Engine::SetClip(GameValue ContextId, GameValue OriginX, GameValue OriginY, GameValue BoxWidth, GameValue BoxHeight)
{
	ChangeClip(ContextId, OriginX, OriginY, BoxWidth, BoxHeight, true);
}

Presentation* Engine::TrackDraw(Bitmap& Target, const BrushState& State)
{
	Presentation* Display = Host.Video.Recording(Target) ? &Host.Video : nullptr;

	if (Display)
	{
		const Frame* Caller = Top;

		while (Caller && !Caller->Anchor.Actor)
		{
			Caller = Caller->Previous;
		}

		const SpriteAnchor& Anchor = Caller ? Caller->Anchor : SpriteAnchor{};
		Display->Track(Anchor, State, Anchor.Motion);
	}

	return Display;
}

void Engine::AttachArtwork(Bitmap& Image, const Wide& Name)
{
	for (const ResourceInfo& File : Game.Media)
	{
		if (!File.ArtworkLength || File.Name != Name)
		{
			continue;
		}

		const std::shared_ptr<Bitmap> Detail = Decode(MediaData.subspan(File.ArtworkStart, File.ArtworkLength));

		if ((Detail->Width == Image.Width * 2 && Detail->Height == Image.Height * 2) ||
			(Detail->Width == Image.Width * 4 && Detail->Height == Image.Height * 4))
		{
			Image.Artwork = Detail;
			return;
		}

		Fail(Kind::IOException, DesktopMessages::GraphicsNotice);
	}
}

std::shared_ptr<Bitmap> Engine::Decode(std::span<const uint8_t> Data)
{
	if (Data.size() < 24 || Data[0] != 137 || Data[1] != 80 || Data[2] != 78 || Data[3] != 71)
	{
		Fail(Kind::IOException, DesktopMessages::GraphicsNotice);
	}

	IStream* Stream = nullptr;

	if (FAILED(CreateStreamOnHGlobal(nullptr, TRUE, &Stream)))
	{
		throw std::bad_alloc();
	}

	std::shared_ptr<IStream> Handle(Stream, std::mem_fn(&IStream::Release));
	ULONG Written = 0;

	if (FAILED(Stream->Write(Data.data(), ULONG(Data.size()), &Written)) ||
		FAILED(Stream->Seek({}, STREAM_SEEK_SET, nullptr)))
	{
		Fail(Kind::IOException);
	}

	Gdiplus::Bitmap Source(Stream, FALSE);
	int Width = int(Source.GetWidth()), Height = int(Source.GetHeight());

	if (Width <= 0 || Height <= 0 || Width > 4096 || Height > 4096)
	{
		Fail(Kind::IOException, DesktopMessages::GraphicsNotice2);
	}

	std::shared_ptr<Bitmap> Result =
		std::make_shared<Bitmap>(Width, Height, std::vector<uint32_t>(size_t(Width) * Height));
	Gdiplus::Rect Region(0, 0, Width, Height);
	Gdiplus::BitmapData Pixels{};

	if (Source.LockBits(&Region, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &Pixels) != Gdiplus::Ok)
	{
		Fail(Kind::IOException, DesktopMessages::GraphicsNotice3);
	}

	for (int Row = 0; Row < Height; ++Row)
	{
		const uint8_t* Begin = static_cast<const uint8_t*>(Pixels.Scan0) + Row * Pixels.Stride;
		std::memcpy(Result->Pixels.data() + size_t(Row) * Width, Begin, size_t(Width) * 4);
	}

	Source.UnlockBits(&Pixels);
	Allocated += Result->Pixels.size() * 4;
	return Result;
}

void Engine::FitGlyph(Glyph& Item, const uint32_t* Pixels, int Stride, int Rows, int Margin)
{
	int Left = Stride;
	int Top = Rows;
	int Right = -1;
	int Bottom = -1;

	for (int Row = 0; Row < Rows; ++Row)
	{
		for (int Col = 0; Col < Stride; ++Col)
		{
			if (uint8_t(Pixels[size_t(Row) * Stride + Col]))
			{
				Left = std::min(Left, Col);
				Right = std::max(Right, Col);
				Top = std::min(Top, Row);
				Bottom = std::max(Bottom, Row);
			}
		}
	}

	if (Right < Left)
	{
		return;
	}

	// Keep a common baseline. Shift only ink that crosses the cell, shrinking oversized fallback glyphs.
	const int Width = std::max(Item.Width, Right - Left + 1);
	const int Height = std::max(Item.Height, Bottom - Top + 1);
	const int OriginX = std::clamp(Margin, Right + 1 - Width, Left);
	const int OriginY = std::clamp(Margin, Bottom + 1 - Height, Top);

	for (int Row = Top; Row <= Bottom; ++Row)
	{
		const int Y = (Row - OriginY) * Item.Height / Height;

		for (int Col = Left; Col <= Right; ++Col)
		{
			const int X = (Col - OriginX) * Item.Width / Width;
			uint8_t& Dest = Item.Mask[size_t(Y) * Item.Width + X];
			Dest = std::max(Dest, uint8_t(Pixels[size_t(Row) * Stride + Col]));
		}
	}
}

const Glyph& Engine::FontGlyph(int Height, wchar_t Letter, bool Smooth)
{
	int Key = (Height << 16) | int(Letter) | (Smooth ? 0x1000000 : 0);
	std::map<int, Glyph>::iterator Found = Glyphs.find(Key);

	if (Found != Glyphs.end())
	{
		return Found->second;
	}

	int Width = Advance(Letter, Height);
	Glyph Item{Width, Height, std::vector<uint8_t>(size_t(Width) * Height)};
	// CreateFont uses the em size. Font fallback can place descenders outside the logical line.
	const int Margin = Height;
	const int Stride = Width + 2 * Margin;
	const int Rows = Height + 2 * Margin;
	HDC Buffer = CreateCompatibleDC(nullptr);
	BITMAPINFO Info{};
	Info.bmiHeader = {sizeof(BITMAPINFOHEADER), Stride, -Rows, 1, 32, BI_RGB};
	void* Pixels = nullptr;
	HBITMAP SurfaceId = CreateDIBSection(Buffer, &Info, DIB_RGB_COLORS, &Pixels, nullptr, 0);
	HFONT Font = CreateFontW(Smooth ? 2 - Height : -Height,
		0,
		0,
		0,
		FW_NORMAL,
		0,
		0,
		0,
		GB2312_CHARSET,
		0,
		0,
		Smooth ? ANTIALIASED_QUALITY : NONANTIALIASED_QUALITY,
		0,
		Smooth ? DesktopMessages::InterfaceFont : DesktopMessages::FallbackFont);
	HGDIOBJ Previous = SelectObject(Buffer, SurfaceId);
	HGDIOBJ OldFont = SelectObject(Buffer, Font);
	SetBkColor(Buffer, RGB(0, 0, 0));
	SetTextColor(Buffer, RGB(255, 255, 255));
	RECT Area{0, 0, Stride, Rows};
	TEXTMETRICW Metrics{};
	SIZE Size{};
	GetTextMetricsW(Buffer, &Metrics);
	GetTextExtentPoint32W(Buffer, &Letter, 1, &Size);
	const int X = Margin + (Width - int(Size.cx)) / 2;
	const int Y = Margin + (Height - int(Metrics.tmHeight)) / 2;
	const bool Rendered = ExtTextOutW(Buffer, X, Y, ETO_OPAQUE, &Area, &Letter, 1, nullptr) != 0;
	GdiFlush();

	if (Rendered && Pixels)
	{
		FitGlyph(Item, static_cast<const uint32_t*>(Pixels), Stride, Rows, Margin);
	}

	SelectObject(Buffer, OldFont);
	SelectObject(Buffer, Previous);
	DeleteObject(Font);
	DeleteObject(SurfaceId);
	DeleteDC(Buffer);
	return Glyphs.emplace(Key, std::move(Item)).first->second;
}
