#pragma once

#include "Versioned.h"
#include <cstddef>
#include <cstdint>

class Offsets {
public:
    class SignatureMatch {
    public:
        static constexpr int LiquidCall = 4;
        static constexpr int LatestInWallReturn = 0xA95;
        static constexpr int LatestPickLength = 0x233B;
        static constexpr int LatestToolSwingStore = 0xE;
        static constexpr int EnchantGroupDestructor = 0xB1;
        static constexpr int SameItemCall = 0xFA;
        static constexpr Offset LocalPlayerVtableLoad{ 3, 0 };
        static constexpr int RuntimeIdCall = 13;
        static constexpr int StringConstructorCall = 49;
        static constexpr int TransactionVtableLoad = 21;
        static constexpr int TransactionConstructorCall = 42;
        static constexpr int KnockbackReturn = 0x14;
        static constexpr int RenderPositionCall = 4;
        static constexpr int HeadRotationCall = 23;
        static constexpr int ActorOwnerId = 17;
        static constexpr int ActorOwnerCall = 21;
        static constexpr int SwingTranslationCall = 0x1A8;
        static constexpr int AppPlatformLoad = 0x2C;
        static constexpr Offset MaterialGroupLoad{ 15, 0x67 };
        static constexpr int LatestAllocatorLoad = 0x39;
        static constexpr int LatestTagVtableLoad = 0x78;
        static constexpr int LatestTransactionVtableLoad = 0x5E;
        static constexpr int LatestTransactionDataCall = 0x92;
        static constexpr int LatestEmptyItemLoad = 0x17;
        static constexpr int AttributesCall = 20;
        static constexpr int SpeedAttributeIdLoad = 30;
        static constexpr int AttributeCall = 39;
        static constexpr int CallDisplacement = 1;
        static constexpr int CallLength = 5;
        static constexpr int ShortLoadDisplacement = 2;
        static constexpr int ShortLoadLength = 6;
        static constexpr int LoadDisplacement = 3;
        static constexpr int LoadLength = 7;
    };

    class Actor {
    public:
        static constexpr int Registry = 0x10;
        static constexpr int EntityId = 0x18;
        static constexpr Offset Dimension{ 0x240, 0x1F0 };
        static constexpr Offset DimensionControl{ 0x248, 0x1F8 };
        static constexpr Offset Level{ 0x250, 0x200 };
        static constexpr Offset StateVector{ 0x290, 0x248 };
        static constexpr Offset BoundingBox{ 0x298, 0x250 };
        static constexpr Offset Rotation{ 0x2A0, 0x258 };
        static constexpr int HurtTime = 0x5A8;
    };

    class ActorType {
    public:
        static constexpr int Player = 0x13F;
        static constexpr int EnderCrystal = 0x47;
        static constexpr int DroppedItem = 0x40;
        static constexpr int NumberMask = 0xFF;
        static constexpr int Boat = 0x5A;
        static constexpr int ChestBoat = 0xDA;
        static constexpr int Pig = 0x0C;
        static constexpr int Strider = 0x7D;
        static constexpr int MobFlag = 0x100;
    };

    class EntityStorage {
    public:
        static constexpr int EntitiesBegin = 0x20;
        static constexpr int EntitiesEnd = 0x28;
        static constexpr int PagesBegin = 0x50;
        static constexpr int PagesEnd = 0x58;
        static constexpr uint32_t EntityIndexMask = 0x3FFFF;
        static constexpr size_t PageSize = 128;
    };

    class Equipment {
    public:
        static constexpr int HandContainer = 0x0;
        static constexpr int ArmorContainer = 0x8;
        static constexpr int OffhandSlot = 1;
        static constexpr size_t LatestSize = 0x10;
    };

    class ItemInUse {
    public:
        static constexpr size_t LatestSize = 0x10;
        static constexpr int TicksLeft = 0x8;
    };

    class GameString {
    public:
        static constexpr int Length = 0x10;
        static constexpr int Capacity = 0x18;
    };

    class SavedTag {
    public:
        static constexpr int Value = 0x8;
        static constexpr int ListBegin = 0x8;
        static constexpr int ListEnd = 0x10;
        static constexpr int MapHead = 0x8;
        static constexpr int MapSize = 0x10;
        static constexpr size_t Size = 0x18;
        static constexpr size_t NodeSize = 0x70;
        static constexpr int NodeColors = 0x18;
        static constexpr uint16_t EmptyMapColors = 0x101;
        static constexpr int NodeLeft = 0x0;
        static constexpr int NodeParent = 0x8;
        static constexpr int NodeRight = 0x10;
        static constexpr int NodeIsEnd = 0x19;
        static constexpr int NodeName = 0x20;
        static constexpr int NodeTag = 0x40;
    };

    class Attribute {
    public:
        static constexpr Offset Current{ 0x84, 0x7C };
        static constexpr int HealthIdBeforeSpeed = 0x1B0;
        static constexpr uint32_t LatestHealthId = 7;
        static constexpr uint32_t LatestSpeedId = 10;
    };

    class AttributeMap {
    public:
        static constexpr size_t Size = 0x50;
        static constexpr int IdsBegin = 0x0;
        static constexpr int IdsEnd = 0x8;
        static constexpr int Attributes = 0x18;
        static constexpr size_t AttributeSize = 0x88;
    };

    class Passenger {
    public:
        static constexpr size_t Size = 0x10;
    };

    class HeadRotation {
    public:
        static constexpr size_t Size = 0x8;
    };

    class SurfaceFriction {
    public:
        static constexpr int Modifier = 0x30;
    };

    class Abilities {
    public:
        static constexpr size_t LatestSize = 0x5B8;
        static constexpr Offset Layers{ 0x4, 0x18 };
        static constexpr Offset LayerSize{ 0xE4, 0xF0 };
        static constexpr Offset LayerCount{ 5, 6 };
        static constexpr int BaseLayer = 1;
        static constexpr int EntrySize = 0xC;
        static constexpr int EntryType = 0x0;
        static constexpr int EntryValue = 0x4;
    };

    class MoveInput {
    public:
        static constexpr int HeldKeys = 0x20;
        static constexpr int LatestHeldBits = 0x10;
        static constexpr size_t LatestSize = 0x64;
    };

    class StateVector {
    public:
        static constexpr int Position = 0x0;
        static constexpr int PreviousPosition = 0xC;
        static constexpr int Velocity = 0x18;
    };

    class BoundingBox {
    public:
        static constexpr int Lower = 0x0;
        static constexpr int Upper = 0xC;
    };

    class Rotation {
    public:
        static constexpr int Pitch = 0x0;
        static constexpr int Yaw = 0x4;
        static constexpr int PreviousPitch = 0x8;
        static constexpr int PreviousYaw = 0xC;
    };

    class Dimension {
    public:
        static constexpr int Id = 0x168;
    };

    class SharedControl {
    public:
        static constexpr int Uses = 0x8;
        static constexpr int Weaks = 0xC;
    };

    class Player {
    public:
        static constexpr Offset OpenContainer{ 0x750, 0x5E0 };
        static constexpr Offset OpenContainerControl{ 0x758, 0x5E8 };
        static constexpr Offset Inventory{ 0x760, 0x5F8 };
        static constexpr int LatestPacketSender = 0x838;
        static constexpr int LatestItemInUse = 0x770;
        static constexpr int ItemUseTicks = 0xB70;
        static constexpr Offset GameMode{ 0xEC8, 0xAE0 };
        static constexpr Offset Name{ 0x1D30, 0xC00 };
    };

    class NameTagRenderer {
    public:
        static constexpr int Name = 0x10;
        static constexpr int ShownName = 0x30;
    };

    class PlayerInventory {
    public:
        static constexpr int SelectedSlot = 0x10;
        static constexpr Offset SelectedContainer{ 0xB8, 0xB0 };
        static constexpr Offset Container{ 0xC0, 0xB8 };
    };

    class ItemStack {
    public:
        static constexpr size_t Size = 0xA0;
        static constexpr int Item = 0x8;
        static constexpr int UserData = 0x10;
        static constexpr int Block = 0x18;
        static constexpr int Variant = 0x20;
        static constexpr int Count = 0x22;
        static constexpr int Valid = 0x23;
    };

    class ItemInHandRenderer {
    public:
        static constexpr int MainHandItem = 0x38;
    };

    class MatrixStack {
    public:
        static constexpr int World = 0x40;
        static constexpr int Pages = 0x8;
        static constexpr int PageCount = 0x10;
        static constexpr int First = 0x18;
        static constexpr int Count = 0x20;
        static constexpr int Dirty = 0x38;
    };

    class Item {
    public:
        static constexpr Offset UseAnimation{ 0x2E, 0x35 };
        static constexpr Offset FullName{ 0xD0, 0x130 };
        static constexpr Offset Block{ 0x1C8, 0x188 };
    };

    class Block {
    public:
        static constexpr Offset Legacy{ 0x30, 0x68 };
        static constexpr Offset RuntimeId{ 0xC4, 0x118 };
    };

    class BlockLegacy {
    public:
        static constexpr Offset Name{ 0x50, 0x98 };
    };

    class GameMode {
    public:
        static constexpr int LatestPlayer = 0x8;
        static constexpr int DestroyProgress = 0x24;
    };

    class ClientInstance {
    public:
        static constexpr Offset LevelRenderer{ 0xE0, 0x1F0 };
        static constexpr Offset ViewMatrix{ 0x330, 0x448 };
        static constexpr Offset GuiData{ 0x558, 0x678 };
        static constexpr int FieldOfViewX = 0x6F0;
        static constexpr int FieldOfViewY = 0x704;
    };

    class MinecraftGame {
    public:
        static constexpr Offset MouseGrabbed{ 0x1A8, 0x200 };
    };

    class GuiData {
    public:
        static constexpr Offset ScreenSize{ 0x30, 0x40 };
        static constexpr Offset GuiScale{ 0x4C, 0x5C };
    };

    class HitResult {
    public:
        static constexpr int Type = 0x18;
        static constexpr int Position = 0x2C;
        static constexpr int Entity = 0x40;
    };

    class CameraComponent {
    public:
        static constexpr Offset Orientation{ 0x30, 0x38 };
        static constexpr Offset Position{ 0x40, 0x48 };
        static constexpr Offset EffectTransform{ 0x5C, 0x64 };
    };

    class CameraBobState {
    public:
        static constexpr int HurtAmount = 0x8;
    };

    class BrightnessTexture {
    public:
        static constexpr Offset Image{ 0x0, 0x70 };
        static constexpr int Dirty = 0x28;
    };

    class Image {
    public:
        static constexpr int Width = 0x4;
        static constexpr int Height = 0x8;
        static constexpr int Data = 0x20;
        static constexpr int DataSize = 0x28;
    };

    class ShadowRenderData {
    public:
        static constexpr Offset First{ 0x10, 0x5F0 };
        static constexpr Offset Last{ 0x18, 0x5F8 };
    };

    class ScreenEffectsRenderer {
    public:
        static constexpr int FireMaterial = 0x708;
    };

    class ActorRenderData {
    public:
        static constexpr int Actor = 0x0;
        static constexpr int Position = 0x10;
    };

    class DroppedItem {
    public:
        static constexpr Offset Stack{ 0x448, 0x3E8 };
        static constexpr int InItemFrame = 0x500;
    };

    class ActorRenderContext {
    public:
        static constexpr int ScreenContext = 0x28;
    };

    class ScreenView {
    public:
        static constexpr Offset VisualTree{ 0x48, 0x50 };
    };

    class VisualTree {
    public:
        static constexpr int Root = 0x8;
        static constexpr int Dirty = 0x4C;
    };

    class InterfaceControl {
    public:
        static constexpr Offset Name{ 0x18, 0x20 };
        static constexpr Offset Position{ 0x78, 0x10 };
    };

    class InterfaceContext {
    public:
        static constexpr int ClientInstance = 0x8;
        static constexpr int ScreenContext = 0x10;
    };

    class LatestItemIcon {
    public:
        static constexpr size_t Size = 0xC0;
        static constexpr size_t StackSize = 0x98;
    };

    class ItemRenderContext {
    public:
        static constexpr size_t Size = 0x2A0;
        static constexpr int ItemRenderer = 0x58;
    };

    class LevelRenderer {
    public:
        static constexpr Offset RendererPlayer{ 0x308, 0x488 };
    };

    class LevelRendererPlayer {
    public:
        static constexpr Offset CameraPosition{ 0x5FC, 0x654 };
        static constexpr Offset RenderOrigin{ 0x608, 0x660 };
        static constexpr int LatestFieldOfViewX = 0xF58;
        static constexpr int LatestFieldOfViewY = 0xF6C;
    };

    class ScreenContext {
    public:
        static constexpr int Matrices = 0x18;
        static constexpr int ShaderColor = 0x30;
        static constexpr Offset Tessellator{ 0xC0, 0xB0 };
    };

    class LoginKeys {
    public:
        static constexpr int LatestPlatform = 0x10;
        static constexpr int SelfSignedCertificate = 0x50;
    };

    class Packet {
    public:
        static constexpr int Dispatcher = 0x20;
        static constexpr int Body = 0x30;
    };

    class PacketDispatcher {
    public:
        static constexpr int DisplacementKind = 11;
        static constexpr int Displacement = 12;
    };

    class ClientNetworkHandler {
    public:
        static constexpr Index VirtualCount{ 217, 269 };
    };

    class NetworkIdentifier {
    public:
        static constexpr size_t Size = 0xA0;
    };

    class AddPlayerPacket {
    public:
        static constexpr Offset Name{ 0x48, 0x40 };
        static constexpr Offset Uuid{ 0x68, 0x30 };
        static constexpr Offset UniqueId{ 0x78, 0x160 };
        static constexpr Offset RuntimeId{ 0x80, 0x60 };
        static constexpr Offset Position{ 0xA8, 0x88 };
        static constexpr Offset Rotation{ 0xC0, 0xA0 };
        static constexpr Offset HeadYaw{ 0xC8, 0xA8 };
        static constexpr Offset BuildPlatform{ 0x580, 0x208 };
    };

    class AddActorPacket {
    public:
        static constexpr Offset Position{ 0x48, 0x60 };
        static constexpr Offset RuntimeId{ 0x78, 0x38 };
        static constexpr Offset FullName{ 0xF8, 0x40 };
    };

    class RemoveActorPacket {
    public:
        static constexpr int UniqueId = 0x30;
    };

    class MovePlayerPacket {
    public:
        static constexpr Offset Size{ 0x70, 0x80 };
        static constexpr int Position = 0x38;
    };

    class PlayerAuthInputPacket {
    public:
        static constexpr Offset Size{ 0xC8, 0xE8 };
        static constexpr int Rotation = 0x30;
        static constexpr int Position = 0x38;
        static constexpr int HeadYaw = 0x44;
        static constexpr int PositionDelta = 0x48;
        static constexpr int MoveVector = 0x64;
        static constexpr Offset Flags{ 0x78, 0x88 };
    };

    class SetActorMotionPacket {
    public:
        static constexpr int RuntimeId = 0x30;
        static constexpr int Motion = 0x38;
    };

    class InteractPacket {
    public:
        static constexpr int Action = 0x30;
        static constexpr int RuntimeId = 0x38;
    };

    class ContainerPacket {
    public:
        static constexpr int ContainerId = 0x30;
        static constexpr int Type = 0x31;
    };

    class CommandRequestPacket {
    public:
        static constexpr int Command = 0x30;
    };

    class LevelEventPacket {
    public:
        static constexpr int Event = 0x30;
        static constexpr int Position = 0x34;
        static constexpr int Data = 0x40;
    };

    class ActorEventPacket {
    public:
        static constexpr int RuntimeId = 0x30;
        static constexpr int Event = 0x38;
    };

    class PlayerActionPacket {
    public:
        static constexpr int Position = 0x30;
        static constexpr int ResultPosition = 0x3C;
        static constexpr int Face = 0x48;
        static constexpr int Action = 0x4C;
        static constexpr int RuntimeId = 0x50;
    };

    class MobEquipmentPacket {
    public:
        static constexpr size_t Size = 0xA8;
        static constexpr Offset SelectedSlot{ 0xA2, 0x9C };
        static constexpr int LatestRuntimeId = 0x30;
        static constexpr int LatestItem = 0x38;
        static constexpr int LatestSlot = 0x98;
        static constexpr int LatestContainer = 0xA0;
    };

    class Glide {
    public:
        static constexpr int Blocked = 0x22;
        static constexpr int Active = 0x23;
        static constexpr uint64_t StartIntent = 0x8000;
        static constexpr uint64_t StopIntent = 0x10000;
        static constexpr uint64_t GlidingFlag = 1ull << 32;
        static constexpr uint64_t FlagsDirty = 1;
    };

    class PlayerList {
    public:
        static constexpr int End = 0x8;
        static constexpr int Count = 0x10;
        static constexpr int NodeName = 0x38;
    };

    class InventoryTransactionPacket {
    public:
        static constexpr size_t Size = 0x68;
        static constexpr Offset Transaction{ 0x58, 0x170 };
    };

    class InventoryTransaction {
    public:
        static constexpr size_t Size = 0x68;
        static constexpr int Type = 0x8;
        static constexpr int Data = 0x10;
        static constexpr int ActionGroups = 0x8;
        static constexpr int GroupActionsBegin = 0x20;
        static constexpr int GroupActionsEnd = 0x28;
    };

    class ItemUseTransaction {
    public:
        static constexpr size_t Size = 0x100;
        static constexpr int Action = 0x68;
        static constexpr int LatestTrigger = 0x6C;
        static constexpr Offset BlockPosition{ 0x6C, 0x70 };
        static constexpr Offset BlockRuntimeId{ 0x78, 0x7C };
        static constexpr Offset Face{ 0x7C, 0x80 };
        static constexpr Offset Slot{ 0x80, 0x84 };
        static constexpr Offset Item{ 0x88, 0x90 };
        static constexpr Offset PlayerPosition{ 0xE8, 0xF0 };
        static constexpr Offset ClickPosition{ 0xF4, 0xFC };
        static constexpr int LatestPrediction = 0x108;
    };

    class ItemUseOnActorTransaction {
    public:
        static constexpr size_t Size = 0xF0;
        static constexpr int RuntimeId = 0x68;
        static constexpr int Action = 0x70;
        static constexpr int Slot = 0x74;
        static constexpr Offset Item{ 0x78, 0x80 };
        static constexpr Offset PlayerPosition{ 0xD8, 0xE0 };
        static constexpr Offset ClickPosition{ 0xE4, 0xEC };
    };

    class InventoryAction {
    public:
        static constexpr size_t LargestSize = 0x210;
        static constexpr Offset Size{ 0x210, 0x200 };
        static constexpr int SourceType = 0x0;
        static constexpr int Container = 0x4;
        static constexpr int Slot = 0xC;
        static constexpr int FromDescriptor = 0x10;
        static constexpr int ToDescriptor = 0x70;
        static constexpr int FromItem = 0xD0;
        static constexpr Offset ToItem{ 0x170, 0x168 };
    };
};
