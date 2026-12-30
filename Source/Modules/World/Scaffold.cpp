#include "Scaffold.h"

Scaffold::Scaffold() : Module("Scaffold", "Places the first block of your hotbar under you", Category::World) {
    worksOnLatest = true;
    blocksPerTick = add<SliderSetting>("Blocks Per Tick", 4.0f, 1.0f, 20.0f, 1.0f);
    predict = add<SliderSetting>("Predict", 3.0f, 0.0f, 10.0f, 1.0f);
    down = add<ToggleSetting>("Down", false);
    keepHeight = add<ToggleSetting>("Keep Height", false);
    render = add<ToggleSetting>("Render", true);
    color = add<ColorSetting>("Color", 0.5f, 0.6f, 1.0f);
    fill = add<SliderSetting>("Fill", 0.2f, 0.0f, 1.0f, 0.05f);
    color->showWhen([this] { return render->value.load(); });
    fill->showWhen([this] { return render->value.load(); });
}

bool Scaffold::isUsable(std::string_view name) {
    return name == "bed" ||
        std::any_of(std::begin(UsableNames), std::end(UsableNames), [name](std::string_view usable) { return name.find(usable) != std::string_view::npos; });
}

int Scaffold::findBlockSlot(const PlayerInventory& inventory) {
    for (int slot = 0; slot < PlayerInventory::HotbarSize; ++slot) {
        const ItemStack* stack = inventory.getItem(slot);
        const Block* block = stack && !stack->isEmpty() ? stack->getBlock() : nullptr;
        if (block && !block->isAir() && !isUsable(block->getName()) && !isUsable(stack->getName())) return slot;
    }
    return -1;
}

float Scaffold::ticksUntilEdge(float start, float motion, int cell) {
    if (motion == 0.0f) return std::numeric_limits<float>::infinity();
    return (static_cast<float>(motion > 0.0f ? cell + 1 : cell) - start) / motion;
}

std::vector<BlockPos> Scaffold::cellsBetween(const Vec3& from, const Vec3& to, int layer) {
    const Vec3 motion = to - from;
    const BlockPos last = BlockPos::containing(to);
    BlockPos cell = BlockPos::containing(from);
    cell.y = layer;
    std::vector<BlockPos> cells{ cell };
    while ((cell.x != last.x || cell.z != last.z) && cells.size() < LongestPath) {
        const bool entersAlongX = ticksUntilEdge(from.x, motion.x, cell.x) < ticksUntilEdge(from.z, motion.z, cell.z);
        if (cell.z == last.z || (cell.x != last.x && entersAlongX))
            cell.x += motion.x > 0.0f ? 1 : -1;
        else
            cell.z += motion.z > 0.0f ? 1 : -1;
        cells.push_back(cell);
    }
    return cells;
}

void Scaffold::onEnable() { restarted = true; }

void Scaffold::onDisable() { published.set({}); }

void Scaffold::onTick(LocalPlayer* player) {
    if (restarted.exchange(false)) {
        lastFeet.reset();
        groundLayer.reset();
        placedBlocks.clear();
    }
    fadePlacedBlocks();
    ClientInstance* clientInstance = Client::getClientInstance();
    BlockSource* region = clientInstance ? clientInstance->getRegion() : nullptr;
    PlayerInventory* inventory = player->getInventory();
    if (!region || !inventory || !player->getGameMode() || !player->isAlive() || player->isUsingItem()) return;
    const std::vector<BlockPos> path = choosePath(player);
    const bool isMissing = std::any_of(path.begin(), path.end(), [region](const BlockPos& position) { return BlockPlacer::isOpen(region, position); });
    const int blockSlot = isMissing ? findBlockSlot(*inventory) : -1;
    if (blockSlot < 0) return;
    const int selectedSlot = inventory->getSelectedSlot();
    inventory->setSelectedSlot(blockSlot);
    const int limit = static_cast<int>(blocksPerTick->value);
    int placed = 0;
    for (int step = 0; step < StepsPerPosition && placed < limit && BlockPlacer::isOpen(region, path.front()); ++step) {
        if (!placeTowards(player, region, path.front())) break;
        ++placed;
    }
    for (size_t index = 1; index < path.size() && placed < limit; ++index) {
        if (!BlockPlacer::isOpen(region, path[index])) continue;
        if (!place(player, region, path[index])) break;
        ++placed;
    }
    inventory->setSelectedSlot(selectedSlot);
    published.set(placedBlocks);
}

std::vector<BlockPos> Scaffold::choosePath(LocalPlayer* player) {
    const std::optional<BoundingBox> box = player->getBoundingBox();
    if (!box) return {};
    const Vec3 center = box->center();
    const Vec3 feet{ center.x, box->lower.y, center.z };
    const Vec3 velocity = player->getVelocity();
    Vec3 motion{ velocity.x, 0.0f, velocity.z };
    if (lastFeet) {
        const Vec3 moved{ feet.x - lastFeet->x, 0.0f, feet.z - lastFeet->z };
        const float distance = moved.horizontalLength();
        if (distance > motion.horizontalLength() && distance < LargestMotion) motion = moved;
    }
    lastFeet = feet;
    const int feetLayer = static_cast<int>(std::floor(feet.y + LayerTolerance));
    if (player->isOnGround()) groundLayer = feetLayer;
    int layer = feetLayer;
    const bool isRising = groundLayer && feetLayer > *groundLayer && !keepHeight->value;
    if (groundLayer && !isRising && feetLayer >= *groundLayer - 1)
        layer = *groundLayer;
    else if (!isRising && velocity.y < 0.0f)
        layer = static_cast<int>(std::floor(feet.y + velocity.y + LayerTolerance));
    const int depth = down->value && player->isSneaking() ? 2 : 1;
    return cellsBetween(feet, feet + motion * predict->value, layer - depth);
}

bool Scaffold::place(LocalPlayer* player, BlockSource* region, const BlockPos& position) {
    if (!BlockPlacer::place(player->getGameMode(), region, position)) return false;
    placedBlocks.push_back({ position, VisibleTicks });
    return true;
}

bool Scaffold::placeTowards(LocalPlayer* player, BlockSource* region, const BlockPos& target) {
    if (place(player, region, target)) return true;
    std::optional<BlockPos> closest;
    float shortest = std::numeric_limits<float>::max();
    for (int x = -SupportRadius; x <= SupportRadius; ++x) {
        for (int z = -SupportRadius; z <= SupportRadius; ++z) {
            const BlockPos candidate = target.offset(x, 0, z);
            const float distance = candidate.toVec3().distanceTo(target.toVec3());
            if (distance >= shortest || !BlockPlacer::isOpen(region, candidate) || !BlockPlacer::hasSupport(region, candidate)) continue;
            closest = candidate;
            shortest = distance;
        }
    }
    return closest && place(player, region, *closest);
}

void Scaffold::fadePlacedBlocks() {
    if (placedBlocks.empty()) return;
    for (PlacedBlock& block : placedBlocks) --block.ticksLeft;
    std::erase_if(placedBlocks, [](const PlacedBlock& block) { return block.ticksLeft <= 0; });
    published.set(placedBlocks);
}

void Scaffold::onRenderWorld() {
    if (!render->value) return;
    for (const PlacedBlock& block : published.get()) {
        Color outline = color->get();
        outline.alpha *= static_cast<float>(block.ticksLeft) / VisibleTicks;
        Color inside = outline;
        inside.alpha *= fill->value;
        WorldBox::draw(block.position.center(), { 1.0f, 1.0f, 1.0f }, inside, outline);
    }
}
