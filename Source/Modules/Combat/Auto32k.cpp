#include "Auto32k.h"

Auto32k::Auto32k() : Module("Auto32k", "Takes 32k swords out of a hopper and kills people while it is open", Category::Combat) {
    worksOnLatest = true;
    autoPlace = add<ToggleSetting>("Auto Place", true);
    range = add<SliderSetting>("Range", 5.0f, 1.0f, 8.0f, 0.1f);
    delay = add<SliderSetting>("Delay", 1.0f, 0.0f, 20.0f, 1.0f);
    swing = add<ToggleSetting>("Swing", true);
}

void Auto32k::onEnable() {
    PlayerTick::post([this](LocalPlayer*) {
        spot.reset();
        stage = Stage::PlaceHopper;
        ticksInStage = 0;
        ticksUntilClick = 0;
        ticksUntilTake = 0;
        ticksUntilAttack = 0;
        wasOpen = false;
    });
}

void Auto32k::onDisable() {
    setStatus({});
    PlayerTick::post([this](LocalPlayer* player) {
        if (!isEnabled()) releaseSneak(player);
    });
}

void Auto32k::onPriorityTick(LocalPlayer* player) {
    PlayerInventory* inventory = player->getInventory();
    if (!inventory || !player->isAlive()) return;
    OpenContainer* hopper = player->getOpenHopper();
    if (!hopper) {
        if (wasOpen)
            setEnabled(false);
        else if (autoPlace->value)
            build(player);
        else
            setStatus("Open a hopper");
        return;
    }
    wasOpen = true;
    releaseSneak(player);
    CombatPause::hold(1);
    const int sword = findSword(inventory);
    if (sword < 0) {
        takeSword(player, hopper);
        return;
    }
    if (player->isUsingItem()) return;
    inventory->setSelectedSlot(sword);
    ServerHand::hold(sword);
    attack(player, sword);
}

void Auto32k::takeSword(LocalPlayer* player, OpenContainer* hopper) {
    const bool canTake = isDue(ticksUntilTake);
    int best = -1;
    int highest = NormalSharpness;
    for (int slot = 0; slot < OpenContainer::HopperSize; ++slot) {
        const int level = ItemEnchants::sharpnessLevel(hopper->getItem(slot));
        if (level <= highest) continue;
        best = slot;
        highest = level;
    }
    const int space = findSpace(player->getInventory());
    setStatus(best < 0 ? "No 32k" : space < 0 ? "No space" : "Taking");
    if (best < 0 || space < 0 || !canTake) return;
    if (PlayerPackets::takeFromContainer(player, hopper, best, space)) ticksUntilTake = RetryTicks;
}

void Auto32k::attack(LocalPlayer* player, int slot) {
    const bool canAttack = isDue(ticksUntilAttack);
    const std::vector<Actor*> targets = findTargets(player, range->value);
    setStatus(std::to_string(targets.size()));
    if (targets.empty() || !canAttack) return;
    for (const Actor* target : targets) PlayerPackets::sendAttack(player, target->getRuntimeId(), slot);
    if (swing->value) player->swing();
    ticksUntilAttack = static_cast<int>(delay->value);
}

void Auto32k::build(LocalPlayer* player) {
    ClientInstance* clientInstance = Client::getClientInstance();
    BlockSource* region = clientInstance ? clientInstance->getRegion() : nullptr;
    if (!region || player->isUsingItem()) return;
    if (!spot || !isInReach(player, *spot)) spot = findSpot(player, region);
    const PlayerInventory* inventory = player->getInventory();
    const int hopperSlot = inventory->chooseHotbarSlot(HopperName, inventory->getSelectedSlot(), true);
    const int shulkerSlot = findShulker(inventory);
    const Block* base = spot ? region->getBlock(*spot) : nullptr;
    const bool hasHopper = base && base->getName() == HopperName;
    const bool hasShulker = hasHopper && isBuilt(region, *spot);
    const bool isMissing = !hasShulker && (shulkerSlot < 0 || (!hasHopper && hopperSlot < 0));
    if (!spot || isMissing) {
        setStatus(!spot ? "No spot" : shulkerSlot < 0 ? "No shulker" : "No hopper");
        releaseSneak(player);
        return;
    }
    CombatPause::hold(1);
    enter(hasShulker ? Stage::OpenHopper : hasHopper ? Stage::PlaceShulker : Stage::PlaceHopper);
    if (stage == Stage::PlaceShulker) {
        holdSneak(player, true);
        isSneaking = true;
    } else
        releaseSneak(player);
    setStatus(stage == Stage::OpenHopper ? "Opening" : "Placing");
    if (stage == Stage::PlaceHopper) {
        if (!BlockPlacer::isOpen(region, *spot))
            spot.reset();
        else
            click(player, region, spot->offset(0, -1, 0), hopperSlot);
    } else if (ticksInStage >= SneakTicks)
        click(player, region, *spot, stage == Stage::PlaceShulker ? shulkerSlot : inventory->getSelectedSlot());
}

void Auto32k::enter(Stage next) {
    if (next != std::exchange(stage, next)) {
        ticksInStage = 0;
        ticksUntilClick = 0;
    }
    ++ticksInStage;
}

void Auto32k::click(LocalPlayer* player, BlockSource* region, const BlockPos& base, int slot) {
    if (isDue(ticksUntilClick) && PlayerPackets::sendPlace(player, base, region->getBlock(base), TopFace, slot)) ticksUntilClick = RetryTicks;
}

void Auto32k::holdSneak(LocalPlayer* player, bool held) {
    if (MoveInput* input = MoveInput::of(player)) input->hold(MoveKey::Sneak, held);
}

void Auto32k::releaseSneak(LocalPlayer* player) {
    if (std::exchange(isSneaking, false)) holdSneak(player, false);
}

bool Auto32k::isBuilt(BlockSource* region, const BlockPos& cell) {
    const Block* hopper = region->getBlock(cell);
    const Block* shulker = region->getBlock(cell.offset(0, 1, 0));
    return hopper && shulker && hopper->getName() == HopperName && isShulker(shulker->getName());
}

bool Auto32k::isInReach(const LocalPlayer* player, const BlockPos& cell) { return cell.offset(0, 1, 0).toVec3().distanceTo(player->getPosition()) <= PlaceReach; }

int Auto32k::findSword(const PlayerInventory* inventory) {
    int best = -1;
    int highest = NormalSharpness;
    for (int slot = 0; slot < PlayerInventory::HotbarSize; ++slot) {
        const int level = ItemEnchants::sharpnessLevel(inventory->getItem(slot));
        if (level <= highest) continue;
        best = slot;
        highest = level;
    }
    return best;
}

int Auto32k::findSpace(const PlayerInventory* inventory) {
    const int empty = inventory->findEmptySlot();
    if (empty >= 0 && empty < PlayerInventory::HotbarSize) return empty;
    for (int slot = 0; slot < PlayerInventory::HotbarSize; ++slot) {
        const ItemStack* stack = inventory->getItem(slot);
        if (stack && stack->getName().ends_with(SwordEnding)) return slot;
    }
    return -1;
}

int Auto32k::findShulker(const PlayerInventory* inventory) {
    int found = -1;
    for (int slot = 0; slot < PlayerInventory::HotbarSize; ++slot) {
        const ItemStack* stack = inventory->getItem(slot);
        if (!stack || !isShulker(stack->getName())) continue;
        if (stack->hasUserData()) return slot;
        found = slot;
    }
    return found;
}

std::optional<BlockPos> Auto32k::findSpot(LocalPlayer* player, BlockSource* region) {
    std::vector<BoundingBox> obstacles;
    if (const std::optional<BoundingBox> own = player->getBoundingBox()) obstacles.push_back(*own);
    for (const Actor* actor : ActorList::collect(player)) {
        const std::optional<BoundingBox> box = actor != player ? HoleBuilder::findObstacle(player, actor) : std::nullopt;
        if (box) obstacles.push_back(*box);
    }
    const BlockPos middle = BlockPos::containing(player->getPosition());
    std::optional<BlockPos> best;
    float nearest = std::numeric_limits<float>::max();
    for (int x = -SearchBlocks; x <= SearchBlocks; ++x) {
        for (int y = -SearchBlocks; y <= SearchBlocks; ++y) {
            for (int z = -SearchBlocks; z <= SearchBlocks; ++z) {
                const BlockPos cell = middle.offset(x, y, z);
                const BlockPos above = cell.offset(0, 1, 0);
                if (!isInReach(player, cell)) continue;
                if (isBuilt(region, cell)) return cell;
                const float distance = above.toVec3().distanceTo(player->getPosition());
                if (distance >= nearest || !BlockPlacer::isOpen(region, cell) || !BlockPlacer::isOpen(region, above)) continue;
                const std::optional<BlockPlacer::Support> support = BlockPlacer::findSupport(region, cell);
                if (!support || support->position != cell.offset(0, -1, 0)) continue;
                const bool isBlocked = std::any_of(obstacles.begin(), obstacles.end(),
                    [&](const BoundingBox& box) { return HoleBuilder::isTouching(cell, box) || HoleBuilder::isTouching(above, box); });
                if (isBlocked) continue;
                best = cell;
                nearest = distance;
            }
        }
    }
    return best;
}

std::vector<Actor*> Auto32k::findTargets(const LocalPlayer* player, float range) {
    std::vector<Actor*> targets;
    for (Actor* actor : ActorList::collect(player)) {
        const std::optional<BoundingBox> box = actor != player ? actor->getBoundingBox() : std::nullopt;
        if (box && box->distanceTo(player->getPosition()) <= range && Friends::isEnemy(actor)) targets.push_back(actor);
    }
    return targets;
}
