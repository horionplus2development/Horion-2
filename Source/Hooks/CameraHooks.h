#pragma once

#include <Game/CameraComponent.h>
#include <Game/HitResult.h>
#include <Player/BlockReach.h>
#include <algorithm>
#include <limits>
#include <optional>

class CameraHooks {
public:
    static bool install();
    static void restoreCamera(void* clientInstance);

private:
    static constexpr float AttackReach = 3.0f;
    static constexpr float HitboxMargin = 0.1f;
    static constexpr float NoReach = 0.1f;
    static constexpr BoundingBox EmptySpace{ { 0.0f, -1000.0f, 0.0f }, { 0.1f, -999.9f, 0.1f } };

    struct FreecamAim {
        const Actor* player;
        Vec3 origin;
        float range;
    };

    struct SavedCamera {
        Quaternion orientation;
        Vec3 position;
        Matrix4 effectTransform;
    };

    struct AimedActor {
        Actor* actor;
        Vec3 position;
    };

    static uint64_t setupCameraDetour(void* levelRendererPlayer, void* screenContext, float colorScale);
    static void directLookDetour(void* context, void* camera, float* look, const float* delta);
    static void orbitLookDetour(void* context, void* camera, float* look, const float* delta);
    static void* syncRotationDetour(void* context, void* camera, void* settings, void* player, bool* updated);
    static bool rendersPlayerDetour(void* clientInstance);
    static bool rendersHandDetour(void* gameRenderer);
    static void* applyTurnDetour(void* turn, void* entity);
    static float reachOf(void* gameRenderer);
    static float pickRangeDetour(void* gameRenderer);
    static float latestPickRangeDetour(void* gameMode, const int* inputMode, bool isVirtualReality);
    static Vec3* eyePositionDetour(Vec3* result, const Actor* actor, float partialTick);
    static float rangeFromCamera(const FreecamView& view, const Vec3& eyes, float reach);
    static void discardOutOfReach(HitResult* hit, const Vec3& eyes, float reach);
    static std::optional<AimedActor> findAimedActor(const LocalPlayer* player, const FreecamView& view, const Vec3& eyes, float limit);
    static void finishAim(LocalPlayer* player, const FreecamView& view, const Vec3& eyes, float reach, float range);
    static bool isPick(const void* returnAddress);
    static Vec3* latestEyePositionDetour(Vec3* result, const Actor* actor, float partialTick);
    static Vec3* latestDirectionDetour(const Actor* actor, Vec3* result, float partialTick);
    static float latestReachDetour(LocalPlayer* player);
    static uint64_t latestPickDetour(void* gameRenderer, void* level, void* cameraEntity, void* origin);
    static uint64_t pickFromPlayer(void* gameRenderer, void* frame, LocalPlayer* player);
    static uint64_t pickDetour(void* gameRenderer, void* frame);
    static bool installCamera();
    static bool installFreecam();
    static bool installLatestFreecam();

    static inline CameraComponent* (*getRenderCamera)(void*) = nullptr;
    static inline void* (*constructEntityHit)(void*, const Vec3*, const Vec3*, const Actor*, const Vec3*) = nullptr;
    static inline uint64_t (*originalSetupCamera)(void*, void*, float) = nullptr;
    static inline void (*originalDirectLook)(void*, void*, float*, const float*) = nullptr;
    static inline void (*originalOrbitLook)(void*, void*, float*, const float*) = nullptr;
    static inline void* (*originalSyncRotation)(void*, void*, void*, void*, bool*) = nullptr;
    static inline bool (*originalRendersPlayer)(void*) = nullptr;
    static inline bool (*originalRendersHand)(void*) = nullptr;
    static inline void* (*originalApplyTurn)(void*, void*) = nullptr;
    static inline uint64_t (*originalPick)(void*, void*) = nullptr;
    static inline float (*originalPickRange)(void*) = nullptr;
    static inline float (*originalLatestPickRange)(void*, const int*, bool) = nullptr;
    static inline Vec3* (*originalEyePosition)(Vec3*, const Actor*, float) = nullptr;
    static inline Vec3* (*originalLatestDirection)(const Actor*, Vec3*, float) = nullptr;
    static inline float (*originalLatestReach)(LocalPlayer*) = nullptr;
    static inline uint64_t (*originalLatestPick)(void*, void*, void*, void*) = nullptr;
    static inline uintptr_t pickStart = 0;
    static inline std::optional<SavedCamera> savedCamera;
    static inline const BlockReach* blockReach = nullptr;
    static inline thread_local const FreecamAim* activeAim = nullptr;
};
