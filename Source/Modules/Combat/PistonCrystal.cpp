#include "PistonCrystal.h"

PistonCrystal::PistonCrystal() : Module("PistonCrystal", "Pushes end crystals into peoples heads with pistons", Category::Combat) {
    worksOnLatest = true;
    targetRange = add<SliderSetting>("Target Range", 8.0f, 1.0f, 12.0f, 0.5f);
    placeRange = add<SliderSetting>("Place Range", 6.0f, 1.0f, 8.0f, 0.1f);
    height = add<ModeSetting>("Height", std::vector<std::string>{ "Both", "Head", "Over Head" }, HeadOrAbove);
    order = add<ModeSetting>("Order", std::vector<std::string>{ "Redstone First", "Crystal First" }, RedstoneFirst);
    delay = add<SliderSetting>("Delay", 0.0f, 0.0f, 20.0f, 1.0f);
    breakDelay = add<SliderSetting>("Break Delay", 2.0f, 0.0f, 10.0f, 1.0f);
    idPredict = add<SliderSetting>("ID Predict", 1.0f, 0.0f, 10.0f, 1.0f);
    secondCrystal = add<ToggleSetting>("Second Crystal", true);
    autoBase = add<ToggleSetting>("Auto Obsidian", true);
    clearsRubble = add<ToggleSetting>("Clear Leftovers", true);
    minDamage = add<SliderSetting>("Min Damage", 4.0f, 0.0f, 20.0f, 0.5f);
    maxSelfDamage = add<SliderSetting>("Max Self Damage", 12.0f, 0.0f, 20.0f, 0.5f);
    renders = add<ToggleSetting>("Render", true);
    color = add<ColorSetting>("Color", 0.05f, 0.6f, 1.0f);
    fill = add<SliderSetting>("Fill", 0.25f, 0.0f, 1.0f, 0.05f);
    showsDamage = add<ToggleSetting>("Show Damage", true);
    color->showWhen([this] { return renders->value.load(); });
    fill->showWhen([this] { return renders->value.load(); });
    showsDamage->showWhen([this] { return renders->value.load(); });
}

void PistonCrystal::onDisable() {
    setStatus({});
    GameThread::post([this] {
        if (isEnabled()) return;
        reset();
        ownPistons.clear();
        crystalBoxes.clear();
        blockBoxes.clear();
    });
}

void PistonCrystal::onTick(LocalPlayer* player) {
    ++currentTick;
    action = Action::None;
    armed = Action::None;
    std::erase_if(ownPistons, [this](const OwnPiston& own) { return own.expiryTick <= currentTick; });
    BlockSource* region = getRegion();
    const PlayerInventory* inventory = player->getInventory();
    const std::vector<Actor*> actors = ActorList::collect(player);
    rememberIds(player, actors);
    if (!region || !inventory || !player->isAlive()) {
        reset();
        return;
    }
    readSurroundings(player, actors);
    chooseTarget(player, actors);
    if (target) snapToFloor(region);
    slots = findSlots(*inventory);
    const char* missing = findMissing();
    if (!self || !target || missing) {
        reset();
        setStatus(target && missing ? missing : "");
        return;
    }
    if (!player->isUsingItem()) chooseAction(region);
    setStatus(describeStage());
    if (!plan) logMissingSpot(region);
}

void PistonCrystal::onBreakCrystals(LocalPlayer* player, HeldSlot&) {
    BlockSource* region = getRegion();
    if (action != Action::Place || !plan || !region) return;
    std::vector<BoundingBox> wanted;
    for (const BlockPos& cell : { plan->base, plan->power, plan->piston, plan->crystal }) wanted.push_back(cellBox(cell));
    if (plan->prop) wanted.push_back(cellBox(*plan->prop));
    for (const Crystal& crystal : crystals) {
        const BoundingBox box = crystalBox(crystal.position);
        if (std::none_of(wanted.begin(), wanted.end(), [&box](const BoundingBox& cell) { return cell.intersects(box); })) continue;
        if (damageTo(region, *self, crystal.position) > maxSelfDamage->value) continue;
        PlayerPackets::sendAttack(player, crystal.runtimeId, ServerHand::restingSlot(player));
    }
}

void PistonCrystal::onPlace(LocalPlayer*, HeldSlot&) {
    const bool mustWait = action == Action::Break && CombatPause::isActive(CombatPause::Break);
    armed = mustWait ? Action::None : action;
}

void PistonCrystal::onSendPacket(Packet& packet, bool&) {
    auto* input = armed != Action::None && self && plan ? packet.as<PlayerAuthInputPacket>() : nullptr;
    if (!input) return;
    const Vec3 eyes = self->feet + Vec3{ 0.0f, Actor::EyeHeight, 0.0f };
    Rotation rotation = Angle::towards(plan->pushed - eyes);
    if (armed == Action::Place) rotation = Angle::towards(BlockPos{ -plan->push.x, 0, -plan->push.z }.toVec3());
    if (clearBase && (armed == Action::Clear || stage == Stage::Clearing)) rotation = Angle::towards(crystalPosition(*clearBase) - eyes);
    input->rotation() = rotation;
    input->headYaw() = rotation.yaw;
}

void PistonCrystal::onInputSent(LocalPlayer* player) {
    const Action chosen = std::exchange(armed, Action::None);
    BlockSource* region = getRegion();
    if (chosen == Action::None || !region || !self || !plan || !player->getInventory()) return;
    if (chosen == Action::Place) placeAll(player, region);
    if (chosen == Action::Clear) placeClear(player, region);
    if (chosen == Action::Break) breakOwnCrystals(player);
    ServerHand::rest(player);
}

void PistonCrystal::onReceivePacket(Packet& packet, bool&) {
    auto* added = packet.as<AddActorPacket>();
    if (!added) return;
    if (!FakePlayers::isFake(added->runtimeId())) newestId = std::max(newestId, added->runtimeId());
    if (!added->isEnderCrystal() || stage == Stage::Idle || !plan) return;
    const Vec3 position = added->position();
    const Vec3 wanted = stage == Stage::Clearing && clearBase ? crystalPosition(*clearBase) : crystalPosition(plan->base);
    if (!isNear(position, wanted)) return;
    sawCrystal = true;
    if (stage == Stage::Pushing) misses[plan->lift] = 0;
}

void PistonCrystal::onFrameEnd(LocalPlayer*) {
    crystalBoxes.update(showsDamage->value, FadeSeconds);
    blockBoxes.update(false, FadeSeconds);
}

void PistonCrystal::onRenderWorld() {
    crystalBoxes.drawBoxes(color->get(), fill->value);
    blockBoxes.drawBoxes(color->get(), fill->value);
}

void PistonCrystal::onRender() { crystalBoxes.drawDamage(); }

std::vector<BoundingBox> PistonCrystal::getReservedCells() const {
    std::vector<BoundingBox> reserved;
    if (!isEnabled() || !plan) return reserved;
    for (const BlockPos& cell : cellsOf(*plan)) reserved.push_back(cellBox(cell));
    return reserved;
}

bool PistonCrystal::isHolding(const Vec3& crystal) const {
    return isEnabled() && plan && stage == Stage::Pushing && !isBreakDue() && isNear(crystal, crystalPosition(plan->base));
}

bool PistonCrystal::ownsPiston(const BlockPos& position) const {
    if (isEnabled() && plan && plan->piston == position) return true;
    return isEnabled() && std::any_of(ownPistons.begin(), ownPistons.end(), [&position](const OwnPiston& own) { return own.position == position; });
}

bool PistonCrystal::ownsCrystal(const Vec3& position) const {
    return isEnabled() && plan && (isNear(position, crystalPosition(plan->base)) || isNear(position, plan->pushed));
}

bool PistonCrystal::isReserved(const BlockPos& cell) const { return ownsPiston(cell) || (isEnabled() && plan && HoleBuilder::contains(cellsOf(*plan), cell)); }

BlockSource* PistonCrystal::getRegion() {
    ClientInstance* clientInstance = Client::getClientInstance();
    return clientInstance ? clientInstance->getRegion() : nullptr;
}

BlockPos PistonCrystal::move(const BlockPos& from, const BlockPos& direction, int distance) {
    return from.offset(direction.x * distance, direction.y * distance, direction.z * distance);
}

BoundingBox PistonCrystal::crystalBox(const Vec3& position) {
    const float half = CrystalSize * 0.5f;
    return { position - Vec3{ half, 0.0f, half }, position + Vec3{ half, CrystalSize, half } };
}

bool PistonCrystal::isNamed(BlockSource* region, const BlockPos& position, std::string_view name) {
    const Block* block = region->getBlock(position);
    return block && block->getName() == name;
}

bool PistonCrystal::isAir(BlockSource* region, const BlockPos& position) {
    const Block* block = region->getBlock(position);
    return block && block->isAir();
}

bool PistonCrystal::isRubble(BlockSource* region, const BlockPos& position) {
    return std::any_of(std::begin(RubbleNames), std::end(RubbleNames), [&](std::string_view name) { return isNamed(region, position, name); });
}

bool PistonCrystal::isNear(const Vec3& first, const Vec3& second) { return first.distanceTo(second) <= NearCrystal; }

float PistonCrystal::damageTo(BlockSource* region, const Victim& victim, const Vec3& explosion) {
    const float seen = victim.box.distanceTo(explosion) <= 0.0f ? 1.0f : region->getSeenPercent(explosion, victim.box);
    return DamageMath::fromCrystal(victim.feet, explosion, seen) * victim.damageTaken;
}

std::vector<BlockPos> PistonCrystal::powerSpots(const BlockPos& piston, const BlockPos& push, bool allowsAbove) {
    const BlockPos side = sideOf(push);
    const BlockPos above = piston.offset(0, 1, 0);
    std::vector<BlockPos> spots{ move(piston, push, -1), move(piston, side), move(piston, side, -1), above, piston.offset(0, -1, 0) };
    if (allowsAbove) spots.insert(spots.end(), { move(above, push, -1), move(above, side), move(above, side, -1), move(above, push), above.offset(0, 1, 0) });
    return spots;
}

std::optional<BlockPlacer::Support> PistonCrystal::findSupport(BlockSource* region, const BlockPos& cell, const std::vector<BlockPos>& planned) {
    if (const std::optional<BlockPlacer::Support> support = BlockPlacer::findSupport(region, cell)) return support;
    uint8_t face = 0;
    for (const BlockPos& direction : FaceDirections) {
        const BlockPos neighbor = move(cell, direction, -1);
        if (HoleBuilder::contains(planned, neighbor)) return BlockPlacer::Support{ neighbor, face };
        ++face;
    }
    return std::nullopt;
}

std::vector<BlockPos> PistonCrystal::cellsOf(const Plan& plan) {
    std::vector<BlockPos> cells{ plan.base, plan.crystal, plan.crystal.offset(0, 1, 0), plan.head, plan.piston, plan.power, move(plan.crystal, plan.push) };
    if (plan.prop) cells.push_back(*plan.prop);
    return cells;
}

void PistonCrystal::reset() {
    forgetPlan();
    stage = Stage::Idle;
    action = Action::None;
    armed = Action::None;
    predictsBreak = false;
    ticksUntilPlace = 0;
    ticksUntilSearch = 0;
}

void PistonCrystal::forgetPlan() {
    plan.reset();
    clearBase.reset();
    blockedTicks = 0;
    clears = 0;
}

void PistonCrystal::rememberIds(const LocalPlayer* player, const std::vector<Actor*>& actors) {
    const uint64_t currentId = player->getRuntimeId();
    if (std::exchange(selfId, currentId) != currentId) newestId = currentId;
    for (const Actor* actor : actors) {
        const uint64_t runtimeId = actor->getRuntimeId();
        if (!FakePlayers::isFake(runtimeId)) newestId = std::max(newestId, runtimeId);
    }
}

std::optional<PistonCrystal::Victim> PistonCrystal::readVictim(Actor* actor) const {
    const std::optional<BoundingBox> box = actor->getBoundingBox();
    if (!box) return std::nullopt;
    const Vec3 center = box->center();
    return Victim{ actor->getRuntimeId(), *box, { center.x, box->lower.y, center.z }, DamageMath::afterArmor(1.0f, actor->getArmorValue()) };
}

void PistonCrystal::readSurroundings(LocalPlayer* player, const std::vector<Actor*>& actors) {
    bodies.clear();
    items.clear();
    crystals.clear();
    self = readVictim(player);
    const Vec3 eyes = player->getPosition();
    for (const Actor* actor : actors) {
        const Vec3 position = actor->getPosition();
        if (position.distanceTo(eyes) > placeRange->value + targetRange->value) continue;
        if (actor->isEnderCrystal())
            crystals.push_back({ actor->getRuntimeId(), position });
        else if (const std::optional<BoundingBox> box = actor->getBoundingBox())
            (HoleBuilder::stopsBlocks(actor) ? bodies : items).push_back(*box);
    }
}

void PistonCrystal::chooseTarget(LocalPlayer* player, const std::vector<Actor*>& actors) {
    const uint64_t previousId = target ? target->runtimeId : 0;
    const Vec3 eyes = player->getPosition();
    Actor* nearest = nullptr;
    float shortest = targetRange->value;
    target.reset();
    for (Actor* actor : actors) {
        const float distance = actor->getPosition().distanceTo(eyes);
        if (actor == player || distance > targetRange->value || !Friends::isEnemy(actor)) continue;
        const bool isPrevious = actor->getRuntimeId() == previousId;
        if (!isPrevious && distance > shortest) continue;
        nearest = actor;
        shortest = distance;
        if (isPrevious) break;
    }
    if (nearest) target = readVictim(nearest);
}

void PistonCrystal::snapToFloor(BlockSource* region) {
    const Vec3 inside = target->feet + Vec3{ 0.0f, FeetTolerance, 0.0f };
    const BlockPos cell = BlockPos::containing(inside);
    const BlockPos below = cell.offset(0, -1, 0);
    if (!BlockPlacer::isOpen(region, cell) || !BlockPlacer::isOpen(region, below) || BlockPlacer::isOpen(region, below.offset(0, -1, 0))) return;
    const Vec3 drop{ 0.0f, target->feet.y - static_cast<float>(below.y), 0.0f };
    target->feet = target->feet - drop;
    target->box = { target->box.lower - drop, target->box.upper - drop };
}

void PistonCrystal::logMissingSpot(BlockSource* region) {
    if (currentTick < nextLogTick) return;
    nextLogTick = currentTick + LogTicks;
    const BlockPos stood = HoleBuilder::findFootprint(region, target->box).front();
    const auto nameOf = [region](const BlockPos& cell) {
        const Block* block = region->getBlock(cell);
        return block ? std::string(block->getName()) : std::string("unloaded");
    };
    std::string around;
    for (const BlockPos& push : Pushes) {
        const BlockPos wall = move(stood, push, -1);
        const BlockPos outer = move(wall, push, -1);
        around += std::format(" | {} {} {} {}", nameOf(wall), nameOf(wall.offset(0, 1, 0)), nameOf(outer), nameOf(outer.offset(0, 1, 0)));
    }
    Logger::info(
        "PistonCrystal found no spot, feet {:.2f} block {} distance {:.2f} own feet {:.2f}{}", target->feet.y, stood.y, bodyDistance(target->feet), self->feet.y, around);
}

PistonCrystal::Slots PistonCrystal::findSlots(const PlayerInventory& inventory) const {
    const int held = PlayerInventory::NoSlot;
    Slots found{ -1, inventory.chooseHotbarSlot(CrystalName, held, true), inventory.chooseHotbarSlot(RedstoneName, held, true),
        inventory.chooseHotbarSlot(HoleBuilder::BlockName, held, true) };
    for (const char* name : PistonNames) {
        if (found.piston < 0) found.piston = inventory.chooseHotbarSlot(name, held, true);
    }
    return found;
}

const char* PistonCrystal::findMissing() const {
    if (slots.piston < 0) return "No Piston";
    if (slots.crystal < 0) return "No Crystal";
    return slots.redstone < 0 ? "No Redstone" : nullptr;
}

bool PistonCrystal::isInFront(const Vec3& look, const Vec3& position, float behind) const {
    const Vec3 path = position - self->feet;
    return look.x * path.x + look.z * path.z >= -behind;
}

bool PistonCrystal::facesCrystal(const Plan& checked) const {
    const Vec3 look = checked.push.toVec3() * -1.0f;
    return isInFront(look, crystalPosition(checked.base), AttackBehind) && isInFront(look, checked.pushed, AttackBehind);
}

bool PistonCrystal::pushesSideways(const BlockPos& piston) const {
    const BlockPos stood = BlockPos::containing(self->feet);
    if (std::abs(stood.x - piston.x) >= 2 || std::abs(stood.z - piston.z) >= 2) return true;
    const float eyes = self->feet.y + Actor::EyeHeight;
    return eyes - static_cast<float>(piston.y) <= HighestEyes && static_cast<float>(piston.y) <= eyes;
}

bool PistonCrystal::isOccupied(const BlockPos& cell) const {
    return std::any_of(bodies.begin(), bodies.end(), [&cell](const BoundingBox& body) { return HoleBuilder::isTouching(cell, body); });
}

bool PistonCrystal::hasCrystalRoom(BlockSource* region, const BlockPos& base) const {
    const Vec3 lower = base.offset(0, 1, 0).toVec3();
    const BoundingBox space{ lower, lower + Vec3{ 1.0f, ClearHeight, 1.0f } };
    const auto isInside = [&space](const BoundingBox& box) { return box.intersects(space); };
    return isAir(region, base.offset(0, 1, 0)) && isAir(region, base.offset(0, 2, 0)) && std::none_of(bodies.begin(), bodies.end(), isInside) &&
        std::none_of(items.begin(), items.end(), isInside);
}

bool PistonCrystal::canPlaceBlock(BlockSource* region, const BlockPos& cell, const Vec3& look, const std::vector<BlockPos>& planned) const {
    if (!BlockPlacer::isOpen(region, cell) || isOccupied(cell)) return false;
    const std::optional<BlockPlacer::Support> support = findSupport(region, cell, planned);
    return support && bodyDistance(support->position.center()) <= placeRange->value && isInFront(look, support->position.center(), PlaceBehind);
}

bool PistonCrystal::canPlaceAll(BlockSource* region, const Plan& checked) const {
    const Vec3 look = checked.push.toVec3() * -1.0f;
    std::vector<BlockPos> planned;
    if (!hasCrystalRoom(region, checked.base) || !BlockPlacer::isOpen(region, checked.head)) return false;
    if (bodyDistance(checked.base.center()) > placeRange->value || !isInFront(look, checked.base.center(), PlaceBehind)) return false;
    if (!isBase(region, checked.base)) {
        if (!autoBase->value || slots.obsidian < 0 || !canPlaceBlock(region, checked.base, look, planned)) return false;
        planned.push_back(checked.base);
    }
    if (checked.prop && BlockPlacer::isOpen(region, *checked.prop)) {
        if (slots.obsidian < 0 || !canPlaceBlock(region, *checked.prop, look, planned)) return false;
        planned.push_back(*checked.prop);
    }
    const bool hasPower = isNamed(region, checked.power, RedstoneName);
    if (order->selected == CrystalFirst) {
        if (!canPlaceBlock(region, checked.piston, look, planned)) return false;
        planned.push_back(checked.piston);
        return !hasPower && canPlaceBlock(region, checked.power, look, planned);
    }
    if (!hasPower) {
        if (!canPlaceBlock(region, checked.power, look, planned)) return false;
        planned.push_back(checked.power);
    }
    return canPlaceBlock(region, checked.piston, look, planned);
}

float PistonCrystal::scorePlan(BlockSource* region, const Plan& checked) const {
    float score = checked.damage - damageTo(region, *self, checked.pushed) * SelfWeight;
    if (checked.lift == 0) score += StraightBonus;
    if (facesCrystal(checked)) score += FacingBonus;
    if (isNamed(region, checked.power, RedstoneName)) score += SmallBonus;
    if (isBase(region, checked.base)) score += SmallBonus;
    if (checked.prop) score -= SmallBonus;
    score -= static_cast<float>(misses[checked.lift]) * MissPenalty;
    return score - bodyDistance(checked.piston.center()) * DistancePenalty;
}

void PistonCrystal::findPistons(BlockSource* region, Plan candidate, std::optional<Plan>& best) const {
    candidate.pushed = crystalPosition(candidate.base) + candidate.push.toVec3();
    if (bodyDistance(candidate.pushed) > AttackReach) return;
    candidate.damage = damageTo(region, *target, candidate.pushed);
    if (candidate.damage < minDamage->value || damageTo(region, *self, candidate.pushed) > maxSelfDamage->value) return;
    const std::vector<BlockPos> used{ candidate.base, candidate.crystal, candidate.crystal.offset(0, 1, 0), move(candidate.crystal, candidate.push) };
    for (int lift = 0; lift <= 1; ++lift) {
        candidate.lift = lift;
        candidate.head = candidate.crystal.offset(0, lift, 0);
        candidate.piston = move(candidate.head, candidate.push, -1);
        if (!BlockPlacer::isOpen(region, candidate.piston) || isOccupied(candidate.piston) || !pushesSideways(candidate.piston)) continue;
        for (const BlockPos& power : powerSpots(candidate.piston, candidate.push, order->selected == RedstoneFirst)) {
            candidate.power = power;
            candidate.prop.reset();
            if (HoleBuilder::contains(used, power)) continue;
            if (!canPlaceAll(region, candidate)) {
                candidate.prop = candidate.piston.offset(0, -1, 0);
                if (!autoBase->value || power == *candidate.prop || !canPlaceAll(region, candidate)) continue;
            }
            candidate.score = scorePlan(region, candidate);
            if (!best || candidate.score > best->score) best = candidate;
        }
    }
}

std::optional<PistonCrystal::Plan> PistonCrystal::findPlanAt(BlockSource* region, int level) const {
    std::optional<Plan> best;
    const BlockPos destination = HoleBuilder::findFootprint(region, target->box).front().offset(0, level, 0);
    if (!BlockPlacer::isOpen(region, destination)) return best;
    for (const BlockPos& push : Pushes) {
        Plan candidate{};
        candidate.targetId = target->runtimeId;
        candidate.push = push;
        candidate.crystal = move(destination, push, -1);
        candidate.base = candidate.crystal.offset(0, -1, 0);
        if (!isBase(region, candidate.base) && !BlockPlacer::isOpen(region, candidate.base)) continue;
        if (hasCrystalRoom(region, candidate.base)) findPistons(region, candidate, best);
    }
    return best;
}

std::optional<PistonCrystal::Plan> PistonCrystal::findPlan(BlockSource* region) const {
    const std::optional<Plan> head = height->selected == AboveOnly ? std::nullopt : findPlanAt(region, 1);
    const std::optional<Plan> above = height->selected == HeadOnly ? std::nullopt : findPlanAt(region, 2);
    if (!head || !above) return head ? head : above;
    return head->score >= above->score ? head : above;
}

const char* PistonCrystal::describeStage() const {
    if (plan) return stage == Stage::Clearing ? "Clearing" : "Pushing";
    return bodyDistance(target->feet + Vec3{ 0.0f, 1.0f, 0.0f }) > AttackReach ? "Too Far" : "No Spot";
}

bool PistonCrystal::isOverHead(const Vec3& position) const {
    const Vec3 offset = position - target->feet;
    return std::max(std::abs(offset.x), std::abs(offset.z)) <= HeadWidth && offset.y >= LowestPush && offset.y <= HighestPush;
}

bool PistonCrystal::isUseful(BlockSource* region) const {
    if (plan->targetId != target->runtimeId || !isOverHead(plan->pushed) || bodyDistance(plan->pushed) > AttackReach || !pushesSideways(plan->piston)) return false;
    const float damage = damageTo(region, *target, plan->pushed);
    return damage >= minDamage->value && damage >= plan->damage * KeepShare && damageTo(region, *self, plan->pushed) <= maxSelfDamage->value;
}

std::optional<std::vector<BlockPos>> PistonCrystal::findRubble(BlockSource* region) const {
    std::vector<BlockPos> rubble;
    for (const BlockPos& cell : { plan->crystal, plan->crystal.offset(0, 1, 0), plan->head, plan->piston, plan->power }) {
        if (cell == plan->power && isNamed(region, cell, RedstoneName) && order->selected == RedstoneFirst) continue;
        if (isRubble(region, cell))
            rubble.push_back(cell);
        else if (!BlockPlacer::isOpen(region, cell))
            return std::nullopt;
    }
    const BoundingBox space = cellBox(plan->crystal);
    if (std::any_of(items.begin(), items.end(), [&space](const BoundingBox& item) { return item.intersects(space); })) rubble.push_back(plan->crystal);
    if (rubble.empty()) return std::nullopt;
    return rubble;
}

std::optional<BlockPos> PistonCrystal::findClearBase(BlockSource* region) const {
    const std::optional<std::vector<BlockPos>> rubble = findRubble(region);
    if (!rubble) return std::nullopt;
    std::optional<BlockPos> best;
    float bestScore = 0.0f;
    for (int x = -ClearSearch; x <= ClearSearch; ++x) {
        for (int z = -ClearSearch; z <= ClearSearch; ++z) {
            const BlockPos base = plan->base.offset(x, 0, z);
            const Vec3 explosion = crystalPosition(base);
            if (!isBase(region, base) || !hasCrystalRoom(region, base) || bodyDistance(explosion) > AttackReach) continue;
            if (bodyDistance(base.center()) > placeRange->value) continue;
            const auto isCleared = [&](const BlockPos& cell) { return cell.y > base.y && cell.center().distanceTo(explosion) <= ClearReach; };
            const float ownDamage = damageTo(region, *self, explosion);
            if (ownDamage > maxSelfDamage->value || !std::all_of(rubble->begin(), rubble->end(), isCleared)) continue;
            const float score = damageTo(region, *target, explosion) - ownDamage;
            if (best && score <= bestScore) continue;
            best = base;
            bestScore = score;
        }
    }
    return best;
}

std::vector<PistonCrystal::Crystal> PistonCrystal::findOwnCrystals() const {
    std::vector<Crystal> own;
    if (!plan) return own;
    for (const Crystal& crystal : crystals) {
        const bool isPushed = isNear(crystal.position, crystalPosition(plan->base)) || isNear(crystal.position, plan->pushed);
        const bool isClearing = clearBase && isNear(crystal.position, crystalPosition(*clearBase));
        if (stage == Stage::Clearing ? isClearing : isPushed) own.push_back(crystal);
    }
    return own;
}

bool PistonCrystal::isBreakDue() const { return stage == Stage::Clearing || currentTick - stageTick >= static_cast<int>(breakDelay->value); }

bool PistonCrystal::isFinished() {
    const int age = currentTick - stageTick;
    const bool isVisible = !findOwnCrystals().empty();
    sawCrystal |= isVisible;
    if (sawCrystal) return !isVisible || age >= BreakTicks;
    if (age < SpawnTicks) return false;
    if (stage != Stage::Pushing) return true;
    if (++misses[plan->lift] >= MostMisses) forgetPlan();
    return true;
}

void PistonCrystal::chooseAction(BlockSource* region) {
    if (stage != Stage::Idle) {
        if (!isFinished()) {
            if (isBreakDue() && (predictsBreak || !findOwnCrystals().empty())) action = Action::Break;
            return;
        }
        if (stage == Stage::Pushing && sawCrystal) clears = 0;
        stage = Stage::Idle;
        predictsBreak = false;
        clearBase.reset();
        ticksUntilPlace = static_cast<int>(delay->value);
    }
    if (ticksUntilPlace > 0) {
        --ticksUntilPlace;
        return;
    }
    if (plan && !isUseful(region)) forgetPlan();
    if (!plan) {
        if (ticksUntilSearch > 0) {
            --ticksUntilSearch;
            return;
        }
        plan = findPlan(region);
        if (plan)
            action = Action::Place;
        else
            ticksUntilSearch = SearchTicks;
        return;
    }
    if (canPlaceAll(region, *plan)) {
        blockedTicks = 0;
        action = Action::Place;
        return;
    }
    if (clearsRubble->value && clears < MostClears) clearBase = findClearBase(region);
    if (clearBase)
        action = Action::Clear;
    else if (++blockedTicks >= BlockedTicks)
        forgetPlan();
}

bool PistonCrystal::placeBlock(LocalPlayer* player, BlockSource* region, HeldSlot& held, const BlockPos& cell, int slot, std::vector<BlockPos>& planned) const {
    const std::optional<BlockPlacer::Support> support = findSupport(region, cell, planned);
    if (!support) return false;
    held.use(slot, false);
    planned.push_back(cell);
    return PlayerPackets::sendPlace(player, support->position, region->getBlock(support->position), support->face, slot);
}

void PistonCrystal::placeCrystal(LocalPlayer* player, BlockSource* region, HeldSlot& held, const BlockPos& base) const {
    held.use(slots.crystal, false);
    PlayerPackets::sendPlace(player, base, region->getBlock(base), TopFace, slots.crystal);
    if (!secondCrystal->value) return;
    BlockPos overlapping = CrystalAura::findOverlapping(region, base);
    const std::vector<BlockPos> cells = cellsOf(*plan);
    if (HoleBuilder::contains(cells, overlapping.offset(0, 1, 0)) || HoleBuilder::contains(cells, overlapping)) overlapping = base;
    PlayerPackets::sendPlace(player, overlapping, region->getBlock(overlapping), TopFace, slots.crystal);
}

void PistonCrystal::placeAll(LocalPlayer* player, BlockSource* region) {
    HeldSlot held(player);
    std::vector<BlockPos> planned;
    const bool putsCrystalFirst = order->selected == CrystalFirst;
    if (!isBase(region, plan->base) && !placeBlock(player, region, held, plan->base, slots.obsidian, planned)) return;
    if (plan->prop && BlockPlacer::isOpen(region, *plan->prop) && !placeBlock(player, region, held, *plan->prop, slots.obsidian, planned)) return;
    if (!putsCrystalFirst && !isNamed(region, plan->power, RedstoneName) && !placeBlock(player, region, held, plan->power, slots.redstone, planned)) return;
    if (!placeBlock(player, region, held, plan->piston, slots.piston, planned)) return;
    placeCrystal(player, region, held, plan->base);
    if (putsCrystalFirst) placeBlock(player, region, held, plan->power, slots.redstone, planned);
    ownPistons.push_back({ plan->piston, currentTick + OwnTicks });
    if (renders->value) {
        crystalBoxes.show(move(plan->crystal, plan->push), plan->damage);
        blockBoxes.show(plan->piston, 0.0f);
        blockBoxes.show(plan->power, 0.0f);
    }
    startStage(Stage::Pushing);
    if (isBreakDue() && facesCrystal(*plan)) breakPredicted(player);
    ModuleManager::dispatch(&Module::onInteract, CombatPause::Place);
}

void PistonCrystal::placeClear(LocalPlayer* player, BlockSource* region) {
    if (!clearBase) return;
    HeldSlot held(player);
    held.use(slots.crystal, false);
    if (!PlayerPackets::sendPlace(player, *clearBase, region->getBlock(*clearBase), TopFace, slots.crystal)) return;
    ++clears;
    startStage(Stage::Clearing);
    breakPredicted(player);
    ModuleManager::dispatch(&Module::onInteract, CombatPause::Place);
}

void PistonCrystal::startStage(Stage wanted) {
    stage = wanted;
    stageTick = currentTick;
    sawCrystal = false;
    predictedId = newestId + 1;
    predictsBreak = idPredict->value > 0.0f;
}

void PistonCrystal::breakOwnCrystals(LocalPlayer* player) {
    const std::vector<Crystal> own = findOwnCrystals();
    const int slot = ServerHand::restingSlot(player);
    for (const Crystal& crystal : own) PlayerPackets::sendAttack(player, crystal.runtimeId, slot);
    if (own.empty() && predictsBreak) breakPredicted(player);
    predictsBreak = false;
}

void PistonCrystal::breakPredicted(LocalPlayer* player) {
    if (!std::exchange(predictsBreak, false)) return;
    const int slot = ServerHand::restingSlot(player);
    for (int count = 0; count < static_cast<int>(idPredict->value); ++count) PlayerPackets::sendAttack(player, predictedId + count, slot);
}
