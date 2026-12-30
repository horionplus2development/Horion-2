#include "Exposure.h"
#include "BlockRay.h"
#include <cmath>

int Exposure::samplesAlong(float size) { return static_cast<int>(std::floor(size * SamplesPerBlock + 1.0f)) + 1; }

bool Exposure::isSeen(BlockSource* region, const Vec3& explosion, const Vec3& point) {
    const Vec3 path = point - explosion;
    const float length = path.length();
    return length <= 0.0f || !BlockRay::cast(region, explosion, path * (1.0f / length), length);
}

float Exposure::seenPercent(BlockSource* region, const Vec3& explosion, const BoundingBox& box) {
    const Vec3 size = box.upper - box.lower;
    const Vec3 step{ 1.0f / (size.x * SamplesPerBlock + 1.0f), 1.0f / (size.y * SamplesPerBlock + 1.0f), 1.0f / (size.z * SamplesPerBlock + 1.0f) };
    const float shiftX = (1.0f - std::floor(1.0f / step.x) * step.x) * 0.5f;
    const float shiftZ = (1.0f - std::floor(1.0f / step.z) * step.z) * 0.5f;
    const int countX = samplesAlong(size.x);
    const int countY = samplesAlong(size.y);
    const int countZ = samplesAlong(size.z);
    int seen = 0;
    for (int x = 0; x < countX; ++x) {
        for (int y = 0; y < countY; ++y) {
            for (int z = 0; z < countZ; ++z) {
                const Vec3 part{ static_cast<float>(x) * step.x, static_cast<float>(y) * step.y, static_cast<float>(z) * step.z };
                const Vec3 point = box.lower + Vec3{ size.x * part.x + shiftX, size.y * part.y, size.z * part.z + shiftZ };
                if (isSeen(region, explosion, point)) ++seen;
            }
        }
    }
    return static_cast<float>(seen) / static_cast<float>(countX * countY * countZ);
}
