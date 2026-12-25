#include "Logic.h"
#include "Symbols.h"
#include "IntegerMath.h"

void AnimationLibraryLogic::AdjustWorldPosition(Engine& Runtime,
	GameValue StageData,
	GameValue AdjustWorldPositionData,
	GameValue InAdjustWorldPositionData,
	GameValue Direction)
{
	Frame Scope(Runtime, Kind::AnimationLibrary, __FUNCTION__);

	if (IntMath::And(Direction, 1) == 1)
	{
		const GameValue WorldY = Runtime.Field(StageData, FieldId::StageDataWorldY);
		const GameValue IntEntry = Runtime.At(AdjustWorldPositionData, 1);
		Runtime.SetField(StageData,
			FieldId::StageDataWorldY,
			IntMath::Subtract(
				WorldY, IntMath::Add(IntMath::Subtract(IntEntry, Runtime.At(InAdjustWorldPositionData, 5)), 1)));
		return;
	}

	if (IntMath::And(Direction, 2) == 2)
	{
		const GameValue WorldY = Runtime.Field(StageData, FieldId::StageDataWorldY);
		const GameValue IntEntry = Runtime.At(InAdjustWorldPositionData, 1);
		Runtime.SetField(StageData,
			FieldId::StageDataWorldY,
			IntMath::Add(WorldY, IntMath::Add(IntMath::Subtract(IntEntry, Runtime.At(AdjustWorldPositionData, 5)), 2)));
		return;
	}

	if (IntMath::And(Direction, 4) == 4)
	{
		const GameValue WorldX = Runtime.Field(StageData, FieldId::StageDataWorldX);
		const GameValue IntEntry = Runtime.At(InAdjustWorldPositionData, 2);
		Runtime.SetField(StageData,
			FieldId::StageDataWorldX,
			IntMath::Add(WorldX, IntMath::Add(IntMath::Subtract(IntEntry, Runtime.At(AdjustWorldPositionData, 0)), 1)));
		return;
	}

	if (IntMath::And(Direction, 8) != 8)
	{
		return;
	}

	const GameValue WorldX2 = Runtime.Field(StageData, FieldId::StageDataWorldX);
	const GameValue IntEntry2 = Runtime.At(AdjustWorldPositionData, 2);
	Runtime.SetField(StageData,
		FieldId::StageDataWorldX,
		IntMath::Subtract(
			WorldX2, IntMath::Add(IntMath::Subtract(IntEntry2, Runtime.At(InAdjustWorldPositionData, 0)), 1)));
}

bool AnimationLibraryLogic::CheckTerrain(Engine& Runtime,
	GameValue Self,
	GameValue StageData,
	GameValue InWorldX,
	GameValue InWorldY,
	GameValue OffsetX,
	GameValue OffsetY,
	GameValue Index,
	GameValue Index2,
	GameValue Index3,
	GameValue,
	GameValue Width,
	GameValue,
	GameValue Height)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue BuildBounds = DrawingContextLogic::BuildBounds(Runtime, InWorldX, InWorldY, OffsetX, OffsetY);
	const GameValue HitState = Height == 0 ? Runtime.Field(StageData, FieldId::StageDataHitState) : Height;

	if (Index3 > 0)
	{
		switch (int(HitState))
		{
			case 2:
			{
				const GameValue BuildBoundEntry = Runtime.At(BuildBounds, 4);

				if (BuildBoundEntry < IntMath::Add(Index, Width) && Runtime.At(BuildBounds, 4) >= Index)
				{
					const GameValue BuildBoundEntry2 = Runtime.At(BuildBounds, 5);
					const GameValue AdjustedIndex = IntMath::Add(Index2, 2);

					if (BuildBoundEntry2 <=
						IntMath::Add(AdjustedIndex,
							Runtime.Divide(
								IntMath::Multiply(IntMath::Subtract(Runtime.At(BuildBounds, 4), Index), 1000), Index3)))
					{
						if (0 == StageData)
						{
							return true;
						}

						const GameValue WorldY = Runtime.Field(StageData, FieldId::StageDataWorldY);
						const GameValue ScaledDrawingContextValue = Runtime.Divide(
							IntMath::Multiply(IntMath::Subtract(Runtime.At(BuildBounds, 4), Index), 1000), Index3);
						Runtime.SetField(StageData,
							FieldId::StageDataWorldY,
							IntMath::Add(WorldY,
								IntMath::Add(IntMath::Subtract(ScaledDrawingContextValue,
												 IntMath::Subtract(Runtime.At(BuildBounds, 5), Index2)),
									2)));
						return true;
					}
				}
				else
				{
					const GameValue AdjustedIndex = IntMath::Subtract(IntMath::Add(Index, Width), 1);

					if (AnimationLibraryLogic::ContainsCoordinates(Runtime,
							AdjustedIndex,
							IntMath::Add(Index2, Runtime.Divide(IntMath::Multiply(Width, 1000), Index3)),
							BuildBounds) != 0)
					{
						if (0 == StageData)
						{
							return true;
						}

						const GameValue WorldY = Runtime.Field(StageData, FieldId::StageDataWorldY);
						const GameValue AdjustedIndex2 =
							IntMath::Add(Index2, Runtime.Divide(IntMath::Multiply(Width, 1000), Index3));
						Runtime.SetField(StageData,
							FieldId::StageDataWorldY,
							IntMath::Add(WorldY,
								IntMath::Add(IntMath::Subtract(AdjustedIndex2, Runtime.At(BuildBounds, 5)), 1)));
						return true;
					}
				}

				break;
			}
			case 8:
			{
				const GameValue BuildBoundEntry = Runtime.At(BuildBounds, 5);

				if (BuildBoundEntry < IntMath::Add(Index2, Runtime.Divide(IntMath::Multiply(Width, 1000), Index3)) &&
					Runtime.At(BuildBounds, 5) >= Index2)
				{
					const GameValue BuildBoundEntry2 = Runtime.At(BuildBounds, 4);
					const GameValue AdjustedIndex = IntMath::Add(Index, 1);

					if (BuildBoundEntry2 >=
						IntMath::Add(AdjustedIndex,
							Runtime.Divide(
								IntMath::Multiply(IntMath::Subtract(Runtime.At(BuildBounds, 5), Index2), Index3),
								1000)))
					{
						if (0 == StageData)
						{
							return true;
						}

						const GameValue WorldY = Runtime.Field(StageData, FieldId::StageDataWorldY);
						const GameValue ScaledDrawingContextValue = Runtime.Divide(
							IntMath::Multiply(IntMath::Subtract(Runtime.At(BuildBounds, 4), Index), 1000), Index3);
						Runtime.SetField(StageData,
							FieldId::StageDataWorldY,
							IntMath::Add(WorldY,
								IntMath::Subtract(
									ScaledDrawingContextValue, IntMath::Subtract(Runtime.At(BuildBounds, 5), Index2))));
						return true;
					}
				}
				else
				{
					if (AnimationLibraryLogic::ContainsCoordinates(Runtime, Index, Index2, BuildBounds) != 0)
					{
						if (0 == StageData)
						{
							return true;
						}

						const GameValue WorldX = Runtime.Field(StageData, FieldId::StageDataWorldX);
						Runtime.SetField(StageData,
							FieldId::StageDataWorldX,
							IntMath::Subtract(
								WorldX, IntMath::Add(IntMath::Subtract(Runtime.At(BuildBounds, 4), Index), 1)));
						return true;
					}
				}

				break;
			}
			default:
			{
				break;
			}
		}

		return false;
	}

	if (Index3 >= 0)
	{
		return false;
	}

	switch (int(HitState))
	{
		case 2:
		{
			const GameValue BuildBoundEntry = Runtime.At(BuildBounds, 6);

			if (BuildBoundEntry >= IntMath::Add(Index, Width) || Runtime.At(BuildBounds, 6) <= Index)
			{
				if (AnimationLibraryLogic::ContainsCoordinates(Runtime, Index, Index2, BuildBounds) == 0)
				{
					return false;
				}

				if (0 == StageData)
				{
					return true;
				}

				const GameValue WorldY = Runtime.Field(StageData, FieldId::StageDataWorldY);
				Runtime.SetField(StageData,
					FieldId::StageDataWorldY,
					IntMath::Add(WorldY, IntMath::Add(IntMath::Subtract(Index2, Runtime.At(BuildBounds, 5)), 2)));
				return true;
			}

			const GameValue BuildBoundEntry2 = Runtime.At(BuildBounds, 7);
			const GameValue AdjustedIndex = IntMath::Add(Index2, 2);
			const GameValue ScaledDrawingContextValue =
				IntMath::Multiply(IntMath::Subtract(Runtime.At(BuildBounds, 6), Index), 1000);

			if (BuildBoundEntry2 > IntMath::Subtract(AdjustedIndex,
									   Runtime.Divide(ScaledDrawingContextValue, IntMath::Subtract(0, Index3))))
			{
				return false;
			}

			if (0 == StageData)
			{
				return true;
			}

			const GameValue WorldY2 = Runtime.Field(StageData, FieldId::StageDataWorldY);
			const GameValue AdjustedIndex2 = IntMath::Subtract(Index2, Runtime.At(BuildBounds, 7));
			const GameValue ScaledDrawingContextValue2 =
				IntMath::Multiply(IntMath::Subtract(Runtime.At(BuildBounds, 6), Index), 1000);
			Runtime.SetField(StageData,
				FieldId::StageDataWorldY,
				IntMath::Add(WorldY2,
					IntMath::Add(IntMath::Subtract(AdjustedIndex2,
									 Runtime.Divide(ScaledDrawingContextValue2, IntMath::Subtract(0, Index3))),
						2)));
			return true;
		}
		case 4:
		{
			if (Runtime.At(BuildBounds, 7) < Index2)
			{
				const GameValue BuildBoundEntry = Runtime.At(BuildBounds, 7);
				const GameValue ScaledWidth = IntMath::Multiply(Width, 1000);

				if (BuildBoundEntry >=
					IntMath::Subtract(Index2, Runtime.Divide(ScaledWidth, IntMath::Subtract(0, Index3))))
				{
					const GameValue BuildBoundEntry2 = Runtime.At(BuildBounds, 6);
					const GameValue AdjustedIndex = IntMath::Subtract(Index2, Runtime.At(BuildBounds, 7));

					if (BuildBoundEntry2 >
						IntMath::Add(Index,
							Runtime.Divide(IntMath::Multiply(AdjustedIndex, IntMath::Subtract(0, Index3)), 1000)))
					{
						return false;
					}

					if (0 == StageData)
					{
						return true;
					}

					const GameValue WorldY = Runtime.Field(StageData, FieldId::StageDataWorldY);
					const GameValue AdjustedIndex2 = IntMath::Subtract(Index2, Runtime.At(BuildBounds, 7));
					Runtime.SetField(StageData,
						FieldId::StageDataWorldY,
						IntMath::Add(WorldY,
							IntMath::Subtract(AdjustedIndex2,
								Runtime.Divide(
									IntMath::Multiply(IntMath::Subtract(Runtime.At(BuildBounds, 6), Index), -1000),
									Index3))));
					return true;
				}
			}

			const GameValue AdjustedIndex3 = IntMath::Subtract(IntMath::Add(Index, Width), 1);
			const GameValue ScaledWidth2 = IntMath::Multiply(Width, 1000);

			if (AnimationLibraryLogic::ContainsCoordinates(Runtime,
					AdjustedIndex3,
					IntMath::Subtract(Index2, Runtime.Divide(ScaledWidth2, IntMath::Subtract(0, Index3))),
					BuildBounds) == 0)
			{
				return false;
			}

			if (0 == StageData)
			{
				return true;
			}

			const GameValue WorldX = Runtime.Field(StageData, FieldId::StageDataWorldX);
			const GameValue AdjustedIndex4 = IntMath::Subtract(IntMath::Add(Index, Width), 1);
			Runtime.SetField(StageData,
				FieldId::StageDataWorldX,
				IntMath::Add(WorldX, IntMath::Add(IntMath::Subtract(AdjustedIndex4, Runtime.At(BuildBounds, 6)), 1)));
			return true;
		}
		default:
		{
			return false;
		}
	}
}

GameValue AnimationLibraryLogic::ClassifyCollision(Engine& Runtime,
	GameValue Left,
	GameValue Top,
	GameValue Width,
	GameValue Height,
	GameValue OtherLeft,
	GameValue OtherTop,
	GameValue OtherWidth,
	GameValue OtherHeight,
	GameValue Direction)
{
	Frame Scope(Runtime, Kind::AnimationLibrary, __FUNCTION__);

	const GameValue BuildBounds = DrawingContextLogic::BuildBounds(Runtime, Left, Top, Width, Height);
	const GameValue Bounds = DrawingContextLogic::BuildBounds(Runtime, OtherLeft, OtherTop, OtherWidth, OtherHeight);

	if ((Width == 0) && (Height == 0))
	{
		return 3000;
	}

	if ((OtherWidth == 0) && (OtherHeight == 0))
	{
		return 3000;
	}

	for (GameValue Index = 0; Index < 4; Index = IntMath::Add(Index, 1))
	{
		const GameValue ClassifyCollisionEntry = Runtime.At(BuildBounds, IntMath::ShiftLeft(Index, 1));

		if (ClassifyCollisionEntry >= Runtime.At(Bounds, 0))
		{
			const GameValue ClassifyCollisionEntry2 = Runtime.At(BuildBounds, IntMath::ShiftLeft(Index, 1));

			if (ClassifyCollisionEntry2 <= Runtime.At(Bounds, 2))
			{
				const GameValue ClassifyCollisionEntry3 =
					Runtime.At(BuildBounds, IntMath::Add(IntMath::ShiftLeft(Index, 1), 1));

				if (ClassifyCollisionEntry3 <= Runtime.At(Bounds, 3))
				{
					const GameValue ClassifyCollisionEntry4 =
						Runtime.At(BuildBounds, IntMath::Add(IntMath::ShiftLeft(Index, 1), 1));

					if (ClassifyCollisionEntry4 >= Runtime.At(Bounds, 5))
					{
						return 1000;
					}
				}
			}
		}

		const GameValue ClassifyCollisionEntry5 = Runtime.At(Bounds, IntMath::ShiftLeft(Index, 1));

		if (ClassifyCollisionEntry5 >= Runtime.At(BuildBounds, 0))
		{
			const GameValue ClassifyCollisionEntry2 = Runtime.At(Bounds, IntMath::ShiftLeft(Index, 1));

			if (ClassifyCollisionEntry2 <= Runtime.At(BuildBounds, 2))
			{
				const GameValue ClassifyCollisionEntry3 =
					Runtime.At(Bounds, IntMath::Add(IntMath::ShiftLeft(Index, 1), 1));

				if (ClassifyCollisionEntry3 <= Runtime.At(BuildBounds, 3))
				{
					const GameValue ClassifyCollisionEntry4 =
						Runtime.At(Bounds, IntMath::Add(IntMath::ShiftLeft(Index, 1), 1));

					if (ClassifyCollisionEntry4 >= Runtime.At(BuildBounds, 5))
					{
						return 1000;
					}
				}
			}
		}
	}

	const GameValue BoundEntry = Runtime.At(Bounds, 0);

	if (BoundEntry >= Runtime.At(BuildBounds, 0))
	{
		const GameValue ClassifyCollisionEntry = Runtime.At(Bounds, 2);

		if (ClassifyCollisionEntry <= Runtime.At(BuildBounds, 2))
		{
			const GameValue ClassifyCollisionEntry2 = Runtime.At(Bounds, 1);

			if (ClassifyCollisionEntry2 >= Runtime.At(BuildBounds, 3))
			{
				const GameValue ClassifyCollisionEntry3 = Runtime.At(Bounds, 7);

				if (ClassifyCollisionEntry3 <= Runtime.At(BuildBounds, 5))
				{
					return 1000;
				}
			}
		}
	}

	const GameValue BuildBoundEntry = Runtime.At(BuildBounds, 0);

	if (BuildBoundEntry >= Runtime.At(Bounds, 0))
	{
		const GameValue ClassifyCollisionEntry = Runtime.At(BuildBounds, 2);

		if (ClassifyCollisionEntry <= Runtime.At(Bounds, 2))
		{
			const GameValue ClassifyCollisionEntry2 = Runtime.At(BuildBounds, 1);

			if (ClassifyCollisionEntry2 >= Runtime.At(Bounds, 3))
			{
				const GameValue ClassifyCollisionEntry3 = Runtime.At(BuildBounds, 7);

				if (ClassifyCollisionEntry3 <= Runtime.At(Bounds, 5))
				{
					return 1000;
				}
			}
		}
	}

	switch (int(Direction))
	{
		case 1:
		{
			const GameValue ClassifyCollisionEntry = Runtime.At(BuildBounds, 1);

			if (ClassifyCollisionEntry != IntMath::Subtract(Runtime.At(Bounds, 5), 1))
			{
				return 3000;
			}

			const GameValue ClassifyCollisionEntry2 = Runtime.At(BuildBounds, 0);

			if (ClassifyCollisionEntry2 >= Runtime.At(Bounds, 0))
			{
				const GameValue ClassifyCollisionEntry3 = Runtime.At(BuildBounds, 0);

				if (ClassifyCollisionEntry3 <= Runtime.At(Bounds, 2))
				{
					return 2000;
				}
			}

			const GameValue ClassifyCollisionEntry4 = Runtime.At(BuildBounds, 2);

			if (ClassifyCollisionEntry4 >= Runtime.At(Bounds, 0))
			{
				const GameValue ClassifyCollisionEntry3 = Runtime.At(BuildBounds, 2);

				if (ClassifyCollisionEntry3 <= Runtime.At(Bounds, 2))
				{
					return 2000;
				}
			}

			const GameValue ClassifyCollisionEntry5 = Runtime.At(Bounds, 0);

			if (ClassifyCollisionEntry5 >= Runtime.At(BuildBounds, 0))
			{
				const GameValue ClassifyCollisionEntry3 = Runtime.At(Bounds, 0);

				if (ClassifyCollisionEntry3 <= Runtime.At(BuildBounds, 2))
				{
					return 2000;
				}
			}

			const GameValue BoundEntry2 = Runtime.At(Bounds, 2);

			if (BoundEntry2 < Runtime.At(BuildBounds, 0))
			{
				return 3000;
			}

			const GameValue BoundEntry3 = Runtime.At(Bounds, 2);

			if (BoundEntry3 > Runtime.At(BuildBounds, 2))
			{
				return 3000;
			}

			return 2000;
		}
		case 2:
		{
			const GameValue ClassifyCollisionEntry = Runtime.At(BuildBounds, 5);

			if (ClassifyCollisionEntry != IntMath::Add(Runtime.At(Bounds, 1), 1))
			{
				return 3000;
			}

			const GameValue ClassifyCollisionEntry2 = Runtime.At(BuildBounds, 0);

			if (ClassifyCollisionEntry2 >= Runtime.At(Bounds, 0))
			{
				const GameValue ClassifyCollisionEntry3 = Runtime.At(BuildBounds, 0);

				if (ClassifyCollisionEntry3 <= Runtime.At(Bounds, 2))
				{
					return 2000;
				}
			}

			const GameValue ClassifyCollisionEntry4 = Runtime.At(BuildBounds, 2);

			if (ClassifyCollisionEntry4 >= Runtime.At(Bounds, 0))
			{
				const GameValue ClassifyCollisionEntry3 = Runtime.At(BuildBounds, 2);

				if (ClassifyCollisionEntry3 <= Runtime.At(Bounds, 2))
				{
					return 2000;
				}
			}

			const GameValue ClassifyCollisionEntry5 = Runtime.At(Bounds, 0);

			if (ClassifyCollisionEntry5 >= Runtime.At(BuildBounds, 0))
			{
				const GameValue ClassifyCollisionEntry3 = Runtime.At(Bounds, 0);

				if (ClassifyCollisionEntry3 <= Runtime.At(BuildBounds, 2))
				{
					return 2000;
				}
			}

			const GameValue BoundEntry2 = Runtime.At(Bounds, 2);

			if (BoundEntry2 < Runtime.At(BuildBounds, 0))
			{
				return 3000;
			}

			const GameValue BoundEntry3 = Runtime.At(Bounds, 2);

			if (BoundEntry3 > Runtime.At(BuildBounds, 2))
			{
				return 3000;
			}

			return 2000;
		}
		case 4:
		{
			const GameValue ClassifyCollisionEntry = Runtime.At(BuildBounds, 0);

			if (ClassifyCollisionEntry != IntMath::Add(Runtime.At(Bounds, 2), 1))
			{
				return 3000;
			}

			const GameValue ClassifyCollisionEntry2 = Runtime.At(BuildBounds, 1);

			if (ClassifyCollisionEntry2 <= Runtime.At(Bounds, 1))
			{
				const GameValue ClassifyCollisionEntry3 = Runtime.At(BuildBounds, 1);

				if (ClassifyCollisionEntry3 >= Runtime.At(Bounds, 7))
				{
					return 2000;
				}
			}

			const GameValue ClassifyCollisionEntry4 = Runtime.At(BuildBounds, 7);

			if (ClassifyCollisionEntry4 <= Runtime.At(Bounds, 1))
			{
				const GameValue ClassifyCollisionEntry3 = Runtime.At(BuildBounds, 7);

				if (ClassifyCollisionEntry3 >= Runtime.At(Bounds, 7))
				{
					return 2000;
				}
			}

			const GameValue ClassifyCollisionEntry5 = Runtime.At(Bounds, 1);

			if (ClassifyCollisionEntry5 <= Runtime.At(BuildBounds, 1))
			{
				const GameValue ClassifyCollisionEntry3 = Runtime.At(Bounds, 1);

				if (ClassifyCollisionEntry3 >= Runtime.At(BuildBounds, 7))
				{
					return 2000;
				}
			}

			const GameValue BoundEntry2 = Runtime.At(Bounds, 7);

			if (BoundEntry2 > Runtime.At(BuildBounds, 1))
			{
				return 3000;
			}

			const GameValue BoundEntry3 = Runtime.At(Bounds, 7);

			if (BoundEntry3 < Runtime.At(BuildBounds, 7))
			{
				return 3000;
			}

			return 2000;
		}
		case 8:
		{
			const GameValue ClassifyCollisionEntry = Runtime.At(BuildBounds, 2);

			if (ClassifyCollisionEntry == IntMath::Subtract(Runtime.At(Bounds, 0), 1))
			{
				const GameValue ClassifyCollisionEntry2 = Runtime.At(Bounds, 1);

				if (ClassifyCollisionEntry2 <= Runtime.At(BuildBounds, 1))
				{
					const GameValue ClassifyCollisionEntry3 = Runtime.At(Bounds, 1);

					if (ClassifyCollisionEntry3 >= Runtime.At(BuildBounds, 7))
					{
						return 2000;
					}
				}

				const GameValue ClassifyCollisionEntry4 = Runtime.At(Bounds, 7);

				if (ClassifyCollisionEntry4 <= Runtime.At(BuildBounds, 1))
				{
					const GameValue ClassifyCollisionEntry3 = Runtime.At(Bounds, 7);

					if (ClassifyCollisionEntry3 >= Runtime.At(BuildBounds, 7))
					{
						return 2000;
					}
				}

				const GameValue ClassifyCollisionEntry5 = Runtime.At(BuildBounds, 1);

				if (ClassifyCollisionEntry5 <= Runtime.At(Bounds, 1))
				{
					const GameValue ClassifyCollisionEntry3 = Runtime.At(BuildBounds, 1);

					if (ClassifyCollisionEntry3 >= Runtime.At(Bounds, 7))
					{
						return 2000;
					}
				}

				const GameValue BoundEntry2 = Runtime.At(BuildBounds, 7);

				if (BoundEntry2 > Runtime.At(Bounds, 1))
				{
					return 3000;
				}

				const GameValue BoundEntry3 = Runtime.At(BuildBounds, 7);

				if (BoundEntry3 < Runtime.At(Bounds, 7))
				{
					return 3000;
				}

				return 2000;
			}

			return 3000;
		}
		default:
		{
			return 3000;
		}
	}
}

bool AnimationLibraryLogic::ContainsCoordinates(
	Engine& Runtime, GameValue PointX, GameValue PointY, GameValue ContainsCoordinatesData)
{
	Frame Scope(Runtime, Kind::AnimationLibrary, __FUNCTION__);

	if (PointX < Runtime.At(ContainsCoordinatesData, 0))
	{
		return false;
	}

	if (PointX > Runtime.At(ContainsCoordinatesData, 2))
	{
		return false;
	}

	if (PointY < Runtime.At(ContainsCoordinatesData, 5))
	{
		return false;
	}

	return PointY <= Runtime.At(ContainsCoordinatesData, 3);
}

void AnimationLibraryLogic::Initialize(Engine& Runtime)
{
	Frame Scope(Runtime, Kind::AnimationLibrary, __FUNCTION__);

	Runtime.SetStatic(Kind::AnimationLibrary,
		Shared::AnimationLibraryCollisionTiles,
		Runtime.LoadTable(GameTables::AnimationLibraryCollisionTiles));
}

void AnimationLibraryLogic::InitializeAnimationLibrary(Engine& Runtime, GameValue Self)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	DrawingContextLogic::InitializeDrawingContext(Runtime, Self);
	Runtime.SetField(Self, FieldId::AnimationLibraryUpdateRate, 60);
	Runtime.SetField(Self,
		FieldId::AnimationLibraryModelFrames,
		Runtime.Matrix(Kind::ArrayOfShort, {Runtime.Field(Self, FieldId::AnimationLibraryUpdateRate), 0}));
	Runtime.SetField(Self,
		FieldId::AnimationLibraryAnimationGroups,
		Runtime.Matrix(Kind::ArrayOfShort, {Runtime.Field(Self, FieldId::AnimationLibraryUpdateRate), 0}));
	Runtime.SetField(Self,
		FieldId::AnimationLibraryModelFrameGroups,
		Runtime.Matrix(Kind::ArrayOfShort, {Runtime.Field(Self, FieldId::AnimationLibraryUpdateRate), 0}));
	Runtime.SetField(Self,
		FieldId::AnimationLibraryPoseBounds,
		Runtime.Matrix(Kind::ArrayOfShort, {Runtime.Field(Self, FieldId::AnimationLibraryUpdateRate), 0}));
	Runtime.SetField(Self,
		FieldId::AnimationLibraryAttackBounds,
		Runtime.Matrix(Kind::ArrayOfShort, {Runtime.Field(Self, FieldId::AnimationLibraryUpdateRate), 0}));
	Runtime.SetField(Self, FieldId::AnimationLibraryStageFrames, Runtime.Array(Kind::ArrayOfObject, 6));
	Runtime.SetField(Self, FieldId::AnimationLibraryTileWidth, LayoutRules::AnimationLibraryTileWidth);
	Runtime.SetField(Self, FieldId::AnimationLibraryTileHeight, LayoutRules::AnimationLibraryTileHeight);
	Runtime.SetField(Self, FieldId::AnimationLibraryViewWidth, LayoutRules::AnimationLibraryViewWidth);
	Runtime.SetField(Self, FieldId::AnimationLibraryViewHeight, LayoutRules::AnimationLibraryViewHeight);
	Runtime.SetField(Self, FieldId::AnimationLibraryLocationIndex, 0);
	Runtime.SetField(Self, FieldId::AnimationLibraryStageIndex, 0);
	Runtime.SetField(Self, FieldId::AnimationLibraryPreviousStage, 0);
	Runtime.SetField(Self, FieldId::AnimationLibrarySelectedStage, 0);
	Runtime.SetField(Self, FieldId::AnimationLibraryStageGroup, 0);
	Runtime.SetField(Self, FieldId::AnimationLibraryStageVariant, 0);
	Runtime.SetField(Self, FieldId::AnimationLibraryCameraLocation, 0);
	Runtime.SetField(Self, FieldId::AnimationLibraryMapEntry, 0);
	Runtime.SetField(Self, FieldId::AnimationLibraryScriptVariant, 0);
}

GameValue AnimationLibraryLogic::ProbeActorCollision(
	Engine& Runtime, GameValue Self, GameValue StageData, GameValue StageData2, GameValue, GameValue, GameValue)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	if (0 == StageData)
	{
		return -1;
	}

	if (0 == StageData2)
	{
		return -1;
	}

	const GameValue ProbeActorCollisionStep = 2;
	const GameValue ProbeActorCollisionStep2 = 1;
	const GameValue ProbeActorCollisionCells = Runtime.Array(Kind::ArrayOfInt, 9);
	const GameValue ReadPoseBounds = AnimationLibraryLogic::ReadPoseBounds(Runtime, Self, StageData);

	for (GameValue NumberIndex = 0; NumberIndex < Runtime.Length(ReadPoseBounds);
		NumberIndex = IntMath::Add(NumberIndex, 1))
	{
		Runtime.SetAt(ProbeActorCollisionCells, NumberIndex, Runtime.At(ReadPoseBounds, NumberIndex));
	}

	const GameValue PoseBounds = AnimationLibraryLogic::ReadPoseBounds(Runtime, Self, StageData2);

	for (GameValue AnimationLibraryValueIndex = 0; AnimationLibraryValueIndex < Runtime.Length(PoseBounds);
		AnimationLibraryValueIndex = IntMath::Add(AnimationLibraryValueIndex, 1))
	{
		const GameValue TotalAnimationLibraryValueIndex = IntMath::Add(AnimationLibraryValueIndex, 4);
		Runtime.SetAt(ProbeActorCollisionCells,
			TotalAnimationLibraryValueIndex,
			Runtime.At(PoseBounds, AnimationLibraryValueIndex));
	}

	switch (int(ProbeActorCollisionStep2))
	{
		case 2:
		{
			const GameValue ProbeActorCollisionCellEntry = Runtime.At(ProbeActorCollisionCells, 1);
			Runtime.SetAt(ProbeActorCollisionCells,
				1,
				IntMath::Subtract(ProbeActorCollisionCellEntry, Runtime.At(ProbeActorCollisionCells, 3)));
			Runtime.SetAt(ProbeActorCollisionCells, 3, 0);
			break;
		}
		default:
		{
			break;
		}
	}

	const GameValue ProbeActorCollisionCellEntry2 = Runtime.At(ProbeActorCollisionCells, 0);
	const GameValue ProbeActorCollisionCellEntry3 = Runtime.At(ProbeActorCollisionCells, 1);
	const GameValue ProbeActorCollisionCellEntry4 = Runtime.At(ProbeActorCollisionCells, 2);
	const GameValue ProbeActorCollisionCellEntry5 = Runtime.At(ProbeActorCollisionCells, 3);
	const GameValue ProbeActorCollisionCellEntry6 = Runtime.At(ProbeActorCollisionCells, 4);
	const GameValue ProbeActorCollisionCellEntry7 = Runtime.At(ProbeActorCollisionCells, 5);
	const GameValue ProbeActorCollisionCellEntry8 = Runtime.At(ProbeActorCollisionCells, 6);
	const GameValue ClassifyCollision = AnimationLibraryLogic::ClassifyCollision(Runtime,
		ProbeActorCollisionCellEntry2,
		ProbeActorCollisionCellEntry3,
		ProbeActorCollisionCellEntry4,
		ProbeActorCollisionCellEntry5,
		ProbeActorCollisionCellEntry6,
		ProbeActorCollisionCellEntry7,
		ProbeActorCollisionCellEntry8,
		Runtime.At(ProbeActorCollisionCells, 7),
		ProbeActorCollisionStep);
	Runtime.SetAt(ProbeActorCollisionCells,
		8,
		IntMath::Add(IntMath::Add(ClassifyCollision, Runtime.Field(StageData2, FieldId::StageDataModelIndex)), 500));
	const GameValue ProbeActorCollisionCellEntry9 =
		Runtime.At(ProbeActorCollisionCells, 8) >= 1000 && Runtime.At(ProbeActorCollisionCells, 8) < 3000
		? ProbeActorCollisionCells
		: 0;

	if (ProbeActorCollisionCellEntry9 == 0)
	{
		return 3000;
	}

	if (Runtime.At(ProbeActorCollisionCellEntry9, 8) >= 1000 && Runtime.At(ProbeActorCollisionCellEntry9, 8) < 2000)
	{
		return IntMath::Add(IntMath::Add(1000, Runtime.Field(StageData2, FieldId::StageDataModelIndex)), 500);
	}

	if (Runtime.At(ProbeActorCollisionCellEntry9, 8) < 2000)
	{
		return 3000;
	}

	if (Runtime.At(ProbeActorCollisionCellEntry9, 8) >= 3000)
	{
		return 3000;
	}

	return IntMath::Add(IntMath::Add(2000, Runtime.Field(StageData2, FieldId::StageDataModelIndex)), 500);
}

GameValue AnimationLibraryLogic::ProbeStageCollision(Engine& Runtime,
	GameValue Self,
	GameValue StageData,
	GameValue PositionX,
	GameValue PositionY,
	GameValue Width,
	GameValue Height,
	GameValue ProbeStageCollisionData,
	GameValue Direction,
	GameValue Enabled)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	GameValue ProbeStageCollisionSelection = 0;
	GameValue ProbeStageCollisionSelection2 = 0;
	GameValue ProbeStageCollisionSelection3 = 2;
	GameValue ProbeStageCollisionSelection4 = 2;
	GameValue PositionX2 = PositionX;
	GameValue PositionY2 = PositionY;
	GameValue ProbeStageCollisionSelection5 = 0;

	switch (int(Direction))
	{
		case 1:
		{
			const GameValue ScaledWidth = Runtime.Divide(Width, 20);
			const GameValue Remainder = Runtime.Remainder(Width, 20) != 0;
			ProbeStageCollisionSelection3 = IntMath::Add(ScaledWidth, Remainder);
			PositionX2 = PositionX;
			PositionY2 = PositionY;
			const GameValue ScaledHeight = Runtime.Divide(Height, 20);
			const GameValue Remainder2 = Runtime.Remainder(Height, 20) != 0;
			ProbeStageCollisionSelection4 = IntMath::Add(ScaledHeight, Remainder2);
			break;
		}
		case 2:
		{
			const GameValue ScaledWidth = Runtime.Divide(Width, 20);
			const GameValue Remainder = Runtime.Remainder(Width, 20) != 0;
			ProbeStageCollisionSelection3 = IntMath::Add(ScaledWidth, Remainder);
			PositionX2 = PositionX;
			PositionY2 = IntMath::Add(IntMath::Subtract(PositionY, Height), 1);
			const GameValue ScaledHeight = Runtime.Divide(Height, 20);
			const GameValue Remainder2 = Runtime.Remainder(Height, 20) != 0;
			ProbeStageCollisionSelection4 = IntMath::Add(ScaledHeight, Remainder2);
			break;
		}
		case 4:
		{
			const GameValue ScaledWidth = Runtime.Divide(Height, 20);
			const GameValue Remainder = Runtime.Remainder(Height, 20) != 0;
			ProbeStageCollisionSelection3 = IntMath::Add(ScaledWidth, Remainder);
			PositionX2 = PositionX;
			PositionY2 = PositionY;
			const GameValue ScaledHeight = Runtime.Divide(Width, 20);
			const GameValue Remainder2 = Runtime.Remainder(Width, 20) != 0;
			ProbeStageCollisionSelection4 = IntMath::Add(ScaledHeight, Remainder2);
			break;
		}
		case 8:
		{
			const GameValue ScaledWidth = Runtime.Divide(Height, 20);
			const GameValue Remainder = Runtime.Remainder(Height, 20) != 0;
			ProbeStageCollisionSelection3 = IntMath::Add(ScaledWidth, Remainder);
			PositionX2 = IntMath::Subtract(IntMath::Add(PositionX, Width), 1);
			PositionY2 = PositionY;
			const GameValue ScaledHeight = Runtime.Divide(Width, 20);
			const GameValue Remainder2 = Runtime.Remainder(Width, 20) != 0;
			ProbeStageCollisionSelection4 = IntMath::Add(ScaledHeight, Remainder2);
			break;
		}
		default:
		{
			break;
		}
	}

	GameValue Index = 0;

	while (true)
	{
		if (Index < ProbeStageCollisionSelection4)
		{
			for (GameValue Index2 = 0; Index2 <= ProbeStageCollisionSelection3; Index2 = IntMath::Add(Index2, 1))
			{
				ProbeStageCollisionSelection = IntMath::Subtract(PositionX2, Runtime.Remainder(PositionX2, 20));
				const GameValue TileHeight = Runtime.Field(Self, FieldId::AnimationLibraryTileHeight);
				ProbeStageCollisionSelection2 = IntMath::Add(
					PositionY2, IntMath::Subtract(IntMath::Subtract(TileHeight, Runtime.Remainder(PositionY2, 20)), 1));

				if (ProbeStageCollisionSelection >= 0 &&
					ProbeStageCollisionSelection < Runtime.Field(Self, FieldId::AnimationLibraryMapWidth) &&
					ProbeStageCollisionSelection2 >= 0 &&
					ProbeStageCollisionSelection2 < Runtime.Field(Self, FieldId::AnimationLibraryMapHeight))
				{
					const GameValue ShortRow =
						Runtime.At(ProbeStageCollisionData, Runtime.Divide(ProbeStageCollisionSelection, 20));
					const GameValue ScaledShortRow =
						IntMath::ShiftRight(Runtime.At(ShortRow, Runtime.Divide(ProbeStageCollisionSelection2, 20)), 3);
					const GameValue CollisionTiles =
						Runtime.Static(Kind::AnimationLibrary, Shared::AnimationLibraryCollisionTiles);
					const GameValue ProbeStageCollisionEntry =
						Runtime.At(CollisionTiles, IntMath::Add(ScaledShortRow, 1));
					ProbeStageCollisionSelection5 = ProbeStageCollisionEntry;

					switch (int(ProbeStageCollisionEntry))
					{
						case 0:
						{
							if (AnimationLibraryLogic::ClassifyCollision(Runtime,
									PositionX,
									PositionY,
									Width,
									Height,
									ProbeStageCollisionSelection,
									ProbeStageCollisionSelection2,
									20,
									20,
									Direction) == 1000)
							{
								if (Enabled != 0 && 0 != StageData)
								{
									const GameValue Bounds =
										DrawingContextLogic::BuildBounds(Runtime, PositionX, PositionY, Width, Height);
									AnimationLibraryLogic::AdjustWorldPosition(Runtime,
										StageData,
										Bounds,
										DrawingContextLogic::BuildBounds(Runtime,
											ProbeStageCollisionSelection,
											ProbeStageCollisionSelection2,
											20,
											20),
										Direction);
								}

								return IntMath::Add(ProbeStageCollisionEntry, 1000);
							}

							break;
						}
						case 1:
						{
							const GameValue TileHeight2 =
								IntMath::Add(IntMath::Subtract(ProbeStageCollisionSelection2,
												 Runtime.Field(Self, FieldId::AnimationLibraryTileHeight)),
									1);

							if (AnimationLibraryLogic::CheckTerrain(Runtime,
									Self,
									StageData,
									PositionX,
									PositionY,
									Width,
									Height,
									ProbeStageCollisionSelection,
									TileHeight2,
									1000,
									1000,
									Runtime.Field(Self, FieldId::AnimationLibraryTileWidth),
									0,
									Direction) != 0)
							{
								return IntMath::Add(ProbeStageCollisionEntry, 1000);
							}

							break;
						}
						case 2:
						{
							if (AnimationLibraryLogic::CheckTerrain(Runtime,
									Self,
									StageData,
									PositionX,
									PositionY,
									Width,
									Height,
									ProbeStageCollisionSelection,
									ProbeStageCollisionSelection2,
									-1000,
									1000,
									Runtime.Field(Self, FieldId::AnimationLibraryTileWidth),
									0,
									Direction) != 0)
							{
								return IntMath::Add(ProbeStageCollisionEntry, 1000);
							}

							break;
						}
						case 3:
						{
							if (Direction == 2)
							{
								const GameValue AdjustedPositionY = IntMath::Subtract(PositionY, Height);

								if (AnimationLibraryLogic::ClassifyCollision(Runtime,
										PositionX,
										AdjustedPositionY,
										Width,
										1,
										ProbeStageCollisionSelection,
										IntMath::Subtract(ProbeStageCollisionSelection2, 20),
										20,
										2,
										Direction) < 3000)
								{
									if (Enabled != 0 && 0 != StageData)
									{
										const GameValue Bounds = DrawingContextLogic::BuildBounds(
											Runtime, PositionX, IntMath::Subtract(PositionY, Height), Width, 1);
										AnimationLibraryLogic::AdjustWorldPosition(Runtime,
											StageData,
											Bounds,
											DrawingContextLogic::BuildBounds(Runtime,
												ProbeStageCollisionSelection,
												IntMath::Subtract(ProbeStageCollisionSelection2, 20),
												20,
												1),
											Direction);
									}

									return IntMath::Add(ProbeStageCollisionEntry, 1000);
								}
							}

							break;
						}
						case 4:
						{
							if (Direction == 1 &&
								AnimationLibraryLogic::ClassifyCollision(Runtime,
									PositionX,
									PositionY,
									Width,
									Height,
									ProbeStageCollisionSelection,
									ProbeStageCollisionSelection2,
									20,
									2,
									Direction) < 3000)
							{
								if (Enabled != 0 && 0 != StageData)
								{
									const GameValue Bounds =
										DrawingContextLogic::BuildBounds(Runtime, PositionX, PositionY, Width, Height);
									AnimationLibraryLogic::AdjustWorldPosition(Runtime,
										StageData,
										Bounds,
										DrawingContextLogic::BuildBounds(Runtime,
											ProbeStageCollisionSelection,
											ProbeStageCollisionSelection2,
											20,
											1),
										Direction);
								}

								return IntMath::Add(ProbeStageCollisionEntry, 1000);
							}

							break;
						}
						case 5:
						{
							if ((Direction == 4 || Direction == 8) &&
								AnimationLibraryLogic::ClassifyCollision(Runtime,
									PositionX,
									PositionY,
									Width,
									Height,
									ProbeStageCollisionSelection,
									ProbeStageCollisionSelection2,
									20,
									20,
									Direction) == 1000)
							{
								if (Enabled != 0 && 0 != StageData)
								{
									const GameValue Bounds =
										DrawingContextLogic::BuildBounds(Runtime, PositionX, PositionY, Width, Height);
									AnimationLibraryLogic::AdjustWorldPosition(Runtime,
										StageData,
										Bounds,
										DrawingContextLogic::BuildBounds(Runtime,
											ProbeStageCollisionSelection,
											ProbeStageCollisionSelection2,
											20,
											20),
										Direction);
								}

								return IntMath::Add(ProbeStageCollisionEntry, 1000);
							}

							break;
						}
						case 6:
						{
							if (Direction == 8 &&
								AnimationLibraryLogic::ClassifyCollision(Runtime,
									PositionX,
									PositionY,
									Width,
									Height,
									ProbeStageCollisionSelection,
									ProbeStageCollisionSelection2,
									20,
									20,
									Direction) == 1000)
							{
								if (Enabled != 0 && 0 != StageData)
								{
									const GameValue Bounds =
										DrawingContextLogic::BuildBounds(Runtime, PositionX, PositionY, Width, Height);
									AnimationLibraryLogic::AdjustWorldPosition(Runtime,
										StageData,
										Bounds,
										DrawingContextLogic::BuildBounds(Runtime,
											ProbeStageCollisionSelection,
											ProbeStageCollisionSelection2,
											20,
											20),
										Direction);
								}

								return IntMath::Add(ProbeStageCollisionEntry, 1000);
							}

							break;
						}
						case 7:
						{
							if (Direction == 4 &&
								AnimationLibraryLogic::ClassifyCollision(Runtime,
									PositionX,
									PositionY,
									Width,
									Height,
									ProbeStageCollisionSelection,
									ProbeStageCollisionSelection2,
									20,
									20,
									Direction) == 1000)
							{
								if (Enabled != 0 && 0 != StageData)
								{
									const GameValue Bounds =
										DrawingContextLogic::BuildBounds(Runtime, PositionX, PositionY, Width, Height);
									AnimationLibraryLogic::AdjustWorldPosition(Runtime,
										StageData,
										Bounds,
										DrawingContextLogic::BuildBounds(Runtime,
											ProbeStageCollisionSelection,
											ProbeStageCollisionSelection2,
											20,
											20),
										Direction);
								}

								return IntMath::Add(ProbeStageCollisionEntry, 1000);
							}

							break;
						}
						case 8:
						{
							if (AnimationLibraryLogic::ClassifyCollision(Runtime,
									PositionX,
									PositionY,
									Width,
									Height,
									ProbeStageCollisionSelection,
									ProbeStageCollisionSelection2,
									20,
									20,
									Direction) == 1000)
							{
								return IntMath::Add(ProbeStageCollisionEntry, 1000);
							}

							break;
						}
						default:
						{
							break;
						}
					}
				}

				const int DirectionCode = int(Direction);

				if (DirectionCode == 1 || DirectionCode == 2)
				{
					const GameValue TileHeight2 =
						IntMath::Add(PositionX2, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth));
					PositionX2 = TileHeight2;

					if (TileHeight2 > IntMath::Add(PositionX, Width))
					{
						PositionX2 = IntMath::Add(PositionX, Width);
					}
				}
				else if (DirectionCode == 4 || DirectionCode == 8)
				{
					const GameValue TileHeight2 =
						IntMath::Subtract(PositionY2, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight));
					PositionY2 = TileHeight2;

					if (TileHeight2 < IntMath::Subtract(PositionY, Height))
					{
						PositionY2 = IntMath::Subtract(PositionY, Height);
					}
				}
			}

			switch (int(Direction))
			{
				case 1:
				{
					const GameValue TileHeight2 =
						IntMath::Subtract(PositionY2, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight));
					PositionY2 = TileHeight2;

					if (TileHeight2 < IntMath::Subtract(PositionY, Height))
					{
						PositionY2 = IntMath::Subtract(PositionY, Height);
					}

					PositionX2 = PositionX;
					break;
				}
				case 2:
				{
					const GameValue TileHeight2 =
						IntMath::Add(PositionY2, Runtime.Field(Self, FieldId::AnimationLibraryTileHeight));
					PositionY2 = TileHeight2;

					if (TileHeight2 > IntMath::Add(PositionY, Height))
					{
						PositionY2 = IntMath::Add(PositionY, Height);
					}

					PositionX2 = PositionX;
					break;
				}
				case 3:
				{
					const GameValue TileHeight2 =
						IntMath::Add(PositionX2, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth));
					PositionX2 = TileHeight2;

					if (TileHeight2 > IntMath::Add(PositionX, Width))
					{
						PositionX2 = IntMath::Add(PositionX, Width);
					}

					PositionY2 = PositionY;
					break;
				}
				case 4:
				{
					const GameValue TileHeight2 =
						IntMath::Subtract(PositionX2, Runtime.Field(Self, FieldId::AnimationLibraryTileWidth));
					PositionX2 = TileHeight2;

					if (TileHeight2 < IntMath::Subtract(PositionX, Width))
					{
						PositionX2 = IntMath::Subtract(PositionX, Width);
					}

					PositionY2 = PositionY;
					break;
				}
				default:
				{
					break;
				}
			}

			Index = IntMath::Add(Index, 1);
		}
		else
		{
			return 3000;
		}
	}

	if (Enabled != 0 && 0 != StageData)
	{
		const GameValue Bounds = DrawingContextLogic::BuildBounds(Runtime, PositionX, PositionY, Width, Height);
		AnimationLibraryLogic::AdjustWorldPosition(Runtime,
			StageData,
			Bounds,
			DrawingContextLogic::BuildBounds(
				Runtime, ProbeStageCollisionSelection, ProbeStageCollisionSelection2, 20, 20),
			Direction);
	}

	return IntMath::Add(ProbeStageCollisionSelection5, 1000);
}

GameValue AnimationLibraryLogic::ReadPoseBounds(Engine& Runtime, GameValue Self, GameValue StageData)
{
	Frame Scope(Runtime, Self, __FUNCTION__);

	const GameValue ReadPoseBoundsCells = Runtime.Array(Kind::ArrayOfInt, 4);
	const GameValue ModelIndex = Runtime.Field(StageData, FieldId::StageDataModelIndex);
	const GameValue PoseValueEntry = Runtime.At(Runtime.Field(StageData, FieldId::StageDataPoseValues), 0);
	const GameValue WorldX = Runtime.Field(StageData, FieldId::StageDataWorldX);
	const GameValue Matches = Runtime.Field(StageData, FieldId::StageDataFacing) != 1;
	const GameValue Index = 0;

	GameValue ReadPoseBoundsStep = 0;

	if (Matches == 0)
	{
		ReadPoseBoundsStep =
			Runtime.At(Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryPoseBounds), ModelIndex),
						   PoseValueEntry),
				0);
	}
	else
	{
		ReadPoseBoundsStep = IntMath::Subtract(0,
			Runtime.At(Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryPoseBounds), ModelIndex),
						   PoseValueEntry),
				2));
	}

	Runtime.SetAt(ReadPoseBoundsCells, Index, IntMath::Add(WorldX, ReadPoseBoundsStep));
	const GameValue WorldY = Runtime.Field(StageData, FieldId::StageDataWorldY);
	Runtime.SetAt(ReadPoseBoundsCells,
		1,
		IntMath::Subtract(WorldY,
			Runtime.At(Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryPoseBounds), ModelIndex),
						   PoseValueEntry),
				1)));
	const GameValue PoseBoundEntry = Runtime.At(
		Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryPoseBounds), ModelIndex), PoseValueEntry),
		2);
	Runtime.SetAt(ReadPoseBoundsCells,
		2,
		IntMath::Subtract(PoseBoundEntry,
			Runtime.At(Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryPoseBounds), ModelIndex),
						   PoseValueEntry),
				0)));
	const GameValue PoseBoundEntry2 = Runtime.At(
		Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryPoseBounds), ModelIndex), PoseValueEntry),
		3);
	Runtime.SetAt(ReadPoseBoundsCells,
		3,
		IntMath::Subtract(PoseBoundEntry2,
			Runtime.At(Runtime.At(Runtime.At(Runtime.Field(Self, FieldId::AnimationLibraryPoseBounds), ModelIndex),
						   PoseValueEntry),
				1)));
	return ReadPoseBoundsCells;
}
