#pragma once

#include <cmath>

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;
};

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    Vec3 operator+(const Vec3& other) const { return { x + other.x, y + other.y, z + other.z }; }
    Vec3 operator-(const Vec3& other) const { return { x - other.x, y - other.y, z - other.z }; }
    Vec3 operator*(float scale) const { return { x * scale, y * scale, z * scale }; }
    float dot(const Vec3& other) const { return x * other.x + y * other.y + z * other.z; }
    float length() const { return std::sqrt(dot(*this)); }
    float horizontalLength() const { return std::sqrt(x * x + z * z); }
    float distanceTo(const Vec3& other) const { return (*this - other).length(); }
    bool isFinite() const { return std::isfinite(x) && std::isfinite(y) && std::isfinite(z); }
};

struct Quaternion {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    float w = 1.0f;
};

struct BlockPos {
    int x = 0;
    int y = 0;
    int z = 0;

    bool operator==(const BlockPos& other) const = default;

    static BlockPos containing(const Vec3& point) {
        return { static_cast<int>(std::floor(point.x)), static_cast<int>(std::floor(point.y)), static_cast<int>(std::floor(point.z)) };
    }

    BlockPos offset(int offsetX, int offsetY, int offsetZ) const { return { x + offsetX, y + offsetY, z + offsetZ }; }
    Vec3 toVec3() const { return { static_cast<float>(x), static_cast<float>(y), static_cast<float>(z) }; }
    Vec3 center() const { return { x + 0.5f, y + 0.5f, z + 0.5f }; }
};

struct Matrix4 {
    static constexpr float Pi = 3.14159265f;

    float values[16];

    void translate(const Vec3& offset) {
        for (int row = 0; row < 4; ++row) values[12 + row] += values[row] * offset.x + values[4 + row] * offset.y + values[8 + row] * offset.z;
    }

    void scale(float amount) {
        for (int index = 0; index < 12; ++index) values[index] *= amount;
    }

    void mirrorX() {
        for (int row = 0; row < 4; ++row) values[row] = -values[row];
    }

    void rotateX(float degrees) { turn(4, 8, degrees); }
    void rotateY(float degrees) { turn(8, 0, degrees); }
    void rotateZ(float degrees) { turn(0, 4, degrees); }

    void turn(int first, int second, float degrees) {
        const float sine = std::sin(degrees * Pi / 180.0f);
        const float cosine = std::cos(degrees * Pi / 180.0f);
        for (int row = 0; row < 4; ++row) {
            const float from = values[first + row];
            const float to = values[second + row];
            values[first + row] = from * cosine + to * sine;
            values[second + row] = to * cosine - from * sine;
        }
    }
};
