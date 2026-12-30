#include "Surround.h"

Surround::Surround() : Module("Surround", "anti crystals", Category::Combat) {
    worksOnLatest = true;
    instant = add<ToggleSetting>("Instant", false);
    placeDelay = add<SliderSetting>("Place Delay", 0.0f, 0.0f, 20.0f, 1.0f);
    blocksPerTick = add<SliderSetting>("Blocks Per Tick", 8.0f, 1.0f, 20.0f, 1.0f);
    switchMode = add<ModeSetting>("Switch", std::vector<std::string>{ "None", "Switch", "Silent" }, SilentSwitch);
    breakCrystals = add<ToggleSetting>("Break Crystals", true);
    jumpDisable = add<ToggleSetting>("Jump Disable", true);
    stopOnEat = add<ToggleSetting>("Stop On Eat", true);
    stopOnPlace = add<ToggleSetting>("Stop On Place", true);
    placeDelay->showWhen([this] { return !instant->value; });
    blocksPerTick->showWhen([this] { return !instant->value; });
}

void Surround::onEnable() { sentCells.clear(); }

void Surround::onDisable() { setStatus({}); }

void Surround::onUpdate(LocalPlayer* player) {
    if (instant->value) placeInstantly(player, false);
}

void Surround::onPriorityTick(LocalPlayer* player) {
    const bool canPlace = isDue(ticksUntilPlace);
    const bool wasPlacing = std::exchange(isPlacing, false);
    if (jumpDisable->value && !player->isOnGround() && player->getVelocity().y > 0.0f) {
        setEnabled(false);
        return;
    }
    setStatus(switchMode->current());
    if (instant->value) {
        sentCells.clear();
        placeInstantly(player, true);
        return;
    }
    BlockSource* region = findRegion(player);
    const std::optional<BoundingBox> box = player->getBoundingBox();
    if (!region || !box) return;
    std::vector<BlockPos> cells = HoleBuilder::findCells(HoleBuilder::findFootprint(region, *box));
    std::erase_if(cells, [region](const BlockPos& cell) { return !BlockPlacer::isOpen(region, cell); });
    if (cells.empty()) return;
    clearBlockedCells(player, cells);
    if (cells.empty()) return;
    isPlacing = canPlace ? placeCells(player, region, cells) : wasPlacing;
    if (isPlacing) pauseOthers();
}

void Surround::placeInstantly(LocalPlayer* player, bool resendsMined) {
    BlockSource* region = findRegion(player);
    const std::optional<BoundingBox> box = player->getBoundingBox();
    if (!region || !box) return;
    std::vector<BlockPos> openCells;
    std::vector<BlockPos> minedCells;
    for (const BlockPos& cell : HoleBuilder::findCells(HoleBuilder::findFootprint(region, *box))) {
        if (!BlockPlacer::isOpen(region, cell)) {
            if (resendsMined && MinedBlocks::contains(cell)) minedCells.push_back(cell);
        } else if (!HoleBuilder::contains(sentCells, cell))
            openCells.push_back(cell);
    }
    if (!minedCells.empty()) resendCells(player, region, minedCells);
    if (openCells.empty()) return;
    sentCells.insert(sentCells.end(), openCells.begin(), openCells.end());
    clearBlockedCells(player, openCells);
    if (openCells.empty() || !placeCells(player, region, openCells)) return;
    if (std::any_of(openCells.begin(), openCells.end(), [region](const BlockPos& cell) { return !BlockPlacer::isOpen(region, cell); })) pauseOthers();
}

void Surround::resendCells(LocalPlayer* player, BlockSource* region, const std::vector<BlockPos>& cells) const {
    HeldSlot held(player);
    const int slot = player->getInventory()->chooseHotbarSlot(HoleBuilder::BlockName, held.getRestingSlot(), switchMode->selected != NoSwitch);
    if (slot < 0) return;
    held.use(slot, switchMode->selected == NormalSwitch);
    for (const BlockPos& cell : cells) {
        const std::optional<BlockPlacer::Support> support = BlockPlacer::findSupport(region, cell);
        if (support) PlayerPackets::sendPlace(player, support->position, region->getBlock(support->position), support->face, slot);
    }
}

void Surround::pauseOthers() const {
    if (stopOnPlace->value) CombatPause::hold(1);
}

BlockSource* Surround::findRegion(LocalPlayer* player) const {
    ClientInstance* clientInstance = Client::getClientInstance();
    const bool waits = stopOnEat->value && player->isUsingItem();
    const bool isReady = clientInstance && player->getInventory() && player->isAlive() && player->isOnGround() && !waits;
    return isReady ? clientInstance->getRegion() : nullptr;
}

void Surround::clearBlockedCells(LocalPlayer* player, std::vector<BlockPos>& cells) const {
    for (Actor* actor : ActorList::collect(player)) {
        const std::optional<BoundingBox> box = actor != player ? HoleBuilder::findObstacle(player, actor) : std::nullopt;
        if (!box) continue;
        const auto isBlocked = [&box](const BlockPos& cell) { return HoleBuilder::isTouching(cell, *box); };
        if (std::none_of(cells.begin(), cells.end(), isBlocked)) continue;
        const bool breaks = breakCrystals->value && actor->isEnderCrystal();
        if (breaks) PlayerPackets::sendAttack(player, actor->getRuntimeId(), player->getInventory()->getSelectedSlot());
        if (!breaks || !instant->value) std::erase_if(cells, isBlocked);
    }
}

int Surround::place(LocalPlayer* player, BlockSource* region, const BlockPos& position) {
    if (HoleBuilder::placeBlock(player, region, position)) return 1;
    if (!HoleBuilder::placeBlock(player, region, position.offset(0, -1, 0))) return 0;
    return HoleBuilder::placeBlock(player, region, position) ? 2 : 1;
}

bool Surround::placeCells(LocalPlayer* player, BlockSource* region, const std::vector<BlockPos>& cells) {
    HeldSlot held(player);
    const int slot = player->getInventory()->chooseHotbarSlot(HoleBuilder::BlockName, held.getRestingSlot(), switchMode->selected != NoSwitch);
    if (slot < 0) return false;
    held.use(slot, switchMode->selected == NormalSwitch);
    const int limit = instant->value ? std::numeric_limits<int>::max() : static_cast<int>(blocksPerTick->value);
    int placed = 0;
    for (const BlockPos& cell : cells) {
        if (placed >= limit) break;
        placed += place(player, region, cell);
    }
    if (placed == 0) return false;
    ticksUntilPlace = static_cast<int>(placeDelay->value);
    return true;
}
