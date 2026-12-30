#include "AnchorAura.h"

AnchorAura::AnchorAura() : Module("AnchorAura", "Places, charges and explodes respawn anchors around players", Category::Combat) {
    worksOnLatest = true;
    placeRange = add<SliderSetting>("Place Range", 5.0f, 1.0f, 10.0f, 0.1f);
    radius = add<SliderSetting>("Radius", 4.0f, 1.0f, 10.0f, 0.5f);
    delay = add<SliderSetting>("Delay", 2.0f, 0.0f, 20.0f, 1.0f);
    selfDamageWeight = add<SliderSetting>("Self Damage Weight", 0.1f, 0.0f, 1.0f, 0.05f);
    switchMode = add<ModeSetting>("Switch", std::vector<std::string>{ "Silent", "Normal" }, SilentSwitch);
    renders = add<ToggleSetting>("Render", true);
    color = add<ColorSetting>("Color", 0.75f, 0.5f, 1.0f);
    fill = add<SliderSetting>("Fill", 0.25f, 0.0f, 1.0f, 0.05f);
    showsDamage = add<ToggleSetting>("Show Damage", true);
    color->showWhen([this] { return renders->value.load(); });
    fill->showWhen([this] { return renders->value.load(); });
    showsDamage->showWhen([this] { return renders->value.load(); });
}

void AnchorAura::onDisable() {
    setStatus({});
    GameThread::post([this] {
        if (!isEnabled()) damageBoxes.clear();
    });
}

void AnchorAura::onFrameEnd(LocalPlayer*) { damageBoxes.update(showsDamage->value, FadeSeconds); }
void AnchorAura::onRenderWorld() { damageBoxes.drawBoxes(color->get(), fill->value); }
void AnchorAura::onRender() { damageBoxes.drawDamage(); }

void AnchorAura::onPlace(LocalPlayer* player, HeldSlot& held) {
    if (!isDue(ticksUntilPlace)) return;
    setStatus({});
    ClientInstance* clientInstance = Client::getClientInstance();
    BlockSource* region = clientInstance ? clientInstance->getRegion() : nullptr;
    const PlayerInventory* inventory = player->getInventory();
    const bool isReady = region && inventory && player->isAlive() && !player->isUsingItem() && !player->isSneaking();
    if (!isReady || player->getDimension() == DimensionId::Nether) return;
    const int anchorSlot = inventory->chooseHotbarSlot(AnchorName, held.getRestingSlot(), true);
    const int glowstoneSlot = inventory->chooseHotbarSlot(GlowstoneName, held.getRestingSlot(), true);
    if (anchorSlot < 0 || glowstoneSlot < 0) return;
    const int detonatorSlot = findDetonator(*inventory, held, anchorSlot);
    const int obsidianSlot = inventory->chooseHotbarSlot(HoleBuilder::BlockName, held.getRestingSlot(), true);
    const Block* obsidian = obsidianSlot >= 0 ? inventory->getItem(obsidianSlot)->getBlock() : nullptr;
    const std::optional<Placement> placement = findPlacement(player, region, obsidian != nullptr);
    if (!placement) return;
    const bool staysHeld = switchMode->selected == NormalSwitch;
    const Block* anchor = inventory->getItem(anchorSlot)->getBlock();
    if (!anchor) anchor = region->getBlock(placement->position);
    const BlockPlacer::Support& support = placement->support;
    const Block* supportBlock = placement->helpers.empty() ? region->getBlock(support.position) : obsidian;
    if (!placement->helpers.empty()) held.use(obsidianSlot, false);
    for (const BlockPos& helper : placement->helpers) {
        const std::optional<BlockPlacer::Support> ground = BlockPlacer::findSupport(region, helper);
        if (ground)
            PlayerPackets::sendPlace(player, ground->position, region->getBlock(ground->position), ground->face, obsidianSlot);
        else
            PlayerPackets::sendPlace(player, helper.offset(0, -1, 0), obsidian, TopFace, obsidianSlot);
    }
    held.use(anchorSlot, staysHeld);
    if (!placement->isPlaced) PlayerPackets::sendPlace(player, support.position, supportBlock, support.face, anchorSlot);
    held.use(glowstoneSlot, staysHeld);
    PlayerPackets::sendPlace(player, placement->position, anchor, TopFace, glowstoneSlot);
    held.use(anchorSlot, staysHeld);
    PlayerPackets::sendPlace(player, support.position, supportBlock, support.face, anchorSlot);
    held.use(detonatorSlot, staysHeld);
    PlayerPackets::sendPlace(player, placement->position, anchor, TopFace, detonatorSlot);
    if (renders->value) damageBoxes.show(placement->position, placement->damage);
    ticksUntilPlace = static_cast<int>(delay->value);
    setStatus(switchMode->current());
    ModuleManager::dispatch(&Module::onInteract, CombatPause::Place);
}

int AnchorAura::findDetonator(const PlayerInventory& inventory, const HeldSlot& held, int anchorSlot) {
    const int crystalSlot = ModuleManager::get<CrystalAura>()->isEnabled() ? inventory.chooseHotbarSlot(CrystalName, held.getRestingSlot(), true) : -1;
    if (crystalSlot >= 0) return crystalSlot;
    const int weaponSlot = ModuleManager::get<KillAura>()->isEnabled() ? inventory.findWeapon() : -1;
    return weaponSlot >= 0 ? weaponSlot : anchorSlot;
}

std::optional<AnchorAura::Victim> AnchorAura::readVictim(Actor* actor) {
    const std::optional<BoundingBox> box = actor->getBoundingBox();
    if (!box) return std::nullopt;
    const Vec3 center = box->center();
    return Victim{ *box, { center.x, box->lower.y, center.z }, actor->getArmorValue() };
}

float AnchorAura::mostDamage(const Victim& victim, const Vec3& explosion) {
    return DamageMath::afterArmor(DamageMath::fromAnchor(victim.feet, explosion, 1.0f), victim.armor);
}

float AnchorAura::seenPercent(BlockSource* region, const Victim& victim, const Vec3& explosion, bool isAnchor) {
    if (!isAnchor) return region->getSeenPercent(explosion, victim.box);
    float most = 0.0f;
    for (const Vec3& side : AnchorSides) most = std::max(most, region->getSeenPercent(explosion + side, victim.box));
    return most;
}

float AnchorAura::damageTo(BlockSource* region, const Victim& victim, const Vec3& explosion, bool isAnchor) {
    return DamageMath::afterArmor(DamageMath::fromAnchor(victim.feet, explosion, seenPercent(region, victim, explosion, isAnchor)), victim.armor);
}

std::vector<BoundingBox> AnchorAura::findObstacles(const std::vector<Actor*>& actors) {
    const auto* crystalAura = ModuleManager::get<CrystalAura>();
    std::vector<BoundingBox> obstacles = ModuleManager::get<PistonCrystal>()->getReservedCells();
    for (const Actor* actor : actors) {
        if (crystalAura->hasBroken(actor)) continue;
        if (actor->isEnderCrystal()) {
            const Vec3 bottom = actor->getPosition();
            const float half = CrystalSize * 0.5f;
            obstacles.push_back({ bottom - Vec3{ half, 0.0f, half }, bottom + Vec3{ half, CrystalSize, half } });
        } else if (const std::optional<BoundingBox> box = HoleBuilder::stopsBlocks(actor) ? actor->getBoundingBox() : std::nullopt)
            obstacles.push_back(*box);
    }
    return obstacles;
}

bool AnchorAura::isBlocked(const std::vector<BoundingBox>& obstacles, const BlockPos& position) {
    return std::any_of(obstacles.begin(), obstacles.end(), [&position](const BoundingBox& obstacle) { return HoleBuilder::isTouching(position, obstacle); });
}

std::vector<BlockPos> AnchorAura::findHelpers(
    BlockSource* region, const Vec3& eyes, const std::vector<BoundingBox>& obstacles, const BlockPos& spot, const HelperSide& side) const {
    std::vector<BlockPos> helpers;
    for (int below = 0; below < MostHelpers; ++below) {
        const BlockPos helper = spot.offset(side.offset.x, -below, side.offset.z);
        if (helper.center().distanceTo(eyes) > placeRange->value || !BlockPlacer::isOpen(region, helper) || isBlocked(obstacles, helper)) return {};
        helpers.insert(helpers.begin(), helper);
        if (BlockPlacer::hasSupport(region, helper)) return helpers;
    }
    return {};
}

std::optional<AnchorAura::Placement> AnchorAura::supportHeadSpot(
    BlockSource* region, const Vec3& eyes, const std::vector<BoundingBox>& obstacles, const BlockPos& spot) const {
    std::optional<Placement> best;
    for (const HelperSide& side : HelperSides) {
        std::vector<BlockPos> helpers = findHelpers(region, eyes, obstacles, spot, side);
        if (helpers.empty() || (best && helpers.size() >= best->helpers.size())) continue;
        const BlockPlacer::Support support{ helpers.back(), side.face };
        best = Placement{ spot, support, false, 0.0f, std::move(helpers) };
    }
    return best;
}

std::vector<AnchorAura::Victim> AnchorAura::findEnemies(LocalPlayer* player, const std::vector<Actor*>& actors) const {
    const Vec3 eyes = player->getPosition();
    std::vector<Victim> enemies;
    for (Actor* actor : actors) {
        if (actor == player || actor->getPosition().distanceTo(eyes) > placeRange->value + radius->value + Actor::EyeHeight || !Friends::isEnemy(actor)) continue;
        if (const std::optional<Victim> enemy = readVictim(actor)) enemies.push_back(*enemy);
    }
    return enemies;
}

std::optional<AnchorAura::Placement> AnchorAura::findPlacement(LocalPlayer* player, BlockSource* region, bool buildsHelpers) const {
    const std::vector<Actor*> actors = ActorList::collect(player);
    const std::vector<Victim> enemies = findEnemies(player, actors);
    const std::optional<Victim> self = readVictim(player);
    if (enemies.empty() || !self) return std::nullopt;
    const std::vector<BoundingBox> obstacles = findObstacles(actors);
    const Vec3 eyes = player->getPosition();
    const int reach = static_cast<int>(std::ceil(radius->value)) + 1;
    std::optional<Placement> best;
    std::optional<Placement> blocking;
    float bestScore = std::numeric_limits<float>::lowest();
    for (const Victim& enemy : enemies) {
        const BlockPos center = BlockPos::containing(enemy.feet);
        const BlockPos headSpot = BlockPos::containing(enemy.feet + Vec3{ 0.0f, FeetTolerance, 0.0f }).offset(0, BlocksToHead, 0);
        for (int x = -reach; x <= reach; ++x) {
            for (int y = -reach; y <= reach; ++y) {
                for (int z = -reach; z <= reach; ++z) {
                    const BlockPos position = center.offset(x, y, z);
                    const Vec3 explosion = position.center();
                    if (explosion.distanceTo(enemy.feet) > radius->value || explosion.distanceTo(eyes) > placeRange->value) continue;
                    const float highest = mostDamage(enemy, explosion);
                    if (highest < LeastDamage || highest <= bestScore) continue;
                    const Block* block = region->getBlock(position);
                    const bool isAnchor = block && block->getName() == AnchorName;
                    if (!isAnchor && !BlockPlacer::isOpen(region, position)) continue;
                    const std::optional<BlockPlacer::Support> support = BlockPlacer::findSupport(region, position);
                    if (!isAnchor && !support && (!buildsHelpers || position != headSpot)) continue;
                    if (!isAnchor && isBlocked(obstacles, position)) continue;
                    const float damage = damageTo(region, enemy, explosion, isAnchor);
                    const BlockPlacer::Support base = support.value_or(BlockPlacer::Support{ position, TopFace });
                    if (isAnchor && (!blocking || damage > blocking->damage)) blocking = Placement{ position, base, true, damage };
                    const float score = damage - damageTo(region, *self, explosion, isAnchor) * selfDamageWeight->value;
                    if (damage < LeastDamage || score <= bestScore) continue;
                    std::optional<Placement> found = support || isAnchor ? Placement{ position, base, isAnchor } : supportHeadSpot(region, eyes, obstacles, position);
                    if (!found) continue;
                    found->damage = damage;
                    best = std::move(found);
                    bestScore = score;
                }
            }
        }
    }
    return best ? best : blocking;
}
