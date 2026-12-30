#pragma once

#include <Modules/Module.h>

struct FreecamView {
    Vec3 position;
    Vec3 direction;
    float playerPitch;
    float playerYaw;
};

class Freecam : public Module {
public:
    Freecam();

    static void setSupported(bool state) { supported = state; }
    static bool isActive();
    static bool usesKey(int key);
    static std::optional<FreecamView> view();
    static void moveCamera(CameraComponent& camera);
    static void turnCamera(const void* source, float pitchDegrees, float yawDegrees);
    static void holdRotation(float* rotation);

    void onEnable() override;
    void onDisable() override;

private:
    static constexpr float LongestFrame = 0.1f;
    static constexpr float SteepestPitch = 89.9f * Angle::ToRadians;
    static constexpr Matrix4 Identity{ { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f } };

    static Quaternion orientationFrom(float yaw, float pitch);

    using Clock = std::chrono::steady_clock;

    void startFrom(CameraComponent& camera, const LocalPlayer* player);
    float playerYaw() const;
    Vec3 step(float seconds) const;

    SliderSetting* horizontalSpeed;
    SliderSetting* verticalSpeed;

    std::mutex mutex;
    Vec3 position;
    float yaw = 0.0f;
    float pitch = 0.0f;
    Vec2 heldRotation;
    bool started = false;
    const LocalPlayer* trackedPlayer = nullptr;
    const void* lookSource = nullptr;
    Clock::time_point lastFrame;

    static inline Freecam* instance = nullptr;
    static inline std::atomic<bool> supported = false;
};
