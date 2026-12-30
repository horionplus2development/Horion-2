#include "AutoCity.h"

AutoCity::AutoCity() : Module("AutoCity", "auto mines peoples surrounds", Category::Combat) {
    worksOnLatest = true;
    holdsFire = add<ToggleSetting>("Hold Fire", true);
}

void AutoCity::onDisable() {
    cityWall.reset();
    minedBlock.reset();
    quietTicks = 0;
    isWallOpen = false;
    setStatus({});
    if (std::exchange(startedMiner, false)) ModuleManager::get<PacketMine>()->setEnabled(false);
}

void AutoCity::onTick(LocalPlayer* player) {
    isWallOpen = false;
    ClientInstance* clientInstance = Client::getClientInstance();
    BlockSource* region = clientInstance ? clientInstance->getRegion() : nullptr;
    if (!region || !player->getGameMode() || !player->isAlive() || player->isUsingItem()) return;
    auto* miner = ModuleManager::get<PacketMine>();
    if (!miner->isEnabled()) {
        miner->setEnabled(true);
        startedMiner = true;
    }
    const std::vector<Actor*> enemies = findEnemies(player);
    if (cityWall && !isBeside(region, enemies, *cityWall)) cityWall.reset();
    isWallOpen = cityWall && BlockPlacer::isOpen(region, *cityWall);
    const std::optional<BlockPos> current = miner->getTarget();
    if (current && current != minedBlock) return;
    for (Actor* enemy : enemies) {
        const std::optional<BlockPos> wall = chooseWall(player, region, *miner, enemy);
        if (!wall) continue;
        setStatus(GameText::plainName(enemy->getNameTag()));
        const BlockPos cover = wall->offset(0, 1, 0);
        const bool isCovered = clearsCovers && holdsCrystal(region, *wall) && !BlockPlacer::isOpen(region, cover) && miner->canMine(player, cover);
        cityWall = wall;
        minedBlock = isCovered ? cover : *wall;
        if (current != minedBlock) player->getGameMode()->startDestroyBlock(BlockPos(*minedBlock), TopFace);
        miner->pauseCombat(1);
        holdFire(*miner, *wall);
        return;
    }
    setStatus({});
}

void AutoCity::holdFire(const PacketMine& miner, const BlockPos& wall) {
    const std::optional<int> ticksLeft = miner.getTarget() == wall ? miner.getTicksLeft() : std::nullopt;
    const bool breaksSoon = ticksLeft && *ticksLeft <= QuietTicks;
    quietTicks = breaksSoon ? quietTicks + 1 : 0;
    if (holdsFire->value && breaksSoon && quietTicks <= MostQuietTicks) CombatPause::hold(1);
}

std::vector<Actor*> AutoCity::findEnemies(LocalPlayer* player) const {
    const Vec3 eyes = player->getPosition();
    std::vector<std::pair<float, Actor*>> found;
    for (Actor* actor : ActorList::collect(player)) {
        const float distance = actor->getPosition().distanceTo(eyes);
        if (actor != player && distance <= LongestRange && Friends::isEnemy(actor)) found.emplace_back(distance, actor);
    }
    std::sort(found.begin(), found.end());
    std::vector<Actor*> enemies;
    for (const auto& [distance, enemy] : found) enemies.push_back(enemy);
    return enemies;
}

std::vector<BlockPos> AutoCity::findWalls(BlockSource* region, const BoundingBox& box) {
    const std::vector<BlockPos> footprint = HoleBuilder::findFootprint(region, box);
    std::vector<BlockPos> walls = HoleBuilder::findCells(footprint);
    std::erase_if(walls, [&footprint](const BlockPos& wall) { return wall.y != footprint.front().y; });
    return walls;
}

bool AutoCity::holdsCrystal(BlockSource* region, const BlockPos& wall) {
    const Block* base = region->getBlock(wall.offset(0, -1, 0));
    return base && (base->getName() == "obsidian" || base->getName() == "bedrock");
}

bool AutoCity::isBeside(BlockSource* region, const std::vector<Actor*>& enemies, const BlockPos& wall) {
    return std::any_of(enemies.begin(), enemies.end(), [&](const Actor* enemy) {
        const std::optional<BoundingBox> box = enemy->getBoundingBox();
        return box && HoleBuilder::contains(findWalls(region, *box), wall);
    });
}

std::optional<BlockPos> AutoCity::chooseWall(LocalPlayer* player, BlockSource* region, const PacketMine& miner, Actor* enemy) const {
    const std::optional<BoundingBox> box = enemy->getBoundingBox();
    const std::optional<BoundingBox> ownBox = player->getBoundingBox();
    if (!box || !ownBox) return std::nullopt;
    const std::vector<BlockPos> walls = findWalls(region, *box);
    if (std::any_of(walls.begin(), walls.end(), [region](const BlockPos& wall) { return BlockPlacer::isOpen(region, wall); })) return std::nullopt;
    const std::vector<BlockPos> ownWalls = findWalls(region, *ownBox);
    std::optional<BlockPos> best;
    std::tuple<bool, bool, float> bestScore;
    for (const BlockPos& wall : walls) {
        if (HoleBuilder::contains(ownWalls, wall) || !miner.canMine(player, wall)) continue;
        const BlockPos cover = wall.offset(0, 1, 0);
        const bool isClear = BlockPlacer::isOpen(region, cover) || (clearsCovers && miner.canMine(player, cover));
        const std::tuple score{ isClear && holdsCrystal(region, wall), cityWall == wall, -wall.center().distanceTo(player->getPosition()) };
        if (best && score <= bestScore) continue;
        best = wall;
        bestScore = score;
    }
    return best;
}
