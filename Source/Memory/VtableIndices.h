#pragma once

#include "Versioned.h"
#include <cstddef>

class VtableIndices {
public:
    static constexpr size_t Destructor = 0;

    class Actor {
    public:
        static constexpr size_t GetStatusFlag = 0;
        static constexpr size_t LerpMotion = 24;
        static constexpr size_t NormalTick = 26;
        static constexpr Index IsPickable{ 40, 36 };
        static constexpr Index IsImmobile{ 43, 39 };
        static constexpr Index IsAlive{ 50, 46 };
        static constexpr Index GetCarriedItem{ 83, 77 };
        static constexpr Index Swing{ 117, 109 };
        static constexpr size_t SetSprinting = 153;
        static constexpr size_t GetSpeed = 155;
        static constexpr size_t GetItemUseDuration = 162;
        static constexpr Index GetArmorValue{ 168, 155 };
    };

    class Player {
    public:
        static constexpr Index DisplayMessage{ 213, 197 };
    };

    class ClientInstance {
    public:
        static constexpr size_t GetRegion = 28;
        static constexpr Index GetLocalPlayer{ 29, 22 };
        static constexpr Index GetMinecraftGame{ 96, 57 };
        static constexpr Index GrabMouse{ 332, 280 };
        static constexpr Index ReleaseMouse{ 333, 281 };
    };

    class Level {
    public:
        static constexpr Index GetPlayerList{ 274, 319 };
        static constexpr size_t GetPacketSender = 281;
        static constexpr Index GetHitResult{ 288, 335 };
        static constexpr Index GetLiquidHitResult{ 289, 336 };
    };

    class Dimension {
    public:
        static constexpr size_t LatestGetRegion = 13;
    };

    class BlockSource {
    public:
        static constexpr size_t GetBlock = 2;
    };

    class Container {
    public:
        static constexpr size_t GetItem = 7;
        static constexpr size_t SetItem = 12;
    };

    class OpenContainer {
    public:
        static constexpr size_t GetId = 1;
        static constexpr size_t GetType = 3;
        static constexpr Index SetItem{ 7, 8 };
        static constexpr Index GetItem{ 8, 9 };
    };

    class ItemStack {
    public:
        static constexpr size_t LatestSetByName = 1;
    };

    class Allocator {
    public:
        static constexpr size_t Allocate = 1;
    };

    class Item {
    public:
        static constexpr size_t GetMaxUseDuration = 5;
        static constexpr size_t IsFood = 18;
        static constexpr Index GetMaxDamage{ 34, 35 };
        static constexpr Index GetAttackDamage{ 35, 36 };
    };

    class GameMode {
    public:
        static constexpr size_t StartDestroyBlock = 1;
        static constexpr size_t DestroyBlock = 2;
        static constexpr size_t StopDestroyBlock = 4;
        static constexpr size_t BuildBlock = 6;
        static constexpr size_t LatestUseItem = 11;
        static constexpr Index Attack{ 14, 15 };
    };

    class Packet {
    public:
        static constexpr size_t GetId = 1;
    };

    class PacketSender {
    public:
        static constexpr Index Send{ 1, 2 };
    };

    class PacketDispatcher {
    public:
        static constexpr size_t Handle = 1;
    };

    class SharedControl {
    public:
        static constexpr size_t DestroyObject = 0;
        static constexpr size_t DestroyControl = 1;
    };

    class System {
    public:
        static constexpr size_t Tick = 5;
    };

    class RenderContext {
    public:
        static constexpr size_t TextWidth = 1;
        static constexpr size_t LatestPlainText = 4;
        static constexpr size_t LatestTextView = 5;
        static constexpr Index Text{ 5, 6 };
        static constexpr Index Image{ 7, 8 };
        static constexpr size_t FillRectangle = 13;
    };

    class NameTagRenderer {
    public:
        static constexpr size_t Render = 16;
    };

    class MaterialGroup {
    public:
        static constexpr size_t GetMaterial = 1;
    };

    class CompoundTag {
    public:
        static constexpr size_t Write = 2;
        static constexpr size_t Load = 3;
        static constexpr size_t LatestGetType = 5;
    };

    class AppPlatform {
    public:
        static constexpr Index GetDeviceOs{ 14, 20 };
    };

    class SwapChain {
    public:
        static constexpr size_t Present = 8;
        static constexpr size_t Present1 = 22;
    };

    class CommandQueue {
    public:
        static constexpr size_t ExecuteCommandLists = 10;
    };
};
