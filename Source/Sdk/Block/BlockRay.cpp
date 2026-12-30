#include "BlockRay.h"

BlockRay::AxisWalk BlockRay::walkAlong(int& cell, float start, float slope) {
    constexpr float Never = std::numeric_limits<float>::infinity();
    if (slope == 0.0f) return { &cell, 0, Never, Never };
    const float edge = static_cast<float>(slope > 0.0f ? cell + 1 : cell);
    return { &cell, slope > 0.0f ? 1 : -1, (edge - start) / slope, 1.0f / std::abs(slope) };
}

bool BlockRay::isSolid(BlockSource* region, const BlockPos& position) {
    const Block* block = region->getBlock(position);
    return block && !block->isReplaceable();
}

std::optional<BlockHit> BlockRay::cast(BlockSource* region, const Vec3& origin, const Vec3& direction, float range) {
    if (!region || !origin.isFinite() || !direction.isFinite()) return std::nullopt;
    BlockPos cell = BlockPos::containing(origin);
    AxisWalk axes[] = { walkAlong(cell.x, origin.x, direction.x), walkAlong(cell.y, origin.y, direction.y), walkAlong(cell.z, origin.z, direction.z) };
    while (true) {
        AxisWalk* nearest = &axes[0];
        for (AxisWalk& axis : axes) {
            if (axis.next < nearest->next) nearest = &axis;
        }
        if (nearest->next > range) return std::nullopt;
        const BlockPos before = cell;
        *nearest->cell += nearest->step;
        nearest->next += nearest->spacing;
        if (isSolid(region, cell)) return BlockHit{ cell, before };
    }
}
