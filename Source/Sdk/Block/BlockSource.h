#pragma once

#include "Block.h"
#include <Game/GameFunctions.h>
#include <Math/BoundingBox.h>
#include <Math/Vector.h>
#include <Memory/VtableIndices.h>

class BlockSource {
public:
    const Block* getBlock(const BlockPos& position) { return Memory::callVirtual<const Block*>(this, VtableIndices::BlockSource::GetBlock, &position); }
    float getSeenPercent(const Vec3& explosion, const BoundingBox& box);
};
