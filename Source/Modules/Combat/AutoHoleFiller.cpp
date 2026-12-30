#include "AutoHoleFiller.h"

AutoHoleFiller::AutoHoleFiller() : Module("AutoHoleFiller", "Fills holes with obsidian before enemies get in", Category::Combat) {
    worksOnLatest = true;
    range = add<SliderSetting>("Range", 6.0f, 1.0f, 8.0f, 0.5f);
    enemyRadius = add<SliderSetting>("Enemy Radius", 2.5f, 0.5f, 8.0f, 0.5f);
    predictTicks = add<SliderSetting>("Predict Ticks", 6.0f, 0.0f, 20.0f, 1.0f);
    replacePackets = add<SliderSetting>("Replace Packets", 2.0f, 1.0f, 5.0f, 1.0f);
    switchMode = add<ModeSetting>("Switch", std::vector<std::string>{ "Silent", "Normal" }, SilentSwitch);
    doubleHoles = add<ToggleSetting>("Double Holes", true);
    keepsOwnHole = add<ToggleSetting>("Keep Own Hole", true);
    breakCrystals = add<ToggleSetting>("Break Crystals", true);
}

void AutoHoleFiller::onDisable() {
    setStatus({});
    PlayerTick::post([this](LocalPlayer*) {
        if (isEnabled()) return;
        targets.clear();
        filledCells.clear();
    });
}

void AutoHoleFiller::onUpdate(LocalPlayer* player) {
    if (targets.empty()) return;
    if (BlockSource* region = findRegion(player)) placeTargets(player, region);
}

void AutoHoleFiller::onPriorityTick(LocalPlayer* player) {
    targets.clear();
    sentCells.clear();
    BlockSource* region = findRegion(player);
    const std::optional<BoundingBox> box = player->getBoundingBox();
    if (!region || !box) return;
    std::erase_if(filledCells,
        [this, player, region](const BlockPos& cell) { return !isInRange(player, cell) || (BlockPlacer::isOpen(region, cell) && !MinedBlocks::contains(cell)); });
    for (const BlockPos& cell : filledCells) {
        if (MinedBlocks::contains(cell)) targets.push_back(cell);
    }
    const Vec3 center = box->center();
    const std::vector<Actor*> actors = ActorList::collect(player);
    for (const Hole& hole : findHoles(player, region, findEnemies(player, actors), { center.x, box->lower.y, center.z })) {
        if (!HoleBuilder::contains(targets, hole.position)) targets.push_back(hole.position);
    }
    const PlayerInventory* inventory = player->getInventory();
    const int obsidianSlot = inventory->findItem(HoleBuilder::BlockName);
    setStatus(obsidianSlot >= 0 && obsidianSlot < PlayerInventory::HotbarSize ? std::to_string(targets.size()) : "No obsidian");
    if (targets.empty()) return;
    readObstacles(player, region, actors);
    replaceEarly(player, region);
    placeTargets(player, region);
}

BlockSource* AutoHoleFiller::findRegion(LocalPlayer* player) {
    ClientInstance* clientInstance = Client::getClientInstance();
    const bool isReady = clientInstance && player->getInventory() && player->isAlive() && !player->isUsingItem();
    return isReady ? clientInstance->getRegion() : nullptr;
}

bool AutoHoleFiller::isSafe(BlockSource* region, const BlockPos& position) {
    const Block* block = region->getBlock(position);
    return block && std::find(std::begin(SafeBlocks), std::end(SafeBlocks), block->getName()) != std::end(SafeBlocks);
}

bool AutoHoleFiller::isClear(BlockSource* region, const BlockPos& position) {
    for (int above = 0; above < ClearBlocks; ++above) {
        if (!BlockPlacer::isOpen(region, position.offset(0, above, 0))) return false;
    }
    return true;
}

bool AutoHoleFiller::isOtherHalf(BlockSource* region, const BlockPos& position, const BlockPos& firstHalf) {
    if (!isClear(region, position) || !isSafe(region, position.offset(0, -1, 0))) return false;
    return std::all_of(std::begin(Sides), std::end(Sides), [&](const BlockPos& side) {
        const BlockPos wall = position.offset(side.x, side.y, side.z);
        return wall == firstHalf || isSafe(region, wall);
    });
}

bool AutoHoleFiller::isHole(BlockSource* region, const BlockPos& position, bool allowsDouble) {
    if (!isClear(region, position) || !isSafe(region, position.offset(0, -1, 0))) return false;
    bool mayOpen = allowsDouble;
    for (const BlockPos& side : Sides) {
        const BlockPos wall = position.offset(side.x, side.y, side.z);
        if (isSafe(region, wall)) continue;
        if (!mayOpen || !isOtherHalf(region, wall, position)) return false;
        mayOpen = false;
    }
    return true;
}

float AutoHoleFiller::distanceToPath(const Enemy& enemy, const BlockPos& position) {
    const Vec3 path = enemy.destination - enemy.feet;
    Vec3 offset = position.center() - enemy.feet;
    offset.y = 0.0f;
    const float length = path.dot(path);
    const float progress = length > 0.0f ? std::clamp(offset.dot(path) / length, 0.0f, 1.0f) : 0.0f;
    return (offset - path * progress).length();
}

bool AutoHoleFiller::isInRange(const LocalPlayer* player, const BlockPos& position) const { return position.center().distanceTo(player->getPosition()) <= range->value; }

std::vector<AutoHoleFiller::Enemy> AutoHoleFiller::findEnemies(LocalPlayer* player, const std::vector<Actor*>& actors) const {
    std::vector<Enemy> enemies;
    for (Actor* actor : actors) {
        if (actor == player || !Friends::isEnemy(actor)) continue;
        const std::optional<BoundingBox> box = actor->getBoundingBox();
        if (!box) continue;
        const Vec3 center = box->center();
        const Vec3 feet{ center.x, box->lower.y, center.z };
        Vec3 motion = actor->getPosition() - actor->getPreviousPosition();
        motion.y = 0.0f;
        if (motion.length() > FastestMotion) motion = {};
        enemies.push_back({ feet, feet + motion * predictTicks->value });
    }
    return enemies;
}

std::vector<AutoHoleFiller::Hole> AutoHoleFiller::findHoles(LocalPlayer* player, BlockSource* region, const std::vector<Enemy>& enemies, const Vec3& ownFeet) const {
    std::vector<Hole> holes;
    if (enemies.empty()) return holes;
    const BlockPos middle = BlockPos::containing(player->getPosition());
    const int reach = static_cast<int>(std::ceil(range->value));
    for (int x = -reach; x <= reach; ++x) {
        for (int y = -reach; y <= reach; ++y) {
            for (int z = -reach; z <= reach; ++z) {
                const BlockPos position = middle.offset(x, y, z);
                if (!isInRange(player, position)) continue;
                float nearest = std::numeric_limits<float>::max();
                for (const Enemy& enemy : enemies) {
                    const float above = enemy.feet.y - static_cast<float>(position.y);
                    if (above >= LowestAbove && above <= HighestAbove) nearest = std::min(nearest, distanceToPath(enemy, position));
                }
                if (nearest > enemyRadius->value || !isHole(region, position, doubleHoles->value)) continue;
                holes.push_back({ position, nearest, (position.toVec3() + Vec3{ 0.5f, 0.0f, 0.5f }).distanceTo(ownFeet) });
            }
        }
    }
    if (keepsOwnHole->value) keepOwnHole(region, ownFeet, holes);
    std::sort(holes.begin(), holes.end(), [](const Hole& first, const Hole& second) { return first.enemyDistance < second.enemyDistance; });
    return holes;
}

void AutoHoleFiller::keepOwnHole(BlockSource* region, const Vec3& ownFeet, std::vector<Hole>& holes) const {
    if (isHole(region, BlockPos::containing(ownFeet + Vec3{ 0.0f, FeetTolerance, 0.0f }), true)) return;
    const auto own = std::min_element(holes.begin(), holes.end(), [](const Hole& first, const Hole& second) { return first.ownDistance < second.ownDistance; });
    if (own != holes.end() && own->ownDistance <= OwnHoleRange && own->ownDistance < own->enemyDistance) holes.erase(own);
}

void AutoHoleFiller::readObstacles(LocalPlayer* player, BlockSource* region, const std::vector<Actor*>& actors) {
    obstacles.clear();
    for (const Actor* actor : actors) {
        const std::optional<BoundingBox> box = HoleBuilder::stopsBlocks(actor) ? HoleBuilder::findObstacle(player, actor) : std::nullopt;
        if (!box) continue;
        const bool isBlocking =
            std::any_of(targets.begin(), targets.end(), [&](const BlockPos& cell) { return BlockPlacer::isOpen(region, cell) && HoleBuilder::isTouching(cell, *box); });
        if (!isBlocking) continue;
        if (breakCrystals->value && actor->isEnderCrystal())
            PlayerPackets::sendAttack(player, actor->getRuntimeId(), player->getInventory()->getSelectedSlot());
        else
            obstacles.push_back(*box);
    }
}

void AutoHoleFiller::placeTargets(LocalPlayer* player, BlockSource* region) {
    std::vector<BlockPos> cells;
    for (const BlockPos& cell : targets) {
        const bool isBlocked = std::any_of(obstacles.begin(), obstacles.end(), [&cell](const BoundingBox& box) { return HoleBuilder::isTouching(cell, box); });
        if (!isBlocked && BlockPlacer::isOpen(region, cell) && !HoleBuilder::contains(sentCells, cell)) cells.push_back(cell);
    }
    if (cells.empty()) return;
    HeldSlot held(player);
    const int slot = player->getInventory()->chooseHotbarSlot(HoleBuilder::BlockName, held.getRestingSlot(), true);
    if (slot < 0) return;
    held.use(slot, switchMode->selected == NormalSwitch);
    for (const BlockPos& cell : cells) {
        sentCells.push_back(cell);
        if (HoleBuilder::placeBlock(player, region, cell) && !HoleBuilder::contains(filledCells, cell)) filledCells.push_back(cell);
    }
}

void AutoHoleFiller::replaceEarly(LocalPlayer* player, BlockSource* region) const {
    std::vector<BlockPos> cells;
    for (const BlockPos& cell : targets) {
        if (MinedBlocks::contains(cell) && !BlockPlacer::isOpen(region, cell)) cells.push_back(cell);
    }
    if (cells.empty()) return;
    HeldSlot held(player);
    const int slot = player->getInventory()->chooseHotbarSlot(HoleBuilder::BlockName, held.getRestingSlot(), true);
    if (slot < 0) return;
    held.use(slot, switchMode->selected == NormalSwitch);
    const int packets = static_cast<int>(replacePackets->value);
    for (const BlockPos& cell : cells) {
        const std::optional<BlockPlacer::Support> support = BlockPlacer::findSupport(region, cell);
        for (int packet = 0; support && packet < packets; ++packet)
            PlayerPackets::sendPlace(player, support->position, region->getBlock(support->position), support->face, slot);
    }
}
