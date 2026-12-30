#pragma once

#include "BlockSource.h"
#include <Math/BoundingBox.h>
#include <Math/Vector.h>

class Exposure {
public:
    static float seenPercent(BlockSource* region, const Vec3& explosion, const BoundingBox& box);

private:
    static constexpr int SamplesPerBlock = 2;

    static bool isSeen(BlockSource* region, const Vec3& explosion, const Vec3& point);
    static int samplesAlong(float size);
};
