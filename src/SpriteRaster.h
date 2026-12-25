#pragma once
#include "Engine.h"
#include <compare>

struct SpriteRegion
{
	GameValue Texture = 0;
	int X = 0;
	int Y = 0;
	int Width = 0;
	int Height = 0;
	int Transform = 0;

	std::strong_ordering operator<=>(const SpriteRegion&) const = default;
};

struct SpriteTile
{
	int Width;
	int Height;
	bool Opaque;
	std::vector<uint32_t> Pixels;
};

class SpriteRaster
{
	public:
		SpriteRaster() = delete;

		static std::shared_ptr<const SpriteTile> Expand(
			std::span<const uint32_t> Pixels, int Width, int Height, int Scale);
		static uint32_t Mix(uint32_t First, uint32_t Second, int Weight);
		static std::shared_ptr<const SpriteTile> Sample(const Bitmap& Source, const SpriteRegion& Region, int Scale);
		static uint32_t Shift(const SpriteTile& Tile, int X, int Y, int WeightX, int WeightY);

	protected:
		static int Distance(uint32_t Left, uint32_t Right);
		static void ShadeCorner(uint32_t* Dest,
			int StepX,
			int StepY,
			int Scale,
			uint32_t Center,
			uint32_t Horizontal,
			uint32_t Vertical,
			uint32_t Diagonal,
			uint32_t AcrossX,
			uint32_t AcrossY);
};
