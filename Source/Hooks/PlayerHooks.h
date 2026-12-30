#pragma once

#include <Actor/Actor.h>
#include <Combat/KillAura.h>
#include <Player/AntiImmobile.h>
#include <Player/NoSwing.h>
#include <Render/Swing.h>
#include <optional>

class PlayerHooks {
public:
    static bool install();
    static std::optional<Rotation> replacedRotation();

private:
    static bool isImmobileDetour(Actor* actor);
    static void swingDetour(Actor* actor);
    static bool latestSwingDetour(Actor* actor, int source, bool isOffhand);
    static int swingDurationDetour(Actor* actor, uint64_t hand);
    static bool inputAllowedDetour(void* externalData);
    static void updateRotationDetour(const void* moveInput, float* rotation);
    static void turnToTarget(Actor* actor);
    static void* rotateFromCameraDetour(void* camera, void* settings, Actor* actor);

    static inline bool (*originalIsImmobile)(Actor*) = nullptr;
    static inline void (*originalSwing)(Actor*) = nullptr;
    static inline bool (*originalLatestSwing)(Actor*, int, bool) = nullptr;
    static inline int (*originalSwingDuration)(Actor*, uint64_t) = nullptr;
    static inline bool (*originalInputAllowed)(void*) = nullptr;
    static inline void (*originalUpdateRotation)(const void*, float*) = nullptr;
    static inline void* (*originalRotateFromCamera)(void*, void*, Actor*) = nullptr;
    static inline const AntiImmobile* antiImmobile = nullptr;
    static inline KillAura* killAura = nullptr;
    static inline const NoSwing* noSwing = nullptr;
    static inline const Swing* swingSpeed = nullptr;
    static inline std::optional<Rotation> cameraRotation;
};
