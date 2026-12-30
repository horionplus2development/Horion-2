#include "AntiCity.h"

AntiCity::AntiCity() : Module("AntiCity", "stop gay japs from mining ur hole", Category::Combat) {
    worksOnLatest = true;
    switchMode = add<ModeSetting>("Switch", std::vector<std::string>{ "None", "Switch", "Silent" }, SilentSwitch);
}

void AntiCity::onDisable() { setStatus({}); }

void AntiCity::onPriorityTick(LocalPlayer* player) {
    setStatus(switchMode->current());
    ClientInstance* clientInstance = Client::getClientInstance();
    BlockSource* region = clientInstance ? clientInstance->getRegion() : nullptr;
    const std::optional<BoundingBox> box = player->getBoundingBox();
    PlayerInventory* inventory = player->getInventory();
    if (!region || !box || !inventory || !player->isAlive() || player->isUsingItem()) return;
    std::vector<BlockPos> covers = findCovers(region, *box);
    if (covers.empty()) return;
    clearBlockedCovers(player, covers);
    if (covers.empty()) return;
    HeldSlot held(player);
    const int slot = inventory->chooseHotbarSlot(HoleBuilder::BlockName, held.getRestingSlot(), switchMode->selected != NoSwitch);
    if (slot < 0) return;
    held.use(slot, switchMode->selected == NormalSwitch);
    for (const BlockPos& cover : covers) {
        if (HoleBuilder::placeBlock(player, region, cover) && !BlockPlacer::isOpen(region, cover)) CombatPause::hold(1);
    }
}

std::vector<BlockPos> AntiCity::findCovers(BlockSource* region, const BoundingBox& box) {
    const std::vector<BlockPos> footprint = HoleBuilder::findFootprint(region, box);
    const std::vector<BlockPos> walls = HoleBuilder::findCells(footprint);
    std::vector<BlockPos> covers;
    for (const BlockPos& wall : walls) {
        const bool isMined = MinedBlocks::contains(wall);
        if (!isMined && BlockPlacer::isOpen(region, wall)) return {};
        if (!isMined) continue;
        for (const BlockPos& direction : Directions) {
            const BlockPos cover = wall.offset(direction.x, direction.y, direction.z);
            const bool isKnown = HoleBuilder::contains(footprint, cover) || HoleBuilder::contains(walls, cover) || HoleBuilder::contains(covers, cover);
            if (!isKnown && BlockPlacer::isOpen(region, cover)) covers.push_back(cover);
        }
    }
    return covers;
}

void AntiCity::clearBlockedCovers(LocalPlayer* player, std::vector<BlockPos>& covers) {
    for (const Actor* actor : ActorList::collect(player)) {
        const std::optional<BoundingBox> box = HoleBuilder::findObstacle(player, actor);
        if (!box) continue;
        const auto isBlocked = [&box](const BlockPos& cover) { return HoleBuilder::isTouching(cover, *box); };
        if (!actor->isEnderCrystal())
            std::erase_if(covers, isBlocked);
        else if (std::any_of(covers.begin(), covers.end(), isBlocked))
            PlayerPackets::sendAttack(player, actor->getRuntimeId(), player->getInventory()->getSelectedSlot());
    }
}
