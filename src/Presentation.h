#pragma once
#include "SpriteRaster.h"

struct SpritePart
{
	SpriteRegion Region;
	std::shared_ptr<const SpriteTile> Tile;
	size_t Layer;
	int X;
	int Y;
};

struct PoseTransition
{
	int X;
	int Y;
	int Width;
	int Height;
	std::vector<uint32_t> Start;
	std::vector<uint32_t> End;
};

struct SpritePose
{
	SpriteAnchor Origin;
	std::vector<SpritePart> Parts;
	std::shared_ptr<const PoseTransition> Transition;
	PoseTiming Timing;
	int DeltaX = 0;
	int DeltaY = 0;
	bool Continuous = false;
	bool Articulated = false;
};

struct PaintLayer
{
	int X;
	int Y;
	int Width;
	int Height;
	int DeltaX;
	int DeltaY;
	uint32_t Color;
	size_t Offset;
	bool Solid;
	bool Opaque;
	BrushState Bounds;
	std::shared_ptr<const SpriteTile> Tile;
	int TravelX = 0;
	int TravelY = 0;
	int HoldsLeft = 0;
	int Duration = 1;
	std::shared_ptr<const PoseTransition> Transition{};
};

class Presentation
{
	public:
		inline const Bitmap& FrameImage() const { return Output; }

		inline bool HasMotion() const { return Moving; }

		inline bool HasPoseMotion() const { return PoseMotion; }

		inline bool IsReady() const { return Ready; }

		bool Recording(const Bitmap& Target) const;

		inline int Scale() const { return Magnification; }

		void Begin(const Bitmap& Target, int RequestedScale = 2, GameValue Scene = 0);
		void Compose(double Progress);
		void End(const Bitmap& Screen);
		void Forget(GameValue Ref);
		void Reset();

		void DrawSpriteRegion(
			int X, int Y, int Width, int Height, std::span<const uint32_t> Pixels, const SpriteRegion& Region = {});
		void DrawTexture(int X, int Y, const Bitmap& Source, const SpriteRegion& Region);
		void Letter(int X, int Y, const Glyph& Shape, uint32_t Color);
		void Place(int X, int Y);
		void RecordPose(GameValue Ref, const PoseTiming& Timing);
		BrushState SampleBounds() const;
		void Solid(int X, int Y, int Width, int Height, uint32_t Color);
		void Track(const SpriteAnchor& Anchor,
			const BrushState& Clip = {0, 0, 240, 320},
			SpriteMotion Motion = SpriteMotion::Articulated);

	protected:
		void AddTile(int X, int Y, const SpriteRegion& Region, std::shared_ptr<const SpriteTile> Tile);
		static uint32_t Blend(uint32_t Back, uint32_t Front);
		void Draw(const PaintLayer& Layer, double Remaining, const BrushState& Dirty);
		void FollowParts(SpritePose& Pose, const SpritePose& Prior);
		void FollowPose(SpritePose& Pose, const SpritePose& Prior);
		void MeasureMotion();
		void PaintPose(const SpritePose& Pose, const PoseTransition& Area, std::vector<uint32_t>& Pixels) const;
		void Replicate(const Bitmap& Source, Bitmap& Dest) const;
		static const SpritePart* UniquePart(const SpritePose& Pose, const SpriteRegion& Region);

	private:
		using TrackId = std::pair<GameValue, bool>;
		using TileMap = std::map<SpriteRegion, std::shared_ptr<const SpriteTile>>;
		const Bitmap* Surface = nullptr;
		int Magnification = 2;
		GameValue SceneId = 0;
		Bitmap Base;
		Bitmap Output;
		std::vector<PaintLayer> Layers;
		std::vector<uint32_t> Colors;
		std::unordered_map<GameValue, TileMap> Textures;
		size_t CachedBytes = 0;
		std::map<TrackId, SpritePose> Last;
		std::map<TrackId, SpritePose> Current;
		BrushState Bounds{0, 0, 240, 320};
		BrushState MotionArea;
		SpritePose* Actor = nullptr;
		int DeltaX = 0;
		int DeltaY = 0;
		int Left = 0;
		int Top = 0;
		bool PoseMotion = false;
		bool Ready = false;
		bool Moving = false;
		bool Drawn = false;
};
