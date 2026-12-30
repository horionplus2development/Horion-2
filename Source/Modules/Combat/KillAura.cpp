#include "KillAura.h"

KillAura::KillAura() : Module("KillAura", "attack mobs automatically by rusher4039", Category::Combat) {
    worksOnLatest = true;
    mode = add<ModeSetting>("Mode", std::vector<std::string>{ "Multi", "Single" }, Single);
    rotations = add<ModeSetting>("Rotations", std::vector<std::string>{ "None", "Silent", "Strafe" }, SilentRotations);
    lerpSpeed = add<SliderSetting>("Lerp Speed", 1.0f, 0.05f, 1.0f, 0.05f);
    lookAhead = add<SliderSetting>("Look Ahead", 0.0f, 0.0f, 5.0f, 0.1f);
    range = add<SliderSetting>("Range", 4.0f, 1.0f, 40.0f, 0.1f);
    delay = add<SliderSetting>("Delay", 10.0f, 0.0f, 20.0f, 1.0f);
    autoWeapon = add<ModeSetting>("AutoWeapon", std::vector<std::string>{ "None", "Switch", "Silent" });
    gameModeAttempts = add<SliderSetting>("Gamemode Attempts", 1.0f, 0.0f, 10.0f, 1.0f);
    packetAttempts = add<SliderSetting>("Packet Attempts", 0.0f, 0.0f, 10.0f, 1.0f);
    visualize = add<ToggleSetting>("Visualize", true);
    swing = add<ToggleSetting>("Swing", true);
    swingDelay = add<SliderSetting>("Swing Delay", 0.0f, 0.0f, 20.0f, 1.0f);
    lerpSpeed->showWhen([this] { return rotations->selected != NoRotations; });
    lookAhead->showWhen([this] { return rotations->selected != NoRotations; });
    swingDelay->showWhen([this] { return swing->value.load(); });
}

void KillAura::onDisable() { forgetTarget(); }

void KillAura::forgetTarget() {
    target = nullptr;
    lastTargetCenter.reset();
    targetMove = {};
    aim.set(std::nullopt);
    setStatus({});
}

void KillAura::onAttack(LocalPlayer* player, HeldSlot& held) {
    const bool canAttack = isDue(ticksUntilAttack);
    const bool canSwing = isDue(ticksUntilSwing);
    const bool isReady = player->isAlive() && !player->isUsingItem();
    const PlayerInventory* inventory = player->getInventory();
    const int switchedSlot = ModuleManager::get<Switcher>()->getSlot(player);
    if (switchedSlot >= 0)
        held.setWeapon(switchedSlot, false);
    else if (inventory && autoWeapon->selected != KeepWeapon)
        held.setWeapon(inventory->findWeapon(), autoWeapon->selected == SwitchWeapon);
    const std::vector<Actor*> targets = isReady ? findTargets(player) : std::vector<Actor*>{};
    if (targets.empty()) {
        forgetTarget();
        return;
    }
    ServerHand::hold(held.getWeaponSlot());
    if (target != targets.front()) {
        target = targets.front();
        lastTargetCenter.reset();
        targetMove = {};
        updateAim(player, true);
    }
    setStatus(mode->current());
    if (canAttack) {
        attack(player, held, targets);
        ticksUntilAttack = static_cast<int>(delay->value);
    }
    if (swing->value && canSwing) {
        player->swing();
        ticksUntilSwing = static_cast<int>(swingDelay->value);
    }
}

void KillAura::onPriorityTick(LocalPlayer* player) {
    lastTick = Clock::now();
    updateAim(player, true);
}

void KillAura::onFrameStart(LocalPlayer* player) { updateAim(player, false); }

int KillAura::takeRotations(Clock::time_point now) {
    const float seconds = secondsBetween(lastRotation, now);
    if (seconds > LongestPause) {
        lastRotation = now;
        return 1;
    }
    const int count = static_cast<int>(seconds * RotationsPerSecond);
    lastRotation += std::chrono::duration_cast<Clock::duration>(std::chrono::duration<float>(static_cast<float>(count) / RotationsPerSecond));
    return count;
}

void KillAura::updateAim(LocalPlayer* player, bool isTick) {
    if (!isEnabled() || !target) return;
    const Clock::time_point now = Clock::now();
    const int count = std::max(takeRotations(now), isTick ? 1 : 0);
    if (count > 0) {
        const std::vector<Actor*> actors = ActorList::collect(player);
        const bool stillExists = std::find(actors.begin(), actors.end(), target) != actors.end();
        const std::optional<BoundingBox> box = stillExists ? target->getBoundingBox() : std::nullopt;
        if (!box) {
            forgetTarget();
            return;
        }
        const Vec3 center = box->center();
        if (isTick) {
            targetMove = lastTargetCenter ? limitMove(center - *lastTargetCenter) : Vec3{};
            lastTargetCenter = center;
        }
        const float tickAge = isTick ? 0.0f : std::min(secondsBetween(lastTick, now) * TicksPerSecond, 1.0f);
        const Vec3 eyes = player->getPosition() + limitMove(player->getPosition() - player->getPreviousPosition()) * tickAge;
        const Rotation wanted = Angle::towards(center + targetMove * (tickAge + lookAhead->value) - eyes);
        const Rotation current = aim.get().value_or(Rotation{ player->getPitch(), player->getYaw() });
        aim.set(Angle::mix(current, wanted, 1.0f - std::pow(1.0f - lerpSpeed->value, static_cast<float>(count))));
    }
    const std::optional<Rotation> strafe = Freecam::isActive() ? std::nullopt : getStrafeRotation();
    if (strafe) player->snapRotation(*strafe);
}

std::vector<Actor*> KillAura::findTargets(const LocalPlayer* player) const {
    const Vec3 eyes = player->getPosition();
    std::vector<std::pair<float, Actor*>> found;
    for (Actor* actor : ActorList::collect(player)) {
        const std::optional<BoundingBox> box = actor != player ? actor->getBoundingBox() : std::nullopt;
        const float distance = box ? box->distanceTo(eyes) : 0.0f;
        if (box && distance <= range->value && Friends::isEnemy(actor)) found.emplace_back(distance, actor);
    }
    std::sort(found.begin(), found.end());
    if (mode->selected == Single && !found.empty()) found.resize(1);
    std::vector<Actor*> targets;
    for (const auto& [distance, actor] : found) targets.push_back(actor);
    return targets;
}

void KillAura::attack(LocalPlayer* player, HeldSlot& held, const std::vector<Actor*>& targets) const {
    PlayerInventory* inventory = player->getInventory();
    GameMode* gameMode = player->getGameMode();
    const int gameModeAttacks = static_cast<int>(gameModeAttempts->value);
    const int packetAttacks = static_cast<int>(packetAttempts->value);
    if (!inventory || !gameMode || gameModeAttacks + packetAttacks == 0) return;
    held.useWeapon();
    for (Actor* enemy : targets) {
        const uint64_t runtimeId = enemy->getRuntimeId();
        for (int count = 0; count < gameModeAttacks; ++count) gameMode->attack(enemy);
        for (int count = 0; count < packetAttacks; ++count) PlayerPackets::sendAttack(player, runtimeId, inventory->getSelectedSlot());
    }
}

void KillAura::onRenderWorld() {
    const LocalPlayer* player = Client::getLocalPlayer();
    if (!visualize->value || !target || !player || !Interface::isPlaying()) return;
    const std::vector<Actor*> actors = ActorList::collect(player);
    if (std::find(actors.begin(), actors.end(), target) == actors.end()) return;
    const auto now = std::chrono::steady_clock::now().time_since_epoch();
    const double seconds = std::chrono::duration<double>(now).count();
    const float height = CircleTravel + CircleTravel * static_cast<float>(std::sin(std::fmod(seconds, 2.0) * Matrix4::Pi));
    const Vec3 center = target->getRenderPosition() + Vec3{ 0.0f, height - CircleBase, 0.0f };
    Vec3 previous = center + Vec3{ 0.0f, 0.0f, CircleRadius };
    for (int line = 1; line <= CircleLines; ++line) {
        const float angle = static_cast<float>(line) / CircleLines * 2.0f * Matrix4::Pi;
        const Vec3 next = center + Vec3{ std::sin(angle) * CircleRadius, 0.0f, std::cos(angle) * CircleRadius };
        WorldBox::drawLine(previous, next, CircleColor, CircleThickness);
        previous = next;
    }
}

std::optional<Rotation> KillAura::getStrafeRotation() const { return isEnabled() && rotations->selected == StrafeRotations ? aim.get() : std::nullopt; }

void KillAura::onSendPacket(Packet& packet, bool&) {
    if (rotations->selected == NoRotations) return;
    auto* input = packet.as<PlayerAuthInputPacket>();
    const std::optional<Rotation> rotation = input ? aim.get() : std::nullopt;
    if (!rotation) return;
    input->rotation().yaw = rotation->yaw;
    if (!ModuleManager::get<AutoXp>()->isLookingDown()) input->rotation().pitch = rotation->pitch;
    input->headYaw() = rotation->yaw;
}
