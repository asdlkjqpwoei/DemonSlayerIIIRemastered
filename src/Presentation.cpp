#include "Presentation.h"
#include <cmath>

bool Presentation::Recording(const Bitmap& Target) const
{
	return Surface == &Target;
}

void Presentation::Begin(const Bitmap& Target, int RequestedScale, GameValue Scene)
{
	if (Target.Width != 240 || Target.Height != 320)
	{
		Reset();
		return;
	}

	const int Scale = RequestedScale == 4 ? 4 : 2;

	if (Magnification != Scale || SceneId != Scene)
	{
		Reset();
	}

	Magnification = Scale;
	SceneId = Scene;
	Surface = &Target;
	Layers.clear();
	Colors.clear();
	Last.swap(Current);
	Current.clear();
	Moving = false;
	PoseMotion = false;
	Actor = nullptr;
	Drawn = false;
	Ready = false;
	DeltaX = 0;
	DeltaY = 0;
	Left = 0;
	Top = 0;
	Bounds = {0, 0, 240, 320};
	// Some scenes repaint only their dirty rectangles. Keep the preceding logical canvas underneath.
	Replicate(Target, Base);
}

void Presentation::Compose(double Progress)
{
	if (!Ready || (Drawn && !Moving))
	{
		return;
	}

	// Rebuild the complete layer stack under moving content, including any stationary foreground.
	// The full frame is always composed once, and again after every native repaint.
	const BrushState Dirty = Drawn ? MotionArea : BrushState{0, 0, Base.Width, Base.Height};

	if (Dirty.X == 0 && Dirty.Right == Base.Width && Dirty.Y == 0 && Dirty.Bottom == Base.Height)
	{
		Output = Base;
	}
	else if (Dirty.X >= Dirty.Right || Dirty.Y >= Dirty.Bottom)
	{
		return;
	}
	else
	{
		for (int Row = Dirty.Y; Row < Dirty.Bottom; ++Row)
		{
			const size_t Offset = size_t(Row) * Base.Width + Dirty.X;
			std::copy_n(Base.Pixels.data() + Offset, Dirty.Right - Dirty.X, Output.Pixels.data() + Offset);
		}
	}

	const double Remaining = 1.0 - std::clamp(Progress, 0.0, 1.0);

	for (const PaintLayer& Layer : Layers)
	{
		Draw(Layer, Remaining, Dirty);
	}

	Drawn = true;
}

void Presentation::End(const Bitmap& Screen)
{
	if (!Surface)
	{
		return;
	}

	// A translated back buffer may leave part of the host canvas visible during a screen shake.
	if (Left != 0 || Top != 0 || Layers.empty())
	{
		Replicate(Screen, Base);
	}

	for (std::pair<const TrackId, SpritePose>& Entry : Current)
	{
		SpritePose& Pose = Entry.second;

		if (Pose.Continuous && Pose.Timing.Clip)
		{
			FollowPose(Pose, Last.at(Entry.first));
		}
		else if (Pose.Continuous && Pose.Articulated)
		{
			FollowParts(Pose, Last.at(Entry.first));
		}
	}

	if (Moving)
	{
		MeasureMotion();
	}

	Actor = nullptr;
	Surface = nullptr;
	Ready = true;
}

void Presentation::Forget(GameValue Ref)
{
	for (bool Widget : {false, true})
	{
		Last.erase({Ref, Widget});
		Current.erase({Ref, Widget});
	}

	std::unordered_map<GameValue, TileMap>::iterator Found = Textures.find(Ref);

	if (Found != Textures.end())
	{
		for (const TileMap::value_type& Entry : Found->second)
		{
			CachedBytes -= Entry.second->Pixels.size() * sizeof(uint32_t);
		}

		Textures.erase(Found);
	}
}

void Presentation::Reset()
{
	Surface = nullptr;
	Last.clear();
	Current.clear();
	Layers.clear();
	Colors.clear();
	Textures.clear();
	CachedBytes = 0;
	Ready = false;
	Moving = false;
	PoseMotion = false;
	Actor = nullptr;
	Drawn = false;
}

void Presentation::DrawSpriteRegion(
	int X, int Y, int Width, int Height, std::span<const uint32_t> Pixels, const SpriteRegion& Region)
{
	if (Width > 0 && Height > 0)
	{
		AddTile(X, Y, Region, SpriteRaster::Expand(Pixels, Width, Height, Magnification));
	}
}

void Presentation::DrawTexture(int X, int Y, const Bitmap& Source, const SpriteRegion& Region)
{
	TileMap& Tiles = Textures[Region.Texture];
	TileMap::const_iterator Found = Tiles.find(Region);

	if (Found != Tiles.end())
	{
		AddTile(X, Y, Region, Found->second);
		return;
	}

	std::shared_ptr<const SpriteTile> Tile = SpriteRaster::Sample(Source, Region, Magnification);
	const size_t BytesNeeded = Tile->Pixels.size() * sizeof(uint32_t);

	if (CachedBytes + BytesNeeded <= size_t(Rendering::TextureCacheMiB) * 1024 * 1024)
	{
		Tiles.emplace(Region, Tile);
		CachedBytes += BytesNeeded;
	}

	AddTile(X, Y, Region, std::move(Tile));
}

void Presentation::Letter(int X, int Y, const Glyph& Shape, uint32_t Color)
{
	const size_t Offset = Colors.size();
	Colors.resize(Offset + Shape.Mask.size());

	for (size_t Index = 0; Index < Shape.Mask.size(); ++Index)
	{
		Colors[Offset + Index] = Color | (uint32_t(Shape.Mask[Index]) << 24);
	}

	Layers.push_back({Magnification * X,
		Magnification * Y,
		Shape.Width,
		Shape.Height,
		DeltaX,
		DeltaY,
		0,
		Offset,
		false,
		false,
		Bounds,
		{}});
	Moving |= DeltaX != 0 || DeltaY != 0;
}

void Presentation::Place(int X, int Y)
{
	Left = Magnification * X;
	Top = Magnification * Y;
}

void Presentation::RecordPose(GameValue Ref, const PoseTiming& Timing)
{
	std::map<TrackId, SpritePose>::iterator Found = Current.find({Ref, false});

	if (Surface && Found != Current.end())
	{
		Found->second.Timing = Timing;
	}
}

BrushState Presentation::SampleBounds() const
{
	BrushState Sample = Bounds;
	const int Margin = Actor && Actor->Continuous && !Actor->Origin.Widget ? Rendering::MaximumPartTravel : 0;
	Sample.X -= std::max(0, DeltaX / Magnification) + Margin;
	Sample.Right -= std::min(0, DeltaX / Magnification) - Margin;
	Sample.Y -= std::max(0, DeltaY / Magnification) + Margin;
	Sample.Bottom -= std::min(0, DeltaY / Magnification) - Margin;
	return Sample;
}

void Presentation::Solid(int X, int Y, int Width, int Height, uint32_t Color)
{
	if (Width <= 0 || Height <= 0 || !(Color >> 24))
	{
		return;
	}

	X *= Magnification;
	Y *= Magnification;
	Width *= Magnification;
	Height *= Magnification;

	if (!Layers.empty())
	{
		PaintLayer& Previous = Layers.back();

		if (Previous.Solid && Previous.Color == Color && Previous.DeltaX == DeltaX && Previous.DeltaY == DeltaY &&
			Previous.Bounds.X == Bounds.X && Previous.Bounds.Y == Bounds.Y && Previous.Bounds.Right == Bounds.Right &&
			Previous.Bounds.Bottom == Bounds.Bottom)
		{
			if (Previous.X == X && Previous.Width == Width && Previous.Y + Previous.Height == Y)
			{
				Previous.Height += Height;
				return;
			}

			if (Previous.Y == Y && Previous.Height == Height && Previous.X + Previous.Width == X)
			{
				Previous.Width += Width;
				return;
			}
		}
	}

	Layers.push_back({X, Y, Width, Height, DeltaX, DeltaY, Color, 0, true, (Color >> 24) == 255, Bounds, {}});
	Moving |= DeltaX != 0 || DeltaY != 0;
}

void Presentation::Track(const SpriteAnchor& Anchor, const BrushState& Clip, SpriteMotion Motion)
{
	Actor = nullptr;
	Bounds = Clip;
	DeltaX = 0;
	DeltaY = 0;

	if (!Anchor.Actor)
	{
		return;
	}

	const TrackId Key{Anchor.Actor, Anchor.Widget};

	// An attachment shares its owner's translation, but keeps its own animation out of pose blending.
	if (Motion == SpriteMotion::Attachment)
	{
		const std::map<TrackId, SpritePose>::const_iterator Owner = Current.find(Key);

		if (Owner != Current.end() && Owner->second.Continuous)
		{
			DeltaX = Owner->second.DeltaX;
			DeltaY = Owner->second.DeltaY;
		}

		return;
	}

	Actor = &Current[Key];
	Actor->Origin = Anchor;
	Actor->Articulated = !Anchor.Widget && Motion == SpriteMotion::Articulated;
	Actor->Continuous = false;
	const std::map<TrackId, SpritePose>::const_iterator It = Last.find(Key);

	if (It == Last.end())
	{
		return;
	}

	const SpriteAnchor& Previous = It->second.Origin;
	int64_t DX = Previous.X - Anchor.X;
	int64_t DY = Previous.Y - Anchor.Y;

	// A scrolling tile strip is drawn several times, one logical viewport apart.
	if (Motion == SpriteMotion::Scenery)
	{
		DX = int64_t(std::remainder(double(DX), double(CanvasSize::Width)));
		DY = int64_t(std::remainder(double(DY), 260.0));
	}

	// Jump paths travel up to 50 pixels per tick and the camera can scroll 40.
	// Preserve the hero's position through takeoff, turns and landing, even across a pose change.
	const bool Hero = Motion == SpriteMotion::Hero && Previous.Motion == SpriteMotion::Hero;
	const bool Stage = Hero || Motion == SpriteMotion::Scenery || Motion == SpriteMotion::Rigid;
	const int Limit = Motion == SpriteMotion::Effect ? Rendering::MaximumEffectTravel
		: Stage                                      ? Rendering::MaximumStageTravel
													 : SpriteAnchor::MaxTravel;
	const bool SamePose = Previous.Action == Anchor.Action && Previous.Facing == Anchor.Facing;

	if ((Hero || SamePose) && std::abs(DX) <= Limit && std::abs(DY) <= Limit)
	{
		Actor->Continuous = true;
		DeltaX = int(DX) * Magnification;
		DeltaY = int(DY) * Magnification;
		Actor->DeltaX = DeltaX;
		Actor->DeltaY = DeltaY;
	}
}

void Presentation::AddTile(int X, int Y, const SpriteRegion& Region, std::shared_ptr<const SpriteTile> Tile)
{
	if (Actor && !Actor->Origin.Widget && Region.Texture)
	{
		Actor->Parts.push_back({Region, Tile, Layers.size(), X - int(Actor->Origin.X), Y - int(Actor->Origin.Y)});
	}

	Layers.push_back({Magnification * X,
		Magnification * Y,
		Tile->Width,
		Tile->Height,
		DeltaX,
		DeltaY,
		0,
		0,
		false,
		Tile->Opaque,
		Bounds,
		std::move(Tile)});
	Moving |= DeltaX != 0 || DeltaY != 0;
}

uint32_t Presentation::Blend(uint32_t Back, uint32_t Front)
{
	uint32_t Alpha = Front >> 24;

	if (Alpha == 255)
	{
		return Front;
	}

	if (!Alpha)
	{
		return Back;
	}

	const uint32_t RedBlue = (((Front & 0xff00ff) * Alpha + (Back & 0xff00ff) * (256 - Alpha)) >> 8) & 0xff00ff;
	const uint32_t Green = (((Front & 0xff00) * Alpha + (Back & 0xff00) * (256 - Alpha)) >> 8) & 0xff00;
	return 0xff000000 | RedBlue | Green;
}

void Presentation::Draw(const PaintLayer& Layer, double Remaining, const BrushState& Dirty)
{
	if (Layer.Width == 0)
	{
		return;
	}

	const double Phase = (Layer.HoldsLeft + Remaining) / Layer.Duration;
	const double TravelX = Layer.TravelX * Phase;
	const double TravelY = Layer.TravelY * Phase;
	const int OffsetX = int(std::floor(TravelX));
	const int OffsetY = int(std::floor(TravelY));
	const int WeightX = int(std::round((TravelX - OffsetX) * 256));
	const int WeightY = int(std::round((TravelY - OffsetY) * 256));
	const int X = Left + Layer.X + int(std::round(Remaining * Layer.DeltaX)) + OffsetX;
	const int Y = Top + Layer.Y + int(std::round(Remaining * Layer.DeltaY)) + OffsetY;
	const int BeginX = std::max({Dirty.X, X, Left + Layer.Bounds.X * Magnification});
	const int BeginY = std::max({Dirty.Y, Y, Top + Layer.Bounds.Y * Magnification});
	const int EndX =
		std::min({Dirty.Right, X + Layer.Width + (WeightX != 0), Left + Layer.Bounds.Right * Magnification});
	const int EndY =
		std::min({Dirty.Bottom, Y + Layer.Height + (WeightY != 0), Top + Layer.Bounds.Bottom * Magnification});

	if (BeginX >= EndX || BeginY >= EndY)
	{
		return;
	}

	for (int Row = BeginY; Row < EndY; ++Row)
	{
		uint32_t* Dest = Output.Pixels.data() + size_t(Row) * Output.Width + BeginX;
		const int Count = EndX - BeginX;

		if (Layer.Transition)
		{
			const size_t Start = size_t(Row - Y) * Layer.Width + BeginX - X;
			const int Weight = int(std::round(Phase * 256));

			for (int Col = 0; Col < Count; ++Col)
			{
				const size_t Index = Start + Col;
				const uint32_t Pixel =
					SpriteRaster::Mix(Layer.Transition->End[Index], Layer.Transition->Start[Index], Weight);
				Dest[Col] = Blend(Dest[Col], Pixel);
			}

			continue;
		}

		if (WeightX || WeightY)
		{
			for (int Col = 0; Col < Count; ++Col)
			{
				Dest[Col] =
					Blend(Dest[Col], SpriteRaster::Shift(*Layer.Tile, BeginX + Col - X, Row - Y, WeightX, WeightY));
			}

			continue;
		}

		if (Layer.Solid && Layer.Opaque)
		{
			std::fill_n(Dest, Count, Layer.Color);
			continue;
		}

		const uint32_t* Src = Layer.Solid ? nullptr
										  : (Layer.Tile ? Layer.Tile->Pixels.data() : Colors.data() + Layer.Offset) +
				size_t(Row - Y) * Layer.Width + (BeginX - X);

		if (Layer.Opaque)
		{
			std::copy_n(Src, Count, Dest);
			continue;
		}

		for (int Col = 0; Col < Count; ++Col)
		{
			Dest[Col] = Blend(Dest[Col], Src ? Src[Col] : Layer.Color);
		}
	}
}

void Presentation::FollowParts(SpritePose& Pose, const SpritePose& Prior)
{
	for (const SpritePart& Part : Pose.Parts)
	{
		const SpritePart* Match = UniquePart(Prior, Part.Region);

		if (!Match || !UniquePart(Pose, Part.Region))
		{
			continue;
		}

		const int DX = Match->X - Part.X;
		const int DY = Match->Y - Part.Y;

		if ((DX || DY) && std::abs(DX) <= Rendering::MaximumPartTravel && std::abs(DY) <= Rendering::MaximumPartTravel)
		{
			PaintLayer& Layer = Layers[Part.Layer];
			Layer.TravelX = DX * Magnification;
			Layer.TravelY = DY * Magnification;
			PoseMotion = true;
			Moving = true;
		}
	}
}

// Reordered or replaced body parts cannot be paired safely. Composite each complete
// pose in its local coordinates, then give the entire silhouette one transition clock.
void Presentation::FollowPose(SpritePose& Pose, const SpritePose& Prior)
{
	const PoseTiming& Timing = Pose.Timing;

	if (Timing.Clip != Prior.Timing.Clip || Pose.Parts.empty() || Prior.Parts.empty() || Timing.Elapsed < 0 ||
		Timing.Elapsed > Timing.Hold)
	{
		return;
	}

	PaintLayer& Layer = Layers[Pose.Parts.back().Layer];

	if (Pose.Parts.back().Layer - Pose.Parts.front().Layer + 1 != Pose.Parts.size())
	{
		return;
	}

	for (const SpritePart& Part : Pose.Parts)
	{
		const BrushState& Clip = Layers[Part.Layer].Bounds;

		if (Clip.X != Layer.Bounds.X || Clip.Y != Layer.Bounds.Y || Clip.Right != Layer.Bounds.Right ||
			Clip.Bottom != Layer.Bounds.Bottom)
		{
			return;
		}
	}

	if (Timing.Frame == Prior.Timing.Frame)
	{
		if (!Prior.Transition || Timing.Elapsed != Prior.Timing.Elapsed + 1 || Pose.Parts.size() != Prior.Parts.size())
		{
			return;
		}

		for (size_t Index = 0; Index < Pose.Parts.size(); ++Index)
		{
			const SpritePart& Now = Pose.Parts[Index];
			const SpritePart& Then = Prior.Parts[Index];

			if (Now.Region != Then.Region || Now.X != Then.X || Now.Y != Then.Y)
			{
				return;
			}
		}

		Pose.Transition = Prior.Transition;
	}
	else
	{
		int X = Base.Width;
		int Y = Base.Height;
		int Right = -X;
		int Bottom = -Y;

		const SpritePose* Samples[] = {&Prior, &Pose};

		for (const SpritePose* Sample : Samples)
		{
			for (const SpritePart& Part : Sample->Parts)
			{
				X = std::min(X, Part.X * Magnification);
				Y = std::min(Y, Part.Y * Magnification);
				Right = std::max(Right, Part.X * Magnification + Part.Tile->Width);
				Bottom = std::max(Bottom, Part.Y * Magnification + Part.Tile->Height);
			}
		}

		if (Right - X > Base.Width || Bottom - Y > Base.Height)
		{
			return;
		}

		std::shared_ptr<PoseTransition> Pair = std::make_shared<PoseTransition>();
		Pair->X = X;
		Pair->Y = Y;
		Pair->Width = Right - X;
		Pair->Height = Bottom - Y;
		PaintPose(Prior, *Pair, Pair->Start);
		PaintPose(Pose, *Pair, Pair->End);
		Pose.Transition = std::move(Pair);
	}

	for (const SpritePart& Part : Pose.Parts)
	{
		Layers[Part.Layer].Width = 0;
	}

	Layer.Transition = Pose.Transition;
	Layer.X = int(Pose.Origin.X) * Magnification + Pose.Transition->X;
	Layer.Y = int(Pose.Origin.Y) * Magnification + Pose.Transition->Y;
	Layer.Width = Pose.Transition->Width;
	Layer.Height = Pose.Transition->Height;
	Layer.Duration = Timing.Hold + 1;
	Layer.HoldsLeft = Timing.Hold - Timing.Elapsed;
	PoseMotion = true;
	Moving = true;
}

void Presentation::MeasureMotion()
{
	MotionArea = {Base.Width, Base.Height, 0, 0};

	for (const PaintLayer& Layer : Layers)
	{
		if (!Layer.Transition && !Layer.DeltaX && !Layer.DeltaY && !Layer.TravelX && !Layer.TravelY)
		{
			continue;
		}

		const int X = Left + Layer.X;
		const int Y = Top + Layer.Y;
		const int StartX = X + std::min(0, Layer.DeltaX) + std::min(0, Layer.TravelX);
		const int StartY = Y + std::min(0, Layer.DeltaY) + std::min(0, Layer.TravelY);
		const int EndX = X + Layer.Width + std::max(0, Layer.DeltaX) + std::max(0, Layer.TravelX);
		const int EndY = Y + Layer.Height + std::max(0, Layer.DeltaY) + std::max(0, Layer.TravelY);
		MotionArea.X = std::min(MotionArea.X, std::max(0, StartX));
		MotionArea.Y = std::min(MotionArea.Y, std::max(0, StartY));
		MotionArea.Right = std::max(MotionArea.Right, std::min(Base.Width, EndX));
		MotionArea.Bottom = std::max(MotionArea.Bottom, std::min(Base.Height, EndY));
	}
}

void Presentation::PaintPose(const SpritePose& Pose, const PoseTransition& Area, std::vector<uint32_t>& Pixels) const
{
	Pixels.resize(size_t(Area.Width) * Area.Height);

	for (const SpritePart& Part : Pose.Parts)
	{
		const int X = Part.X * Magnification - Area.X;
		const int Y = Part.Y * Magnification - Area.Y;
		const SpriteTile& Tile = *Part.Tile;

		for (int Row = 0; Row < Tile.Height; ++Row)
		{
			uint32_t* Dest = Pixels.data() + size_t(Y + Row) * Area.Width + X;
			const uint32_t* Source = Tile.Pixels.data() + size_t(Row) * Tile.Width;

			for (int Col = 0; Col < Tile.Width; ++Col)
			{
				const uint32_t Front = Source[Col];
				const uint32_t Back = Dest[Col];
				const uint32_t Alpha = Front >> 24;

				if (Alpha == 255 || !(Back >> 24))
				{
					Dest[Col] = Front;
				}
				else if (Alpha)
				{
					const uint32_t Total = Alpha * 255 + (Back >> 24) * (255 - Alpha);
					const uint32_t Weight = (Alpha * 255 * 256 + Total / 2) / Total;
					const uint32_t Color = SpriteRaster::Mix(Back | 0xff000000, Front | 0xff000000, int(Weight));
					Dest[Col] = ((Total + 127) / 255 << 24) | (Color & 0xffffff);
				}
			}
		}
	}
}

void Presentation::Replicate(const Bitmap& Source, Bitmap& Dest) const
{
	Dest.Width = Source.Width * Magnification;
	Dest.Height = Source.Height * Magnification;
	Dest.Pixels.resize(size_t(Dest.Width) * Dest.Height);

	for (int Row = 0; Row < Source.Height; ++Row)
	{
		const uint32_t* Pixels = Source.Pixels.data() + size_t(Row) * Source.Width;
		uint32_t* OutputRow = Dest.Pixels.data() + size_t(Row) * Dest.Width * Magnification;

		for (int X = 0; X < Source.Width; ++X)
		{
			std::fill_n(OutputRow + X * Magnification, Magnification, Pixels[X]);
		}

		for (int Sub = 1; Sub < Magnification; ++Sub)
		{
			std::copy_n(OutputRow, Dest.Width, OutputRow + Sub * Dest.Width);
		}
	}
}

const SpritePart* Presentation::UniquePart(const SpritePose& Pose, const SpriteRegion& Region)
{
	const SpritePart* Match = nullptr;
	const size_t Count = Pose.Parts.size();

	for (size_t Index = 0; Index < Count; ++Index)
	{
		if (Pose.Parts[Index].Region == Region)
		{
			if (Match)
			{
				return nullptr;
			}

			Match = &Pose.Parts[Index];
		}
	}

	return Match;
}
