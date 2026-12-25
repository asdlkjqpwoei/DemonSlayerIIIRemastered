#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

GameValue DataCodecLogic::CreateString(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Text2 = Runtime.Intern(GameMessages::SlayerAppInitializeLabel);

	try
	{
		const GameValue String = Runtime.New(Kind::String);
		const GameValue PreparedBytes = Runtime.Field(Self, FieldId::DataCodecPreparedBytes);
		Runtime.DecodeBuffer(String,
			DataCodecLogic::ProcessBlocks(
				Runtime, Self, PreparedBytes, DataCodecLogic::ParseHex(Runtime, Runtime.EncodeString(Text)), 0));
		const GameValue StringLength = Runtime.TextLength(String);
		return Runtime.Substring(String, 0, IntMath::Subtract(StringLength, 6));
	}

	catch (const Fault& Error)
	{
		GameValue CaughtException = Error.ExceptionHandle;

		if (Runtime.Is(Error.ExceptionHandle, Kind::Exception))
		{
			try
			{
				Runtime.LogException(CaughtException);
				return Text2;
			}

			catch (const Fault& Error)
			{
				CaughtException = Error.ExceptionHandle;
			}
		}

		Runtime.Raise(CaughtException);
	}
}

GameValue DataCodecLogic::ExpandWords(Engine& Runtime, GameValue Self, GameValue ExpandWordsData)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ExpandWordsCells = Runtime.Array(Kind::ArrayOfInt, 52);

	if (Runtime.Length(ExpandWordsData) < 16)
	{
		const GameValue Bytes = Runtime.Array(Kind::ArrayOfByte, 16);
		const GameValue Count = Runtime.Length(Bytes);
		const GameValue AdjustedCount = IntMath::Subtract(Count, Runtime.Length(ExpandWordsData));
		Runtime.CopyRange(ExpandWordsData, 0, Bytes, AdjustedCount, Runtime.Length(ExpandWordsData));
		ExpandWordsData = Bytes;
	}

	for (GameValue NumberIndex = 0; NumberIndex < 8; NumberIndex = IntMath::Add(NumberIndex, 1))
	{
		Runtime.SetAt(ExpandWordsCells,
			NumberIndex,
			DataCodecLogic::ReadBigEndianWord(Runtime, ExpandWordsData, IntMath::ShiftLeft(NumberIndex, 1)));
	}

	for (GameValue NumberIndex2 = 8; NumberIndex2 < 52; NumberIndex2 = IntMath::Add(NumberIndex2, 1))
	{
		if (IntMath::And(NumberIndex2, 7) < 6)
		{
			const GameValue ScaledNumbers = IntMath::ShiftLeft(
				IntMath::And(Runtime.At(ExpandWordsCells, IntMath::Subtract(NumberIndex2, 7)), 127), 9);
			Runtime.SetAt(ExpandWordsCells,
				NumberIndex2,
				IntMath::And(
					IntMath::Or(ScaledNumbers,
						IntMath::ShiftRight(Runtime.At(ExpandWordsCells, IntMath::Subtract(NumberIndex2, 6)), 7)),
					65535));
		}
		else
		{
			if (IntMath::And(NumberIndex2, 7) == 6)
			{
				const GameValue ScaledNumbers = IntMath::ShiftLeft(
					IntMath::And(Runtime.At(ExpandWordsCells, IntMath::Subtract(NumberIndex2, 7)), 127), 9);
				Runtime.SetAt(ExpandWordsCells,
					NumberIndex2,
					IntMath::And(
						IntMath::Or(ScaledNumbers,
							IntMath::ShiftRight(Runtime.At(ExpandWordsCells, IntMath::Subtract(NumberIndex2, 14)), 7)),
						65535));
			}
			else
			{
				const GameValue ScaledNumbers = IntMath::ShiftLeft(
					IntMath::And(Runtime.At(ExpandWordsCells, IntMath::Subtract(NumberIndex2, 15)), 127), 9);
				Runtime.SetAt(ExpandWordsCells,
					NumberIndex2,
					IntMath::And(
						IntMath::Or(ScaledNumbers,
							IntMath::ShiftRight(Runtime.At(ExpandWordsCells, IntMath::Subtract(NumberIndex2, 14)), 7)),
						65535));
			}
		}
	}

	return ExpandWordsCells;
}

void DataCodecLogic::InitializeDataCodec(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);
}

GameValue DataCodecLogic::InvertWord(Engine& Runtime, GameValue Word)
{
	Frame Scope(Runtime, Kind::DataCodec, __FUNCTION__);

	if (Word < 2)
	{
		return Word;
	}

	GameValue Total = 1;
	GameValue Amount = Runtime.Divide(65537, Word);
	GameValue Index = Runtime.Remainder(65537, Word);

	while (Index != 1)
	{
		const GameValue DividedWord = Runtime.Divide(Word, Index);
		Word = Runtime.Remainder(Word, Index);
		Total = IntMath::And(IntMath::Add(Total, IntMath::Multiply(Amount, DividedWord)), 65535);

		if (Word == 1)
		{
			return Total;
		}
		else
		{
			const GameValue ScaledIndex = Runtime.Divide(Index, Word);
			Index = Runtime.Remainder(Index, Word);
			Amount = IntMath::And(IntMath::Add(Amount, IntMath::Multiply(Total, ScaledIndex)), 65535);
		}
	}

	return IntMath::And(IntMath::Subtract(1, Amount), 65535);
}

GameValue DataCodecLogic::MultiplyWords(Engine& Runtime, GameValue LeftWord, GameValue RightWord)
{
	Frame Scope(Runtime, Kind::DataCodec, __FUNCTION__);

	GameValue Amount = 0;

	if (LeftWord == 0)
	{
		Amount = IntMath::Subtract(65537, RightWord);
	}
	else
	{
		if (RightWord == 0)
		{
			Amount = IntMath::Subtract(65537, LeftWord);
		}
		else
		{
			const GameValue ScaledLeftWord = IntMath::Multiply(LeftWord, RightWord);
			const GameValue Bits = IntMath::And(ScaledLeftWord, 65535);
			const GameValue Amount2 = IntMath::UnsignedShiftRight(ScaledLeftWord, 16);
			const GameValue AdjustedBits = IntMath::Subtract(Bits, Amount2);
			const GameValue MultiplyWordsStep = Bits < Amount2;
			Amount = IntMath::Add(AdjustedBits, MultiplyWordsStep);
		}
	}

	return IntMath::And(Amount, 65535);
}

GameValue DataCodecLogic::PadBlocks(Engine& Runtime, GameValue PadBlocksData, GameValue BitLength)
{
	Frame Scope(Runtime, Kind::DataCodec, __FUNCTION__);

	const GameValue Count = Runtime.Length(PadBlocksData);
	const GameValue DeltaBitLength = IntMath::Subtract(BitLength, Runtime.Remainder(Count, BitLength));
	const GameValue AdjustedCount = IntMath::Add(Count, DeltaBitLength);
	const GameValue Bytes = Runtime.Array(Kind::ArrayOfByte, AdjustedCount);
	Runtime.CopyRange(PadBlocksData, 0, Bytes, 0, Count);

	for (GameValue Index = Count; Index < AdjustedCount; Index = IntMath::Add(Index, 1))
	{
		Runtime.SetAt(Bytes, Index, int8_t(DeltaBitLength));
	}

	return Bytes;
}

GameValue DataCodecLogic::ParseHex(Engine& Runtime, GameValue ParseHexData)
{
	Frame Scope(Runtime, Kind::DataCodec, __FUNCTION__);

	if (Runtime.Remainder(Runtime.Length(ParseHexData), 2) != 0)
	{
		const GameValue IllegalArgumentException = Runtime.New(Kind::IllegalArgumentException);
		Runtime.SetExceptionMessage(IllegalArgumentException, Runtime.Intern(GameMessages::DataCodecParseHexLabel));
		Runtime.Raise(IllegalArgumentException);
	}

	const GameValue Bytes = Runtime.Array(Kind::ArrayOfByte, Runtime.Divide(Runtime.Length(ParseHexData), 2));
	GameValue Index = 0;

	while (Index < Runtime.Length(ParseHexData))
	{
		const GameValue String = Runtime.New(Kind::String);
		Runtime.DecodeString(String, ParseHexData, Index, 2);
		const GameValue ScaledIndex = Runtime.Divide(Index, 2);
		Runtime.SetAt(Bytes, ScaledIndex, int8_t(int8_t(Runtime.ParseInteger(String, 16))));
		Index = IntMath::Add(Index, 2);
	}

	return Bytes;
}

GameValue DataCodecLogic::PrepareBytes(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue StringLength = Runtime.TextLength(Text);

	if (StringLength >= 16)
	{
		Text = Runtime.Substring(Text, 0, 16);
	}
	else
	{
		for (GameValue Index = 0; Index < IntMath::Subtract(16, StringLength); Index = IntMath::Add(Index, 1))
		{
			Text = Runtime.ConcatText(Text, Runtime.Intern(GameMessages::GameCanvasFormatTimePartLabel));
		}
	}

	Runtime.SetField(Self, FieldId::DataCodecPreparedBytes, Runtime.EncodeString(Text));
	return Runtime.Field(Self, FieldId::DataCodecPreparedBytes);
}

GameValue DataCodecLogic::ProcessBlocks(
	Engine& Runtime, GameValue Self, GameValue PreparedBytes, GameValue InProcessBlocksData, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue PadBlocks = DataCodecLogic::PadBlocks(Runtime, PreparedBytes, 16);
	const GameValue PadBlocks2 = DataCodecLogic::PadBlocks(Runtime, InProcessBlocksData, 8);

	const GameValue Count = Runtime.Length(PadBlocks2);
	const GameValue ScaledCount = Runtime.Divide(Count, 8);
	const GameValue Bytes = Runtime.Array(Kind::ArrayOfByte, Count);
	GameValue Index = 0;

	GameValue DataCodecValue4 = 0;

	while (Index < ScaledCount)
	{
		const GameValue Bytes2 = Runtime.Array(Kind::ArrayOfByte, 16);
		const GameValue Bytes3 = Runtime.Array(Kind::ArrayOfByte, 8);
		Runtime.CopyRange(PadBlocks, 0, Bytes2, 0, 16);
		Runtime.CopyRange(PadBlocks2, IntMath::ShiftLeft(Index, 3), Bytes3, 0, 8);
		const GameValue Index2 = 0;

		const GameValue Bytes5 = Runtime.Array(Kind::ArrayOfByte, 8);

		if (Index2 != 0)
		{
			DataCodecValue4 = DataCodecLogic::ExpandWords(Runtime, Self, Bytes2);
		}
		else
		{
			const GameValue ExpandWords = DataCodecLogic::ExpandWords(Runtime, Self, Bytes2);
			const GameValue Index3 = 52;
			const GameValue Index4 = 0;
			const GameValue ProcessBlocksCells = Runtime.Array(Kind::ArrayOfInt, 52);
			const GameValue Index5 = IntMath::Add(Index4, 1);
			const GameValue InvertWord2 = DataCodecLogic::InvertWord(Runtime, Runtime.At(ExpandWords, 0));
			const GameValue Index6 = IntMath::Add(Index5, 1);
			const GameValue Index7 = IntMath::And(IntMath::Subtract(0, Runtime.At(ExpandWords, 1)), 65535);
			const GameValue Index8 = IntMath::Add(Index6, 1);
			const GameValue Bits = IntMath::And(IntMath::Subtract(0, Runtime.At(ExpandWords, 2)), 65535);
			GameValue Index9 = IntMath::Add(Index8, 1);
			const GameValue InvertWord3 = DataCodecLogic::InvertWord(Runtime, Runtime.At(ExpandWords, 3));
			const GameValue Index10 = IntMath::Add(Index3, -1);
			Runtime.SetAt(ProcessBlocksCells, 51, InvertWord3);
			const GameValue Index11 = IntMath::Add(Index10, -1);
			Runtime.SetAt(ProcessBlocksCells, 50, Bits);
			const GameValue Index12 = IntMath::Add(Index11, -1);
			Runtime.SetAt(ProcessBlocksCells, 49, Index7);
			GameValue NumberIndex = IntMath::Add(Index12, -1);
			Runtime.SetAt(ProcessBlocksCells, 48, InvertWord2);
			GameValue Index13 = 1;

			while (Index13 < 8)
			{
				const GameValue Index14 = Index9;
				const GameValue Index15 = IntMath::Add(Index9, 1);
				const GameValue ExpandWordEntry = Runtime.At(ExpandWords, Index14);
				const GameValue Index16 = Index15;
				const GameValue Index17 = IntMath::Add(Index15, 1);
				const GameValue ExpandWordEntry2 = Runtime.At(ExpandWords, Index16);
				const GameValue NumberIndex2 = IntMath::Add(NumberIndex, -1);
				Runtime.SetAt(ProcessBlocksCells, NumberIndex2, ExpandWordEntry2);
				const GameValue NumberIndex3 = IntMath::Add(NumberIndex2, -1);
				Runtime.SetAt(ProcessBlocksCells, NumberIndex3, ExpandWordEntry);

				const GameValue Index19 = IntMath::Add(Index17, 1);
				const GameValue InvertWord4 = DataCodecLogic::InvertWord(Runtime, Runtime.At(ExpandWords, Index17));

				const GameValue Index21 = IntMath::Add(Index19, 1);
				const GameValue Index22 = IntMath::And(IntMath::Subtract(0, Runtime.At(ExpandWords, Index19)), 65535);

				const GameValue Index24 = IntMath::Add(Index21, 1);
				const GameValue Bits2 = IntMath::And(IntMath::Subtract(0, Runtime.At(ExpandWords, Index21)), 65535);

				Index9 = IntMath::Add(Index24, 1);
				const GameValue InvertWord = DataCodecLogic::InvertWord(Runtime, Runtime.At(ExpandWords, Index24));
				const GameValue NumberIndex4 = IntMath::Add(NumberIndex3, -1);
				Runtime.SetAt(ProcessBlocksCells, NumberIndex4, InvertWord);
				const GameValue NumberIndex5 = IntMath::Add(NumberIndex4, -1);
				Runtime.SetAt(ProcessBlocksCells, NumberIndex5, Index22);
				const GameValue NumberIndex6 = IntMath::Add(NumberIndex5, -1);
				Runtime.SetAt(ProcessBlocksCells, NumberIndex6, Bits2);
				NumberIndex = IntMath::Add(NumberIndex6, -1);
				Runtime.SetAt(ProcessBlocksCells, NumberIndex, InvertWord4);
				Index13 = IntMath::Add(Index13, 1);
			}

			const GameValue Index26 = Index9;
			const GameValue Index27 = IntMath::Add(Index9, 1);
			const GameValue ExpandWordEntry3 = Runtime.At(ExpandWords, Index26);

			const GameValue Index29 = IntMath::Add(Index27, 1);
			const GameValue ExpandWordEntry4 = Runtime.At(ExpandWords, Index27);
			const GameValue NumberIndex7 = IntMath::Add(NumberIndex, -1);
			Runtime.SetAt(ProcessBlocksCells, NumberIndex7, ExpandWordEntry4);
			const GameValue NumberIndex8 = IntMath::Add(NumberIndex7, -1);
			Runtime.SetAt(ProcessBlocksCells, NumberIndex8, ExpandWordEntry3);

			const GameValue Index31 = IntMath::Add(Index29, 1);
			const GameValue InvertWord5 = DataCodecLogic::InvertWord(Runtime, Runtime.At(ExpandWords, Index29));

			const GameValue Index33 = IntMath::Add(Index31, 1);
			const GameValue Index34 = IntMath::And(IntMath::Subtract(0, Runtime.At(ExpandWords, Index31)), 65535);

			const GameValue DataCodecValueIndex = IntMath::Add(Index33, 1);
			const GameValue Bits3 = IntMath::And(IntMath::Subtract(0, Runtime.At(ExpandWords, Index33)), 65535);
			const GameValue InvertWord6 =
				DataCodecLogic::InvertWord(Runtime, Runtime.At(ExpandWords, DataCodecValueIndex));
			const GameValue NumberIndex9 = IntMath::Add(NumberIndex8, -1);
			Runtime.SetAt(ProcessBlocksCells, NumberIndex9, InvertWord6);
			const GameValue NumberIndex10 = IntMath::Add(NumberIndex9, -1);
			Runtime.SetAt(ProcessBlocksCells, NumberIndex10, Bits3);
			const GameValue NumberIndex11 = IntMath::Add(NumberIndex10, -1);
			Runtime.SetAt(ProcessBlocksCells, NumberIndex11, Index34);
			const GameValue NumberIndex12 = IntMath::Add(NumberIndex11, -1);
			Runtime.SetAt(ProcessBlocksCells, NumberIndex12, InvertWord5);
			DataCodecValue4 = ProcessBlocksCells;
		}

		const GameValue DataCodecValue43 = DataCodecValue4;

		GameValue Index36 = 0;
		GameValue ReadBigEndianWord = DataCodecLogic::ReadBigEndianWord(Runtime, Bytes3, 0);
		GameValue BigEndianWord = DataCodecLogic::ReadBigEndianWord(Runtime, Bytes3, 2);
		GameValue BigEndianWord2 = DataCodecLogic::ReadBigEndianWord(Runtime, Bytes3, 4);
		GameValue BigEndianWord3 = DataCodecLogic::ReadBigEndianWord(Runtime, Bytes3, 6);

		for (GameValue Index37 = 0; Index37 < 8; Index37 = IntMath::Add(Index37, 1))
		{
			const GameValue Index3 = Index36;
			const GameValue Index4 = IntMath::Add(Index36, 1);
			const GameValue ExpandWords =
				DataCodecLogic::MultiplyWords(Runtime, ReadBigEndianWord, Runtime.At(DataCodecValue43, Index3));
			const GameValue Index5 = Index4;
			const GameValue Index6 = IntMath::Add(Index4, 1);
			const GameValue Index7 =
				IntMath::And(IntMath::Add(BigEndianWord, Runtime.At(DataCodecValue43, Index5)), 65535);
			const GameValue Index8 = Index6;
			const GameValue Index9 = IntMath::Add(Index6, 1);
			const GameValue Bits =
				IntMath::And(IntMath::Add(BigEndianWord2, Runtime.At(DataCodecValue43, Index8)), 65535);
			const GameValue Index10 = Index9;
			const GameValue Index11 = IntMath::Add(Index9, 1);
			const GameValue InvertWord2 =
				DataCodecLogic::MultiplyWords(Runtime, BigEndianWord3, Runtime.At(DataCodecValue43, Index10));
			const GameValue Index12 = Index7;
			const GameValue Bits2 = Bits;
			const GameValue Amount = IntMath::Xor(Bits, ExpandWords);
			const GameValue Index13 = IntMath::Xor(Index7, InvertWord2);
			const GameValue Index14 = Index11;
			const GameValue Index15 = IntMath::Add(Index11, 1);
			const GameValue InvertWord3 =
				DataCodecLogic::MultiplyWords(Runtime, Amount, Runtime.At(DataCodecValue43, Index14));
			const GameValue Bits3 = IntMath::And(IntMath::Add(Index13, InvertWord3), 65535);
			const GameValue Index16 = Index15;
			Index36 = IntMath::Add(Index15, 1);
			const GameValue InvertWord4 =
				DataCodecLogic::MultiplyWords(Runtime, Bits3, Runtime.At(DataCodecValue43, Index16));
			const GameValue Bits4 = IntMath::And(IntMath::Add(InvertWord3, InvertWord4), 65535);
			ReadBigEndianWord = IntMath::Xor(ExpandWords, InvertWord4);
			BigEndianWord3 = IntMath::Xor(InvertWord2, Bits4);
			BigEndianWord = IntMath::Xor(InvertWord4, Bits2);
			BigEndianWord2 = IntMath::Xor(Bits4, Index12);
		}

		const GameValue Index38 = Index36;
		const GameValue Index39 = IntMath::Add(Index36, 1);
		DataCodecLogic::WriteInteger(Runtime,
			DataCodecLogic::MultiplyWords(Runtime, ReadBigEndianWord, Runtime.At(DataCodecValue43, Index38)),
			Bytes5,
			0);

		const GameValue Index41 = IntMath::Add(Index39, 1);
		DataCodecLogic::WriteInteger(
			Runtime, IntMath::Add(BigEndianWord2, Runtime.At(DataCodecValue43, Index39)), Bytes5, 2);

		const GameValue DataCodecValueIndex2 = IntMath::Add(Index41, 1);
		DataCodecLogic::WriteInteger(
			Runtime, IntMath::Add(BigEndianWord, Runtime.At(DataCodecValue43, Index41)), Bytes5, 4);
		DataCodecLogic::WriteInteger(Runtime,
			DataCodecLogic::MultiplyWords(Runtime, BigEndianWord3, Runtime.At(DataCodecValue43, DataCodecValueIndex2)),
			Bytes5,
			6);
		Runtime.CopyRange(Bytes5, 0, Bytes, IntMath::ShiftLeft(Index, 3), 8);
		Index = IntMath::Add(Index, 1);
	}

	return Bytes;
}

GameValue DataCodecLogic::ReadBigEndianWord(Engine& Runtime, GameValue ReadBigEndianWordData, GameValue Index)
{
	Frame Scope(Runtime, Kind::DataCodec, __FUNCTION__);

	const GameValue Bits = IntMath::And(IntMath::ShiftLeft(Runtime.At(ReadBigEndianWordData, Index), 8), 65280);
	return IntMath::Add(Bits, IntMath::And(Runtime.At(ReadBigEndianWordData, IntMath::Add(Index, 1)), 255));
}

void DataCodecLogic::WriteInteger(Engine& Runtime, GameValue Number, GameValue WriteIntegerData, GameValue Index)
{
	Frame Scope(Runtime, Kind::DataCodec, __FUNCTION__);

	Runtime.SetAt(WriteIntegerData, Index, int8_t(int8_t(IntMath::UnsignedShiftRight(Number, 8))));
	const GameValue AdjustedIndex = IntMath::Add(Index, 1);
	Runtime.SetAt(WriteIntegerData, AdjustedIndex, int8_t(Number));
}

GameValue HexCodecLogic::FirstRound(Engine& Runtime,
	GameValue Self,
	GameValue LeftWord,
	GameValue RightWord,
	GameValue StateWord,
	GameValue NextWord,
	GameValue BlockWord,
	GameValue Shift,
	GameValue RoundConstant)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Bits = IntMath::And(RightWord, StateWord);
	return HexCodecLogic::MixWord(Runtime,
		Self,
		IntMath::Or(Bits, IntMath::And(IntMath::Xor(RightWord, -1), NextWord)),
		LeftWord,
		RightWord,
		BlockWord,
		Shift,
		RoundConstant);
}

GameValue HexCodecLogic::FormatDigest(Engine& Runtime, GameValue Self, GameValue Text)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue AdjustedText = IntMath::Add(IntMath::ShiftRight(IntMath::Add(Runtime.TextLength(Text), 8), 6), 1);
	const GameValue FormatDigestCells = Runtime.Array(Kind::ArrayOfInt, IntMath::ShiftLeft(AdjustedText, 4));

	for (GameValue NumberIndex = 0; NumberIndex < IntMath::ShiftLeft(AdjustedText, 4);
		NumberIndex = IntMath::Add(NumberIndex, 1))
	{
		Runtime.SetAt(FormatDigestCells, NumberIndex, 0);
	}

	GameValue Index = 0;

	while (Index < Runtime.TextLength(Text))
	{
		const GameValue ScaledIndex = IntMath::ShiftRight(Index, 2);
		const GameValue FormatDigestCellEntry = Runtime.At(FormatDigestCells, ScaledIndex);
		const GameValue StringCharAt = Runtime.CharacterAt(Text, Index);
		Runtime.SetAt(FormatDigestCells,
			ScaledIndex,
			IntMath::Or(FormatDigestCellEntry,
				IntMath::ShiftLeft(StringCharAt, IntMath::ShiftLeft(Runtime.Remainder(Index, 4), 3))));
		Index = IntMath::Add(Index, 1);
	}

	const GameValue ScaledIndex2 = IntMath::ShiftRight(Index, 2);
	const GameValue FormatDigestCellEntry2 = Runtime.At(FormatDigestCells, ScaledIndex2);
	Runtime.SetAt(FormatDigestCells,
		ScaledIndex2,
		IntMath::Or(
			FormatDigestCellEntry2, IntMath::ShiftLeft(128, IntMath::ShiftLeft(Runtime.Remainder(Index, 4), 3))));
	const GameValue AdjustedText2 = IntMath::Subtract(IntMath::ShiftLeft(AdjustedText, 4), 2);
	Runtime.SetAt(FormatDigestCells, AdjustedText2, IntMath::ShiftLeft(Runtime.TextLength(Text), 3));

	GameValue FormatDigestSelection = 1732584193;
	GameValue FormatDigestSelection2 = -271733879;
	GameValue Index2 = -1732584194;
	GameValue FormatDigestSelection3 = 271733878;
	GameValue NumberIndex2 = 0;

	while (NumberIndex2 < Runtime.Length(FormatDigestCells))
	{
		const GameValue FormatDigestSelection4 = FormatDigestSelection;
		const GameValue FormatDigestSelection22 = FormatDigestSelection2;
		const GameValue Index3 = Index2;
		const GameValue FormatDigestSelection32 = FormatDigestSelection3;
		const GameValue FirstRound = HexCodecLogic::FirstRound(Runtime,
			Self,
			FormatDigestSelection,
			FormatDigestSelection2,
			Index2,
			FormatDigestSelection3,
			Runtime.At(FormatDigestCells, NumberIndex2),
			7,
			-680876936);
		const GameValue FirstRound2 = HexCodecLogic::FirstRound(Runtime,
			Self,
			FormatDigestSelection3,
			FirstRound,
			FormatDigestSelection2,
			Index2,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 1)),
			12,
			-389564586);
		const GameValue FirstRound3 = HexCodecLogic::FirstRound(Runtime,
			Self,
			Index2,
			FirstRound2,
			FirstRound,
			FormatDigestSelection2,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 2)),
			17,
			606105819);
		const GameValue FirstRound4 = HexCodecLogic::FirstRound(Runtime,
			Self,
			FormatDigestSelection2,
			FirstRound3,
			FirstRound2,
			FirstRound,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 3)),
			22,
			-1044525330);
		const GameValue FirstRound5 = HexCodecLogic::FirstRound(Runtime,
			Self,
			FirstRound,
			FirstRound4,
			FirstRound3,
			FirstRound2,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 4)),
			7,
			-176418897);
		const GameValue FirstRound6 = HexCodecLogic::FirstRound(Runtime,
			Self,
			FirstRound2,
			FirstRound5,
			FirstRound4,
			FirstRound3,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 5)),
			12,
			1200080426);
		const GameValue FirstRound7 = HexCodecLogic::FirstRound(Runtime,
			Self,
			FirstRound3,
			FirstRound6,
			FirstRound5,
			FirstRound4,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 6)),
			17,
			-1473231341);
		const GameValue FirstRound8 = HexCodecLogic::FirstRound(Runtime,
			Self,
			FirstRound4,
			FirstRound7,
			FirstRound6,
			FirstRound5,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 7)),
			22,
			-45705983);
		const GameValue FirstRound9 = HexCodecLogic::FirstRound(Runtime,
			Self,
			FirstRound5,
			FirstRound8,
			FirstRound7,
			FirstRound6,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 8)),
			7,
			1770035416);
		const GameValue FirstRound10 = HexCodecLogic::FirstRound(Runtime,
			Self,
			FirstRound6,
			FirstRound9,
			FirstRound8,
			FirstRound7,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 9)),
			12,
			-1958414417);
		const GameValue FirstRound11 = HexCodecLogic::FirstRound(Runtime,
			Self,
			FirstRound7,
			FirstRound10,
			FirstRound9,
			FirstRound8,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 10)),
			17,
			-42063);
		const GameValue FirstRound12 = HexCodecLogic::FirstRound(Runtime,
			Self,
			FirstRound8,
			FirstRound11,
			FirstRound10,
			FirstRound9,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 11)),
			22,
			-1990404162);
		const GameValue FirstRound13 = HexCodecLogic::FirstRound(Runtime,
			Self,
			FirstRound9,
			FirstRound12,
			FirstRound11,
			FirstRound10,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 12)),
			7,
			1804603682);
		const GameValue FirstRound14 = HexCodecLogic::FirstRound(Runtime,
			Self,
			FirstRound10,
			FirstRound13,
			FirstRound12,
			FirstRound11,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 13)),
			12,
			-40341101);
		const GameValue FirstRound15 = HexCodecLogic::FirstRound(Runtime,
			Self,
			FirstRound11,
			FirstRound14,
			FirstRound13,
			FirstRound12,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 14)),
			17,
			-1502002290);
		const GameValue FirstRound16 = HexCodecLogic::FirstRound(Runtime,
			Self,
			FirstRound12,
			FirstRound15,
			FirstRound14,
			FirstRound13,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 15)),
			22,
			1236535329);
		const GameValue SecondRound = HexCodecLogic::SecondRound(Runtime,
			Self,
			FirstRound13,
			FirstRound16,
			FirstRound15,
			FirstRound14,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 1)),
			5,
			-165796510);
		const GameValue SecondRound2 = HexCodecLogic::SecondRound(Runtime,
			Self,
			FirstRound14,
			SecondRound,
			FirstRound16,
			FirstRound15,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 6)),
			9,
			-1069501632);
		const GameValue SecondRound3 = HexCodecLogic::SecondRound(Runtime,
			Self,
			FirstRound15,
			SecondRound2,
			SecondRound,
			FirstRound16,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 11)),
			14,
			643717713);
		const GameValue SecondRound4 = HexCodecLogic::SecondRound(Runtime,
			Self,
			FirstRound16,
			SecondRound3,
			SecondRound2,
			SecondRound,
			Runtime.At(FormatDigestCells, NumberIndex2),
			20,
			-373897302);
		const GameValue SecondRound5 = HexCodecLogic::SecondRound(Runtime,
			Self,
			SecondRound,
			SecondRound4,
			SecondRound3,
			SecondRound2,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 5)),
			5,
			-701558691);
		const GameValue SecondRound6 = HexCodecLogic::SecondRound(Runtime,
			Self,
			SecondRound2,
			SecondRound5,
			SecondRound4,
			SecondRound3,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 10)),
			9,
			38016083);
		const GameValue SecondRound7 = HexCodecLogic::SecondRound(Runtime,
			Self,
			SecondRound3,
			SecondRound6,
			SecondRound5,
			SecondRound4,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 15)),
			14,
			-660478335);
		const GameValue SecondRound8 = HexCodecLogic::SecondRound(Runtime,
			Self,
			SecondRound4,
			SecondRound7,
			SecondRound6,
			SecondRound5,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 4)),
			20,
			-405537848);
		const GameValue SecondRound9 = HexCodecLogic::SecondRound(Runtime,
			Self,
			SecondRound5,
			SecondRound8,
			SecondRound7,
			SecondRound6,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 9)),
			5,
			568446438);
		const GameValue SecondRound10 = HexCodecLogic::SecondRound(Runtime,
			Self,
			SecondRound6,
			SecondRound9,
			SecondRound8,
			SecondRound7,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 14)),
			9,
			-1019803690);
		const GameValue SecondRound11 = HexCodecLogic::SecondRound(Runtime,
			Self,
			SecondRound7,
			SecondRound10,
			SecondRound9,
			SecondRound8,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 3)),
			14,
			-187363961);
		const GameValue SecondRound12 = HexCodecLogic::SecondRound(Runtime,
			Self,
			SecondRound8,
			SecondRound11,
			SecondRound10,
			SecondRound9,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 8)),
			20,
			1163531501);
		const GameValue SecondRound13 = HexCodecLogic::SecondRound(Runtime,
			Self,
			SecondRound9,
			SecondRound12,
			SecondRound11,
			SecondRound10,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 13)),
			5,
			-1444681467);
		const GameValue SecondRound14 = HexCodecLogic::SecondRound(Runtime,
			Self,
			SecondRound10,
			SecondRound13,
			SecondRound12,
			SecondRound11,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 2)),
			9,
			-51403784);
		const GameValue SecondRound15 = HexCodecLogic::SecondRound(Runtime,
			Self,
			SecondRound11,
			SecondRound14,
			SecondRound13,
			SecondRound12,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 7)),
			14,
			1735328473);
		const GameValue SecondRound16 = HexCodecLogic::SecondRound(Runtime,
			Self,
			SecondRound12,
			SecondRound15,
			SecondRound14,
			SecondRound13,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 12)),
			20,
			-1926607734);
		const GameValue ThirdRound = HexCodecLogic::ThirdRound(Runtime,
			Self,
			SecondRound13,
			SecondRound16,
			SecondRound15,
			SecondRound14,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 5)),
			4,
			-378558);
		const GameValue ThirdRound2 = HexCodecLogic::ThirdRound(Runtime,
			Self,
			SecondRound14,
			ThirdRound,
			SecondRound16,
			SecondRound15,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 8)),
			11,
			-2022574463);
		const GameValue ThirdRound3 = HexCodecLogic::ThirdRound(Runtime,
			Self,
			SecondRound15,
			ThirdRound2,
			ThirdRound,
			SecondRound16,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 11)),
			16,
			1839030562);
		const GameValue ThirdRound4 = HexCodecLogic::ThirdRound(Runtime,
			Self,
			SecondRound16,
			ThirdRound3,
			ThirdRound2,
			ThirdRound,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 14)),
			23,
			-35309556);
		const GameValue ThirdRound5 = HexCodecLogic::ThirdRound(Runtime,
			Self,
			ThirdRound,
			ThirdRound4,
			ThirdRound3,
			ThirdRound2,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 1)),
			4,
			-1530992060);
		const GameValue ThirdRound6 = HexCodecLogic::ThirdRound(Runtime,
			Self,
			ThirdRound2,
			ThirdRound5,
			ThirdRound4,
			ThirdRound3,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 4)),
			11,
			1272893353);
		const GameValue ThirdRound7 = HexCodecLogic::ThirdRound(Runtime,
			Self,
			ThirdRound3,
			ThirdRound6,
			ThirdRound5,
			ThirdRound4,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 7)),
			16,
			-155497632);
		const GameValue ThirdRound8 = HexCodecLogic::ThirdRound(Runtime,
			Self,
			ThirdRound4,
			ThirdRound7,
			ThirdRound6,
			ThirdRound5,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 10)),
			23,
			-1094730640);
		const GameValue ThirdRound9 = HexCodecLogic::ThirdRound(Runtime,
			Self,
			ThirdRound5,
			ThirdRound8,
			ThirdRound7,
			ThirdRound6,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 13)),
			4,
			681279174);
		const GameValue ThirdRound10 = HexCodecLogic::ThirdRound(Runtime,
			Self,
			ThirdRound6,
			ThirdRound9,
			ThirdRound8,
			ThirdRound7,
			Runtime.At(FormatDigestCells, NumberIndex2),
			11,
			-358537222);
		const GameValue ThirdRound11 = HexCodecLogic::ThirdRound(Runtime,
			Self,
			ThirdRound7,
			ThirdRound10,
			ThirdRound9,
			ThirdRound8,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 3)),
			16,
			-722521979);
		const GameValue ThirdRound12 = HexCodecLogic::ThirdRound(Runtime,
			Self,
			ThirdRound8,
			ThirdRound11,
			ThirdRound10,
			ThirdRound9,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 6)),
			23,
			76029189);
		const GameValue ThirdRound13 = HexCodecLogic::ThirdRound(Runtime,
			Self,
			ThirdRound9,
			ThirdRound12,
			ThirdRound11,
			ThirdRound10,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 9)),
			4,
			-640364487);
		const GameValue ThirdRound14 = HexCodecLogic::ThirdRound(Runtime,
			Self,
			ThirdRound10,
			ThirdRound13,
			ThirdRound12,
			ThirdRound11,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 12)),
			11,
			-421815835);
		const GameValue ThirdRound15 = HexCodecLogic::ThirdRound(Runtime,
			Self,
			ThirdRound11,
			ThirdRound14,
			ThirdRound13,
			ThirdRound12,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 15)),
			16,
			530742520);
		const GameValue ThirdRound16 = HexCodecLogic::ThirdRound(Runtime,
			Self,
			ThirdRound12,
			ThirdRound15,
			ThirdRound14,
			ThirdRound13,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 2)),
			23,
			-995338651);
		const GameValue FourthRound = HexCodecLogic::FourthRound(Runtime,
			Self,
			ThirdRound13,
			ThirdRound16,
			ThirdRound15,
			ThirdRound14,
			Runtime.At(FormatDigestCells, NumberIndex2),
			6,
			-198630844);
		const GameValue FourthRound2 = HexCodecLogic::FourthRound(Runtime,
			Self,
			ThirdRound14,
			FourthRound,
			ThirdRound16,
			ThirdRound15,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 7)),
			10,
			1126891415);
		const GameValue FourthRound3 = HexCodecLogic::FourthRound(Runtime,
			Self,
			ThirdRound15,
			FourthRound2,
			FourthRound,
			ThirdRound16,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 14)),
			15,
			-1416354905);
		const GameValue FourthRound4 = HexCodecLogic::FourthRound(Runtime,
			Self,
			ThirdRound16,
			FourthRound3,
			FourthRound2,
			FourthRound,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 5)),
			21,
			-57434055);
		const GameValue FourthRound5 = HexCodecLogic::FourthRound(Runtime,
			Self,
			FourthRound,
			FourthRound4,
			FourthRound3,
			FourthRound2,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 12)),
			6,
			1700485571);
		const GameValue FourthRound6 = HexCodecLogic::FourthRound(Runtime,
			Self,
			FourthRound2,
			FourthRound5,
			FourthRound4,
			FourthRound3,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 3)),
			10,
			-1894986606);
		const GameValue FourthRound7 = HexCodecLogic::FourthRound(Runtime,
			Self,
			FourthRound3,
			FourthRound6,
			FourthRound5,
			FourthRound4,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 10)),
			15,
			-1051523);
		const GameValue FourthRound8 = HexCodecLogic::FourthRound(Runtime,
			Self,
			FourthRound4,
			FourthRound7,
			FourthRound6,
			FourthRound5,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 1)),
			21,
			-2054922799);
		const GameValue FourthRound9 = HexCodecLogic::FourthRound(Runtime,
			Self,
			FourthRound5,
			FourthRound8,
			FourthRound7,
			FourthRound6,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 8)),
			6,
			1873313359);
		const GameValue FourthRound10 = HexCodecLogic::FourthRound(Runtime,
			Self,
			FourthRound6,
			FourthRound9,
			FourthRound8,
			FourthRound7,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 15)),
			10,
			-30611744);
		const GameValue FourthRound11 = HexCodecLogic::FourthRound(Runtime,
			Self,
			FourthRound7,
			FourthRound10,
			FourthRound9,
			FourthRound8,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 6)),
			15,
			-1560198380);
		const GameValue FourthRound12 = HexCodecLogic::FourthRound(Runtime,
			Self,
			FourthRound8,
			FourthRound11,
			FourthRound10,
			FourthRound9,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 13)),
			21,
			1309151649);
		const GameValue FourthRound13 = HexCodecLogic::FourthRound(Runtime,
			Self,
			FourthRound9,
			FourthRound12,
			FourthRound11,
			FourthRound10,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 4)),
			6,
			-145523070);
		const GameValue FourthRound14 = HexCodecLogic::FourthRound(Runtime,
			Self,
			FourthRound10,
			FourthRound13,
			FourthRound12,
			FourthRound11,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 11)),
			10,
			-1120210379);
		const GameValue FourthRound15 = HexCodecLogic::FourthRound(Runtime,
			Self,
			FourthRound11,
			FourthRound14,
			FourthRound13,
			FourthRound12,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 2)),
			15,
			718787259);
		const GameValue FourthRound16 = HexCodecLogic::FourthRound(Runtime,
			Self,
			FourthRound12,
			FourthRound15,
			FourthRound14,
			FourthRound13,
			Runtime.At(FormatDigestCells, IntMath::Add(NumberIndex2, 9)),
			21,
			-343485551);
		FormatDigestSelection = HexCodecLogic::RotateWord(Runtime, FourthRound13, FormatDigestSelection4);
		FormatDigestSelection2 = HexCodecLogic::RotateWord(Runtime, FourthRound16, FormatDigestSelection22);
		Index2 = HexCodecLogic::RotateWord(Runtime, FourthRound15, Index3);
		FormatDigestSelection3 = HexCodecLogic::RotateWord(Runtime, FourthRound14, FormatDigestSelection32);
		NumberIndex2 = IntMath::Add(NumberIndex2, 16);
	}

	const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);
	Runtime.InitializeText(
		TextBuffer, Runtime.ObjectText(HexCodecLogic::FormatWord(Runtime, Self, FormatDigestSelection)));
	const GameValue TextBuilder =
		Runtime.AppendText(TextBuffer, HexCodecLogic::FormatWord(Runtime, Self, FormatDigestSelection2));
	const GameValue TextBuilder2 = Runtime.AppendText(TextBuilder, HexCodecLogic::FormatWord(Runtime, Self, Index2));
	return Runtime.FinishText(
		Runtime.AppendText(TextBuilder2, HexCodecLogic::FormatWord(Runtime, Self, FormatDigestSelection3)));
}

GameValue HexCodecLogic::FormatWord(Engine& Runtime, GameValue Self, GameValue Word)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue Text = Runtime.Intern(GameMessages::SlayerAppInitializeLabel);

	for (GameValue Index = 0; Index <= 3; Index = IntMath::Add(Index, 1))
	{
		const GameValue TextBuffer = Runtime.New(Kind::StringBuffer);
		Runtime.InitializeText(TextBuffer, Runtime.ObjectText(Text));
		const GameValue Digits = Runtime.Field(Self, FieldId::HexCodecDigits);
		const GameValue TextBuilder = Runtime.AppendCharacter(TextBuffer,
			Runtime.CharacterAt(
				Digits, IntMath::And(IntMath::ShiftRight(Word, IntMath::Add(IntMath::ShiftLeft(Index, 3), 4)), 15)));
		const GameValue Digits2 = Runtime.Field(Self, FieldId::HexCodecDigits);
		Text = Runtime.FinishText(Runtime.AppendCharacter(TextBuilder,
			Runtime.CharacterAt(Digits2, IntMath::And(IntMath::ShiftRight(Word, IntMath::ShiftLeft(Index, 3)), 15))));
	}

	return Text;
}

GameValue HexCodecLogic::FourthRound(Engine& Runtime,
	GameValue Self,
	GameValue LeftWord,
	GameValue RightWord,
	GameValue StateWord,
	GameValue NextWord,
	GameValue BlockWord,
	GameValue Shift,
	GameValue RoundConstant)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HexCodecLogic::MixWord(Runtime,
		Self,
		IntMath::Xor(StateWord, IntMath::Or(RightWord, IntMath::Xor(NextWord, -1))),
		LeftWord,
		RightWord,
		BlockWord,
		Shift,
		RoundConstant);
}

void HexCodecLogic::InitializeHexCodec(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	Runtime.SetField(Self, FieldId::HexCodecDigits, Runtime.Intern(GameMessages::HexCodecSetupLabel));
}

GameValue HexCodecLogic::MixWord(Engine& Runtime,
	GameValue Self,
	GameValue Combined,
	GameValue InputWord,
	GameValue RoundWord,
	GameValue BlockWord,
	GameValue Shift,
	GameValue RoundConstant)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue RotateWord = HexCodecLogic::RotateWord(Runtime, InputWord, Combined);
	const GameValue RotateWord2 =
		HexCodecLogic::RotateWord(Runtime, RotateWord, HexCodecLogic::RotateWord(Runtime, BlockWord, RoundConstant));

	const GameValue ScaledRotateWord2 = IntMath::ShiftLeft(RotateWord2, Shift);
	return HexCodecLogic::RotateWord(Runtime,
		IntMath::Or(ScaledRotateWord2, IntMath::UnsignedShiftRight(RotateWord2, IntMath::Subtract(32, Shift))),
		RoundWord);
}

GameValue HexCodecLogic::RotateWord(Engine& Runtime, GameValue Word, GameValue Shift)
{
	Frame Scope(Runtime, Kind::HexCodec, __FUNCTION__);

	const GameValue Bits = IntMath::And(Word, 2147483647);
	const GameValue AdjustedBits = IntMath::Add(Bits, IntMath::And(Shift, 2147483647));
	const GameValue Amount = IntMath::Xor(AdjustedBits, IntMath::And(Word, -2147483648LL));
	return IntMath::Xor(Amount, IntMath::And(Shift, -2147483648LL));
}

GameValue HexCodecLogic::SecondRound(Engine& Runtime,
	GameValue Self,
	GameValue LeftWord,
	GameValue RightWord,
	GameValue StateWord,
	GameValue NextWord,
	GameValue BlockWord,
	GameValue Shift,
	GameValue RoundConstant)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue Bits = IntMath::And(RightWord, NextWord);
	return HexCodecLogic::MixWord(Runtime,
		Self,
		IntMath::Or(Bits, IntMath::And(StateWord, IntMath::Xor(NextWord, -1))),
		LeftWord,
		RightWord,
		BlockWord,
		Shift,
		RoundConstant);
}

GameValue HexCodecLogic::ThirdRound(Engine& Runtime,
	GameValue Self,
	GameValue LeftWord,
	GameValue RightWord,
	GameValue StateWord,
	GameValue NextWord,
	GameValue BlockWord,
	GameValue Shift,
	GameValue RoundConstant)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	return HexCodecLogic::MixWord(Runtime,
		Self,
		IntMath::Xor(IntMath::Xor(RightWord, StateWord), NextWord),
		LeftWord,
		RightWord,
		BlockWord,
		Shift,
		RoundConstant);
}
