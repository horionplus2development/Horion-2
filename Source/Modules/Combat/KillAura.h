#pragma once

#include <Modules/Module.h>

class KillAura : public Module {
public:
    KillAura();

    void onDisable() override;
    void onPriorityTick(LocalPlayer* player) override;
    void onFrameStart(LocalPlayer* player) override;
    void onAttack(LocalPlayer* player, HeldSlot& held) override;
    void onRenderWorld() override;
    void onSendPacket(Packet& packet, bool& cancel) override;

    std::optional<Rotation> getStrafeRotation() const;

private:
    using Clock = std::chrono::steady_clock;
    enum Mode { Multi, Single };
    enum Rotations { NoRotations, SilentRotations, StrafeRotations };
    enum AutoWeapon { KeepWeapon, SwitchWeapon, SilentWeapon };
    static constexpr float FastestMove = 4.0f;
    static constexpr float RotationsPerSecond = 100.0f;
    static constexpr float TicksPerSecond = 20.0f;
    static constexpr float LongestPause = 0.25f;
    static constexpr int CircleLines = 36;
    static constexpr float CircleRadius = 1.0f;
    static constexpr float CircleThickness = 1.0f;
    static constexpr float CircleBase = 1.6f;
    static constexpr float CircleTravel = 0.9f;
    static constexpr Color CircleColor{ 1.0f, 1.0f, 1.0f, 0.9f };

    std::vector<Actor*> findTargets(const LocalPlayer* player) const;
    void attack(LocalPlayer* player, HeldSlot& held, const std::vector<Actor*>& targets) const;
    void updateAim(LocalPlayer* player, bool isTick);
    int takeRotations(Clock::time_point now);
    void forgetTarget();

    static float secondsBetween(Clock::time_point from, Clock::time_point to) { return std::chrono::duration<float>(to - from).count(); }
    static Vec3 limitMove(const Vec3& move) { return move.length() < FastestMove ? move : Vec3{}; }

    ModeSetting* mode;
    ModeSetting* rotations;
    SliderSetting* lerpSpeed;
    SliderSetting* lookAhead;
    SliderSetting* range;
    SliderSetting* delay;
    ModeSetting* autoWeapon;
    SliderSetting* gameModeAttempts;
    SliderSetting* packetAttempts;
    ToggleSetting* visualize;
    ToggleSetting* swing;
    SliderSetting* swingDelay;

    Shared<std::optional<Rotation>> aim;
    Actor* target = nullptr;
    std::optional<Vec3> lastTargetCenter;
    Vec3 targetMove;
    Clock::time_point lastTick;
    Clock::time_point lastRotation;
    int ticksUntilAttack = 0;
    int ticksUntilSwing = 0;
};
