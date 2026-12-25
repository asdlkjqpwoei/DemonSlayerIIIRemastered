#include "SpriteRaster.h"

std::shared_ptr<const SpriteTile> SpriteRaster::Expand(
	std::span<const uint32_t> Pixels, int Width, int Height, int Scale)
{
	std::shared_ptr<SpriteTile> Tile = std::make_shared<SpriteTile>();
	Tile->Width = Width * Scale;
	Tile->Height = Height * Scale;
	Tile->Opaque = true;
	Tile->Pixels.resize(size_t(Tile->Width) * Tile->Height);

	for (int Row = 0; Row < Height; ++Row)
	{
		const uint32_t* Line = Pixels.data() + size_t(Row) * Width;
		const uint32_t* Above = Row ? Line - Width : Line;
		const uint32_t* Below = Row + 1 < Height ? Line + Width : Line;
		uint32_t* Output = Tile->Pixels.data() + size_t(Row) * Scale * Tile->Width;

		for (int X = 0; X < Width; ++X)
		{
			const uint32_t Center = Line[X];
			Tile->Opaque &= Center >> 24 == 255;
			const int West = std::max(0, X - 1);
			const int East = std::min(Width - 1, X + 1);
			uint32_t* Upper = Output + X * Scale;

			if (Scale == 1 ||
				(Center == Line[West] && Center == Line[East] && Center == Above[X] && Center == Below[X]))
			{
				for (int Sub = 0; Sub < Scale; ++Sub)
				{
					std::fill_n(Upper + Sub * Tile->Width, Scale, Center);
				}

				continue;
			}

			uint32_t* Lower = Upper + (Scale - 1) * Tile->Width;
			ShadeCorner(Upper, 1, Tile->Width, Scale, Center, Line[West], Above[X], Above[West], Line[East], Below[X]);
			ShadeCorner(Upper + Scale - 1,
				-1,
				Tile->Width,
				Scale,
				Center,
				Line[East],
				Above[X],
				Above[East],
				Line[West],
				Below[X]);
			ShadeCorner(Lower, 1, -Tile->Width, Scale, Center, Line[West], Below[X], Below[West], Line[East], Above[X]);
			ShadeCorner(Lower + Scale - 1,
				-1,
				-Tile->Width,
				Scale,
				Center,
				Line[East],
				Below[X],
				Below[East],
				Line[West],
				Above[X]);
		}
	}

	return Tile;
}

// Weights are in 256ths. Weight RGB by coverage so transparent padding cannot tint an edge.
uint32_t SpriteRaster::Mix(uint32_t First, uint32_t Second, int Weight)
{
	if (First == Second || Weight == 0)
	{
		return First;
	}

	const uint32_t A = (First >> 24) * (256 - Weight);
	const uint32_t B = (Second >> 24) * Weight;
	const uint32_t Total = A + B;

	if (!Total)
	{
		return 0;
	}

	const uint32_t Red = (((First >> 16) & 255) * A + ((Second >> 16) & 255) * B + Total / 2) / Total;
	const uint32_t Green = (((First >> 8) & 255) * A + ((Second >> 8) & 255) * B + Total / 2) / Total;
	const uint32_t Blue = ((First & 255) * A + (Second & 255) * B + Total / 2) / Total;
	return (((Total + 128) >> 8) << 24) | (Red << 16) | (Green << 8) | Blue;
}

std::shared_ptr<const SpriteTile> SpriteRaster::Sample(const Bitmap& Source, const SpriteRegion& Region, int Scale)
{
	const Bitmap& Sheet = Source.Artwork ? *Source.Artwork : Source;
	const int Factor = Sheet.Width / Source.Width;
	const int Width = Region.Width * Factor;
	const int Height = Region.Height * Factor;
	const bool Swap = (Region.Transform & 4) != 0;
	const int Columns = Swap ? Height : Width;
	const int Rows = Swap ? Width : Height;
	const int Reduction = Factor > Scale ? 2 : 1;
	const int Stride = Columns / Reduction;
	std::vector<uint32_t> Patch(size_t(Stride) * (Rows / Reduction));

	// Crop in sheet space before filtering. Mirrors, quarter-turns and the native blit share the same convention.
	for (int Row = 0; Row < Rows; Row += Reduction)
	{
		for (int Column = 0; Column < Columns; Column += Reduction)
		{
			const int U = Swap ? Row : Column;
			const int V = Swap ? Column : Row;
			const int X = Region.X * Factor + ((Region.Transform & 2) ? Width - Reduction - U : U);
			const int Y = Region.Y * Factor + ((Region.Transform & 1) ? Height - Reduction - V : V);

			if (X < 0 || Y < 0 || X > Sheet.Width - Reduction || Y > Sheet.Height - Reduction)
			{
				continue;
			}

			const uint32_t* SourcePixel = Sheet.Pixels.data() + size_t(Y) * Sheet.Width + X;
			uint32_t Pixel = SourcePixel[0];

			if (Reduction == 2)
			{
				Pixel = Mix(Mix(Pixel, SourcePixel[1], 128),
					Mix(SourcePixel[Sheet.Width], SourcePixel[Sheet.Width + 1], 128),
					128);
			}

			Patch[size_t(Row / Reduction) * Stride + Column / Reduction] = Pixel;
		}
	}

	return Expand(Patch, Stride, Rows / Reduction, Scale * Reduction / Factor);
}

// Bilinear coverage for subpixel pose travel. Never sample the adjacent atlas cell.
uint32_t SpriteRaster::Shift(const SpriteTile& Tile, int X, int Y, int WeightX, int WeightY)
{
	uint32_t Lower = 0;
	uint32_t Upper = 0;

	if (Y < Tile.Height)
	{
		const uint32_t* Row = Tile.Pixels.data() + size_t(Y) * Tile.Width;
		Lower = Mix(X < Tile.Width ? Row[X] : 0, X > 0 ? Row[X - 1] : 0, WeightX);
	}

	if (Y > 0 && WeightY)
	{
		const uint32_t* Row = Tile.Pixels.data() + size_t(Y - 1) * Tile.Width;
		Upper = Mix(X < Tile.Width ? Row[X] : 0, X > 0 ? Row[X - 1] : 0, WeightX);
	}

	return Mix(Lower, Upper, WeightY);
}

int SpriteRaster::Distance(uint32_t Left, uint32_t Right)
{
	const int Alpha = int(Left >> 24);
	const int Other = int(Right >> 24);
	const int Red = std::abs(int((Left >> 16) & 255) - int((Right >> 16) & 255));
	const int Green = std::abs(int((Left >> 8) & 255) - int((Right >> 8) & 255));
	const int Blue = std::abs(int(Left & 255) - int(Right & 255));
	return std::abs(Alpha - Other) + ((Red + 2 * Green + Blue) * std::min(Alpha, Other) >> 10);
}

void SpriteRaster::ShadeCorner(uint32_t* Dest,
	int StepX,
	int StepY,
	int Scale,
	uint32_t Center,
	uint32_t Horizontal,
	uint32_t Vertical,
	uint32_t Diagonal,
	uint32_t AcrossX,
	uint32_t AcrossY)
{
	// Extend a diagonal only where the two adjoining colours agree better than either agrees with the centre.
	// Opposite samples protect narrow strokes, isolated highlights and one-pixel outlines.
	const int Contrast = std::min(Distance(Center, Horizontal), Distance(Center, Vertical));
	const int Difference = Distance(Horizontal, Vertical);
	const bool Bevel = Contrast > 2 * Difference && Horizontal != AcrossX && Vertical != AcrossY &&
		Distance(Center, Diagonal) > Difference;
	const uint32_t Edge = Bevel ? Mix(Horizontal, Vertical, 128) : Center;
	const int Strength = Bevel ? 256 - Difference * 256 / Contrast : 0;
	const int HorizontalWeight = std::max(0, 64 - Distance(Center, Horizontal));
	const int VerticalWeight = std::max(0, 64 - Distance(Center, Vertical));

	for (int Row = 0; Row < Scale / 2; ++Row)
	{
		for (int Column = 0; Column < Scale / 2; ++Column)
		{
			const int X = HorizontalWeight * (Scale - 1 - 2 * Column) / Scale;
			const int Y = VerticalWeight * (Scale - 1 - 2 * Row) / Scale;
			const int Coverage = Scale == 2 ? 128 : (Row + Column == 0 ? 240 : Row + Column == 1 ? 112 : 0);
			uint32_t Color = Center;

			if (X + Y != 0)
			{
				Color = Mix(Center, Mix(Horizontal, Vertical, 256 * Y / (X + Y)), X + Y);
			}

			Dest[Column * StepX + Row * StepY] = Mix(Color, Edge, Coverage * Strength / 256);
		}
	}
}
