#include "CrystalAura.h"

CrystalAura::CrystalAura() : Module("CrystalAura", "place and break crystals by rusher4039", Category::Combat) {
    worksOnLatest = true;
    page = add<ModeSetting>("Page", std::vector<std::string>{ "Targets", "Place", "Break", "Damage", "Render" }, TargetsPage);

    targetMode = addTo<ModeSetting>(TargetsPage, "Targets", std::vector<std::string>{ "All", "Closest", "Least Armor" }, AllTargets);
    targetRange = addTo<SliderSetting>(TargetsPage, "Target Range", 12.0f, 1.0f, 20.0f, 0.5f);
    mostTargets = addTo<SliderSetting>(TargetsPage, "Most Targets", 5.0f, 1.0f, 10.0f, 1.0f);
    predict = addTo<SliderSetting>(TargetsPage, "Predict", 1.0f, 0.0f, 10.0f, 0.5f);
    pausesForEating = addTo<ToggleSetting>(TargetsPage, "Pause While Eating", true);
    needsTotem = addTo<ToggleSetting>(TargetsPage, "Pause Without Totem", false);

    places = addTo<ToggleSetting>(PlacePage, "Place", true);
    placeRange = addTo<SliderSetting>(PlacePage, "Place Range", 5.0f, 1.0f, 10.0f, 0.1f);
    placeWallRange = addTo<SliderSetting>(PlacePage, "Place Wall Range", 10.0f, 0.0f, 10.0f, 0.1f);
    radius = addTo<SliderSetting>(PlacePage, "Radius", 4.0f, 1.0f, 10.0f, 0.5f);
    placeDelay = addTo<SliderSetting>(PlacePage, "Place Delay", 0.0f, 0.0f, 20.0f, 1.0f);
    multiplace = addTo<SliderSetting>(PlacePage, "Multiplace", 1.0f, 1.0f, 10.0f, 1.0f);
    multiTarget = addTo<ToggleSetting>(PlacePage, "Multi Target", false);
    switchMode = addTo<ModeSetting>(PlacePage, "Switch", std::vector<std::string>{ "None", "Switch", "Silent" }, SilentSwitch);
    secondCrystal = addTo<ToggleSetting>(PlacePage, "Second Crystal", true);
    instantReplace = addTo<ToggleSetting>(PlacePage, "Instant Replace", true);
    autoBase = addTo<ToggleSetting>(PlacePage, "Auto Obsidian", false);
    baseMinDamage = addTo<SliderSetting>(PlacePage, "Obsidian Min Damage", 6.0f, 0.0f, 20.0f, 0.5f);
    baseDelay = addTo<SliderSetting>(PlacePage, "Obsidian Delay", 10.0f, 1.0f, 40.0f, 1.0f);

    breaks = addTo<ToggleSetting>(BreakPage, "Break", true);
    breakRange = addTo<SliderSetting>(BreakPage, "Break Range", 6.0f, 1.0f, 10.0f, 0.1f);
    breakWallRange = addTo<SliderSetting>(BreakPage, "Break Wall Range", 10.0f, 0.0f, 10.0f, 0.1f);
    breakDelay = addTo<SliderSetting>(BreakPage, "Break Delay", 0.0f, 0.0f, 20.0f, 1.0f);
    crystalsPerTick = addTo<SliderSetting>(BreakPage, "Crystals Per Tick", 10.0f, 1.0f, 20.0f, 1.0f);
    gameModeAttempts = addTo<SliderSetting>(BreakPage, "Gamemode Break Attempts", 1.0f, 0.0f, 10.0f, 1.0f);
    packetAttempts = addTo<SliderSetting>(BreakPage, "Packet Break Attempts", 0.0f, 0.0f, 10.0f, 1.0f);
    idPredict = addTo<SliderSetting>(BreakPage, "ID Predict", 0.0f, 0.0f, 10.0f, 1.0f);
    spawnBreak = addTo<ToggleSetting>(BreakPage, "Break On Spawn", true);
    ownOnly = addTo<ToggleSetting>(BreakPage, "Own Crystals Only", false);
    hitCooldown = addTo<SliderSetting>(BreakPage, "Hit Cooldown", 0.0f, 0.0f, 20.0f, 1.0f);

    placeMinDamage = addTo<SliderSetting>(DamagePage, "Place Min Damage", 4.0f, 0.0f, 20.0f, 0.5f);
    breakMinDamage = addTo<SliderSetting>(DamagePage, "Break Min Damage", 2.0f, 0.0f, 20.0f, 0.5f);
    maxSelfDamage = addTo<SliderSetting>(DamagePage, "Max Self Damage", 12.0f, 0.0f, NoLimit, 0.5f);
    selfDamageWeight = addTo<SliderSetting>(DamagePage, "Self Damage Weight", 0.25f, 0.0f, 1.0f, 0.05f);
    maxFriendDamage = addTo<SliderSetting>(DamagePage, "Max Friend Damage", NoLimit, 0.0f, NoLimit, 0.5f);
    holeMinDamage = addTo<SliderSetting>(DamagePage, "Hole Min Damage", 2.0f, 0.0f, 20.0f, 0.5f);
    weakArmor = addTo<SliderSetting>(DamagePage, "Weak Armor Percent", 15.0f, 0.0f, 100.0f, 5.0f);
    popFollowUp = addTo<SliderSetting>(DamagePage, "Pop Follow Up", 20.0f, 0.0f, 100.0f, 5.0f);
    finishDamage = addTo<SliderSetting>(DamagePage, "Finish Min Damage", 1.5f, 0.0f, 20.0f, 0.5f);
    countsEnchants = addTo<ToggleSetting>(DamagePage, "Count Enchants", false);

    renders = addTo<ToggleSetting>(RenderPage, "Render", true);
    color = addTo<ColorSetting>(RenderPage, "Color", 0.5f, 0.5f, 1.0f);
    fill = addTo<SliderSetting>(RenderPage, "Fill", 0.25f, 0.0f, 1.0f, 0.05f);
    showsDamage = addTo<ToggleSetting>(RenderPage, "Show Damage", true);
    fadeTime = addTo<SliderSetting>(RenderPage, "Fade Time", 0.5f, 0.1f, 3.0f, 0.1f);

    multiTarget->showWhen([this] { return page->selected == PlacePage && targetMode->selected == AllTargets; });
    showOn(baseMinDamage, PlacePage, autoBase);
    showOn(baseDelay, PlacePage, autoBase);
}

void CrystalAura::showOn(Setting* setting, Page wantedPage, const ToggleSetting* parent) {
    setting->showWhen([this, wantedPage, parent] { return page->selected == wantedPage && (!parent || parent->value); });
}

void CrystalAura::onDisable() {
    setStatus({});
    GameThread::post([this] {
        if (isEnabled()) return;
        forgetSurroundings();
        pendingBases.clear();
        ownBases.clear();
        recentHits.clear();
        recentPops.clear();
        damageBoxes.clear();
    });
}

void CrystalAura::onBreakCrystals(LocalPlayer* player, HeldSlot& held) {
    const bool rushes = isRushing();
    canPlace = isDue(ticksUntilPlace) || rushes;
    canPlaceBase = isDue(ticksUntilBase);
    const bool canBreak = isDue(ticksUntilBreak) || rushes;
    ++currentTick;
    forgetExpired();
    BlockSource* region = getRegion();
    readSurroundings(player, region);
    if (enemies.empty()) {
        setStatus({});
        return;
    }
    setStatus(switchMode->current());
    ServerHand::hold(held.getWeaponSlot());
    if (breaks->value && canBreak) breakCrystals(player, held, region);
}

void CrystalAura::onPlace(LocalPlayer* player, HeldSlot& held) {
    BlockSource* region = getRegion();
    if (places->value && canPlace && region && !enemies.empty()) placeCrystals(player, held, region);
}

void CrystalAura::rush(LocalPlayer* player) {
    BlockSource* region = getRegion();
    if (!isEnabled() || !region) return;
    readSurroundings(player, region);
    if (enemies.empty()) return;
    HeldSlot held(player);
    held.setWeapon(player->getInventory()->findWeapon(), false);
    if (breaks->value) breakCrystals(player, held, region);
    if (places->value) placeCrystals(player, held, region);
}

bool CrystalAura::isRushing() {
    const auto* antiTotem = ModuleManager::get<AntiTotem>();
    return antiTotem->isRushing() && antiTotem->usesCrystals();
}

void CrystalAura::onReceivePacket(Packet& packet, bool&) {
    auto* added = packet.as<AddActorPacket>();
    auto* removed = added ? nullptr : packet.as<RemoveActorPacket>();
    if (!removed && (!added || !added->isEnderCrystal())) return;
    LocalPlayer* player = Client::getLocalPlayer();
    BlockSource* region = getRegion();
    if (!player || !region || !player->getInventory() || enemies.empty()) return;
    if (added)
        onCrystalAdded(player, region, added->runtimeId(), added->position());
    else
        onCrystalRemoved(player, region, static_cast<uint64_t>(removed->uniqueId()));
}

void CrystalAura::onTotemPop(Actor* actor) {
    const uint64_t runtimeId = actor->getRuntimeId();
    std::erase_if(recentPops, [runtimeId](const TimedId& pop) { return pop.runtimeId == runtimeId; });
    recentPops.push_back({ runtimeId, currentTick + static_cast<int>(popFollowUp->value) });
}

void CrystalAura::onFrameEnd(LocalPlayer*) { damageBoxes.update(showsDamage->value, fadeTime->value); }
void CrystalAura::onRenderWorld() { damageBoxes.drawBoxes(color->get(), fill->value); }
void CrystalAura::onRender() { damageBoxes.drawDamage(); }

bool CrystalAura::hasBroken(const Actor* actor) const {
    return isEnabled() && std::any_of(crystals.begin(), crystals.end(), [actor](const Crystal& crystal) { return crystal.isBroken && crystal.actor == actor; });
}

BlockSource* CrystalAura::getRegion() {
    ClientInstance* clientInstance = Client::getClientInstance();
    return clientInstance ? clientInstance->getRegion() : nullptr;
}

BoundingBox CrystalAura::crystalBox(const Vec3& position) {
    const float half = CrystalSize * 0.5f;
    return { position - Vec3{ half, 0.0f, half }, position + Vec3{ half, CrystalSize, half } };
}

Vec3 CrystalAura::crystalPosition(const BlockPos& base) { return base.toVec3() + Vec3{ 0.5f, 1.0f, 0.5f }; }
BlockPos CrystalAura::baseOf(const Vec3& position) { return BlockPos::containing(position - Vec3{ 0.0f, 0.5f, 0.0f }); }
float CrystalAura::mostDamage(const Body& body, const Vec3& explosion) { return DamageMath::fromCrystal(body.feet, explosion, 1.0f) * body.damageTaken; }

float CrystalAura::damageTo(BlockSource* region, const Body& body, const Vec3& explosion) {
    if (body.feet.distanceTo(explosion) > DamageMath::CrystalReach) return 0.0f;
    return DamageMath::fromCrystal(body.feet, explosion, region->getSeenPercent(explosion, body.box)) * body.damageTaken;
}

bool CrystalAura::isInReach(BlockSource* region, const Vec3& eyes, const Vec3& position, float distance, float range, float wallRange) {
    if (distance > range) return false;
    if (distance <= wallRange) return true;
    const Vec3 path = position + Vec3{ 0.0f, 0.5f, 0.0f } - eyes;
    const float length = path.length();
    return length <= 0.0f || !BlockRay::cast(region, eyes, path * (1.0f / length), length);
}

bool CrystalAura::hasRoom(BlockSource* region, const BlockPos& base) {
    const Block* space = region->getBlock(base.offset(0, 1, 0));
    if (!space || !space->isAir()) return false;
    const Block* above = region->getBlock(base.offset(0, 2, 0));
    return above && above->isAir();
}

bool CrystalAura::isCrystalBase(BlockSource* region, const BlockPos& base) {
    const Block* block = region->getBlock(base);
    const std::string_view name = block ? block->getName() : std::string_view();
    return (name == "obsidian" || name == "bedrock") && hasRoom(region, base);
}

bool CrystalAura::isInHole(BlockSource* region, const Vec3& feet) {
    const BlockPos stood = BlockPos::containing(feet + Vec3{ 0.0f, FeetTolerance, 0.0f });
    return std::none_of(std::begin(Sides), std::end(Sides), [&](const BlockPos& side) { return BlockPlacer::isOpen(region, stood.offset(side.x, side.y, side.z)); });
}

BlockPos CrystalAura::findOverlapping(BlockSource* region, const BlockPos& base) {
    for (const BlockPos& side : Sides) {
        const BlockPos neighbor = base.offset(side.x, side.y, side.z);
        if (isCrystalBase(region, neighbor)) return neighbor;
    }
    return base;
}

Vec3 CrystalAura::predictMove(BlockSource* region, const Actor* actor, const Vec3& feet, float ticks) {
    const Vec3 moved = actor->getPosition() - actor->getPreviousPosition();
    const Vec3 shift{ moved.x * ticks, 0.0f, moved.z * ticks };
    if (ticks <= 0.0f || moved.length() > FastestMove) return {};
    return BlockPlacer::isOpen(region, BlockPos::containing(feet + shift + Vec3{ 0.0f, FeetTolerance, 0.0f })) ? shift : Vec3{};
}

void CrystalAura::forgetExpired() {
    const auto isOldBase = [this](const TimedBase& timed) { return timed.expiryTick <= currentTick; };
    const auto isOldId = [this](const TimedId& timed) { return timed.expiryTick <= currentTick; };
    std::erase_if(pendingBases, isOldBase);
    std::erase_if(ownBases, isOldBase);
    std::erase_if(recentHits, isOldId);
    std::erase_if(recentPops, isOldId);
}

void CrystalAura::forgetSurroundings() {
    self.reset();
    enemies.clear();
    friends.clear();
    obstacles.clear();
    crystals.clear();
}

void CrystalAura::readSurroundings(LocalPlayer* player, BlockSource* region) {
    forgetSurroundings();
    if (!region || !player->getInventory() || !player->getGameMode() || !player->isAlive() || (pausesForEating->value && player->isUsingItem())) return;
    const ItemStack* offhand = player->getOffhandItem();
    if (needsTotem->value && (!offhand || offhand->getName() != TotemName)) return;
    const Vec3 eyes = player->getPosition();
    const float farthest = std::max({ targetRange->value.load(), placeRange->value.load(), breakRange->value.load() }) + CrystalSize;
    for (Actor* actor : ActorList::collect(player)) {
        const Vec3 position = actor->getPosition();
        if (position.distanceTo(eyes) > farthest) continue;
        if (actor->isEnderCrystal()) {
            const uint64_t runtimeId = actor->getRuntimeId();
            crystals.push_back({ actor, runtimeId, position, wasHit(runtimeId) });
            continue;
        }
        const std::optional<BoundingBox> box = actor->getBoundingBox();
        if (!box) continue;
        obstacles.push_back(*box);
        if (actor == player) {
            self = readBody(actor, *box);
            continue;
        }
        const float distance = box->distanceTo(eyes);
        if (!actor->isPlayer() || !actor->isAlive()) continue;
        if (!Friends::isEnemy(actor)) {
            if (maxFriendDamage->value < NoLimit) friends.push_back(readBody(actor, *box));
        } else if (distance <= targetRange->value)
            enemies.push_back(readEnemy(region, actor, *box, distance));
    }
    for (const BoundingBox& cell : ModuleManager::get<PistonCrystal>()->getReservedCells())
        obstacles.push_back({ cell.lower - Vec3{ CrystalSpread, CrystalRise, CrystalSpread }, cell.upper + Vec3{ CrystalSpread, 0.0f, CrystalSpread } });
    chooseTargets();
    updateOffsets();
}

void CrystalAura::chooseTargets() {
    const bool prefersWeak = targetMode->selected == WeakestTarget;
    std::sort(enemies.begin(), enemies.end(), [prefersWeak](const Enemy& first, const Enemy& second) {
        if (prefersWeak && first.body.damageTaken != second.body.damageTaken) return first.body.damageTaken > second.body.damageTaken;
        return first.distance < second.distance;
    });
    const size_t limit = targetMode->selected == AllTargets ? static_cast<size_t>(mostTargets->value) : 1;
    if (enemies.size() > limit) enemies.erase(enemies.begin() + static_cast<std::ptrdiff_t>(limit), enemies.end());
}

void CrystalAura::updateOffsets() {
    const float wanted = radius->value;
    if (offsetsRadius == wanted) return;
    offsetsRadius = wanted;
    offsets.clear();
    const int reach = static_cast<int>(std::ceil(wanted)) + 1;
    const auto gapTo = [](int offset) { return std::max(0.0f, std::abs(static_cast<float>(offset)) - 0.5f); };
    for (int x = -reach; x <= reach; ++x) {
        for (int y = -reach; y <= reach; ++y) {
            for (int z = -reach; z <= reach; ++z) {
                const float height = static_cast<float>(std::max({ 0, y, -(y + 1) }));
                const float nearest = Vec3{ gapTo(x), height, gapTo(z) }.length();
                if (nearest <= wanted) offsets.push_back({ { x, y, z }, nearest });
            }
        }
    }
    std::sort(offsets.begin(), offsets.end(), [](const Offset& first, const Offset& second) { return first.nearest < second.nearest; });
}

CrystalAura::Body CrystalAura::readBody(Actor* actor, const BoundingBox& box) const {
    const Vec3 center = box.center();
    float damageTaken = DamageMath::afterArmor(1.0f, actor->getArmorValue());
    if (countsEnchants->value) {
        int protection = 0;
        for (int slot = 0; slot < Actor::ArmorSlots; ++slot) protection += ItemEnchants::blastProtection(actor->getArmor(slot));
        damageTaken = DamageMath::afterProtection(damageTaken, protection);
    }
    return { box, { center.x, box.lower.y, center.z }, damageTaken };
}

CrystalAura::Enemy CrystalAura::readEnemy(BlockSource* region, Actor* actor, const BoundingBox& box, float distance) const {
    Enemy enemy{ readBody(actor, box), distance, placeMinDamage->value, breakMinDamage->value };
    const Vec3 shift = predictMove(region, actor, enemy.body.feet, predict->value);
    enemy.body.box = { box.lower + shift, box.upper + shift };
    enemy.body.feet = enemy.body.feet + shift;
    float least = NoLimit;
    if (isInHole(region, enemy.body.feet)) least = holeMinDamage->value;
    if (hasRecentPop(actor->getRuntimeId()) || hasWeakArmor(actor)) least = std::min(least, finishDamage->value.load());
    enemy.placeDamage = std::min(enemy.placeDamage, least);
    enemy.breakDamage = std::min(enemy.breakDamage, least);
    return enemy;
}

bool CrystalAura::hasWeakArmor(const Actor* actor) const {
    if (weakArmor->value <= 0.0f) return false;
    for (int slot = 0; slot < Actor::ArmorSlots; ++slot) {
        const ItemStack* armor = actor->getArmor(slot);
        const std::string_view name = armor ? armor->getName() : std::string_view();
        for (const auto& [material, durability] : ArmorMaterials) {
            if (!name.starts_with(material)) continue;
            const float full = static_cast<float>(durability * ArmorSlotDurability[slot]);
            if ((full - static_cast<float>(armor->getDamage())) / full * 100.0f <= weakArmor->value) return true;
        }
    }
    return false;
}

bool CrystalAura::hasRecentPop(uint64_t runtimeId) const {
    return std::any_of(recentPops.begin(), recentPops.end(), [runtimeId](const TimedId& pop) { return pop.runtimeId == runtimeId; });
}

bool CrystalAura::wasHit(uint64_t runtimeId) const {
    return std::any_of(recentHits.begin(), recentHits.end(), [runtimeId](const TimedId& hit) { return hit.runtimeId == runtimeId; });
}

bool CrystalAura::isOwn(const BlockPos& base) const {
    return std::any_of(ownBases.begin(), ownBases.end(), [&base](const TimedBase& own) { return own.base == base; });
}

bool CrystalAura::isSafe(BlockSource* region, const Vec3& explosion) const {
    const float most = maxSelfDamage->value;
    if (self && most < NoLimit && mostDamage(*self, explosion) > most && damageTo(region, *self, explosion) > most) return false;
    const float friendLimit = maxFriendDamage->value;
    return std::none_of(
        friends.begin(), friends.end(), [&](const Body& body) { return mostDamage(body, explosion) > friendLimit && damageTo(region, body, explosion) > friendLimit; });
}

float CrystalAura::enemyDamage(BlockSource* region, const Vec3& explosion, float Enemy::* least) const {
    float highest = 0.0f;
    for (const Enemy& enemy : enemies) {
        const float possible = mostDamage(enemy.body, explosion);
        if (possible < enemy.*least || possible <= highest) continue;
        const float damage = damageTo(region, enemy.body, explosion);
        if (damage >= enemy.*least) highest = std::max(highest, damage);
    }
    return highest;
}

float CrystalAura::breakingDamage(BlockSource* region, const Vec3& eyes, const Crystal& crystal) const {
    if (ownOnly->value && !isOwn(baseOf(crystal.position))) return 0.0f;
    if (wasHit(crystal.runtimeId)) return 0.0f;
    if (!isInReach(region, eyes, crystal.position, crystalBox(crystal.position).distanceTo(eyes), breakRange->value, breakWallRange->value)) return 0.0f;
    const float damage = enemyDamage(region, crystal.position, &Enemy::breakDamage);
    const bool canBreak = damage > 0.0f && isSafe(region, crystal.position) && !ModuleManager::get<PistonCrystal>()->isHolding(crystal.position);
    return canBreak ? damage : 0.0f;
}

void CrystalAura::breakCrystals(LocalPlayer* player, HeldSlot& held, BlockSource* region) {
    const Vec3 eyes = player->getPosition();
    std::vector<std::pair<float, Crystal*>> chosen;
    for (Crystal& crystal : crystals) {
        const float damage = breakingDamage(region, eyes, crystal);
        if (damage > 0.0f) chosen.emplace_back(damage, &crystal);
    }
    if (chosen.empty()) return;
    std::sort(chosen.begin(), chosen.end(), [](const auto& first, const auto& second) { return first.first > second.first; });
    chosen.resize(std::min(chosen.size(), static_cast<size_t>(crystalsPerTick->value)));
    held.useWeapon();
    GameMode* gameMode = player->getGameMode();
    const int slot = player->getInventory()->getSelectedSlot();
    const int gameModeAttacks = static_cast<int>(gameModeAttempts->value);
    const int packetAttacks = std::max(static_cast<int>(packetAttempts->value), gameModeAttacks == 0 ? 1 : 0);
    const int cooldown = static_cast<int>(hitCooldown->value);
    uint64_t newestId = 0;
    for (const auto& [damage, crystal] : chosen) {
        crystal->isBroken = true;
        newestId = std::max(newestId, crystal->runtimeId);
        std::erase_if(pendingBases, [base = baseOf(crystal->position)](const TimedBase& pending) { return pending.base == base; });
        if (cooldown > 0) recentHits.push_back({ crystal->runtimeId, currentTick + cooldown });
        for (int count = 0; count < gameModeAttacks; ++count) gameMode->attack(crystal->actor);
        for (int count = 0; count < packetAttacks; ++count) PlayerPackets::sendAttack(player, crystal->runtimeId, slot);
    }
    for (int count = 0; count < static_cast<int>(idPredict->value); ++count) PlayerPackets::sendAttack(player, newestId + count, slot);
    ticksUntilBreak = static_cast<int>(breakDelay->value);
}

void CrystalAura::onCrystalAdded(LocalPlayer* player, BlockSource* region, uint64_t runtimeId, const Vec3& position) {
    std::erase_if(pendingBases, [base = baseOf(position)](const TimedBase& pending) { return pending.base == base; });
    crystals.push_back({ nullptr, runtimeId, position, false });
    if (!breaks->value || !spawnBreak->value || breakDelay->value > 1.0f || CombatPause::isActive(CombatPause::Break)) return;
    if (breakingDamage(region, player->getPosition(), crystals.back()) <= 0.0f) return;
    if (!PlayerPackets::sendAttack(player, runtimeId, ServerHand::restingSlot(player))) return;
    crystals.back().isBroken = true;
    if (hitCooldown->value > 0.0f) recentHits.push_back({ runtimeId, currentTick + static_cast<int>(hitCooldown->value) });
    ModuleManager::dispatch(&Module::onInteract, CombatPause::Break);
}

void CrystalAura::onCrystalRemoved(LocalPlayer* player, BlockSource* region, uint64_t runtimeId) {
    const auto removed = std::find_if(crystals.begin(), crystals.end(), [runtimeId](const Crystal& crystal) { return crystal.runtimeId == runtimeId; });
    if (removed == crystals.end()) return;
    const BlockPos base = baseOf(removed->position);
    crystals.erase(removed);
    if (!places->value || !instantReplace->value || placeDelay->value > 1.0f || CombatPause::isActive(CombatPause::Place) || !isOwn(base)) return;
    const Vec3 explosion = crystalPosition(base);
    const Vec3 eyes = player->getPosition();
    if (!isInReach(region, eyes, explosion, explosion.distanceTo(eyes), placeRange->value, placeWallRange->value)) return;
    if (!isCrystalBase(region, base) || !fits(base)) return;
    const float damage = enemyDamage(region, explosion, &Enemy::placeDamage);
    if (damage <= 0.0f || !isSafe(region, explosion)) return;
    HeldSlot held(player);
    const int slot = findCrystalSlot(*player->getInventory(), held);
    if (slot < 0) return;
    held.use(slot, switchMode->selected == NormalSwitch);
    if (placeCrystal(player, { base, damage, damage }, region->getBlock(base), slot)) ModuleManager::dispatch(&Module::onInteract, CombatPause::Place);
    ServerHand::rest(player);
}

int CrystalAura::findCrystalSlot(const PlayerInventory& inventory, const HeldSlot& held) const {
    const int preferred = switchMode->selected == SilentSwitch ? PlayerInventory::NoSlot : held.getRestingSlot();
    return inventory.chooseHotbarSlot(CrystalName, preferred, switchMode->selected != NoSwitch);
}

bool CrystalAura::fits(const BlockPos& base) const {
    const Vec3 lower = base.offset(0, 1, 0).toVec3();
    const BoundingBox clear{ lower, lower + Vec3{ 1.0f, ClearHeight, 1.0f } };
    const auto hitsObstacle = [&clear](const BoundingBox& obstacle) { return obstacle.intersects(clear); };
    const auto hitsPending = [&](const TimedBase& pending) { return pending.base != base && crystalBox(crystalPosition(pending.base)).intersects(clear); };
    const auto hitsCrystal = [&clear](const Crystal& crystal) { return !crystal.isBroken && crystalBox(crystal.position).intersects(clear); };
    return std::none_of(pendingBases.begin(), pendingBases.end(), hitsPending) && std::none_of(crystals.begin(), crystals.end(), hitsCrystal) &&
        std::none_of(obstacles.begin(), obstacles.end(), hitsObstacle);
}

bool CrystalAura::canBuildBase(BlockSource* region, const BlockPos& base) const {
    if (!BlockPlacer::isOpen(region, base) || !hasRoom(region, base) || !BlockPlacer::hasSupport(region, base) || !fits(base)) return false;
    const auto isTouching = [&base](const BoundingBox& box) { return HoleBuilder::isTouching(base, box); };
    return std::none_of(obstacles.begin(), obstacles.end(), isTouching) &&
        std::none_of(crystals.begin(), crystals.end(), [&](const Crystal& crystal) { return isTouching(crystalBox(crystal.position)); });
}

std::vector<CrystalAura::Candidate> CrystalAura::findCandidates(
    LocalPlayer* player, BlockSource* region, const std::vector<Enemy>& targets, int wanted, bool buildsBase) const {
    const Vec3 eyes = player->getPosition();
    std::vector<Candidate> candidates;
    for (const Enemy& enemy : targets) {
        const BlockPos center = BlockPos::containing(enemy.body.feet);
        const float least = buildsBase ? std::max(enemy.placeDamage, baseMinDamage->value.load()) : enemy.placeDamage;
        for (const Offset& offset : offsets) {
            const float bestScore = wanted == 1 && !candidates.empty() ? candidates.front().score : 0.0f;
            const float possible = DamageMath::fromCrystal({}, { offset.nearest, 0.0f, 0.0f }, 1.0f) * enemy.body.damageTaken;
            if (possible < least || possible <= bestScore) break;
            const BlockPos base = center.offset(offset.position.x, offset.position.y, offset.position.z);
            const Vec3 explosion = crystalPosition(base);
            const float distance = explosion.distanceTo(eyes);
            if (distance > placeRange->value || explosion.distanceTo(enemy.body.feet) > radius->value) continue;
            const float highest = mostDamage(enemy.body, explosion);
            if (highest < least || highest <= bestScore) continue;
            if (buildsBase ? !canBuildBase(region, base) : !isCrystalBase(region, base) || !fits(base)) continue;
            if (!isInReach(region, eyes, explosion, distance, placeRange->value, placeWallRange->value)) continue;
            const float damage = damageTo(region, enemy.body, explosion);
            if (damage < least || damage <= bestScore || !isSafe(region, explosion)) continue;
            const bool weighsSelf = self && selfDamageWeight->value > 0.0f;
            const float score = weighsSelf ? damage - damageTo(region, *self, explosion) * selfDamageWeight->value : damage;
            if (score <= bestScore) continue;
            if (wanted == 1) candidates.clear();
            candidates.push_back({ base, damage, score });
        }
    }
    std::sort(candidates.begin(), candidates.end(), [](const Candidate& first, const Candidate& second) { return first.score > second.score; });
    return candidates;
}

bool CrystalAura::placeCrystal(LocalPlayer* player, const Candidate& candidate, const Block* block, int slot) {
    if (!PlayerPackets::sendPlace(player, candidate.base, block, TopFace, slot)) return false;
    const auto isSame = [&candidate](const TimedBase& timed) { return timed.base == candidate.base; };
    std::erase_if(pendingBases, isSame);
    std::erase_if(ownBases, isSame);
    pendingBases.push_back({ candidate.base, currentTick + PendingTicks });
    ownBases.push_back({ candidate.base, currentTick + OwnTicks });
    if (renders->value) damageBoxes.show(candidate.base, candidate.damage);
    return true;
}

void CrystalAura::placeAround(LocalPlayer* player, HeldSlot& held, BlockSource* region, const std::vector<Enemy>& targets, int slot, std::vector<BlockPos>& placed) {
    const int available = player->getInventory()->getItem(slot)->getCount();
    const int wanted = std::max(static_cast<int>(multiplace->value), isRushing() ? ModuleManager::get<AntiTotem>()->getCrystals() : 1);
    const int limit = std::min(wanted, available);
    int count = 0;
    for (const Candidate& candidate : findCandidates(player, region, targets, limit, false)) {
        if (count >= limit || static_cast<int>(placed.size()) >= available) return;
        if (HoleBuilder::contains(placed, candidate.base)) {
            if (multiTarget->value) ++count;
            continue;
        }
        if (!fits(candidate.base)) continue;
        if (placed.empty()) held.use(slot, switchMode->selected == NormalSwitch);
        if (!placeCrystal(player, candidate, region->getBlock(candidate.base), slot)) return;
        placed.push_back(candidate.base);
        ++count;
    }
}

void CrystalAura::placeCrystals(LocalPlayer* player, HeldSlot& held, BlockSource* region) {
    const PlayerInventory* inventory = player->getInventory();
    const int slot = findCrystalSlot(*inventory, held);
    if (slot < 0) return;
    std::vector<BlockPos> placed;
    if (multiTarget->value) {
        for (const Enemy& enemy : enemies) placeAround(player, held, region, { enemy }, slot, placed);
    } else
        placeAround(player, held, region, enemies, slot, placed);
    if (placed.size() == 1 && multiplace->value <= 1.0f && secondCrystal->value) {
        const BlockPos overlapping = findOverlapping(region, placed.front());
        PlayerPackets::sendPlace(player, overlapping, region->getBlock(overlapping), TopFace, slot);
    }
    const bool builds = placed.empty() && autoBase->value && canPlaceBase && pendingBases.empty();
    if (placed.empty() && (!builds || !placeBase(player, held, region, slot))) return;
    ticksUntilPlace = static_cast<int>(placeDelay->value);
    ModuleManager::dispatch(&Module::onInteract, CombatPause::Place);
}

bool CrystalAura::placeBase(LocalPlayer* player, HeldSlot& held, BlockSource* region, int crystalSlot) {
    const PlayerInventory* inventory = player->getInventory();
    const int slot = inventory->chooseHotbarSlot(HoleBuilder::BlockName, held.getRestingSlot(), switchMode->selected != NoSwitch);
    const Block* obsidian = slot >= 0 ? inventory->getItem(slot)->getBlock() : nullptr;
    if (!obsidian) return false;
    const std::vector<Candidate> candidates = findCandidates(player, region, enemies, 1, true);
    const std::optional<BlockPlacer::Support> support = candidates.empty() ? std::nullopt : BlockPlacer::findSupport(region, candidates.front().base);
    if (!support) return false;
    held.use(slot, false);
    if (!PlayerPackets::sendPlace(player, support->position, region->getBlock(support->position), support->face, slot)) return false;
    held.use(crystalSlot, switchMode->selected == NormalSwitch);
    ticksUntilBase = static_cast<int>(baseDelay->value);
    return placeCrystal(player, candidates.front(), obsidian, crystalSlot);
}
