#pragma once
#include "Engine.h"

class AnimationLibraryLogic
{
	public:
		static void AdjustWorldPosition(Engine& Runtime,
			GameValue StageData,
			GameValue AdjustWorldPositionData,
			GameValue InAdjustWorldPositionData,
			GameValue Direction);
		static bool CheckTerrain(Engine& Runtime,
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
			GameValue Height);
		static GameValue ClassifyCollision(Engine& Runtime,
			GameValue Left,
			GameValue Top,
			GameValue Width,
			GameValue Height,
			GameValue OtherLeft,
			GameValue OtherTop,
			GameValue OtherWidth,
			GameValue OtherHeight,
			GameValue Direction);
		static bool ContainsCoordinates(
			Engine& Runtime, GameValue PointX, GameValue PointY, GameValue ContainsCoordinatesData);
		static void Initialize(Engine& Runtime);
		static void InitializeAnimationLibrary(Engine& Runtime, GameValue Self);
		static GameValue ProbeActorCollision(Engine& Runtime,
			GameValue Self,
			GameValue StageData,
			GameValue StageData2,
			GameValue,
			GameValue,
			GameValue);
		static GameValue ProbeStageCollision(Engine& Runtime,
			GameValue Self,
			GameValue StageData,
			GameValue PositionX,
			GameValue PositionY,
			GameValue Width,
			GameValue Height,
			GameValue ProbeStageCollisionData,
			GameValue Direction,
			GameValue Enabled);
		static GameValue ReadPoseBounds(Engine& Runtime, GameValue Self, GameValue StageData);
};

class BattleActorLogic
{
	public:
		static void Initialize(Engine& Runtime);
		static void InitializeBattleActor(Engine& Runtime, GameValue Self);
		static void PushAction(Engine& Runtime, GameValue BattleActor, GameValue PushActionCode);
		static void ReadActorStats(
			Engine& Runtime, GameValue Self, GameValue ActorStats, GameValue Index, GameValue Index2, GameValue);
		static void SaveState(Engine& Runtime, GameValue BattleActor, GameValue);
		static void SetCoordinatePairs(Engine& Runtime,
			GameValue Coordinates,
			GameValue OriginX,
			GameValue OriginY,
			GameValue ExtentX,
			GameValue ExtentY);
		static void SetWorldPosition(Engine& Runtime, GameValue BattleActor, GameValue WorldX, GameValue WorldY);
};

class DrawingContextLogic
{
	public:
		static GameValue BuildBounds(
			Engine& Runtime, GameValue Width, GameValue Height, GameValue Index, GameValue Index2);
		static GameValue CharacterWidth(Engine& Runtime, GameValue Font);
		static GameValue DecimalPlace(Engine& Runtime, GameValue PlaceIndex);
		static GameValue DigitCount(Engine& Runtime, GameValue Number);
		static void DrawShape(
			Engine& Runtime, GameValue Left, GameValue Top, GameValue Width, GameValue Height, GameValue Canvas);
		static GameValue EncodeNumber(Engine& Runtime, GameValue Number, GameValue);
		static GameValue FindByte(Engine& Runtime, GameValue SearchByte, GameValue Bytes);
		static GameValue FindCharacter(Engine& Runtime, GameValue Character, GameValue Characters);
		static GameValue FindNumber(Engine& Runtime, GameValue SearchNumber, GameValue Values);
		static void Initialize(Engine& Runtime);
		static void InitializeDrawingContext(Engine& Runtime, GameValue Self);
		static GameValue IntegerSquareRoot(Engine& Runtime, GameValue Radicand);
		static bool Intersects(Engine& Runtime,
			GameValue Left,
			GameValue Top,
			GameValue Width,
			GameValue Height,
			GameValue OtherLeft,
			GameValue OtherTop,
			GameValue OtherWidth,
			GameValue OtherHeight);
		static GameValue LoadByteGroups(Engine& Runtime, GameValue Path);
		static GameValue LoadByteRows(Engine& Runtime, GameValue Path);
		static GameValue LoadByteTables(Engine& Runtime, GameValue Path);
		static GameValue LoadImageResource(Engine& Runtime, GameValue Path);
		static GameValue LoadIntegerRows(Engine& Runtime, GameValue Path);
		static GameValue LoadPackedImage(Engine& Runtime, GameValue Self, GameValue Path);
		static GameValue LoadTextRows(Engine& Runtime, GameValue Path);
		static GameValue MapChecksum(Engine& Runtime, GameValue MapChecksumData);
		static GameValue OpenResource(Engine& Runtime, GameValue Path);
		static GameValue PassThrough(Engine& Runtime, GameValue InputNumber);
		static void PushByteState(Engine& Runtime, GameValue History, GameValue State);
		static void PushState(Engine& Runtime, GameValue History, GameValue State);
		static GameValue RandomBelow(Engine& Runtime, GameValue Limit);
		static GameValue RandomRemainder(Engine& Runtime, GameValue Divisor);
		static GameValue ReadShortRows(Engine& Runtime, GameValue InputStream);
		static GameValue ReadShortTables(Engine& Runtime, GameValue InputStream);
		static void Render(Engine& Runtime,
			GameValue Canvas,
			GameValue SpriteImage,
			GameValue Left,
			GameValue Top,
			GameValue,
			GameValue Index,
			GameValue Width,
			GameValue Height,
			GameValue Transform,
			GameValue Anchor);
		static GameValue SaveChecksum(Engine& Runtime, GameValue SaveChecksumData);
		static GameValue ScaleSteps(Engine& Runtime, GameValue, GameValue);
		static GameValue Square(Engine& Runtime, GameValue Factor);
};

class EnemyActorLogic
{
	public:
		static void InitializeEnemyActor(Engine& Runtime, GameValue Self);
};

class GameAudioLogic
{
	public:
		static void ClosePlayer(Engine& Runtime, GameValue Object2, GameValue);
		static bool HasClass(Engine& Runtime, GameValue Text);
		static void Initialize(Engine& Runtime);
		static void InitializeGameAudio(Engine& Runtime, GameValue Self);
		static void Mute(Engine& Runtime, GameValue);
		static GameValue OpenPlayer(Engine& Runtime, GameValue Path, GameValue);
		static void RestoreVolume(Engine& Runtime, GameValue);
		static void SaveOptions(Engine& Runtime);
		static void SetTrackEnabled(Engine& Runtime, GameValue, GameValue Enabled);
		static void StartPlayer(
			Engine& Runtime, GameValue Object2, GameValue, GameValue, GameValue TrackIndex, GameValue);
		static GameValue TrackSetting(Engine& Runtime, GameValue);
};

class GameCanvasLogic
{
	public:
		static void ConfigureFont(Engine& Runtime, GameValue FontSize, GameValue Font);
		static void DrawActorPose(Engine& Runtime,
			GameValue Canvas,
			GameValue Actor,
			GameValue Atlases,
			GameValue Regions,
			GameValue Poses,
			GameValue Animations,
			GameValue CameraX,
			GameValue CameraY);
		static void DrawAdvanceHint(Engine& Runtime, GameValue Self);
		static void DrawAudioOptions(Engine& Runtime,
			GameValue Self,
			GameValue ImageRows,
			GameValue IncomingGameAudio,
			GameValue ModelFrames,
			GameValue ModelFrameGroups);
		static void DrawBattleHud(Engine& Runtime,
			GameValue Self,
			GameValue ImageRows,
			GameValue HeroStats,
			GameValue DrawBattleHudCode,
			GameValue DrawBattleHudData,
			GameValue ModelFrames,
			GameValue ModelFrameGroups);
		static void DrawBossList(Engine& Runtime,
			GameValue Self,
			GameValue ImageRows,
			GameValue StageData,
			GameValue ActivePageEntry,
			GameValue SourceActivePageEntry,
			GameValue HelpText,
			GameValue CursorX,
			GameValue CursorY,
			GameValue SelectedIndex,
			GameValue ModelFrames,
			GameValue ModelFrameGroups);
		static void DrawBossRoomGuide(Engine& Runtime,
			GameValue Self,
			GameValue ImageRows,
			GameValue StageData,
			GameValue DrawBossRoomGuideCode,
			GameValue Index,
			GameValue ModelFrames,
			GameValue ModelFrameGroups);
		static void DrawCenteredImage(Engine& Runtime, GameValue ImageRows, GameValue CenterX, GameValue CenterY);
		static void DrawClippedArea(Engine& Runtime,
			GameValue Self,
			GameValue InClipX,
			GameValue InClipY,
			GameValue Width,
			GameValue Height,
			GameValue Left,
			GameValue Top,
			GameValue Text,
			GameValue Anchor);
		static void DrawConsumablePrompt(Engine& Runtime,
			GameValue Self,
			GameValue ImageRows,
			GameValue ActivePageEntry,
			GameValue StageData,
			GameValue ItemOrder,
			GameValue SourceActivePageEntry,
			GameValue Inventory,
			GameValue MenuTextEntry,
			GameValue ModelFrames,
			GameValue ModelFrameGroups);
		static void DrawControlHelp(Engine& Runtime,
			GameValue Self,
			GameValue ImageRows,
			GameValue StageData,
			GameValue PageIndex,
			GameValue OffsetY,
			GameValue ModelFrames,
			GameValue ModelFrameGroups);
		static void DrawCredits(
			Engine& Runtime, GameValue Self, GameValue ImageRows, GameValue ModelFrames, GameValue ModelFrameGroups);
		static void DrawDigits(Engine& Runtime,
			GameValue Self,
			GameValue ImageRows,
			GameValue,
			GameValue Left,
			GameValue Top,
			GameValue Number,
			GameValue Digits,
			GameValue Spacing,
			GameValue Anchor,
			GameValue DrawDigitsData,
			GameValue InDrawDigitsData);
		static void DrawEnchantmentPanel(Engine& Runtime,
			GameValue Self,
			GameValue ImageRows,
			GameValue UpgradeRows,
			GameValue Configuration,
			GameValue MenuLayout,
			GameValue StageData,
			GameValue DialogEvents,
			GameValue ActivePageEntry,
			GameValue DialogState,
			GameValue SourceActivePageEntry,
			GameValue HeroStats,
			GameValue MenuTextEntry,
			GameValue ModelFrames,
			GameValue ModelFrameGroups);
		static void DrawEnding(Engine& Runtime, GameValue Self, GameValue PageIndex);
		static void DrawEquipmentOptions(Engine& Runtime,
			GameValue Self,
			GameValue ImageRows,
			GameValue Index,
			GameValue Column,
			GameValue Row,
			GameValue MenuLabels,
			GameValue ModelFrames,
			GameValue ModelFrameGroups);
		static void DrawExplorationMap(Engine& Runtime,
			GameValue Self,
			GameValue ImageRows,
			GameValue MapMode,
			GameValue StageData,
			GameValue InteractionData,
			GameValue InDrawExplorationMapData,
			GameValue InDrawExplorationMapData2,
			GameValue InDrawExplorationMapData3,
			GameValue ActorRoles,
			GameValue PositionX,
			GameValue PositionY,
			GameValue Index,
			GameValue Index2,
			GameValue ModelFrames,
			GameValue ModelFrameGroups);
		static void DrawGameOver(Engine& Runtime,
			GameValue Self,
			GameValue ImageRows,
			GameValue DialogState,
			GameValue ModelFrames,
			GameValue ModelFrameGroups);
		static void DrawHudParts(Engine& Runtime,
			GameValue Self,
			GameValue ImageRows,
			GameValue,
			GameValue,
			GameValue PositionX,
			GameValue PositionY,
			GameValue DrawHudPartsData,
			GameValue InDrawHudPartsData);
		static void DrawItemPanel(Engine& Runtime,
			GameValue Self,
			GameValue ImageRows,
			GameValue StageData,
			GameValue DialogState,
			GameValue Inventory,
			GameValue StatChanges,
			GameValue ActivePageEntry,
			GameValue SourceActivePageEntry,
			GameValue HeroStats,
			GameValue MenuTextEntry,
			GameValue ModelFrames,
			GameValue ModelFrameGroups);
		static void DrawOutlinedText(Engine& Runtime,
			GameValue Text,
			GameValue Left,
			GameValue Top,
			GameValue Anchor,
			GameValue Canvas,
			GameValue Font,
			GameValue InColor,
			GameValue OutlineColor);
		static void DrawOverwritePrompt(Engine& Runtime,
			GameValue Self,
			GameValue ActivePageEntry,
			GameValue SlotIndex,
			GameValue StageData,
			GameValue ImageRows,
			GameValue ModelFrames,
			GameValue ModelFrameGroups);
		static void DrawPauseMenu(Engine& Runtime,
			GameValue Self,
			GameValue ImageRows,
			GameValue StageData,
			GameValue PauseChoices,
			GameValue ActivePageEntry,
			GameValue ModelFrames,
			GameValue ModelFrameGroups);
		static void DrawPlayTimeRewards(Engine& Runtime,
			GameValue Self,
			GameValue ImageRows,
			GameValue StageData,
			GameValue MenuSpacing,
			GameValue ActivePageEntry,
			GameValue MenuTextEntry,
			GameValue ModelFrames,
			GameValue ModelFrameGroups);
		static void DrawProgressBar(Engine& Runtime,
			GameValue Self,
			GameValue Left,
			GameValue Top,
			GameValue Width,
			GameValue,
			GameValue Height,
			GameValue Current,
			GameValue Maximum,
			GameValue Color);
		static void DrawRectangle(
			Engine& Runtime, GameValue X, GameValue Y, GameValue Width, GameValue Height, GameValue Color);
		static void DrawScoreDialog(Engine& Runtime,
			GameValue Self,
			GameValue Score,
			GameValue Configuration,
			GameValue Text,
			GameValue Enabled,
			GameValue Font,
			GameValue ImageRows,
			GameValue ModelFrames,
			GameValue ModelFrameGroups);
		static void DrawScreenOverlay(Engine& Runtime,
			GameValue Color,
			GameValue Alpha,
			GameValue,
			GameValue,
			GameValue,
			GameValue,
			GameValue DrawContext);
		static void DrawSellDialog(Engine& Runtime,
			GameValue Self,
			GameValue ImageRows,
			GameValue StageData,
			GameValue DialogState,
			GameValue Inventory,
			GameValue ItemChanges,
			GameValue EquipmentMenuOrder,
			GameValue UpgradeRows,
			GameValue ActivePageEntry,
			GameValue SourceActivePageEntry,
			GameValue HeroStats,
			GameValue MenuTextEntry,
			GameValue ModelFrames,
			GameValue ModelFrameGroups);
		static void DrawSpriteParts(Engine& Runtime,
			GameValue Self,
			GameValue Sheets,
			GameValue Parts,
			GameValue ActorX,
			GameValue ActorY,
			GameValue Regions,
			GameValue TransformMode,
			GameValue CameraX,
			GameValue CameraY,
			GameValue,
			GameValue Top,
			GameValue,
			GameValue Height);
		static void DrawString(Engine& Runtime,
			GameValue Self,
			GameValue Text,
			GameValue Left,
			GameValue Top,
			GameValue Anchor,
			GameValue Color,
			GameValue Font);
		static void DrawTileLayer(Engine& Runtime,
			GameValue LayerCells,
			GameValue TileSheets,
			GameValue CameraX,
			GameValue CameraY,
			GameValue TileRegions,
			GameValue DrawContext,
			GameValue,
			GameValue,
			GameValue,
			GameValue);
		static void DrawTrainingAreas(Engine& Runtime,
			GameValue Self,
			GameValue StageData,
			GameValue InventoryObject,
			GameValue DrawTrainingAreasCode,
			GameValue DrawTrainingAreasData,
			GameValue Index,
			GameValue MapObjects,
			GameValue MenuText,
			GameValue ImageRows,
			GameValue ModelFrames,
			GameValue ModelFrameGroups);
		static void DrawUnlockConditions(Engine& Runtime,
			GameValue Self,
			GameValue ImageRows,
			GameValue StageData,
			GameValue MenuLayout,
			GameValue DialogEvents,
			GameValue ActivePageEntry,
			GameValue HeroStats,
			GameValue MenuTextEntry,
			GameValue ModelFrames,
			GameValue ModelFrameGroups);
		static void DrawWeaponDetails(Engine& Runtime,
			GameValue Self,
			GameValue ImageRows,
			GameValue ActivePageEntry,
			GameValue DialogState,
			GameValue StageData,
			GameValue UpgradeRows,
			GameValue Configuration,
			GameValue EquipmentOrder,
			GameValue SourceActivePageEntry,
			GameValue HeroStats,
			GameValue MenuTextEntry,
			GameValue ModelFrames,
			GameValue ModelFrameGroups);
		static void FillRectangle(
			Engine& Runtime, GameValue X, GameValue Y, GameValue Width, GameValue Height, GameValue Color);
		static GameValue FormatTimePart(Engine& Runtime, GameValue TimePart);
		static void HandleExternalText(Engine& Runtime, GameValue Self, GameValue InputText);
		static void HideNotify(Engine& Runtime, GameValue Self);
		static void InitializeGameCanvas(Engine& Runtime, GameValue Self, GameValue SlayerApp);
		static void KeyPressed(Engine& Runtime, GameValue Self, GameValue Key);
		static void KeyReleased(Engine& Runtime, GameValue Self, GameValue Key);
		static void LayoutMenuText(Engine& Runtime, GameValue Self);
		static GameValue LookupColor(Engine& Runtime, GameValue PaletteIndex);
		static void Paint(Engine& Runtime, GameValue Self, GameValue Canvas);
		static void Render(Engine& Runtime,
			GameValue Canvas,
			GameValue Text,
			GameValue Color,
			GameValue Left,
			GameValue Top,
			GameValue LineStep,
			GameValue MaxWidth,
			GameValue Font,
			GameValue Bottom = CanvasSize::Height);
		static void RequestExit(Engine& Runtime, GameValue Self);
		static void Run(Engine& Runtime, GameValue Canvas);
		static void ShowNotify(Engine& Runtime, GameValue Self);
		static GameValue SplitTime(Engine& Runtime, GameValue Self, GameValue TotalSeconds);
};

class GameSessionLogic
{
	public:
		static void AdvanceObjectAnimation(Engine& Runtime, GameValue Self, GameValue StageData);
		static void ApplyAttackReaction(
			Engine& Runtime, GameValue Self, GameValue BattleActor, GameValue BattleActor2, GameValue ReactionIndex);
		static void ApplyHeroStats(Engine& Runtime, GameValue Self, GameValue HeroStats, GameValue ExperienceGain);
		static void ApplyReward(Engine& Runtime, GameValue Self);
		static void BeginScreenTransition(Engine& Runtime, GameValue Self);
		static void BindActorModel(Engine& Runtime,
			GameValue Self,
			GameValue Index,
			GameValue BattleActor,
			GameValue Index2,
			GameValue ModelIndex);
		static GameValue BuildAttackStats(Engine& Runtime, GameValue Self, GameValue AttackIndex);
		static void BuildEquipmentOrder(Engine& Runtime, GameValue Self);
		static GameValue CalculateLevelGrowth(
			Engine& Runtime, GameValue BaseAmount, GameValue LinearGrowth, GameValue SquareDivisor, GameValue Level);
		static bool CheckActorMovement(
			Engine& Runtime, GameValue Self, GameValue BattleActor, GameValue DeltaX, GameValue DeltaY);
		static void CheckHeroStatus(Engine& Runtime, GameValue Self);
		static GameValue ChooseWeightedIndex(Engine& Runtime, GameValue ChooseWeightedIndexData);
		static GameValue ClampActorPosition(Engine& Runtime, GameValue BattleActor);
		static GameValue ClampShort(
			Engine& Runtime, GameValue Current, GameValue Delta, GameValue Minimum, GameValue Maximum);
		static void ClearKeys(Engine& Runtime, GameValue Self);
		static void ClearObjectRow(Engine& Runtime, GameValue Self, GameValue Index);
		static void ClearOverlay(Engine& Runtime, GameValue Self);
		static GameValue CompletionPercentage(Engine& Runtime, GameValue Self);
		static GameValue ComputeMovement(Engine& Runtime, GameValue Index, GameValue Index2, GameValue Ticks);
		static void ConfigureEnemy(Engine& Runtime,
			GameValue Self,
			GameValue EnemyActor,
			GameValue EnemyIndex,
			GameValue SpawnX,
			GameValue SpawnY);
		static void ConfigureMapObject(Engine& Runtime, GameValue Self);
		static void ConfigureStageMarker(Engine& Runtime, GameValue Self);
		static void ConfigureStageObject(Engine& Runtime,
			GameValue Self,
			GameValue StageData,
			GameValue Slot,
			GameValue GroupIndex,
			GameValue OffsetX,
			GameValue OffsetY,
			GameValue Facing,
			GameValue ModelIndex,
			GameValue PlaybackMode,
			GameValue LoopCount,
			GameValue,
			GameValue FrameStep,
			GameValue LastFrameDuration);
		static GameValue CountProgressFlags(Engine& Runtime, GameValue Self);
		static GameValue CreateBattleActor(
			Engine& Runtime, GameValue Self, GameValue ActorIndex, GameValue BattleActorData);
		static GameValue CreateBattleActor2(
			Engine& Runtime, GameValue Self, GameValue ActorIndex, GameValue BattleActor2Data);
		static void CreateEffectObject(Engine& Runtime, GameValue Self, GameValue EffectIndex);
		static GameValue CreateStageActor(Engine& Runtime,
			GameValue Self,
			GameValue ActorIndex,
			GameValue StageActorCode,
			GameValue SpawnX,
			GameValue SpawnY,
			GameValue,
			GameValue,
			GameValue,
			GameValue,
			GameValue);
		static GameValue CreateStageData(Engine& Runtime,
			GameValue Self,
			GameValue ModelIndex,
			GameValue SpawnX,
			GameValue SpawnY,
			GameValue InitialAction,
			GameValue InitialActionMode,
			GameValue AnimationSlots);
		static void CreateStageObjects(Engine& Runtime, GameValue Self);
		static void DrawBattleActor(Engine& Runtime, GameValue Self, GameValue BattleActor);
		static void DrawObjectParts(
			Engine& Runtime, GameValue Self, GameValue ItemRowEntry, GameValue OffsetX, GameValue OffsetY);
		static void DrawStage(Engine& Runtime, GameValue Self);
		static void DrawStageLayers(Engine& Runtime, GameValue Self);
		static void DrawTimedOverlay(Engine& Runtime, GameValue Self);
		static GameValue EnchantmentValue(
			Engine& Runtime, GameValue Self, GameValue PropertyIndex, GameValue Level, GameValue Index);
		static void EquipItem(Engine& Runtime, GameValue Self, GameValue ItemIndex);
		static GameValue ExperienceForNextLevel(Engine& Runtime, GameValue Level);
		static GameValue FindHealingItem(Engine& Runtime, GameValue Self);
		static GameValue FindIntersection(
			Engine& Runtime, GameValue Left, GameValue Top, GameValue Right, GameValue Bottom);
		static GameValue FindManaItem(Engine& Runtime, GameValue Self);
		static void GrantBonus(Engine& Runtime, GameValue Self, GameValue Index);
		static void HandleDialogInput(Engine& Runtime, GameValue Self, GameValue HandleDialogInputData);
		static void HandleMap(Engine& Runtime, GameValue Self);
		static void HandleMenuKeys(Engine& Runtime, GameValue Self);
		static void HandleRewardInput(
			Engine& Runtime, GameValue Self, GameValue HandleRewardInputData, GameValue KeyCode);
		static void HandleScoreInput(
			Engine& Runtime, GameValue Self, GameValue KeyCode, GameValue HandleScoreInputCode, GameValue Selection);
		static void HandleStageInput(Engine& Runtime, GameValue Self);
		static GameValue HeroMotionValue(Engine& Runtime, GameValue Self);
		static void Initialize(Engine& Runtime);
		static void InitializeCounters(Engine& Runtime, GameValue Self, GameValue Configuration);
		static void InitializeGameSession(Engine& Runtime, GameValue Self, GameValue GameCanvas);
		static GameValue InsertByte(Engine& Runtime,
			GameValue Self,
			GameValue ItemChanges,
			GameValue InsertIndex,
			GameValue Number,
			GameValue Capacity);
		static GameValue InsertionSlot(Engine& Runtime, GameValue Self, GameValue Index, GameValue ItemIndex);
		static GameValue InsertNumber(Engine& Runtime,
			GameValue Self,
			GameValue EventValues,
			GameValue InsertIndex,
			GameValue Number,
			GameValue Capacity);
		static GameValue IntersectionBounds(Engine& Runtime,
			GameValue Left,
			GameValue Top,
			GameValue Width,
			GameValue Height,
			GameValue OtherLeft,
			GameValue OtherTop,
			GameValue OtherWidth,
			GameValue OtherHeight);
		static GameValue IsEnemyInRange(
			Engine& Runtime, GameValue BattleActor, GameValue EnemyActor, GameValue EnemySetup, GameValue);
		static GameValue IsHeld(Engine& Runtime, GameValue Self, GameValue KeyCode);
		static GameValue ItemValue(
			Engine& Runtime, GameValue Self, GameValue InDrawItemPanelDataEntry, GameValue Index);
		static GameValue KeyIndex(Engine& Runtime, GameValue KeyCode);
		static void LoadActorActions(Engine& Runtime, GameValue Self, GameValue Index);
		static void LoadAnimationTables(Engine& Runtime, GameValue Self, GameValue Index);
		static void LoadArrowData(Engine& Runtime, GameValue Self);
		static void LoadConfiguration(Engine& Runtime, GameValue Self);
		static void LoadEnemies(Engine& Runtime, GameValue Self);
		static void LoadGame(Engine& Runtime, GameValue Self);
		static void LoadMap(Engine& Runtime, GameValue Self, GameValue MapIndex);
		static void LoadObjectImages(Engine& Runtime, GameValue Self, GameValue Index);
		static void LoadObjectTables(Engine& Runtime, GameValue Self);
		static void LoadPackedRoleImages(Engine& Runtime, GameValue Self, GameValue Index);
		static void LoadRoleImages(Engine& Runtime, GameValue Self, GameValue Index);
		static void LoadStageModel(Engine& Runtime, GameValue Self, GameValue ModelIndex);
		static void LoadStageResources(Engine& Runtime, GameValue Self);
		static void MoveBattleActor(Engine& Runtime, GameValue BattleActor, GameValue DeltaX, GameValue DeltaY);
		static void MoveStageObject(Engine& Runtime,
			GameValue Self,
			GameValue StageData,
			GameValue DeltaX,
			GameValue DeltaY,
			GameValue Index,
			GameValue Index2);
		static void NavigateMenu(Engine& Runtime, GameValue Self);
		static void OpenMenuPage(Engine& Runtime, GameValue Self);
		static void OpenStageMenu(Engine& Runtime, GameValue Self);
		static GameValue PackSaveValues(
			Engine& Runtime, GameValue PackSaveValuesData, GameValue StartIndex, GameValue Count);
		static void Paint(Engine& Runtime, GameValue Self);
		static void PauseForHiddenCanvas(Engine& Runtime, GameValue Self);
		static void PlayMusic(Engine& Runtime, GameValue Self, GameValue Index, GameValue TrackIndex);
		static void PrepareStageObjects(Engine& Runtime, GameValue Self);
		static void PressKey(Engine& Runtime, GameValue Session, GameValue KeyCode);
		static GameValue ProbeTerrain(
			Engine& Runtime, GameValue Self, GameValue BattleActor, GameValue Direction, GameValue);
		static void ProcessInput(Engine& Runtime, GameValue Self);
		static void ProcessMenuSelection(Engine& Runtime, GameValue Self);
		static void ProcessReward(Engine& Runtime, GameValue Self);
		static GameValue ProgressScore(Engine& Runtime, GameValue Self);
		static GameValue ProgressThreshold(Engine& Runtime, GameValue Self);
		static GameValue RandomPointInBounds(Engine& Runtime, GameValue Bounds);
		static GameValue ReadByteGroups(
			Engine& Runtime, GameValue Buffer, GameValue Offset, GameValue Groups, GameValue Column);
		static GameValue ReadByteTableRange(Engine& Runtime, GameValue Buffer, GameValue Offset, GameValue Table);
		static GameValue ReadByteTables(Engine& Runtime, GameValue Buffer, GameValue Offset, GameValue Tables);
		static void ReleaseKey(Engine& Runtime, GameValue Self);
		static void ReleaseMusicPlayers(Engine& Runtime, GameValue Self);
		static void ReleaseRoleImages(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue ReorderInventory(Engine& Runtime,
			GameValue Self,
			GameValue EquipmentOrder,
			GameValue UpgradeRows,
			GameValue SourceIndex,
			GameValue DestinationIndex);
		static void ResetEnemyStats(
			Engine& Runtime, GameValue Self, GameValue EnemyActor, GameValue EnemyIndex, GameValue);
		static void ResetMenus(Engine& Runtime, GameValue Self);
		static void ResetViewCounters(Engine& Runtime, GameValue Self);
		static GameValue ResolveActorAttack(Engine& Runtime,
			GameValue Self,
			GameValue Attacker,
			GameValue Defender,
			GameValue SourceModel,
			GameValue TargetModel,
			GameValue AttackX,
			GameValue AttackY,
			GameValue AttackWidth,
			GameValue AttackHeight,
			GameValue Reaction);
		static void ResolveActorAttack(
			Engine& Runtime, GameValue Self, GameValue AttackIndex, GameValue Attacker, GameValue Target);
		static GameValue ResolveAttackContact(Engine& Runtime,
			GameValue Self,
			GameValue Target,
			GameValue AttackX,
			GameValue AttackY,
			GameValue AttackWidth,
			GameValue AttackHeight,
			GameValue AttackPower,
			GameValue Reaction,
			GameValue SkillPercent,
			GameValue SourceModel);
		static GameValue ResolveHorizontalMotion(Engine& Runtime, GameValue Self, GameValue BattleActor);
		static GameValue ResolveVerticalMotion(Engine& Runtime, GameValue Self, GameValue BattleActor);
		static void ResumeCanvas(Engine& Runtime, GameValue Self);
		static void ResumeMusic(Engine& Runtime, GameValue Self);
		static bool RunActorScript(Engine& Runtime, GameValue Self, GameValue Actor, GameValue Target);
		static void SaveGame(Engine& Runtime, GameValue Self);
		static void SaveProgress(Engine& Runtime, GameValue Self);
		static GameValue ScaleByColor(Engine& Runtime, GameValue Self, GameValue Index, GameValue Color);
		static GameValue SellPrice(
			Engine& Runtime, GameValue Self, GameValue ItemCategory, GameValue PriceIndex, GameValue Quantity);
		static void SetActorState(Engine& Runtime, GameValue Actor, GameValue ActionIndex, GameValue ScriptOffset);
		static void SetCameraBounds(
			Engine& Runtime, GameValue Self, GameValue, GameValue WorldX, GameValue WorldY, GameValue);
		static void SetKeyState(Engine& Runtime, GameValue Self, GameValue KeyCode, GameValue Pressed);
		static void SetObjectAction(
			Engine& Runtime, GameValue Self, GameValue StageData, GameValue NextAction, GameValue ActionMode);
		static void SetStageCounter(Engine& Runtime, GameValue Self, GameValue CounterIndex, GameValue Count);
		static void SetStageCounters(Engine& Runtime,
			GameValue Self,
			GameValue Enabled,
			GameValue CounterIndex,
			GameValue,
			GameValue FirstCount,
			GameValue SecondCount);
		static void SetTransition(
			Engine& Runtime, GameValue Self, GameValue Transition, GameValue Phase, GameValue Ticks);
		static void SpawnActorEffect(Engine& Runtime,
			GameValue Self,
			GameValue BattleActor,
			GameValue EffectIndex,
			GameValue OffsetX,
			GameValue OffsetY,
			GameValue Direction);
		static void SpawnActorTrail(Engine& Runtime,
			GameValue Self,
			GameValue BattleActor,
			GameValue Index,
			GameValue OffsetX,
			GameValue OffsetY);
		static void SpawnEnemyGroup(
			Engine& Runtime, GameValue Self, GameValue Index, GameValue GroupIndex, GameValue SpawnX, GameValue SpawnY);
		static void SpawnStageEffect(Engine& Runtime,
			GameValue Self,
			GameValue EffectIndex,
			GameValue WorldX,
			GameValue WorldY,
			GameValue Direction);
		static GameValue StageGroup(Engine& Runtime, GameValue Index);
		static GameValue StageVariant(Engine& Runtime, GameValue StageIndex);
		static void StartGame(Engine& Runtime, GameValue Self);
		static void StopMusic(Engine& Runtime, GameValue Self);
		static bool TickOverlay(Engine& Runtime, GameValue Self);
		static GameValue TierBonus(Engine& Runtime, GameValue Index);
		static GameValue TierPercent(Engine& Runtime, GameValue Index);
		static void TriggerEvent(Engine& Runtime, GameValue Self, GameValue Index);
		static void TriggerItemEvent(Engine& Runtime, GameValue Self, GameValue ItemIndex);
		static GameValue UnlockPercentage(Engine& Runtime, GameValue Self);
		static void UpdateActorAnimation(Engine& Runtime, GameValue Self, GameValue Actor);
		static void UpdateActorCounters(Engine& Runtime, GameValue Self, GameValue BattleActor, GameValue ElapsedTicks);
		static void UpdateActorList(Engine& Runtime, GameValue Self, GameValue BattleActorList);
		static void UpdateAnimationGroup(Engine& Runtime,
			GameValue Self,
			GameValue Playback,
			GameValue GroupIndex,
			GameValue OffsetX,
			GameValue OffsetY,
			GameValue Facing,
			GameValue ModelIndex,
			GameValue PlaybackMode,
			GameValue LoopCount,
			GameValue OverrideFrame,
			GameValue FrameStep,
			GameValue LastFrameDuration);
		static void UpdateBattleActor(Engine& Runtime, GameValue Self, GameValue BattleActor);
		static void UpdateBattleMotion(Engine& Runtime, GameValue Self, GameValue BattleActor);
		static void UpdateCamera(Engine& Runtime, GameValue Self, GameValue Index);
		static void UpdateCameraMode(Engine& Runtime, GameValue Self);
		static void UpdateDialog(Engine& Runtime, GameValue Self);
		static void UpdateEnemyAction(Engine& Runtime, GameValue Self, GameValue Enemy);
		static void UpdateEnemyGroup(Engine& Runtime, GameValue Self, GameValue EnemyActor);
		static void UpdateHero(Engine& Runtime, GameValue Self);
		static void UpdateHeroAction(Engine& Runtime, GameValue Self);
		static void UpdateInventoryOrder(Engine& Runtime, GameValue Self, GameValue Index, GameValue Index2, GameValue);
		static void UpdateMovingObjects(Engine& Runtime, GameValue Self);
		static void UpdateObjectSequence(Engine& Runtime, GameValue Self, GameValue Sequence, GameValue StageObject);
		static void UpdateSession(Engine& Runtime, GameValue Self);
		static void UpdateStageEvents(Engine& Runtime, GameValue Self);
		static void UpdateStageObject(Engine& Runtime, GameValue Self, GameValue StageObject);
		static void UpdateStageObjects(Engine& Runtime, GameValue Self);
		static void UseItem(Engine& Runtime, GameValue Self, GameValue Index);
		static GameValue WriteByteGroups(
			Engine& Runtime, GameValue Buffer, GameValue Offset, GameValue Groups, GameValue Column);
		static GameValue WriteByteRows(Engine& Runtime, GameValue Buffer, GameValue Offset, GameValue Rows);
		static GameValue WriteGroupColumnThree(Engine& Runtime, GameValue Buffer, GameValue Offset, GameValue Groups);
		static GameValue WriteSlotValues(
			Engine& Runtime, GameValue Buffer, GameValue Offset, GameValue Table, GameValue Count);

	protected:
		// Resolve a confirmed hit inside the active combat frame.
		static void ApplyContactDamage(Engine& Runtime,
			GameValue Self,
			GameValue Target,
			GameValue AttackPower,
			GameValue Reaction,
			GameValue SkillPercent,
			GameValue SourceModel);

		// Offline grants keep the enclosing frame alive.
		static void GrantRewardLevels(Engine& Runtime, GameValue Self, GameValue Hero, GameValue Level, bool Enhanced);
		static void GrantStageEquipment(Engine& Runtime, GameValue Self);

		// Session modes run inside the current update or paint frame.
		static void AdvanceHeroPose(Engine& Runtime, GameValue Self);
		static void LoadMenuActors(Engine& Runtime, GameValue Self);
		static void LoadStageActors(Engine& Runtime, GameValue Self);
		static void PaintActiveStage(Engine& Runtime, GameValue Self);
		static void PaintAnimationScene(Engine& Runtime, GameValue Self);
		static void PaintDialogScene(Engine& Runtime, GameValue Self);
		static void PaintMenuScreen(Engine& Runtime, GameValue Self);
		static void PaintStageMap(Engine& Runtime, GameValue Self);
		static void PaintStageMessage(Engine& Runtime, GameValue Self);
		static void PaintTrainingStage(Engine& Runtime, GameValue Self);
		static void PrepareDialogScene(Engine& Runtime, GameValue Self);
		static void PrepareStageEntry(Engine& Runtime, GameValue Self);
		static void PrepareStageImages(Engine& Runtime, GameValue Self);
		static void ReadSessionStores(Engine& Runtime, GameValue Self);
		static void ResolveHeroAttacks(Engine& Runtime, GameValue Self, GameValue Hero, bool IncludeMagic);
		static void ResolveHeroTarget(
			Engine& Runtime, GameValue Self, GameValue Hero, GameValue Enemy, bool IncludeMagic);
		static void RestoreStageActors(Engine& Runtime, GameValue Self);
		static void RestoreStageResources(Engine& Runtime, GameValue Self);
		static void TickActiveStage(Engine& Runtime, GameValue Self);
		static void TickMenuScreen(Engine& Runtime, GameValue Self);
		static void TickTrainingStage(Engine& Runtime, GameValue Self);
};

class GameStorageLogic
{
	public:
		static bool CheckRecord(Engine& Runtime, GameValue InputText, GameValue SecondaryText);
		static GameValue GetInstance(Engine& Runtime);
		static void InitializeGameStorage(Engine& Runtime, GameValue Self);
};

class HeroStatsLogic
{
	public:
		static void Initialize(Engine& Runtime);
		static void InitializeHeroStats(Engine& Runtime, GameValue Self);
};

class OfflineClientLogic
{
	public:
		static void InitializeOfflineClient(Engine& Runtime, GameValue Self);
		static GameValue UnavailableFifthValue(Engine& Runtime,
			GameValue Self,
			GameValue,
			GameValue,
			GameValue,
			GameValue,
			GameValue,
			GameValue,
			GameValue);
		static GameValue UnavailableFirstValue(
			Engine& Runtime, GameValue Self, GameValue, GameValue, GameValue, GameValue, GameValue, GameValue);
		static GameValue UnavailableFourthValue(Engine& Runtime,
			GameValue Self,
			GameValue,
			GameValue,
			GameValue,
			GameValue,
			GameValue,
			GameValue,
			GameValue);
		static GameValue UnavailableLabel(Engine& Runtime, GameValue Self, GameValue);
		static GameValue UnavailableSecondValue(Engine& Runtime,
			GameValue Self,
			GameValue,
			GameValue,
			GameValue,
			GameValue,
			GameValue,
			GameValue,
			GameValue);
		static GameValue UnavailableText(Engine& Runtime, GameValue Self, GameValue InputText);
		static GameValue UnavailableThirdValue(Engine& Runtime,
			GameValue Self,
			GameValue,
			GameValue,
			GameValue,
			GameValue,
			GameValue,
			GameValue,
			GameValue);
		static GameValue UnavailableValue(Engine& Runtime, GameValue, GameValue);
};

class OfflineConnectionLogic
{
	public:
		static void Close(Engine& Runtime, GameValue Self);
		static void InitializeOfflineConnection(Engine& Runtime, GameValue Self);
		static GameValue NewMessage(Engine& Runtime, GameValue Self, GameValue InputText);
		static GameValue NewMessage2(Engine& Runtime, GameValue Self, GameValue InputText, GameValue SecondaryText);
		static GameValue NumberOfSegments(Engine& Runtime, GameValue Self, GameValue);
		static GameValue Receive(Engine& Runtime, GameValue Self);
		static void Send(Engine& Runtime, GameValue Self, GameValue);
		static void SetMessageListener(Engine& Runtime, GameValue Self, GameValue);
		static GameValue ToString(Engine& Runtime, GameValue Self);
};

class OfflineMessageLogic
{
	public:
		static GameValue GetAddress(Engine& Runtime, GameValue Self);
		static GameValue GetPayloadData(Engine& Runtime, GameValue Self);
		static GameValue GetPayloadText(Engine& Runtime, GameValue Self);
		static GameValue GetTimestamp(Engine& Runtime, GameValue Self);
		static void InitializeOfflineMessage(Engine& Runtime, GameValue Self);
		static void SetAddress(Engine& Runtime, GameValue Self, GameValue InputText);
		static void SetPayloadData(Engine& Runtime, GameValue Self, GameValue);
		static void SetPayloadText(Engine& Runtime, GameValue Self, GameValue InputText);
		static GameValue ToString(Engine& Runtime, GameValue Self);
};

class OfflineRequestLogic
{
	public:
		static void BindApplication(Engine& Runtime, GameValue Self, GameValue Application);
		static void Initialize(Engine& Runtime);
		static void InitializeOfflineRequest(Engine& Runtime, GameValue Self, GameValue Application);
		static GameValue RequestState(Engine& Runtime);
		static void ResetRequest(Engine& Runtime, GameValue Self);
		static GameValue UnavailableAlternateRange(Engine& Runtime, GameValue Self, GameValue, GameValue);
		static GameValue UnavailableBytes(Engine& Runtime, GameValue);
		static GameValue UnavailableFieldB(Engine& Runtime);
		static GameValue UnavailableFieldC(Engine& Runtime);
		static GameValue UnavailableFieldD(Engine& Runtime);
		static GameValue UnavailableFieldE(Engine& Runtime);
		static GameValue UnavailableList(Engine& Runtime);
		static GameValue UnavailableName(Engine& Runtime);
		static GameValue UnavailablePage(Engine& Runtime, GameValue);
		static GameValue UnavailablePageText(Engine& Runtime, GameValue, GameValue InputText);
		static GameValue UnavailableRange(Engine& Runtime, GameValue Self, GameValue, GameValue);
		static GameValue UnavailableStatus(Engine& Runtime, GameValue InputText);
		static GameValue UnavailableText(Engine& Runtime, GameValue InputText);
		static GameValue UnavailableTextPair(Engine& Runtime, GameValue InputText, GameValue SecondaryText);
};

class ProgressDataLogic
{
	public:
		static void InitializeProgressData(Engine& Runtime, GameValue Self);
};

class RecordStorageLogic
{
	public:
		static GameValue AccessRecord(Engine& Runtime,
			GameValue Self,
			GameValue RecordIndex,
			GameValue AccessRecordData,
			GameValue Offset,
			GameValue Length,
			GameValue AccessMode);
		static void Append(Engine& Runtime, GameValue Self, GameValue AppendData, GameValue, GameValue RecordSize);
		static void Close(Engine& Runtime, GameValue Self);
		static GameValue Count(Engine& Runtime, GameValue Self);
		static void DeleteStore(Engine& Runtime, GameValue Self);
		static void InitializeRecordStorage(Engine& Runtime, GameValue Self, GameValue Text);
		static GameValue Read(Engine& Runtime, GameValue Self, GameValue);
		static void Write(
			Engine& Runtime, GameValue Self, GameValue, GameValue WriteData, GameValue, GameValue RecordSize);
};

class SessionResourcesLogic
{
	public:
		static void InitializeSessionResources(Engine& Runtime, GameValue Self);
};

class SessionTablesLogic
{
	public:
		static void InitializeSessionTables(Engine& Runtime, GameValue Self);
};

class SlayerAppLogic
{
	public:
		static void DestroyApp(Engine& Runtime, GameValue Self, GameValue);
		static void Initialize(Engine& Runtime);
		static void InitializeSlayerApp(Engine& Runtime, GameValue Self);
		static void PauseApp(Engine& Runtime, GameValue Self);
		static void StartApp(Engine& Runtime, GameValue Self);
};

class StageDataLogic
{
	public:
		static void InitializeStageData(Engine& Runtime, GameValue Self);
};

class DataCodecLogic
{
	public:
		static GameValue CreateString(Engine& Runtime, GameValue Self, GameValue Text);
		static GameValue ExpandWords(Engine& Runtime, GameValue Self, GameValue ExpandWordsData);
		static void InitializeDataCodec(Engine& Runtime, GameValue Self);
		static GameValue InvertWord(Engine& Runtime, GameValue Word);
		static GameValue MultiplyWords(Engine& Runtime, GameValue LeftWord, GameValue RightWord);
		static GameValue PadBlocks(Engine& Runtime, GameValue PadBlocksData, GameValue BitLength);
		static GameValue ParseHex(Engine& Runtime, GameValue ParseHexData);
		static GameValue PrepareBytes(Engine& Runtime, GameValue Self, GameValue Text);
		static GameValue ProcessBlocks(
			Engine& Runtime, GameValue Self, GameValue PreparedBytes, GameValue InProcessBlocksData, GameValue);
		static GameValue ReadBigEndianWord(Engine& Runtime, GameValue ReadBigEndianWordData, GameValue Index);
		static void WriteInteger(Engine& Runtime, GameValue Number, GameValue WriteIntegerData, GameValue Index);
};

class HexCodecLogic
{
	public:
		static GameValue FirstRound(Engine& Runtime,
			GameValue Self,
			GameValue LeftWord,
			GameValue RightWord,
			GameValue StateWord,
			GameValue NextWord,
			GameValue BlockWord,
			GameValue Shift,
			GameValue RoundConstant);
		static GameValue FormatDigest(Engine& Runtime, GameValue Self, GameValue Text);
		static GameValue FormatWord(Engine& Runtime, GameValue Self, GameValue Word);
		static GameValue FourthRound(Engine& Runtime,
			GameValue Self,
			GameValue LeftWord,
			GameValue RightWord,
			GameValue StateWord,
			GameValue NextWord,
			GameValue BlockWord,
			GameValue Shift,
			GameValue RoundConstant);
		static void InitializeHexCodec(Engine& Runtime, GameValue Self);
		static GameValue MixWord(Engine& Runtime,
			GameValue Self,
			GameValue Combined,
			GameValue InputWord,
			GameValue RoundWord,
			GameValue BlockWord,
			GameValue Shift,
			GameValue RoundConstant);
		static GameValue RotateWord(Engine& Runtime, GameValue Word, GameValue Shift);
		static GameValue SecondRound(Engine& Runtime,
			GameValue Self,
			GameValue LeftWord,
			GameValue RightWord,
			GameValue StateWord,
			GameValue NextWord,
			GameValue BlockWord,
			GameValue Shift,
			GameValue RoundConstant);
		static GameValue ThirdRound(Engine& Runtime,
			GameValue Self,
			GameValue LeftWord,
			GameValue RightWord,
			GameValue StateWord,
			GameValue NextWord,
			GameValue BlockWord,
			GameValue Shift,
			GameValue RoundConstant);
};
