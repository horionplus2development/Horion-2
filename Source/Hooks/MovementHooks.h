#pragma once

#include <Movement/NoSlowDown.h>

class MovementHooks {
public:
    static bool install();

private:
    using SystemTick = void (*)(void* system, void* context);
    using ApplyGroundFriction = void (*)(
        void* system, void* movement, void* third, void* fourth, void* fifth, void* sixth, float* modifier, void* flags, void* stateVector);

    using UpdateMoveVector = void (*)(
        void* first, const uint8_t* flight, void* third, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth, void* ninth, void* tenth, void* eleventh);

    using ItemSlowdown = void (*)(void* entity, void* modifier, void* moveInput, void* sprintTrigger);
    using BlockSlowdown = void (*)(Vec3* multiplier, void* moveRequest, void* stateVector);
    using LatestGroundFriction = void (*)(void* entity, void* movement, void* lava, void* entityModifier, void* surface, void* flags, void* stateVector);
    using LatestMoveVector = void* (*)(void* result, const void* input, bool flying, const void* flags, bool inWater, const float* sneakSpeed);

    static constexpr uint8_t Flying = 1;
    static constexpr float FullSpeed = 1.0f;

    static void moveVectorDetour(
        void* first, const uint8_t* flight, void* third, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth, void* ninth, void* tenth, void* eleventh);
    static void itemSlowdownDetour(void* system, void* context);
    static void blockSlowdownDetour(void* system, void* context);
    static void groundFrictionDetour(void* system, void* movement, void* third, void* fourth, void* fifth, void* sixth, float* modifier, void* flags, void* stateVector);
    static uintptr_t systemTick(std::string_view name);
    static bool keepsSneakSpeed();

    static void latestItemDetour(void* entity, void* modifier, void* moveInput, void* sprintTrigger);
    static void latestBlockDetour(Vec3* multiplier, void* moveRequest, void* stateVector);
    static void latestFrictionDetour(void* entity, void* movement, void* lava, void* entityModifier, void* surface, void* flags, void* stateVector);
    static void* latestMoveVectorDetour(void* result, const void* input, bool flying, const void* flags, bool inWater, const float* sneakSpeed);
    static bool installLatest();

    static inline UpdateMoveVector originalMoveVector = nullptr;
    static inline SystemTick originalItemSlowdown = nullptr;
    static inline SystemTick originalBlockSlowdown = nullptr;
    static inline ApplyGroundFriction originalGroundFriction = nullptr;
    static inline ItemSlowdown originalLatestItem = nullptr;
    static inline BlockSlowdown originalLatestBlock = nullptr;
    static inline LatestGroundFriction originalLatestFriction = nullptr;
    static inline LatestMoveVector originalLatestMoveVector = nullptr;
    static inline const NoSlowDown* noSlowDown = nullptr;
};
