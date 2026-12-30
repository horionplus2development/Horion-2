#pragma once

#include <Actor/Actor.h>
#include <Game/ClientInstance.h>
#include <intrin.h>
#include <chrono>

class GameHooks {
public:
    static bool install();

private:
    using Clock = std::chrono::steady_clock;

    static constexpr std::chrono::milliseconds TickLength{ 50 };
    static constexpr int MostLateTicks = 5;

    static void updateDetour(ClientInstance* clientInstance, uint64_t firstFlag, uint64_t secondFlag);
    static void tickByTime(LocalPlayer* player);
    static void tick(LocalPlayer* player);
    static void recordInterface();
    static void normalTickDetour(Actor* actor);
    static void lerpMotionDetour(Actor* actor, Vec3* motion);
    static void motionPacketDetour(void* handler, const void* source, void* packet);
    static uint64_t renderLevelDetour(LevelRenderer* levelRenderer, void* screenContext, void* frame);

    static inline void (*originalUpdate)(ClientInstance*, uint64_t, uint64_t) = nullptr;
    static inline void (*originalNormalTick)(Actor*) = nullptr;
    static inline void (*originalLerpMotion)(Actor*, Vec3*) = nullptr;
    static inline uint64_t (*originalRenderLevel)(LevelRenderer*, void*, void*) = nullptr;
    static inline void (*originalMotionPacket)(void*, const void*, void*) = nullptr;
    static inline uintptr_t knockbackReturn = 0;
    static inline Clock::time_point lastTick;
};
