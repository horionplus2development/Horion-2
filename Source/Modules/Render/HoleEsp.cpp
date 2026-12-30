#include "HoleEsp.h"

HoleEsp::HoleEsp() : Module("HoleESP", "Shows holes that protect you from crystals", Category::Render) {
    worksOnLatest = true;
    radius = add<SliderSetting>("Radius", 8.0f, 1.0f, 16.0f, 1.0f);
    height = add<SliderSetting>("Height", 0.2f, 0.05f, 1.0f, 0.05f);
    bedrockColor = add<ColorSetting>("Bedrock Color", 0.333f, 0.8f, 1.0f);
    obsidianColor = add<ColorSetting>("Obsidian Color", 0.0f, 0.8f, 1.0f);
    fill = add<SliderSetting>("Fill", 0.3f, 0.0f, 1.0f, 0.05f);
}

void HoleEsp::onEnable() { ticksUntilScan = 0; }

void HoleEsp::onDisable() {
    GameThread::post([this] {
        if (!isEnabled()) holes.clear();
    });
}

HoleEsp::Wall HoleEsp::wallAt(BlockSource* region, const BlockPos& position) {
    const Block* block = region->getBlock(position);
    const std::string_view name = block ? block->getName() : std::string_view();
    if (name == "bedrock") return BedrockWall;
    return name == "obsidian" || name == "crying_obsidian" ? ObsidianWall : WeakWall;
}

HoleEsp::Wall HoleEsp::findHole(BlockSource* region, const BlockPos& position) {
    for (int above = 0; above < ClearBlocks; ++above) {
        const Block* block = region->getBlock(position.offset(0, above, 0));
        if (!block || !block->isAir()) return WeakWall;
    }
    Wall weakest = BedrockWall;
    for (const BlockPos& wall : Walls) {
        weakest = std::min(weakest, wallAt(region, position.offset(wall.x, wall.y, wall.z)));
        if (weakest == WeakWall) break;
    }
    return weakest;
}

void HoleEsp::onTick(LocalPlayer* player) {
    if (!isDue(ticksUntilScan)) return;
    ticksUntilScan = ScanTicks;
    holes.clear();
    ClientInstance* clientInstance = Client::getClientInstance();
    BlockSource* region = clientInstance ? clientInstance->getRegion() : nullptr;
    if (!region) return;
    const BlockPos center = BlockPos::containing(player->getPosition());
    const int reach = static_cast<int>(radius->value);
    for (int x = -reach; x <= reach; ++x) {
        for (int y = -VerticalRange; y <= VerticalRange; ++y) {
            for (int z = -reach; z <= reach; ++z) {
                const BlockPos position = center.offset(x, y, z);
                const Wall wall = findHole(region, position);
                if (wall != WeakWall) holes.push_back({ position, wall });
            }
        }
    }
    setStatus(std::to_string(holes.size()));
}

void HoleEsp::onRenderWorld() {
    for (const Hole& hole : holes) {
        const Color outline = hole.wall == BedrockWall ? bedrockColor->get() : obsidianColor->get();
        Color inside = outline;
        inside.alpha *= fill->value;
        const Vec3 center = hole.position.toVec3() + Vec3{ 0.5f, height->value * 0.5f, 0.5f };
        WorldBox::draw(center, { 1.0f, height->value, 1.0f }, inside, outline);
    }
}
