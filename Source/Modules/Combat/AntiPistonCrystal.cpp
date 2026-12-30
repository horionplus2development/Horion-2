#include "AntiPistonCrystal.h"

AntiPistonCrystal::AntiPistonCrystal() : Module("AntiPistonCrystal", "Blocks the spots people use to push crystals into you with pistons", Category::Combat) {
    worksOnLatest = true;
    switchMode = add<ModeSetting>("Switch", std::vector<std::string>{ "None", "Switch", "Silent" }, SilentSwitch);
    breakCrystals = add<ToggleSetting>("Break Crystals", true);
}

void AntiPistonCrystal::onDisable() {
    setStatus({});
    PlayerTick::post([this](LocalPlayer*) {
        if (isEnabled()) return;
        blockedCells.clear();
        sentCells.clear();
    });
}

void AntiPistonCrystal::onUpdate(LocalPlayer* player) {
    BlockSource* region = findRegion(player);
    const std::optional<BoundingBox> box = player->getBoundingBox();
    if (!region || !box) return;
    const Vec3 center = box->center();
    const std::vector<Actor*> actors = ActorList::collect(player);
    findAttacks(region, actors, BlockPos::containing({ center.x, box->lower.y + FeetTolerance, center.z }));
    findPower(region);
    if (blockedCells.empty() || player->isUsingItem()) return;
    std::vector<BlockPos> cells;
    for (const BlockPos& cell : blockedCells) {
        if (ModuleManager::get<PistonCrystal>()->isReserved(cell)) continue;
        if (BlockPlacer::isOpen(region, cell) && !HoleBuilder::contains(sentCells, cell)) cells.push_back(cell);
    }
    if (cells.empty()) return;
    sentCells.insert(sentCells.end(), cells.begin(), cells.end());
    clearObstacles(player, actors, cells);
    if (!cells.empty()) placeCells(player, region, cells);
}

void AntiPistonCrystal::onPriorityTick(LocalPlayer* player) {
    sentCells.clear();
    std::erase_if(blockedCells, [player](const BlockPos& cell) { return cell.center().distanceTo(player->getPosition()) > BlockRange; });
    setStatus(blockedCells.empty() ? std::string() : std::to_string(blockedCells.size()));
    BlockSource* region = findRegion(player);
    if (region && !player->isUsingItem()) resendMined(player, region);
}

BlockSource* AntiPistonCrystal::findRegion(LocalPlayer* player) {
    ClientInstance* clientInstance = Client::getClientInstance();
    const bool isReady = clientInstance && player->getInventory() && player->isAlive();
    return isReady ? clientInstance->getRegion() : nullptr;
}

bool AntiPistonCrystal::isPiston(BlockSource* region, const BlockPos& position) {
    const Block* block = region->getBlock(position);
    return block && (block->getName() == "piston" || block->getName() == "sticky_piston");
}

bool AntiPistonCrystal::isPower(BlockSource* region, const BlockPos& position) {
    const Block* block = region->getBlock(position);
    if (!block) return false;
    const std::string_view name = block->getName();
    return name.ends_with("_button") || std::find(std::begin(PowerBlocks), std::end(PowerBlocks), name) != std::end(PowerBlocks);
}

int AntiPistonCrystal::distanceSquared(const BlockPos& first, const BlockPos& second) {
    const int x = first.x - second.x;
    const int z = first.z - second.z;
    return x * x + z * z;
}

void AntiPistonCrystal::findAttacks(BlockSource* region, const std::vector<Actor*>& actors, const BlockPos& feet) {
    for (const Actor* actor : actors) {
        if (!actor->isEnderCrystal() || ModuleManager::get<PistonCrystal>()->ownsCrystal(actor->getPosition())) continue;
        const BlockPos crystal = BlockPos::containing(actor->getPosition() + Vec3{ 0.0f, FeetTolerance, 0.0f });
        const int height = crystal.y - feet.y;
        const bool isNear = std::abs(crystal.x - feet.x) <= CrystalRange && std::abs(crystal.z - feet.z) <= CrystalRange;
        if (isNear && height >= LowestCrystal && height <= HighestCrystal) findPistons(region, crystal, feet);
    }
}

void AntiPistonCrystal::findPistons(BlockSource* region, const BlockPos& crystal, const BlockPos& feet) {
    for (const BlockPos& push : PushDirections) {
        for (int distance = 1; distance <= LongestPush; ++distance) {
            const BlockPos piston = crystal.offset(-push.x * distance, 0, -push.z * distance);
            const BlockPos start = piston.offset(push.x, 0, push.z);
            const BlockPos end = start.offset(push.x, 0, push.z);
            if (distanceSquared(end, feet) >= distanceSquared(start, feet) || !isPiston(region, piston)) continue;
            if (ModuleManager::get<PistonCrystal>()->ownsPiston(piston)) continue;
            remember(start);
            remember(piston);
        }
    }
}

void AntiPistonCrystal::findPower(BlockSource* region) {
    const std::vector<BlockPos> knownCells = blockedCells;
    for (const BlockPos& cell : knownCells) {
        if (!isPiston(region, cell)) continue;
        for (const BlockPos& neighbor : Neighbors) {
            const BlockPos power = cell.offset(neighbor.x, neighbor.y, neighbor.z);
            if (isPower(region, power)) remember(power);
        }
    }
}

void AntiPistonCrystal::remember(const BlockPos& cell) {
    if (!ModuleManager::get<PistonCrystal>()->isReserved(cell) && !HoleBuilder::contains(blockedCells, cell)) blockedCells.push_back(cell);
}

void AntiPistonCrystal::clearObstacles(LocalPlayer* player, const std::vector<Actor*>& actors, std::vector<BlockPos>& cells) const {
    for (const Actor* actor : actors) {
        const std::optional<BoundingBox> box = HoleBuilder::findObstacle(player, actor);
        if (!box) continue;
        const auto isBlocked = [&box](const BlockPos& cell) { return HoleBuilder::isTouching(cell, *box); };
        if (!breakCrystals->value || !actor->isEnderCrystal() || ModuleManager::get<PistonCrystal>()->ownsCrystal(actor->getPosition()))
            std::erase_if(cells, isBlocked);
        else if (std::any_of(cells.begin(), cells.end(), isBlocked))
            PlayerPackets::sendAttack(player, actor->getRuntimeId(), player->getInventory()->getSelectedSlot());
    }
}

void AntiPistonCrystal::placeCells(LocalPlayer* player, BlockSource* region, const std::vector<BlockPos>& cells) const {
    HeldSlot held(player);
    const int slot = player->getInventory()->chooseHotbarSlot(HoleBuilder::BlockName, held.getRestingSlot(), switchMode->selected != NoSwitch);
    if (slot < 0) return;
    held.use(slot, switchMode->selected == NormalSwitch);
    for (const BlockPos& cell : cells) {
        if (HoleBuilder::placeBlock(player, region, cell) && !BlockPlacer::isOpen(region, cell)) CombatPause::hold(1);
    }
}

void AntiPistonCrystal::resendMined(LocalPlayer* player, BlockSource* region) const {
    std::vector<BlockPos> minedCells;
    for (const BlockPos& cell : blockedCells) {
        if (ModuleManager::get<PistonCrystal>()->isReserved(cell)) continue;
        if (!BlockPlacer::isOpen(region, cell) && MinedBlocks::contains(cell)) minedCells.push_back(cell);
    }
    if (minedCells.empty()) return;
    HeldSlot held(player);
    const int slot = player->getInventory()->chooseHotbarSlot(HoleBuilder::BlockName, held.getRestingSlot(), switchMode->selected != NoSwitch);
    if (slot < 0) return;
    held.use(slot, switchMode->selected == NormalSwitch);
    for (const BlockPos& cell : minedCells) {
        const std::optional<BlockPlacer::Support> support = BlockPlacer::findSupport(region, cell);
        if (support) PlayerPackets::sendPlace(player, support->position, region->getBlock(support->position), support->face, slot);
    }
}
