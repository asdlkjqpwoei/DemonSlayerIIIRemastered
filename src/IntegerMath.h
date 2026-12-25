#pragma once
#include "Engine.h"

// The original integer model wraps on overflow and masks shift counts to the width of the operand.
template <typename Signed, typename Unsigned> class IntegerMath
{
	public:
		static GameValue Add(GameValue Left, GameValue Right) { return Signed(Unsigned(Left) + Unsigned(Right)); }

		static GameValue And(GameValue Left, GameValue Right) { return Signed(Unsigned(Left) & Unsigned(Right)); }

		static GameValue Compare(GameValue Left, GameValue Right) { return (Left > Right) - (Left < Right); }

		static GameValue Multiply(GameValue Left, GameValue Right) { return Signed(Unsigned(Left) * Unsigned(Right)); }

		static GameValue Or(GameValue Left, GameValue Right) { return Signed(Unsigned(Left) | Unsigned(Right)); }

		static GameValue ShiftLeft(GameValue Operand, GameValue Bits)
		{
			return Signed(Unsigned(Operand) << (Bits & (sizeof(Signed) * 8 - 1)));
		}

		static GameValue ShiftRight(GameValue Operand, GameValue Bits)
		{
			return Signed(Operand) >> (Bits & (sizeof(Signed) * 8 - 1));
		}

		static GameValue Subtract(GameValue Left, GameValue Right) { return Signed(Unsigned(Left) - Unsigned(Right)); }

		static GameValue UnsignedShiftRight(GameValue Operand, GameValue Bits)
		{
			return Signed(Unsigned(Operand) >> (Bits & (sizeof(Signed) * 8 - 1)));
		}

		static GameValue Xor(GameValue Left, GameValue Right) { return Signed(Unsigned(Left) ^ Unsigned(Right)); }
};

using IntMath = IntegerMath<int32_t, uint32_t>;
using LongMath = IntegerMath<int64_t, uint64_t>;
