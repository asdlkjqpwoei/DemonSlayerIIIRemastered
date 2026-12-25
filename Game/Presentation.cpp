#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

GameValue DrawingContextLogic::BuildBounds(
	Engine& Runtime, GameValue Width, GameValue Height, GameValue Index, GameValue Index2)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	const GameValue BuildBoundsCells = Runtime.Array(Kind::ArrayOfInt, 8);
	Runtime.SetAt(BuildBoundsCells, 0, Width);
	Runtime.SetAt(BuildBoundsCells, 1, Height);
	Runtime.SetAt(BuildBoundsCells, 2, IntMath::Subtract(IntMath::Add(Width, Index), 1));
	Runtime.SetAt(BuildBoundsCells, 3, Height);
	Runtime.SetAt(BuildBoundsCells, 4, IntMath::Subtract(IntMath::Add(Width, Index), 1));
	Runtime.SetAt(BuildBoundsCells, 5, IntMath::Add(IntMath::Subtract(Height, Index2), 1));
	Runtime.SetAt(BuildBoundsCells, 6, Width);
	Runtime.SetAt(BuildBoundsCells, 7, IntMath::Add(IntMath::Subtract(Height, Index2), 1));
	return BuildBoundsCells;
}

GameValue DrawingContextLogic::CharacterWidth(Engine& Runtime, GameValue Font)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	return Runtime.MeasureText(Font, Runtime.Intern(GameMessages::DrawingContextCharacterWidthLabel));
}

GameValue DrawingContextLogic::DecimalPlace(Engine& Runtime, GameValue PlaceIndex)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	GameValue DecimalPlaceResult = 1;

	for (GameValue Index = 0; Index < IntMath::Subtract(PlaceIndex, 1); Index = IntMath::Add(Index, 1))
	{
		DecimalPlaceResult = IntMath::Multiply(DecimalPlaceResult, 10);
	}

	return DecimalPlaceResult;
}

GameValue DrawingContextLogic::DigitCount(Engine& Runtime, GameValue Number)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	return Runtime.TextLength(Runtime.FinishText(Runtime.AppendNumber(
		Runtime.AppendText(TextBuffer, Runtime.Intern(GameMessages::SlayerAppInitializeLabel)), Number)));
}

void DrawingContextLogic::DrawShape(
	Engine& Runtime, GameValue Left, GameValue Top, GameValue Width, GameValue Height, GameValue Canvas)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	Runtime.SetBrushColor(Canvas, Height);
	const GameValue DeltaLeft = IntMath::Subtract(Left, Width);
	const GameValue AdjustedTop = IntMath::Subtract(Top, Width);
	const GameValue AdjustedWidth = IntMath::Add(Width, Width);
	const GameValue AdjustedWidth2 = IntMath::Add(Width, Width);
	const GameValue AdjustedWidth3 = IntMath::Add(Width, Width);
	Runtime.DrawRoundedBorder(
		Canvas, DeltaLeft, AdjustedTop, AdjustedWidth, AdjustedWidth2, AdjustedWidth3, IntMath::Add(Width, Width));
}

GameValue DrawingContextLogic::EncodeNumber(Engine& Runtime, GameValue Number, GameValue)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	const GameValue Bytes = Runtime.Array(Kind::ArrayOfByte, 4);
	GameValue Index = 3;
	GameValue ByteIndex = 0;

	while (Index >= 0)
	{
		Runtime.SetAt(Bytes,
			ByteIndex,
			int8_t(int8_t(int32_t(LongMath::And(LongMath::ShiftRight(Number, IntMath::ShiftLeft(Index, 3)), 255)))));
		Index = IntMath::Add(Index, -1);
		ByteIndex = IntMath::Add(ByteIndex, 1);
	}

	return Bytes;
}

GameValue DrawingContextLogic::FindByte(Engine& Runtime, GameValue SearchByte, GameValue Bytes)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	for (GameValue ByteIndex = 0; ByteIndex < Runtime.Length(Bytes); ByteIndex = IntMath::Add(ByteIndex, 1))
	{
		if (SearchByte == Runtime.At(Bytes, ByteIndex))
		{
			return ByteIndex;
		}
	}

	return -1;
}

GameValue DrawingContextLogic::FindCharacter(Engine& Runtime, GameValue Character, GameValue Characters)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	for (GameValue CharacterIndex = 0; CharacterIndex < Runtime.Length(Characters);
		CharacterIndex = IntMath::Add(CharacterIndex, 1))
	{
		if (Character == Runtime.At(Characters, CharacterIndex))
		{
			return CharacterIndex;
		}
	}

	return -1;
}

GameValue DrawingContextLogic::FindNumber(Engine& Runtime, GameValue SearchNumber, GameValue Values)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	for (GameValue RowIndex = 0; RowIndex < Runtime.Length(Values); RowIndex = IntMath::Add(RowIndex, 1))
	{
		if (SearchNumber == Runtime.At(Values, RowIndex))
		{
			return RowIndex;
		}
	}

	return -1;
}

void DrawingContextLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	Runtime.SetStatic(Kind::DrawingContext,
		Shared::DrawingContextDirectionSigns,
		Runtime.LoadTable(GameTables::DrawingContextDirectionSigns));
	const GameValue Fonts = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.SetAt(Fonts, 0, Runtime.SelectFont(0, 0, 8));
	Runtime.SetAt(Fonts, 1, Runtime.SelectFont(0, 0, 0));
	Runtime.SetAt(Fonts, 2, Runtime.SelectFont(0, 0, 16));
	Runtime.SetStatic(Kind::DrawingContext, Shared::DrawingContextFonts, Fonts);
	const GameValue Random = Runtime.New(Kind::Random);
	Runtime.SeedRandom(Random);
	Runtime.SetStatic(Kind::DrawingContext, Shared::DrawingContextSignedRandom, Random);
	Runtime.SetStatic(Kind::DrawingContext,
		Shared::DrawingContextRenderArea,
		Runtime.LoadTable(GameTables::DrawingContextRenderArea));
	Runtime.SetStatic(Kind::DrawingContext,
		Shared::DrawingContextMirroredTransforms,
		Runtime.LoadTable(GameTables::DrawingContextMirroredTransforms));
	const GameValue Random2 = Runtime.New(Kind::Random);
	Runtime.SeedRandom(Random2);
	Runtime.SetStatic(Kind::DrawingContext, Shared::DrawingContextUnsignedRandom, Random2);
	Runtime.SetStatic(Kind::DrawingContext,
		Shared::DrawingContextMotionTable,
		Runtime.LoadTable(GameTables::DrawingContextMotionTable));
}

void DrawingContextLogic::InitializeDrawingContext(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue DrawingContextLogic::IntegerSquareRoot(Engine& Runtime, GameValue Radicand)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	GameValue Total = 0;
	GameValue Index = 1048576;

	while (Index != 0)
	{
		const GameValue TotalTotal = IntMath::Add(Total, Index);
		Total = IntMath::ShiftRight(Total, 1);

		if (LongMath::Compare(TotalTotal, Radicand) <= 0)
		{
			Radicand = LongMath::Subtract(Radicand, TotalTotal);
			Total = IntMath::Add(Total, Index);
		}

		Index = IntMath::ShiftRight(Index, 2);
	}

	return Total;
}

bool DrawingContextLogic::Intersects(Engine& Runtime,
	GameValue Left,
	GameValue Top,
	GameValue Width,
	GameValue Height,
	GameValue OtherLeft,
	GameValue OtherTop,
	GameValue OtherWidth,
	GameValue OtherHeight)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	if (IntMath::Add(Left, Width) < OtherLeft)
	{
		return false;
	}

	if (IntMath::Add(Top, Height) < OtherTop)
	{
		return false;
	}

	if (IntMath::Add(OtherLeft, OtherWidth) < Left)
	{
		return false;
	}

	return IntMath::Add(OtherTop, OtherHeight) >= Top;
}

GameValue DrawingContextLogic::LoadByteGroups(Engine& Runtime, GameValue Path)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	GameValue LoadByteGroupsResult = 0;

	try
	{
		const GameValue Stream = Runtime.OpenResource(Runtime.New(Kind::Class), Path);
		const GameValue InputStream = Runtime.New(Kind::DataInputStream);
		Runtime.AttachStream(InputStream, Stream);
		const GameValue DecodedShort = Runtime.ReadShort(InputStream);

		if (DecodedShort > 0)
		{
			LoadByteGroupsResult = Runtime.Array(Kind::ArrayOfObject, DecodedShort);
		}

		for (GameValue RowIndex = 0; RowIndex < Runtime.Length(LoadByteGroupsResult);
			RowIndex = IntMath::Add(RowIndex, 1))
		{
			const GameValue DecodedShort2 = Runtime.ReadShort(InputStream);
			Runtime.SetAt(LoadByteGroupsResult, RowIndex, Runtime.Array(Kind::ArrayOfObject, DecodedShort2));

			for (GameValue Index = 0; Index < Runtime.Length(Runtime.At(LoadByteGroupsResult, RowIndex));
				Index = IntMath::Add(Index, 1))
			{
				const GameValue DecodedShort3 = Runtime.ReadShort(InputStream);
				const GameValue LoadByteGroupsResultEntry = Runtime.At(LoadByteGroupsResult, RowIndex);
				Runtime.SetAt(LoadByteGroupsResultEntry, Index, Runtime.Array(Kind::ArrayOfObject, DecodedShort3));

				for (GameValue Index2 = 0;
					Index2 < Runtime.Length(Runtime.At(Runtime.At(LoadByteGroupsResult, RowIndex), Index));
					Index2 = IntMath::Add(Index2, 1))
				{
					const GameValue DecodedShort4 = Runtime.ReadShort(InputStream);
					const GameValue LoadByteGroupsResultEntry2 =
						Runtime.At(Runtime.At(LoadByteGroupsResult, RowIndex), Index);
					Runtime.SetAt(LoadByteGroupsResultEntry2, Index2, Runtime.Array(Kind::ArrayOfByte, DecodedShort4));

					for (GameValue Index3 = 0; Index3 < DecodedShort4; Index3 = IntMath::Add(Index3, 1))
					{
						const GameValue LoadByteGroupsResultEntry3 =
							Runtime.At(Runtime.At(Runtime.At(LoadByteGroupsResult, RowIndex), Index), Index2);
						Runtime.SetAt(LoadByteGroupsResultEntry3, Index3, int8_t(Runtime.ReadByte(InputStream)));
					}
				}
			}
		}

		return LoadByteGroupsResult;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		return LoadByteGroupsResult;
	}
}

GameValue DrawingContextLogic::LoadByteRows(Engine& Runtime, GameValue Path)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	GameValue LoadByteRowsResult = 0;

	try
	{
		const GameValue Stream = Runtime.OpenResource(Runtime.New(Kind::Class), Path);
		const GameValue InputStream = Runtime.New(Kind::DataInputStream);
		Runtime.AttachStream(InputStream, Stream);
		const GameValue DecodedShort = Runtime.ReadShort(InputStream);

		if (DecodedShort >= 0)
		{
			LoadByteRowsResult = Runtime.Array(Kind::ArrayOfObject, DecodedShort);
		}

		for (GameValue RowIndex = 0; RowIndex < Runtime.Length(LoadByteRowsResult);
			RowIndex = IntMath::Add(RowIndex, 1))
		{
			const GameValue DecodedShort2 = Runtime.ReadShort(InputStream);
			Runtime.SetAt(LoadByteRowsResult, RowIndex, Runtime.Array(Kind::ArrayOfByte, DecodedShort2));

			for (GameValue Index = 0; Index < Runtime.Length(Runtime.At(LoadByteRowsResult, RowIndex));
				Index = IntMath::Add(Index, 1))
			{
				const GameValue LoadByteRowsResultEntry = Runtime.At(LoadByteRowsResult, RowIndex);
				Runtime.SetAt(LoadByteRowsResultEntry, Index, int8_t(Runtime.ReadByte(InputStream)));
			}
		}

		return LoadByteRowsResult;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		return LoadByteRowsResult;
	}
}

GameValue DrawingContextLogic::LoadByteTables(Engine& Runtime, GameValue Path)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	GameValue LoadByteTablesResult = 0;

	try
	{
		const GameValue Stream = Runtime.OpenResource(Runtime.New(Kind::Class), Path);
		const GameValue InputStream = Runtime.New(Kind::DataInputStream);
		Runtime.AttachStream(InputStream, Stream);
		const GameValue DecodedShort = Runtime.ReadShort(InputStream);

		if (DecodedShort > 0)
		{
			LoadByteTablesResult = Runtime.Array(Kind::ArrayOfObject, DecodedShort);
		}

		for (GameValue RowIndex = 0; RowIndex < Runtime.Length(LoadByteTablesResult);
			RowIndex = IntMath::Add(RowIndex, 1))
		{
			const GameValue DecodedShort2 = Runtime.ReadShort(InputStream);
			Runtime.SetAt(LoadByteTablesResult, RowIndex, Runtime.Array(Kind::ArrayOfObject, DecodedShort2));

			for (GameValue Index = 0; Index < Runtime.Length(Runtime.At(LoadByteTablesResult, RowIndex));
				Index = IntMath::Add(Index, 1))
			{
				const GameValue DecodedShort3 = Runtime.ReadShort(InputStream);
				const GameValue LoadByteTablesResultEntry = Runtime.At(LoadByteTablesResult, RowIndex);
				Runtime.SetAt(LoadByteTablesResultEntry, Index, Runtime.Array(Kind::ArrayOfByte, DecodedShort3));

				for (GameValue Index2 = 0; Index2 < DecodedShort3; Index2 = IntMath::Add(Index2, 1))
				{
					const GameValue LoadByteTablesResultEntry2 =
						Runtime.At(Runtime.At(LoadByteTablesResult, RowIndex), Index);
					Runtime.SetAt(LoadByteTablesResultEntry2, Index2, int8_t(Runtime.ReadByte(InputStream)));
				}
			}
		}

		return LoadByteTablesResult;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		return LoadByteTablesResult;
	}
}

GameValue DrawingContextLogic::LoadImageResource(Engine& Runtime, GameValue Path)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	try
	{
		return Runtime.OpenBitmapResource(Path);
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		return 0;
	}
}

GameValue DrawingContextLogic::LoadIntegerRows(Engine& Runtime, GameValue Path)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	GameValue LoadIntegerRowsResult = 0;

	try
	{
		const GameValue Stream = Runtime.OpenResource(Runtime.New(Kind::Class), Path);
		const GameValue InputStream = Runtime.New(Kind::DataInputStream);
		Runtime.AttachStream(InputStream, Stream);
		const GameValue DecodedShort = Runtime.ReadShort(InputStream);

		if (DecodedShort >= 0)
		{
			LoadIntegerRowsResult = Runtime.Array(Kind::ArrayOfObject, DecodedShort);
		}

		for (GameValue RowIndex = 0; RowIndex < Runtime.Length(LoadIntegerRowsResult);
			RowIndex = IntMath::Add(RowIndex, 1))
		{
			const GameValue DecodedShort2 = Runtime.ReadShort(InputStream);
			Runtime.SetAt(LoadIntegerRowsResult, RowIndex, Runtime.Array(Kind::ArrayOfInt, DecodedShort2));

			for (GameValue Index = 0; Index < Runtime.Length(Runtime.At(LoadIntegerRowsResult, RowIndex));
				Index = IntMath::Add(Index, 1))
			{
				const GameValue LoadIntegerRowsResultEntry = Runtime.At(LoadIntegerRowsResult, RowIndex);
				Runtime.SetAt(LoadIntegerRowsResultEntry, Index, Runtime.ReadInt(InputStream));
			}
		}

		return LoadIntegerRowsResult;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		return LoadIntegerRowsResult;
	}
}

GameValue DrawingContextLogic::LoadPackedImage(Engine& Runtime, GameValue Self, GameValue Path)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue LoadPackedImageResult = 0;
	const GameValue Table = Runtime.Matrix(Kind::ArrayOfInt, {4, 2});

	try
	{
		const GameValue Stream = Runtime.OpenResource(Runtime.New(Kind::Class), Path);
		const GameValue InputStream = Runtime.New(Kind::DataInputStream);
		Runtime.AttachStream(InputStream, Stream);
		const GameValue ByteArrayOutputStream = Runtime.New(Kind::ByteArrayOutputStream);
		Runtime.OpenByteOutput(ByteArrayOutputStream);
		Runtime.WriteBuffer(ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, -1991225785, 4));
		Runtime.WriteBuffer(ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, 218765834, 4));
		Runtime.WriteBuffer(ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, 13, 4));
		Runtime.WriteBuffer(ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, 1229472850, 4));
		Runtime.WriteBuffer(
			ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, Runtime.ReadInt(InputStream), 4));
		Runtime.WriteBuffer(
			ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, Runtime.ReadInt(InputStream), 4));
		Runtime.WriteByte(ByteArrayOutputStream, Runtime.ReadByte(InputStream));
		Runtime.WriteBuffer(ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, 50331648, 4));
		Runtime.WriteBuffer(ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, 0, 4));
		Runtime.SetAt(Runtime.At(Table, 0), 0, 8);
		Runtime.SetAt(Runtime.At(Table, 0), 1, 13);
		const GameValue AdjustedTable = IntMath::Add(8, IntMath::Add(Runtime.At(Runtime.At(Table, 0), 1), 12));
		const GameValue DecodedInt = Runtime.ReadInt(InputStream);
		Runtime.WriteBuffer(ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, DecodedInt, 4));
		Runtime.WriteBuffer(ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, 1347179589, 4));
		const GameValue Bytes = Runtime.Array(Kind::ArrayOfByte, DecodedInt);

		for (GameValue ByteIndex = 0; ByteIndex < Runtime.Length(Bytes); ByteIndex = IntMath::Add(ByteIndex, 1))
		{
			Runtime.SetAt(Bytes, ByteIndex, int8_t(int8_t(Runtime.ReadNextByte(InputStream))));
		}

		Runtime.WriteBuffer(ByteArrayOutputStream, Bytes);
		Runtime.WriteBuffer(ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, 0, 4));
		Runtime.SetAt(Runtime.At(Table, 1), 0, AdjustedTable);
		Runtime.SetAt(Runtime.At(Table, 1), 1, DecodedInt);
		GameValue Total = IntMath::Add(AdjustedTable, IntMath::Add(Runtime.At(Runtime.At(Table, 1), 1), 12));
		const GameValue DecodedInt2 = Runtime.ReadInt(InputStream);
		GameValue DecodedInt22 = DecodedInt2;

		if (DecodedInt2 == 1951551059)
		{
			const GameValue DecodedFrom = Runtime.ReadNextByte(InputStream);
			GameValue DecodedFrom3 = DecodedFrom;

			if (DecodedFrom == 0)
			{
				DecodedFrom3 = 256;
			}

			Runtime.WriteBuffer(ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, DecodedFrom3, 4));
			Runtime.WriteBuffer(ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, 1951551059, 4));
			const GameValue DecodedFrom2 = Runtime.ReadNextByte(InputStream);
			GameValue Index = 0;

			while (Index < DecodedFrom3)
			{
				if (Index == DecodedFrom2)
				{
					Runtime.WriteByte(ByteArrayOutputStream, 0);
				}
				else
				{
					Runtime.WriteByte(ByteArrayOutputStream, 255);
				}

				Index = IntMath::Add(Index, 1);
			}

			Runtime.WriteBuffer(ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, 0, 4));
			Runtime.SetAt(Runtime.At(Table, 2), 0, Total);
			Runtime.SetAt(Runtime.At(Table, 2), 1, DecodedFrom3);
			Total = IntMath::Add(Total, IntMath::Add(Runtime.At(Runtime.At(Table, 2), 1), 12));
			DecodedInt22 = Runtime.ReadInt(InputStream);
		}
		else
		{
			Runtime.SetAt(Runtime.At(Table, 2), 0, Total);
			Runtime.SetAt(Runtime.At(Table, 2), 1, DecodedInt2);
		}

		Runtime.WriteBuffer(ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, DecodedInt22, 4));
		Runtime.WriteBuffer(ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, 1229209940, 4));
		const GameValue Bytes2 = Runtime.Array(Kind::ArrayOfByte, DecodedInt22);

		for (GameValue ByteIndex2 = 0; ByteIndex2 < Runtime.Length(Bytes2); ByteIndex2 = IntMath::Add(ByteIndex2, 1))
		{
			Runtime.SetAt(Bytes2, ByteIndex2, int8_t(int8_t(Runtime.ReadNextByte(InputStream))));
		}

		Runtime.WriteBuffer(ByteArrayOutputStream, Bytes2);
		Runtime.WriteBuffer(ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, 0, 4));
		Runtime.SetAt(Runtime.At(Table, 3), 0, Total);
		Runtime.SetAt(Runtime.At(Table, 3), 1, DecodedInt22);
		Runtime.WriteBuffer(ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, 0, 4));
		Runtime.WriteBuffer(ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, 1229278788, 4));
		Runtime.WriteBuffer(ByteArrayOutputStream, DrawingContextLogic::EncodeNumber(Runtime, -1371381630, 4));
		const GameValue Bytes3 = Runtime.WrittenBytes(ByteArrayOutputStream);

		for (GameValue TableIndex = 0; TableIndex < Runtime.Length(Table); TableIndex = IntMath::Add(TableIndex, 1))
		{
			const GameValue TableEntry = Runtime.At(Runtime.At(Table, TableIndex), 0);
			const GameValue TableEntry2 = Runtime.At(Runtime.At(Table, TableIndex), 1);
			const GameValue AdjustedElement = IntMath::Add(TableEntry, 4);
			const GameValue AdjustedElement2 = IntMath::Add(TableEntry2, 4);
			GameValue DecodedFrom3 = -1;

			if (Runtime.Static(Kind::DrawingContext, Shared::DrawingContextImageOffsets) == 0)
			{
				Runtime.SetStatic(
					Kind::DrawingContext, Shared::DrawingContextImageOffsets, Runtime.Array(Kind::ArrayOfInt, 256));

				for (GameValue Index = 0; Index < 256; Index = IntMath::Add(Index, 1))
				{
					GameValue Index2 = Index;

					for (GameValue Index3 = 0; Index3 < 8; Index3 = IntMath::Add(Index3, 1))
					{
						if (IntMath::And(Index2, 1) == 1)
						{
							Index2 = IntMath::Xor(-306674912, IntMath::UnsignedShiftRight(Index2, 1));
						}
						else
						{
							Index2 = IntMath::UnsignedShiftRight(Index2, 1);
						}
					}

					Runtime.SetAt(
						Runtime.Static(Kind::DrawingContext, Shared::DrawingContextImageOffsets), Index, Index2);
				}
			}

			for (GameValue ByteIndex3 = AdjustedElement; ByteIndex3 < IntMath::Add(AdjustedElement2, AdjustedElement);
				ByteIndex3 = IntMath::Add(ByteIndex3, 1))
			{
				const GameValue ImageOffsets = Runtime.Static(Kind::DrawingContext, Shared::DrawingContextImageOffsets);
				const GameValue LoadPackedImageEntry = Runtime.At(
					ImageOffsets, IntMath::And(IntMath::Xor(DecodedFrom3, Runtime.At(Bytes3, ByteIndex3)), 255));
				DecodedFrom3 = IntMath::Xor(LoadPackedImageEntry, IntMath::UnsignedShiftRight(DecodedFrom3, 8));
			}

			const GameValue Amount = IntMath::Xor(DecodedFrom3, -1);
			const GameValue AdjustedElement3 = IntMath::Add(IntMath::Add(TableEntry, 8), TableEntry2);
			Runtime.SetAt(Bytes3, AdjustedElement3, int8_t(int8_t(IntMath::UnsignedShiftRight(Amount, 24))));
			const GameValue AdjustedElement4 = IntMath::Add(IntMath::Add(IntMath::Add(TableEntry, 8), TableEntry2), 1);
			Runtime.SetAt(Bytes3, AdjustedElement4, int8_t(int8_t(IntMath::ShiftRight(Amount, 16))));
			const GameValue AdjustedElement5 = IntMath::Add(IntMath::Add(IntMath::Add(TableEntry, 8), TableEntry2), 2);
			Runtime.SetAt(Bytes3, AdjustedElement5, int8_t(int8_t(IntMath::ShiftRight(Amount, 8))));
			const GameValue AdjustedElement6 = IntMath::Add(IntMath::Add(IntMath::Add(TableEntry, 8), TableEntry2), 3);
			Runtime.SetAt(Bytes3, AdjustedElement6, int8_t(Amount));
		}

		LoadPackedImageResult = Runtime.DecodeBitmap(Bytes3, 0, Runtime.Length(Bytes3), Path);

		return LoadPackedImageResult;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		return LoadPackedImageResult;
	}
}

GameValue DrawingContextLogic::LoadTextRows(Engine& Runtime, GameValue Path)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	GameValue LoadTextRowsResult = 0;
	GameValue TextBuffer = Runtime.New(Kind::StringBuffer);

	try
	{
		const GameValue Stream = Runtime.OpenResource(Runtime.New(Kind::Class), Path);
		const GameValue InputStream = Runtime.New(Kind::DataInputStream);
		Runtime.AttachStream(InputStream, Stream);
		const GameValue DecodedShort = Runtime.ReadShort(InputStream);

		if (DecodedShort > 0)
		{
			LoadTextRowsResult = Runtime.Array(Kind::ArrayOfObject, DecodedShort);
		}

		for (GameValue RowIndex = 0; RowIndex < Runtime.Length(LoadTextRowsResult);
			RowIndex = IntMath::Add(RowIndex, 1))
		{
			const GameValue DecodedShort2 = Runtime.ReadShort(InputStream);
			Runtime.SetAt(LoadTextRowsResult, RowIndex, Runtime.Array(Kind::ArrayOfObject, DecodedShort2));

			for (GameValue Index = 0; Index < Runtime.Length(Runtime.At(LoadTextRowsResult, RowIndex));
				Index = IntMath::Add(Index, 1))
			{
				const GameValue DecodedByte = Runtime.ReadByte(InputStream);

				for (GameValue Index2 = 0; Index2 < DecodedByte; Index2 = IntMath::Add(Index2, 1))
				{
					const GameValue DecodedShort3 = Runtime.ReadShort(InputStream);
					static_cast<void>(Runtime.AppendCharacter(TextBuffer, uint16_t(DecodedShort3)));
				}

				const GameValue LoadTextRowsResultEntry = Runtime.At(LoadTextRowsResult, RowIndex);
				const GameValue Label = Runtime.FinishText(TextBuffer);
				const Wide Value = Runtime.ToString(Label);
				Runtime.SetAt(
					LoadTextRowsResultEntry, Index, Value.find(L'{') == Wide::npos ? Label : Runtime.Intern(Value));
				TextBuffer = Runtime.New(Kind::StringBuffer);
			}
		}

		return LoadTextRowsResult;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		return LoadTextRowsResult;
	}
}

GameValue DrawingContextLogic::MapChecksum(Engine& Runtime, GameValue MapChecksumData)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	GameValue Total = 0;
	const GameValue Count = Runtime.Length(MapChecksumData);

	for (GameValue ByteIndex = 0; ByteIndex < Count; ByteIndex = IntMath::Add(ByteIndex, 1))
	{
		switch (int(Count))
		{
			case 1:
			{
				const GameValue Bits = IntMath::And(Runtime.At(MapChecksumData, ByteIndex), 255);
				Total = IntMath::Add(Total, int8_t(IntMath::ShiftLeft(Bits, IntMath::ShiftLeft(ByteIndex, 3))));
				break;
			}
			case 2:
			{
				const GameValue Bits = IntMath::And(Runtime.At(MapChecksumData, ByteIndex), 255);
				Total = IntMath::Add(Total, int16_t(IntMath::ShiftLeft(Bits, IntMath::ShiftLeft(ByteIndex, 3))));
				break;
			}
			case 4:
			{
				const GameValue Bits = IntMath::And(Runtime.At(MapChecksumData, ByteIndex), 255);
				Total = IntMath::Add(Total, IntMath::ShiftLeft(Bits, IntMath::ShiftLeft(ByteIndex, 3)));
				break;
			}
			case 8:
			{
				const GameValue Bits = IntMath::And(Runtime.At(MapChecksumData, ByteIndex), 255);
				Total = int32_t(LongMath::Add(Total, IntMath::ShiftLeft(Bits, IntMath::ShiftLeft(ByteIndex, 3))));
				break;
			}
			default:
			{
				break;
			}
		}
	}

	return Total;
}

GameValue DrawingContextLogic::OpenResource(Engine& Runtime, GameValue Path)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	try
	{
		return Runtime.OpenResource(Runtime.New(Kind::Class), Path);
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		return 0;
	}
}

GameValue DrawingContextLogic::PassThrough(Engine& Runtime, GameValue InputNumber)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	if (InputNumber <= 1 && InputNumber >= -1)
	{
		return InputNumber;
	}

	return InputNumber;
}

void DrawingContextLogic::PushByteState(Engine& Runtime, GameValue History, GameValue State)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	Runtime.SetAt(History, 1, int8_t(Runtime.At(History, 0)));
	Runtime.SetAt(History, 0, int8_t(State));
}

void DrawingContextLogic::PushState(Engine& Runtime, GameValue History, GameValue State)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	Runtime.SetAt(History, 1, Runtime.At(History, 0));
	Runtime.SetAt(History, 0, State);
}

GameValue DrawingContextLogic::RandomBelow(Engine& Runtime, GameValue Limit)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	return Runtime.Remainder(
		IntMath::And(Runtime.NextRandomInt(Runtime.Static(Kind::DrawingContext, Shared::DrawingContextUnsignedRandom)),
			2147483647),
		Limit);
}

GameValue DrawingContextLogic::RandomRemainder(Engine& Runtime, GameValue Divisor)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	return Runtime.Remainder(
		Runtime.NextRandomInt(Runtime.Static(Kind::DrawingContext, Shared::DrawingContextSignedRandom)), Divisor);
}

GameValue DrawingContextLogic::ReadShortRows(Engine& Runtime, GameValue InputStream)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	GameValue ReadShortRowsResult = 0;

	if (InputStream == 0)
	{
		return 0;
	}

	try
	{
		const GameValue InputStream2 = Runtime.New(Kind::DataInputStream);
		Runtime.AttachStream(InputStream2, InputStream);
		const GameValue DecodedShort = Runtime.ReadShort(InputStream2);

		if (DecodedShort >= 0)
		{
			ReadShortRowsResult = Runtime.Array(Kind::ArrayOfObject, DecodedShort);
		}

		for (GameValue RowIndex = 0; RowIndex < Runtime.Length(ReadShortRowsResult);
			RowIndex = IntMath::Add(RowIndex, 1))
		{
			const GameValue DecodedShort2 = Runtime.ReadShort(InputStream2);
			Runtime.SetAt(ReadShortRowsResult, RowIndex, Runtime.Array(Kind::ArrayOfShort, DecodedShort2));

			for (GameValue Index = 0; Index < Runtime.Length(Runtime.At(ReadShortRowsResult, RowIndex));
				Index = IntMath::Add(Index, 1))
			{
				const GameValue ReadShortRowsResultEntry = Runtime.At(ReadShortRowsResult, RowIndex);
				Runtime.SetAt(ReadShortRowsResultEntry, Index, int16_t(Runtime.ReadShort(InputStream2)));
			}
		}

		return ReadShortRowsResult;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		return ReadShortRowsResult;
	}
}

GameValue DrawingContextLogic::ReadShortTables(Engine& Runtime, GameValue InputStream)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	GameValue ReadShortTablesResult = 0;

	if (InputStream == 0)
	{
		return 0;
	}

	try
	{
		const GameValue InputStream2 = Runtime.New(Kind::DataInputStream);
		Runtime.AttachStream(InputStream2, InputStream);
		const GameValue DecodedShort = Runtime.ReadShort(InputStream2);

		if (DecodedShort >= 0)
		{
			ReadShortTablesResult = Runtime.Array(Kind::ArrayOfObject, DecodedShort);
		}

		for (GameValue RowIndex = 0; RowIndex < Runtime.Length(ReadShortTablesResult);
			RowIndex = IntMath::Add(RowIndex, 1))
		{
			const GameValue DecodedShort2 = Runtime.ReadShort(InputStream2);
			Runtime.SetAt(ReadShortTablesResult, RowIndex, Runtime.Array(Kind::ArrayOfObject, DecodedShort2));

			for (GameValue Index = 0; Index < Runtime.Length(Runtime.At(ReadShortTablesResult, RowIndex));
				Index = IntMath::Add(Index, 1))
			{
				const GameValue DecodedShort3 = Runtime.ReadShort(InputStream2);
				const GameValue ReadShortTablesResultEntry = Runtime.At(ReadShortTablesResult, RowIndex);
				Runtime.SetAt(ReadShortTablesResultEntry, Index, Runtime.Array(Kind::ArrayOfShort, DecodedShort3));

				for (GameValue Index2 = 0; Index2 < DecodedShort3; Index2 = IntMath::Add(Index2, 1))
				{
					const GameValue ReadShortTablesResultEntry2 =
						Runtime.At(Runtime.At(ReadShortTablesResult, RowIndex), Index);
					Runtime.SetAt(ReadShortTablesResultEntry2, Index2, int16_t(Runtime.ReadShort(InputStream2)));
				}
			}
		}

		return ReadShortTablesResult;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		return ReadShortTablesResult;
	}
}

void DrawingContextLogic::Render(Engine& Runtime,
	GameValue Canvas,
	GameValue SpriteImage,
	GameValue Left,
	GameValue Top,
	GameValue,
	GameValue Index,
	GameValue Width,
	GameValue Height,
	GameValue Transform,
	GameValue Anchor)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	Runtime.DrawRegion(Canvas,
		SpriteImage,
		Width,
		Height,
		Transform,
		Anchor,
		Runtime.At(Runtime.Static(Kind::DrawingContext, Shared::DrawingContextRenderArea), Index),
		Left,
		Top,
		20);
}

GameValue DrawingContextLogic::SaveChecksum(Engine& Runtime, GameValue SaveChecksumData)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	GameValue SaveChecksumResult = 0;

	if (SaveChecksumData == 0)
	{
		return -2147483647;
	}

	const GameValue Count = Runtime.Length(SaveChecksumData);
	GameValue Index = IntMath::Subtract(Count, 1);
	GameValue ByteIndex = 0;

	while (Index >= 0)
	{
		switch (int(Count))
		{
			case 1:
			{
				const GameValue Bits = IntMath::And(Runtime.At(SaveChecksumData, ByteIndex), 255);
				SaveChecksumResult =
					LongMath::Add(SaveChecksumResult, int8_t(IntMath::ShiftLeft(Bits, IntMath::ShiftLeft(Index, 3))));
				break;
			}
			case 2:
			{
				const GameValue Bits = IntMath::And(Runtime.At(SaveChecksumData, ByteIndex), 255);
				SaveChecksumResult =
					LongMath::Add(SaveChecksumResult, int16_t(IntMath::ShiftLeft(Bits, IntMath::ShiftLeft(Index, 3))));
				break;
			}
			case 4:
			{
				const GameValue Bits = IntMath::And(Runtime.At(SaveChecksumData, ByteIndex), 255);
				SaveChecksumResult =
					LongMath::Add(SaveChecksumResult, IntMath::ShiftLeft(Bits, IntMath::ShiftLeft(Index, 3)));
				break;
			}
			case 8:
			{
				const GameValue Bits = IntMath::And(Runtime.At(SaveChecksumData, ByteIndex), 255);
				SaveChecksumResult =
					LongMath::Add(SaveChecksumResult, IntMath::ShiftLeft(Bits, IntMath::ShiftLeft(Index, 3)));
				break;
			}
			default:
			{
				break;
			}
		}

		Index = IntMath::Add(Index, -1);
		ByteIndex = IntMath::Add(ByteIndex, 1);
	}

	return SaveChecksumResult;
}

GameValue DrawingContextLogic::ScaleSteps(Engine& Runtime, GameValue, GameValue)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	GameValue ScaleStepsResult = 1;

	for (GameValue Index = 0; Index < 16; Index = IntMath::Add(Index, 1))
	{
		ScaleStepsResult = IntMath::ShiftLeft(ScaleStepsResult, 1);
	}

	return ScaleStepsResult;
}

GameValue DrawingContextLogic::Square(Engine& Runtime, GameValue Factor)
{
	Frame Scope(Runtime, Kind::DrawingContext, __FUNCTION__);

	return IntMath::Multiply(Factor, Factor);
}

void GameAudioLogic::ClosePlayer(Engine& Runtime, GameValue Object2, GameValue)
{
	Frame Scope(Runtime, Kind::GameAudio, __FUNCTION__);

	if (Object2 == 0)
	{
		return;
	}

	if (GameAudioLogic::HasClass(Runtime, Runtime.Intern(GameMessages::GameAudioClosePlayerLabel)) == 0)
	{
		return;
	}

	Runtime.Check(Object2, Kind::Player);
	Runtime.ReleasePlayer(Object2);
	Runtime.Check(Object2, Kind::Player);
	Runtime.ClosePlayer(Object2);
}

bool GameAudioLogic::HasClass(Engine& Runtime, GameValue Text)
{
	Frame Scope(Runtime, Kind::GameAudio, __FUNCTION__);

	try
	{
		const GameValue StringEquals =
			Runtime.TextEquals(Text, Runtime.Intern(GameMessages::GameAudioHasClassLabel)) == 0 &&
				Runtime.TextEquals(Text, Runtime.Intern(GameMessages::GameAudioHasClassLabel2)) == 0
			? Runtime.LookupMediaClass(Text)
			: 0;
		return StringEquals != 0;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		return false;
	}
}

void GameAudioLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GameAudio, __FUNCTION__);

	Runtime.SetStatic(
		Kind::GameAudio, Shared::GameAudioVolumeLevels, Runtime.LoadTable(GameTables::GameAudioVolumeLevels));
	const GameValue InitializeStep = Runtime.Array(Kind::ArrayOfObject, 3);
	Runtime.SetAt(InitializeStep, 0, Runtime.LoadTable(GameTables::GameAudioDefaultsRow));
	const GameValue Bytes = Runtime.Array(Kind::ArrayOfByte, 4);
	Runtime.SetAt(Bytes,
		0,
		int8_t(int8_t(
			IntMath::Subtract(Runtime.Length(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeLevels)), 1))));
	Runtime.SetAt(Bytes,
		1,
		int8_t(int8_t(
			IntMath::Subtract(Runtime.Length(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeLevels)), 1))));
	Runtime.Fill(Bytes, 2, {int8_t(1), int8_t(2)});
	Runtime.SetAt(InitializeStep, 1, Bytes);
	Runtime.SetAt(InitializeStep, 2, Runtime.LoadTable(GameTables::GameAudioDefaultsRow2));
	Runtime.SetStatic(Kind::GameAudio, Shared::GameAudioVolumeTable, InitializeStep);
	Runtime.SetStatic(Kind::GameAudio, Shared::GameAudioMediaTypes, Runtime.LoadTable(GameTables::GameAudioMediaTypes));
	Runtime.SetStatic(
		Kind::GameAudio, Shared::GameAudioOptionsRecord, Runtime.Intern(GameMessages::GameAudioInitializeLabel));
	Runtime.SetStatic(Kind::GameAudio, Shared::GameAudioVolumeControl, 0);
}

void GameAudioLogic::InitializeGameAudio(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	try
	{
		const GameValue Store =
			Runtime.OpenRecordStore(Runtime.Static(Kind::GameAudio, Shared::GameAudioOptionsRecord), 1);

		GameValue RecordStoreEnumerateRecords = Runtime.EnumerateRecords(Store);

		if (Runtime.RecordCount(Store) == 0)
		{
			const GameValue VolumeTableEntry =
				Runtime.At(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeTable), 0);
			static_cast<void>(Runtime.AppendRecord(Store,
				VolumeTableEntry,
				0,
				Runtime.Length(Runtime.At(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeTable), 0))));
		}
		else
		{
			const GameValue RecordStoreEnumerateRecords2 = Runtime.EnumerateRecords(Store);
			RecordStoreEnumerateRecords = RecordStoreEnumerateRecords2;
			Runtime.ResetEnumeration(RecordStoreEnumerateRecords2);
			const GameValue RecordEnumerationNextRecordId = Runtime.NextElement(RecordStoreEnumerateRecords2);
			static_cast<void>(Runtime.CopyRecord(Store,
				RecordEnumerationNextRecordId,
				Runtime.At(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeTable), 0),
				0));
		}

		Runtime.ResetEnumeration(RecordStoreEnumerateRecords);
		return;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		return;
	}
}

void GameAudioLogic::Mute(Engine& Runtime, GameValue)
{
	Frame Scope(Runtime, Kind::GameAudio, __FUNCTION__);

	Runtime.SetAt(Runtime.At(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeTable), 0), 1, int8_t(0));
}

GameValue GameAudioLogic::OpenPlayer(Engine& Runtime, GameValue Path, GameValue)
{
	Frame Scope(Runtime, Kind::GameAudio, __FUNCTION__);

	try
	{
		if (GameAudioLogic::HasClass(Runtime, Runtime.Intern(GameMessages::GameAudioClosePlayerLabel)) == 0)
		{
			return 0;
		}

		const GameValue Stream = Runtime.OpenResource(Runtime.New(Kind::Class), Path);
		return Runtime.CreatePlayer(
			Stream, Runtime.At(Runtime.Static(Kind::GameAudio, Shared::GameAudioMediaTypes), 1));
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		return 0;
	}
}

void GameAudioLogic::RestoreVolume(Engine& Runtime, GameValue)
{
	Frame Scope(Runtime, Kind::GameAudio, __FUNCTION__);

	const GameValue VolumeTableEntry = Runtime.At(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeTable), 0);
	Runtime.SetAt(VolumeTableEntry,
		1,
		int8_t(Runtime.At(Runtime.At(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeTable), 2), 1)));
}

void GameAudioLogic::SaveOptions(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::GameAudio, __FUNCTION__);

	try
	{
		const GameValue Store =
			Runtime.OpenRecordStore(Runtime.Static(Kind::GameAudio, Shared::GameAudioOptionsRecord), 1);

		if (Runtime.RecordCount(Store) == 0)
		{
			static_cast<void>(Runtime.AppendRecord(
				Store, Runtime.At(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeTable), 0), 0, 1));
		}

		const GameValue RecordStoreEnumerateRecords = Runtime.EnumerateRecords(Store);
		Runtime.ResetEnumeration(RecordStoreEnumerateRecords);
		const GameValue RecordEnumerationNextRecordId = Runtime.NextElement(RecordStoreEnumerateRecords);
		const GameValue VolumeTableEntry = Runtime.At(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeTable), 0);
		Runtime.ReplaceRecord(Store,
			RecordEnumerationNextRecordId,
			VolumeTableEntry,
			0,
			Runtime.Length(Runtime.At(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeTable), 0)));

		Runtime.ResetEnumeration(RecordStoreEnumerateRecords);
		return;
	}

	catch (const Fault& Error)
	{
		if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			throw;
		}

		return;
	}
}

void GameAudioLogic::SetTrackEnabled(Engine& Runtime, GameValue, GameValue Enabled)
{
	Frame Scope(Runtime, Kind::GameAudio, __FUNCTION__);

	if (Enabled != 0)
	{
		const GameValue VolumeTableEntry = Runtime.At(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeTable), 0);
		const GameValue ByteValue = int8_t(IntMath::Add(Runtime.At(VolumeTableEntry, 1), 1));
		Runtime.SetAt(VolumeTableEntry, 1, int8_t(ByteValue));

		if (ByteValue <= Runtime.At(Runtime.At(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeTable), 1), 1))
		{
			return;
		}

		const GameValue VolumeTableEntry2 =
			Runtime.At(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeTable), 0);
		Runtime.SetAt(VolumeTableEntry2,
			1,
			int8_t(Runtime.At(Runtime.At(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeTable), 1), 1)));
		return;
	}

	const GameValue VolumeTableEntry3 = Runtime.At(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeTable), 0);
	const GameValue ByteValue2 = int8_t(IntMath::Subtract(Runtime.At(VolumeTableEntry3, 1), 1));
	Runtime.SetAt(VolumeTableEntry3, 1, int8_t(ByteValue2));

	if (ByteValue2 >= 0)
	{
		return;
	}

	Runtime.SetAt(Runtime.At(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeTable), 0), 1, int8_t(0));
}

void GameAudioLogic::StartPlayer(
	Engine& Runtime, GameValue Object2, GameValue, GameValue, GameValue TrackIndex, GameValue)
{
	Frame Scope(Runtime, Kind::GameAudio, __FUNCTION__);

	if (Object2 != 0)
	{
		try
		{
			if (Runtime.At(Runtime.At(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeTable), 0), 1) != 0 &&
				GameAudioLogic::HasClass(Runtime, Runtime.Intern(GameMessages::GameAudioClosePlayerLabel)) != 0)
			{
				Runtime.Check(Object2, Kind::Player);
				Runtime.PrefetchPlayer(Object2);
				Runtime.Check(Object2, Kind::Player);

				if (Runtime.PlayerState(Object2) == 300)
				{
					Runtime.Check(Object2, Kind::Player);
					Runtime.SetLoopCount(Object2, TrackIndex);
					Runtime.Check(Object2, Kind::Player);
					static_cast<void>(Runtime.ResetPlayerTime(Object2, 0));
					const GameValue VolumeLevels = Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeLevels);
					const GameValue VolumeTableEntry = Runtime.At(VolumeLevels,
						Runtime.At(Runtime.At(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeTable), 0), 1));

					if (GameAudioLogic::HasClass(Runtime, Runtime.Intern(GameMessages::GameAudioStartPlayerLabel)) != 0)
					{
						Runtime.Check(Object2, Kind::Player);
						const GameValue PlayerGetControl =
							Runtime.PlayerControl(Object2, Runtime.Intern(GameMessages::GameAudioStartPlayerLabel));
						Runtime.SetStatic(Kind::GameAudio, Shared::GameAudioVolumeControl, PlayerGetControl);
						Runtime.Check(PlayerGetControl, Kind::VolumeControl);
						static_cast<void>(Runtime.SetVolumeLevel(PlayerGetControl, VolumeTableEntry));
					}

					Runtime.Check(Object2, Kind::Player);
					Runtime.StartPlayer(Object2);
				}
			}

			return;
		}

		catch (const Fault& Error)
		{
			if (!Runtime.Is(Error.ExceptionHandle, Kind::Exception))
			{
				throw;
			}
		}
	}
}

GameValue GameAudioLogic::TrackSetting(Engine& Runtime, GameValue)
{
	Frame Scope(Runtime, Kind::GameAudio, __FUNCTION__);

	return Runtime.At(Runtime.At(Runtime.Static(Kind::GameAudio, Shared::GameAudioVolumeTable), 0), 1);
}
