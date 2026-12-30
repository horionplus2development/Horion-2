#pragma once

#include "BlockSource.h"
#include <Math/Vector.h>
#include <cmath>
#include <limits>
#include <optional>

struct BlockHit {
    BlockPos block;
    BlockPos before;
};

class BlockRay {
public:
    static std::optional<BlockHit> cast(BlockSource* region, const Vec3& origin, const Vec3& direction, float range);

private:
    struct AxisWalk {
        int* cell;
        int step;
        float next;
        float spacing;
    };

    static AxisWalk walkAlong(int& cell, float start, float slope);
    static bool isSolid(BlockSource* region, const BlockPos& position);
};
