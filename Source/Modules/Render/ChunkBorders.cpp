#include "ChunkBorders.h"

ChunkBorders::ChunkBorders() : Module("ChunkBorders", "Shows where chunks begin and end", Category::Render) {
    worksOnLatest = true;
    radius = add<SliderSetting>("Radius", 2.0f, 0.0f, 8.0f, 1.0f);
    height = add<SliderSetting>("Height", 32.0f, 8.0f, 128.0f, 8.0f);
    spacing = add<SliderSetting>("Line Spacing", 8.0f, 1.0f, 16.0f, 1.0f);
    thickness = add<SliderSetting>("Thickness", 1.5f, 1.0f, 5.0f, 0.5f);
    currentColor = add<ColorSetting>("Current Color", 0.15f, 0.7f, 1.0f);
    nearbyColor = add<ColorSetting>("Nearby Color", 0.5f, 0.6f, 1.0f, 0.6f);
    nearbyColor->showWhen([this] { return radius->value > 0.0f; });
}

void ChunkBorders::onDisable() {
    feet.set(std::nullopt);
    setStatus({});
}

BlockPos ChunkBorders::chunkOf(const BlockPos& block) {
    return { static_cast<int>(std::floor(block.x / static_cast<float>(ChunkSize))), 0, static_cast<int>(std::floor(block.z / static_cast<float>(ChunkSize))) };
}

void ChunkBorders::onFrameEnd(LocalPlayer* player) {
    const BlockPos block = BlockPos::containing(player->getRenderPosition() - Vec3{ 0.0f, Actor::EyeHeight - FloorGap, 0.0f });
    const BlockPos chunk = chunkOf(block);
    feet.set(block);
    setStatus(std::format("{}, {}", chunk.x, chunk.z));
}

void ChunkBorders::onRenderWorld() {
    const std::optional<BlockPos> block = feet.get();
    if (!block) return;
    const BlockPos chunk = chunkOf(*block);
    const Vec3 corner{ static_cast<float>(chunk.x * ChunkSize), static_cast<float>(block->y), static_cast<float>(chunk.z * ChunkSize) };
    if (radius->value > 0.0f) drawNearby(corner);
    drawCurrent(corner);
}

void ChunkBorders::drawNearby(const Vec3& corner) const {
    const Color color = nearbyColor->get();
    const int reach = static_cast<int>(radius->value);
    const float first = static_cast<float>(-reach * ChunkSize);
    const float last = static_cast<float>((reach + 1) * ChunkSize);
    for (int x = -reach; x <= reach + 1; ++x) {
        const float side = static_cast<float>(x * ChunkSize);
        WorldBox::drawLine(corner + Vec3{ side, FloorGap, first }, corner + Vec3{ side, FloorGap, last }, color, thickness->value);
        WorldBox::drawLine(corner + Vec3{ first, FloorGap, side }, corner + Vec3{ last, FloorGap, side }, color, thickness->value);
        for (int z = -reach; z <= reach + 1; ++z) {
            const bool isCurrent = (x == 0 || x == 1) && (z == 0 || z == 1);
            const Vec3 pillar = corner + Vec3{ side, 0.0f, static_cast<float>(z * ChunkSize) };
            const Vec3 up{ 0.0f, height->value, 0.0f };
            if (!isCurrent) WorldBox::drawLine(pillar - up, pillar + up, color, thickness->value);
        }
    }
}

void ChunkBorders::drawCurrent(const Vec3& corner) const {
    const Color color = currentColor->get();
    const float size = static_cast<float>(ChunkSize);
    const Vec3 corners[] = { corner, corner + Vec3{ size, 0.0f, 0.0f }, corner + Vec3{ size, 0.0f, size }, corner + Vec3{ 0.0f, 0.0f, size } };
    const float highest = corner.y + height->value;
    const float lowest = corner.y - height->value;
    for (size_t index = 0; index < std::size(corners); ++index) {
        const Vec3& from = corners[index];
        const Vec3& to = corners[(index + 1) % std::size(corners)];
        WorldBox::drawLine({ from.x, lowest, from.z }, { from.x, highest, from.z }, color, thickness->value);
        for (float y = std::ceil(lowest / spacing->value) * spacing->value; y <= highest; y += spacing->value)
            WorldBox::drawLine({ from.x, y, from.z }, { to.x, y, to.z }, color, thickness->value);
    }
}
