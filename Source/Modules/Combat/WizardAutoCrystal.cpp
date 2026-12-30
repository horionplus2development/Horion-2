#include "WizardAutoCrystal.h"

WizardAutoCrystal::WizardAutoCrystal() : Module("WizardAutoCrystal", "Like CrystalAura lol", Category::Combat) {
    worksOnLatest = true;
    page = add<ModeSetting>("Page", std::vector<std::string>{ "Place", "Break", "IDPredict", "Switch", "Render", "FacePlace", "Target", "Damage", "Misc" }, PlacePage);
    autoPlace = addTo<ToggleSetting>(PlacePage, "Auto Place", true);
    multiPlace = addTo<SliderSetting>(PlacePage, "MultiPlace", 1.0f, 1.0f, 5.0f, 1.0f);
    placeDelay = addTo<SliderSetting>(PlacePage, "Place Delay", 1.0f, 0.0f, 3.0f, 0.1f);
    autoBreak = addTo<ToggleSetting>(BreakPage, "Auto Break", true);
    breakDelay = addTo<SliderSetting>(BreakPage, "Break Delay", 1.0f, 0.0f, 3.0f, 0.1f);
    idPredict = addTo<ToggleSetting>(IdPredictPage, "ID Predict", false);
    packets = addTo<SliderSetting>(IdPredictPage, "Packets", 30.0f, 1.0f, 80.0f, 1.0f);
    sendDelay = addTo<SliderSetting>(IdPredictPage, "Send Delay", 1.0f, 0.0f, 20.0f, 0.1f);
    switchMode = addTo<ModeSetting>(SwitchPage, "Switch", std::vector<std::string>{ "None", "Normal", "Spoof" }, SpoofSwitch);
    drawMode = addTo<ModeSetting>(RenderPage, "Draw", std::vector<std::string>{ "Outline", "Filled", "Both" }, Both);
    height = addTo<SliderSetting>(RenderPage, "Height", 0.01f, 0.0f, 1.0f, 0.01f);
    facePlace = addTo<ToggleSetting>(FacePlacePage, "FP-ON", true);
    facePlaceMinHealth = addTo<SliderSetting>(FacePlacePage, "FP-MinHealth", 0.0f, 0.0f, 20.0f, 1.0f);
    facePlaceMaxHealth = addTo<SliderSetting>(FacePlacePage, "FP-MaxHealth", 8.0f, 0.0f, 20.0f, 1.0f);
    range = addTo<SliderSetting>(TargetPage, "Range", 12.0f, 5.0f, 20.0f, 0.5f);
    multiTarget = addTo<ToggleSetting>(TargetPage, "MultiTarget", true);
    priority = addTo<ModeSetting>(TargetPage, "Priority", std::vector<std::string>{ "Distance", "MinHealth" }, DistancePriority);
    minDamage = addTo<SliderSetting>(DamagePage, "Min Damage", 1.52f, 1.0f, 20.0f, 0.02f);
    maxDamage = addTo<SliderSetting>(DamagePage, "Max Damage", 20.0f, 1.0f, 20.0f, 0.1f);
    stopHealth = addTo<SliderSetting>(MiscPage, "Stop Health", 6.0f, 0.0f, 20.0f, 1.0f);
    stopWhenEating = addTo<ToggleSetting>(MiscPage, "StopWhenEating", true);
    stopWhenMining = addTo<ToggleSetting>(MiscPage, "StopWhenMining", true);
    stopWhenShield = addTo<ToggleSetting>(MiscPage, "StopWhenShield", false);
}

void WizardAutoCrystal::onDisable() {
    setStatus({});
    GameThread::post([this] {
        if (isEnabled()) return;
        placements.clear();
        fadingBoxes.clear();
        shownBase.reset();
    });
}

void WizardAutoCrystal::onPlace(LocalPlayer* player, HeldSlot& held) {
    placements.clear();
    BlockSource* region = Client::getClientInstance()->getRegion();
    GameMode* gameMode = player->getGameMode();
    PlayerInventory* inventory = player->getInventory();
    if (!region || !gameMode || !inventory || isMining(gameMode) || (stopWhenEating->value && isUsingHeldItem(inventory))) return;
    const std::vector<Actor*> actors = ActorList::collect(player);
    Actor* targetActor = chooseTarget(player, actors);
    const std::optional<Victim> target = targetActor ? readVictim(targetActor) : std::nullopt;
    const std::optional<Victim> self = readVictim(player);
    setStatus(target ? GameText::plainName(targetActor->getNameTag()) : std::string());
    if (!target || !self || stopHealth->value > std::floor(player->getHealth())) return;
    if (autoPlace->value) findPlacements(region, actors, *self, *target);
    Actor* crystal = autoBreak->value ? findCrystal(region, actors, *self, *target) : nullptr;
    if (stopWhenEating->value && player->getItemUseDuration() > 0) return;
    const int slot = inventory->chooseHotbarSlot(CrystalName, PlayerInventory::NoSlot, true);
    const bool switches = switchMode->selected != NoSwitch && slot != PlayerInventory::NoSlot;
    held.use(switches ? slot : held.getRestingSlot(), switches && switchMode->selected == NormalSwitch);
    placeCrystals(gameMode, inventory, targetActor);
    if (crystal) breakCrystal(gameMode, crystal);
    if (idPredict->value) breakPredicted(player);
}

bool WizardAutoCrystal::isMining(GameMode* gameMode) {
    if (!stopWhenMining->value) return false;
    if (gameMode->destroyProgress() > 0.0f) miningPause = MiningPause;
    if (ModuleManager::get<AutoCity>()->hasOpenWall()) miningPause = 0.0f;
    if (miningPause <= 0.0f) return false;
    miningPause -= PausePerTick;
    return true;
}

bool WizardAutoCrystal::isUsingHeldItem(const PlayerInventory* inventory) {
    const ItemStack* stack = inventory->getSelectedItem();
    if (!stack || stack->isEmpty() || !InputState::isMouseButtonDown(MouseButton::Right)) return false;
    const bool isThrown = std::find(std::begin(ThrownItems), std::end(ThrownItems), stack->getName()) != std::end(ThrownItems);
    return isThrown || stack->getItem()->getMaxUseDuration(stack) > 0;
}

Actor* WizardAutoCrystal::chooseTarget(LocalPlayer* player, const std::vector<Actor*>& actors) const {
    const bool prefersWeak = !multiTarget->value && priority->selected == MinHealthPriority;
    Actor* best = nullptr;
    float lowest = std::numeric_limits<float>::max();
    for (Actor* actor : actors) {
        if (actor == player || !Friends::isEnemy(actor) || !hasLegalName(actor)) continue;
        const float distance = actor->getPosition().distanceTo(player->getPosition());
        if (distance > range->value || (stopWhenShield->value && actor->isBlocking())) continue;
        const float rank = prefersWeak ? static_cast<float>(shownHealth(actor)) : distance;
        if (rank > lowest) continue;
        lowest = rank;
        best = actor;
    }
    return best;
}

bool WizardAutoCrystal::hasLegalName(const Actor* actor) {
    const std::string_view name = actor->getNameTag();
    return name.find_first_of(IllegalLetters) == std::string_view::npos && name.find(FormattingSign) == std::string_view::npos;
}

int WizardAutoCrystal::shownHealth(const Actor* actor) {
    const std::string_view name = actor->getNameTag();
    const size_t lineEnd = name.find('\n');
    return lineEnd == std::string_view::npos ? 0 : std::atoi(GameText::plainName(name.substr(lineEnd + 1)).c_str());
}

Vec3 WizardAutoCrystal::feetOf(const Actor* actor) { return actor->getPosition() - Vec3{ 0.0f, actor->isPlayer() ? EyeHeight : 0.0f, 0.0f }; }

std::optional<WizardAutoCrystal::Victim> WizardAutoCrystal::readVictim(Actor* actor) {
    const std::optional<BoundingBox> box = actor->getBoundingBox();
    if (!box) return std::nullopt;
    float protection = 0.0f;
    for (int slot = 0; slot < Actor::ArmorSlots; ++slot) {
        const ItemStack* armor = actor->getArmor(slot);
        if (armor && !armor->isEmpty()) protection += ProtectionPerPiece;
    }
    const float afterArmor = 1.0f - static_cast<float>(actor->getArmorValue()) * ArmorReduction;
    return Victim{ feetOf(actor), *box, afterArmor * (1.0f - std::ceil(protection * ProtectionShare) * ArmorReduction) };
}

float WizardAutoCrystal::damageTo(BlockSource* region, const Victim& victim, const Vec3& explosion) {
    if (victim.feet.distanceTo(explosion) > DamageMath::CrystalReach) return 0.0f;
    return DamageMath::fromCrystal(victim.feet, explosion, region->getSeenPercent(explosion, victim.box)) * victim.damageTaken;
}

bool WizardAutoCrystal::isCrystalBase(BlockSource* region, const BlockPos& base) {
    const Block* block = region->getBlock(base);
    const std::string_view name = block ? block->getName() : std::string_view();
    if (name != "obsidian" && name != "bedrock") return false;
    const Block* space = region->getBlock(base.offset(0, 1, 0));
    const Block* above = region->getBlock(base.offset(0, 2, 0));
    return space && above && space->isAir() && above->isAir();
}

void WizardAutoCrystal::findPlacements(BlockSource* region, const std::vector<Actor*>& actors, const Victim& self, const Victim& target) {
    std::vector<BoundingBox> obstacles;
    for (Actor* actor : actors) {
        const std::optional<BoundingBox> box = actor->isEnderCrystal() ? std::nullopt : actor->getBoundingBox();
        if (!box) continue;
        const float margin = actor->isPlayer() ? BodyMargin : 0.0f;
        obstacles.push_back({ box->lower - Vec3{ margin, 0.0f, margin }, box->upper + Vec3{ margin, 0.0f, margin } });
    }
    const BlockPos middle{ static_cast<int>(target.feet.x), static_cast<int>(target.feet.y), static_cast<int>(target.feet.z) };
    for (int x = -SearchRadius; x <= SearchRadius; ++x) {
        for (int y = -SearchHeight; y <= SearchHeight; ++y) {
            for (int z = -SearchRadius; z <= SearchRadius; ++z) {
                const BlockPos base = middle.offset(x, y, z);
                if (self.feet.distanceTo(base.center()) > PlaceRange || !isCrystalBase(region, base)) continue;
                const Vec3 corner = base.offset(0, 1, 0).toVec3();
                const BoundingBox space{ corner, corner + Vec3{ 1.0f, 1.0f, 1.0f } };
                if (std::any_of(obstacles.begin(), obstacles.end(), [&space](const BoundingBox& obstacle) { return obstacle.intersects(space); })) continue;
                const Vec3 explosion = corner + Vec3{ 0.5f, 0.0f, 0.5f };
                const float damage = damageTo(region, target, explosion);
                if (damage >= minDamage->value && damageTo(region, self, explosion) < maxDamage->value) placements.push_back({ base, damage });
            }
        }
    }
    std::sort(placements.begin(), placements.end(), [](const Placement& first, const Placement& second) { return first.damage > second.damage; });
}

Actor* WizardAutoCrystal::findCrystal(BlockSource* region, const std::vector<Actor*>& actors, const Victim& self, const Victim& target) {
    Actor* best = nullptr;
    float highestDamage = 0.0f;
    for (Actor* actor : actors) {
        if (!actor->isEnderCrystal()) continue;
        highestId = std::max(highestId, actor->getRuntimeId());
        const Vec3 position = actor->getPosition();
        const float damage = position.distanceTo(self.feet) <= BreakRange ? damageTo(region, target, position) : 0.0f;
        if (damage < BreakMinDamage || damage <= highestDamage) continue;
        highestDamage = damage;
        best = actor;
    }
    return best;
}

bool WizardAutoCrystal::canFacePlace(const Actor* target) const {
    const auto health = static_cast<float>(shownHealth(target));
    return facePlace->value && (health <= facePlaceMaxHealth->value || health >= facePlaceMinHealth->value);
}

void WizardAutoCrystal::placeCrystals(GameMode* gameMode, const PlayerInventory* inventory, const Actor* target) {
    const ItemStack* stack = inventory->getSelectedItem();
    if (placements.empty() || !stack || stack->getName() != CrystalName) return;
    if (static_cast<float>(placeTicks) < placeDelay->value) {
        ++placeTicks;
        return;
    }
    placeTicks = 0;
    const int faceHeight = BlockPos::containing(target->getPosition()).y;
    const bool facePlaces = canFacePlace(target);
    int placed = 0;
    for (const Placement& placement : placements) {
        if (placement.base.y == faceHeight && !facePlaces) continue;
        gameMode->buildBlock(placement.base, static_cast<uint8_t>(std::uniform_int_distribution(0, LastFace)(random)));
        if (++placed >= static_cast<int>(multiPlace->value)) return;
    }
}

void WizardAutoCrystal::breakCrystal(GameMode* gameMode, Actor* crystal) {
    if (static_cast<float>(breakTicks) < breakDelay->value) {
        ++breakTicks;
        return;
    }
    breakTicks = 0;
    highestId = crystal->getRuntimeId();
    gameMode->attack(crystal);
}

void WizardAutoCrystal::breakPredicted(LocalPlayer* player) {
    if (!autoBreak->value || placements.empty()) return;
    if (static_cast<float>(sendTicks) < sendDelay->value) {
        ++sendTicks;
        return;
    }
    sendTicks = 0;
    const int slot = player->getInventory()->getSelectedSlot();
    for (int count = 0; count < static_cast<int>(packets->value); ++count) PlayerPackets::sendAttack(player, highestId + count, slot);
}

void WizardAutoCrystal::onFrameEnd(LocalPlayer*) {
    const Clock::time_point now = Clock::now();
    const float fade = std::min(std::chrono::duration<float>(now - lastFrame).count() * FadeSpeed, 1.0f);
    lastFrame = now;
    if (placements.empty()) {
        fadingBoxes.clear();
        shownBase.reset();
        return;
    }
    const BlockPos& base = placements.front().base;
    if (shownBase && *shownBase != base) fadingBoxes.push_back({ *shownBase, FillOpacity });
    shownBase = base;
    for (FadingBox& box : fadingBoxes) box.opacity -= box.opacity * fade;
    std::erase_if(fadingBoxes, [](const FadingBox& box) { return box.opacity < LeastOpacity; });
}

void WizardAutoCrystal::onRenderWorld() {
    if (!shownBase) return;
    drawBox(*shownBase, FillOpacity);
    for (const FadingBox& box : fadingBoxes) {
        if (box.base != *shownBase) drawBox(box.base, box.opacity);
    }
}

void WizardAutoCrystal::drawBox(const BlockPos& base, float opacity) const {
    const Vec3 center = base.toVec3() + Vec3{ 0.5f, 1.0f + height->value * 0.5f, 0.5f };
    const Color fill = rainbow(drawMode->selected == Outline ? 0.0f : opacity);
    WorldBox::draw(center, { 1.0f, height->value, 1.0f }, fill, rainbow(drawMode->selected == Filled ? 0.0f : opacity * 2.0f));
}

Color WizardAutoCrystal::rainbow(float opacity) {
    const auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now().time_since_epoch()).count() % RainbowMilliseconds;
    const float share = static_cast<float>(milliseconds) / RainbowMilliseconds;
    return Color::fromHue(0.5f + std::min(share, 1.0f - share), 0.5f, 1.0f, opacity);
}
