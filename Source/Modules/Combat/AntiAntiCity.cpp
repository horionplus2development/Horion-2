#include "AntiAntiCity.h"

AntiAntiCity::AntiAntiCity() : Module("AntiAntiCity", "Gets AutoCity past players who use AntiCity and Surround", Category::Combat) { worksOnLatest = true; }

void AntiAntiCity::onDisable() {
    auto* city = ModuleManager::get<AutoCity>();
    city->setClearsCovers(false);
    if (std::exchange(startedCity, false)) city->setEnabled(false);
}

void AntiAntiCity::onTick(LocalPlayer* player) {
    auto* city = ModuleManager::get<AutoCity>();
    city->setClearsCovers(true);
    if (!city->isEnabled()) {
        city->setEnabled(true);
        startedCity = true;
    }
    const std::optional<BlockPos> wall = city->getCityWall();
    ClientInstance* clientInstance = Client::getClientInstance();
    BlockSource* region = clientInstance ? clientInstance->getRegion() : nullptr;
    if (!wall || !region || !player->isAlive() || player->isUsingItem()) return;
    if (!breakCrystal(player, *wall) && BlockPlacer::isOpen(region, *wall)) placeCrystal(player, *wall);
}

void AntiAntiCity::onBreakSent(LocalPlayer* player, const BlockPos& position) {
    if (ModuleManager::get<AutoCity>()->getCityWall() == position) placeCrystal(player, position);
}

void AntiAntiCity::placeCrystal(LocalPlayer* player, const BlockPos& wall) {
    ClientInstance* clientInstance = Client::getClientInstance();
    BlockSource* region = clientInstance ? clientInstance->getRegion() : nullptr;
    if (!region || !player->getInventory()) return;
    HeldSlot held(player);
    const int slot = player->getInventory()->chooseHotbarSlot(CrystalName, held.getRestingSlot(), true);
    if (slot < 0) return;
    held.use(slot, false);
    const BlockPos base = wall.offset(0, -1, 0);
    PlayerPackets::sendPlace(player, base, region->getBlock(base), TopFace, slot);
}

bool AntiAntiCity::breakCrystal(LocalPlayer* player, const BlockPos& wall) {
    if (!player->getInventory()) return false;
    const Vec3 bottom = wall.toVec3() + Vec3{ 0.5f, 0.0f, 0.5f };
    for (const Actor* actor : ActorList::collect(player)) {
        if (actor->getPosition().distanceTo(bottom) > 0.5f || !actor->isEnderCrystal()) continue;
        PlayerPackets::sendAttack(player, actor->getRuntimeId(), player->getInventory()->getSelectedSlot());
        return true;
    }
    return false;
}
