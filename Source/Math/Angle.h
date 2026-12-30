#pragma once

#include "Vector.h"
#include <cmath>
#include <numbers>

struct Rotation {
    float pitch = 0.0f;
    float yaw = 0.0f;
};

class Angle {
public:
    static constexpr float Pi = std::numbers::pi_v<float>;
    static constexpr float ToRadians = Pi / 180.0f;
    static constexpr float ToDegrees = 180.0f / Pi;

    static float wrapDegrees(float degrees) { return std::remainder(degrees, 360.0f); }
    static float wrapRadians(float radians) { return std::remainder(radians, 2.0f * Pi); }

    static Rotation towards(const Vec3& offset) {
        return { -std::atan2(offset.y, offset.horizontalLength()) * ToDegrees, wrapDegrees(std::atan2(offset.z, offset.x) * ToDegrees - 90.0f) };
    }

    static Rotation mix(const Rotation& from, const Rotation& to, float amount) {
        return { from.pitch + (to.pitch - from.pitch) * amount, wrapDegrees(from.yaw + wrapDegrees(to.yaw - from.yaw) * amount) };
    }

    static Vec3 lookDirection(float pitchDegrees, float yawDegrees) {
        const float pitch = pitchDegrees * ToRadians;
        const float yaw = yawDegrees * ToRadians;
        return { -std::sin(yaw) * std::cos(pitch), -std::sin(pitch), std::cos(yaw) * std::cos(pitch) };
    }
};
