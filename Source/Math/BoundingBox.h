#pragma once

#include "Vector.h"
#include <algorithm>
#include <cmath>
#include <optional>
#include <utility>

struct BoundingBox {
    Vec3 lower;
    Vec3 upper;

    Vec3 center() const { return (lower + upper) * 0.5f; }
    Vec3 size() const { return upper - lower; }

    BoundingBox expanded(float amount) const {
        const Vec3 margin{ amount, amount, amount };
        return { lower - margin, upper + margin };
    }

    float distanceTo(const Vec3& point) const {
        const Vec3 closest{ std::clamp(point.x, lower.x, upper.x), std::clamp(point.y, lower.y, upper.y), std::clamp(point.z, lower.z, upper.z) };
        return closest.distanceTo(point);
    }

    bool intersects(const BoundingBox& other) const {
        return lower.x < other.upper.x && upper.x > other.lower.x && lower.y < other.upper.y && upper.y > other.lower.y && lower.z < other.upper.z &&
            upper.z > other.lower.z;
    }

    std::optional<float> rayDistance(const Vec3& origin, const Vec3& direction) const {
        constexpr float Parallel = 1e-8f;
        const float starts[] = { origin.x, origin.y, origin.z };
        const float slopes[] = { direction.x, direction.y, direction.z };
        const float lows[] = { lower.x, lower.y, lower.z };
        const float highs[] = { upper.x, upper.y, upper.z };
        float nearest = 0.0f;
        float farthest = 1e30f;
        for (int axis = 0; axis < 3; ++axis) {
            if (std::abs(slopes[axis]) < Parallel) {
                if (starts[axis] < lows[axis] || starts[axis] > highs[axis]) return std::nullopt;
                continue;
            }
            float enter = (lows[axis] - starts[axis]) / slopes[axis];
            float exit = (highs[axis] - starts[axis]) / slopes[axis];
            if (enter > exit) std::swap(enter, exit);
            nearest = std::max(nearest, enter);
            farthest = std::min(farthest, exit);
            if (nearest > farthest) return std::nullopt;
        }
        return nearest;
    }
};
