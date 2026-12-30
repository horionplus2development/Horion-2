#pragma once

#include <Modules/Module.h>

class ItemPhysics : public Module {
public:
    ItemPhysics();

    void apply(Matrix4& matrix, const Actor* actor, const ItemStack* stack, float scale);

private:
    using Clock = std::chrono::steady_clock;
    static constexpr float SpriteScale = 0.3f;
    static constexpr float SpritePixel = 1.5f / 16.0f;
    static constexpr float SpriteMiddle = 8.0f;
    static constexpr float BlockSpriteMiddle = 3.0f;
    static constexpr float FullTurn = 360.0f;
    static constexpr float HalfTurn = 180.0f;
    static constexpr float QuarterTurn = 90.0f;
    static constexpr float GoldenAngle = 137.5f;
    static constexpr float SettleRate = 14.0f;
    static constexpr float SpinUpRate = 8.0f;
    static constexpr float LandRate = 12.0f;
    static constexpr float SlowestFlight = 0.02f;
    static constexpr float SecondsToFly = 0.15f;
    static constexpr float RestWeight = 1.5f;
    static constexpr float LiquidSlowdown = 0.2f;
    static constexpr float LongestStep = 0.1f;
    static constexpr float ForgetSeconds = 5.0f;
    static constexpr size_t MostRemembered = 512;

    struct Motion {
        float pitch = 0.0f;
        float yaw = 0.0f;
        Clock::time_point updated;
        float speed = 0.0f;
        float restingPitch = 0.0f;
        float airSeconds = 0.0f;
        float landed = 1.0f;
        bool isFlying = false;
    };

    static float secondsBetween(Clock::time_point from, Clock::time_point to) { return std::chrono::duration<float>(to - from).count(); }
    static float flatPitch(float pitch, bool isSprite);
    static float approach(float rate, float seconds) { return 1.0f - std::exp(-rate * seconds); }
    static bool isLying(const Actor* actor);
    static void settle(Motion& motion, float seconds);

    Motion& motionOf(uint64_t id, Clock::time_point now);
    void update(Motion& motion, const Actor* actor, bool isSprite, Clock::time_point now) const;

    SliderSetting* itemScale;
    SliderSetting* spinSpeed;

    std::unordered_map<uint64_t, Motion> motions;
};
