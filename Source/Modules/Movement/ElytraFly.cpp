#include "ElytraFly.h"

ElytraFly::ElytraFly() : Module("ElytraFly", "Flies with your elytra, with launch, firework and durability handling", Category::Movement) {
    worksOnLatest = true;
    instance = this;
    mode = add<ModeSetting>("Mode", std::vector<std::string>{ "Control", "Boost", "Packet", "Bounce", "Vanilla" }, Control);
    horizontalSpeed = add<SliderSetting>("Horizontal Speed", 1.8f, 0.1f, 5.0f, 0.1f);
    verticalSpeed = add<SliderSetting>("Vertical Speed", 1.0f, 0.1f, 3.0f, 0.1f);
    fallSpeed = add<SliderSetting>("Fall Speed", 0.0f, 0.0f, 0.5f, 0.01f);
    acceleration = add<SliderSetting>("Acceleration", 1.0f, 0.05f, 1.0f, 0.05f);
    dynamic = add<ToggleSetting>("Dynamic", false);
    stopWithoutInput = add<ToggleSetting>("Stop Without Input", true);
    antiKick = add<ToggleSetting>("AntiKick", false);
    boostAmount = add<SliderSetting>("Boost Amount", 0.05f, 0.01f, 0.5f, 0.01f);
    maxSpeed = add<SliderSetting>("Max Speed", 2.5f, 0.5f, 5.0f, 0.1f);
    bouncePitch = add<SliderSetting>("Bounce Pitch", 85.0f, 0.0f, 90.0f, 1.0f);
    lockPitch = add<ToggleSetting>("Lock Pitch", false);
    pitch = add<SliderSetting>("Pitch", 0.0f, -90.0f, 90.0f, 1.0f);
    autoLaunch = add<ToggleSetting>("Auto Launch", true);
    launchFirework = add<ToggleSetting>("Launch Firework", false);
    autoFirework = add<ToggleSetting>("Auto Firework", false);
    fireworkDelay = add<SliderSetting>("Firework Delay", 40.0f, 5.0f, 200.0f, 1.0f);
    fireworkSpeed = add<SliderSetting>("Firework Below Speed", 1.0f, 0.1f, 3.0f, 0.1f);
    minDurability = add<SliderSetting>("Min Durability", 10.0f, 2.0f, 100.0f, 1.0f);
    autoEquip = add<ToggleSetting>("Auto Equip", true);
    disableOnLow = add<ToggleSetting>("Disable On Low", false);
    stopInLiquid = add<ToggleSetting>("Stop In Liquid", true);
    for (Setting* setting : std::initializer_list<Setting*>{ horizontalSpeed, verticalSpeed, fallSpeed, acceleration, dynamic, stopWithoutInput, antiKick })
        setting->showWhen([this] { return usesDirectControl(); });
    boostAmount->showWhen([this] { return mode->selected == Boost; });
    maxSpeed->showWhen([this] { return mode->selected == Boost; });
    bouncePitch->showWhen([this] { return mode->selected == Bounce; });
    lockPitch->showWhen([this] { return mode->selected != Bounce; });
    pitch->showWhen([this] { return mode->selected != Bounce && lockPitch->value; });
    launchFirework->showWhen([this] { return autoLaunch->value.load(); });
    fireworkDelay->showWhen([this] { return autoFirework->value.load(); });
    fireworkSpeed->showWhen([this] { return autoFirework->value.load(); });
}

void ElytraFly::resetState() {
    takesVerticalKeys = false;
    forcedGlide = false;
    startRequested = false;
    pendingStart = false;
    pendingStop = false;
    fireworkPending = false;
    lastPlayer = nullptr;
    ticksSinceFirework = static_cast<int>(fireworkDelay->value);
    equipTicks = 0;
    antiKickDirection = -1.0f;
    antiKickOffset = 0.0f;
}

void ElytraFly::onEnable() {
    stopRequested = false;
    resetState();
}

void ElytraFly::onDisable() {
    stopRequested = forcedGlide && mode->selected == Bounce;
    resetState();
    setStatus({});
}

ElytraFly::GlideOverride ElytraFly::getGlideOverride() {
    if (!instance || !instance->isEnabled()) return GlideOverride::None;
    if (instance->mode->selected == PacketGlide) return GlideOverride::ForceOff;
    return instance->mode->selected == Bounce && instance->forcedGlide ? GlideOverride::ForceOn : GlideOverride::None;
}

bool ElytraFly::usesKey(int key) { return takesVerticalKeys && (key == VK_SPACE || MovementKeys::isShift(key)); }

int ElytraFly::durabilityOf(const ItemStack* stack) {
    return stack && !stack->isEmpty() && stack->getName() == ElytraName ? stack->getItem()->getMaxDamage() - stack->getDamage() : NoElytra;
}

bool ElytraFly::isUsable(int durability) const { return durability > BrokenDurability && durability >= static_cast<int>(minDurability->value); }

bool ElytraFly::useHotbarItem(LocalPlayer* player, int slot) {
    PlayerInventory* inventory = player->getInventory();
    GameMode* gameMode = player->getGameMode();
    const ItemStack* stack = inventory ? inventory->getItem(slot) : nullptr;
    if (!gameMode || !stack || stack->isEmpty()) return false;
    HeldSlot heldSlot(player);
    heldSlot.use(slot, false);
    return gameMode->useItem(stack);
}

bool ElytraFly::equipElytra(LocalPlayer* player) {
    const PlayerInventory* inventory = player->getInventory();
    if (!inventory || !autoEquip->value || equipTicks > 0) return false;
    int bestSlot = -1;
    int bestDurability = 0;
    for (int slot = 0; slot < PlayerInventory::HotbarSize; ++slot) {
        const int durability = durabilityOf(inventory->getItem(slot));
        if (!isUsable(durability) || durability <= bestDurability) continue;
        bestSlot = slot;
        bestDurability = durability;
    }
    if (bestSlot < 0) return false;
    equipTicks = EquipDelay;
    return useHotbarItem(player, bestSlot);
}

bool ElytraFly::useFirework(LocalPlayer* player) {
    const PlayerInventory* inventory = player->getInventory();
    const int slot = inventory ? inventory->findItem(FireworkName) : -1;
    if (slot < 0 || slot >= PlayerInventory::HotbarSize || !useHotbarItem(player, slot)) return false;
    ticksSinceFirework = 0;
    return true;
}

void ElytraFly::startGliding() {
    if (forcesGlide())
        forcedGlide = true;
    else
        startRequested = true;
    stopRequested = false;
    pendingStart = true;
    pendingStop = false;
}

void ElytraFly::stopGliding(LocalPlayer* player) {
    if (!isFlying(player)) return;
    forcedGlide = false;
    startRequested = false;
    stopRequested = true;
    pendingStop = true;
    pendingStart = false;
}

void ElytraFly::launch(LocalPlayer* player) {
    const bool bounces = mode->selected == Bounce;
    if (!autoLaunch->value && !bounces) return;
    if (player->isOnGround()) {
        const MovementKeys keys = MovementKeys::read();
        const bool wantsFlight = keys.forward > 0.0f || keys.up > 0.0f;
        if (!wantsFlight || (isFlying(player) && !bounces)) return;
        Vec3 velocity = player->getVelocity();
        velocity.y = JumpVelocity;
        player->setVelocity(velocity);
        fireworkPending = launchFirework->value && !bounces;
        return;
    }
    if (isFlying(player) || (!bounces && player->getVelocity().y >= 0.0f)) return;
    startGliding();
    if (std::exchange(fireworkPending, false)) useFirework(player);
}

void ElytraFly::fly(LocalPlayer* player) {
    if (mode->selected == Bounce)
        player->setPitch(bouncePitch->value);
    else if (lockPitch->value)
        player->setPitch(pitch->value);
    const bool needsFirework = autoFirework->value && ticksSinceFirework >= static_cast<int>(fireworkDelay->value);
    if (needsFirework && player->getVelocity().horizontalLength() < fireworkSpeed->value) useFirework(player);
    if (usesDirectControl()) flyWithControl(player);
    if (mode->selected == Boost) flyWithBoost(player);
}

void ElytraFly::flyWithControl(LocalPlayer* player) const {
    const MovementKeys keys = MovementKeys::read();
    float horizontal = horizontalSpeed->value;
    float vertical = verticalSpeed->value;
    if (dynamic->value && keys.up > 0.0f && keys.isMoving()) {
        horizontal = std::min(horizontal, DynamicSpeed);
        vertical = std::min(vertical, DynamicSpeed);
    }
    Vec3 velocity = player->getVelocity();
    if (keys.isMoving() || stopWithoutInput->value) {
        const Vec3 wanted = keys.direction(player->getYaw()) * horizontal;
        velocity.x = approach(velocity.x, wanted.x, acceleration->value);
        velocity.z = approach(velocity.z, wanted.z, acceleration->value);
    }
    velocity.y = keys.up != 0.0f ? keys.up * vertical : -fallSpeed->value;
    player->setVelocity(velocity);
}

void ElytraFly::flyWithBoost(LocalPlayer* player) const {
    const MovementKeys keys = MovementKeys::read();
    const float amount = boostAmount->value;
    const float yaw = player->getYaw() * Angle::ToRadians;
    Vec3 velocity = player->getVelocity();
    if (keys.forward > 0.0f) {
        velocity.x -= std::sin(yaw) * amount;
        velocity.z += std::cos(yaw) * amount;
    }
    const float slowdown = keys.forward < 0.0f ? 1.0f - amount : 1.0f;
    const float speed = velocity.horizontalLength() * slowdown;
    const float scale = speed > maxSpeed->value ? slowdown * maxSpeed->value / speed : slowdown;
    velocity.x *= scale;
    velocity.z *= scale;
    velocity.y += keys.up * amount;
    player->setVelocity(velocity);
}

void ElytraFly::showStatus(const std::string& detail) { setStatus(detail.empty() ? mode->current() : mode->current() + " " + detail); }

void ElytraFly::onTick(LocalPlayer* player) {
    if (lastPlayer != player) antiKickOffset = 0.0f;
    lastPlayer = player;
    ++ticksSinceFirework;
    if (equipTicks > 0) --equipTicks;
    if (stopInLiquid->value && player->isInLiquid()) {
        stopGliding(player);
        takesVerticalKeys = false;
        showStatus("Liquid");
        return;
    }
    const int durability = durabilityOf(player->getArmor(ChestSlot));
    if (!isUsable(durability)) {
        stopGliding(player);
        takesVerticalKeys = false;
        if (equipElytra(player)) return;
        showStatus(durability == NoElytra ? "No Elytra" : "Low Durability");
        if (durability != NoElytra && disableOnLow->value) setEnabled(false);
        return;
    }
    const bool landed = mode->selected == PacketGlide && player->isOnGround() && MovementKeys::read().up <= 0.0f;
    if (forcedGlide && (!forcesGlide() || landed)) stopGliding(player);
    launch(player);
    if (isFlying(player)) fly(player);
    takesVerticalKeys = isFlying(player) && (usesDirectControl() || mode->selected == Boost);
    showStatus(durability == NoElytra ? "" : std::to_string(durability));
}

bool ElytraFly::canShiftBy(LocalPlayer* player, float offset) {
    ClientInstance* clientInstance = Client::getClientInstance();
    BlockSource* region = clientInstance ? clientInstance->getRegion() : nullptr;
    const std::optional<BoundingBox> box = player->getBoundingBox();
    if (std::abs(offset) > AntiKickReach || !region || !box) return false;
    const Vec3 shift{ 0.0f, offset, 0.0f };
    const BlockPos lowest = BlockPos::containing(box->lower + shift);
    const BlockPos highest = BlockPos::containing(box->upper + shift);
    for (int x = lowest.x; x <= highest.x; ++x) {
        for (int y = lowest.y; y <= highest.y; ++y) {
            for (int z = lowest.z; z <= highest.z; ++z) {
                const Block* block = region->getBlock({ x, y, z });
                if (block && !block->isReplaceable()) return false;
            }
        }
    }
    return true;
}

float ElytraFly::nextAntiKickOffset(LocalPlayer* player) {
    const MovementKeys keys = MovementKeys::read();
    const bool hovers = antiKick->value && usesDirectControl() && isFlying(player) && !player->isOnGround() && !keys.isMoving() && keys.up == 0.0f;
    if (!hovers) {
        antiKickDirection = -1.0f;
        return antiKickOffset - std::clamp(antiKickOffset, -AntiKickStep, AntiKickStep);
    }
    if (!canShiftBy(player, antiKickOffset + antiKickDirection * AntiKickStep)) antiKickDirection = -antiKickDirection;
    const float next = antiKickOffset + antiKickDirection * AntiKickStep;
    return canShiftBy(player, next) ? next : antiKickOffset;
}

void ElytraFly::onSendPacket(Packet& packet, bool&) {
    auto* input = packet.as<PlayerAuthInputPacket>();
    LocalPlayer* player = Client::getLocalPlayer();
    if (!input || !player || player != lastPlayer) return;
    const bool startAllowed = mode->selected != Control || autoLaunch->value;
    const bool starts = std::exchange(pendingStart, false) || forcedGlide;
    if (startAllowed && starts) {
        input->setFlag(InputFlag::StartGliding, true);
        input->setFlag(InputFlag::StopGliding, false);
    } else if (std::exchange(pendingStop, false)) {
        input->setFlag(InputFlag::StopGliding, true);
    }
    if (takesVerticalKeys) {
        for (const InputFlag flag : VerticalFlags) input->setFlag(flag, false);
    }
    const float offset = nextAntiKickOffset(player);
    input->position().y += offset;
    input->positionDelta().y += offset - antiKickOffset;
    antiKickOffset = offset;
    if (!isFlying(player)) return;
    if (mode->selected == Bounce)
        input->rotation().pitch = bouncePitch->value;
    else if (lockPitch->value)
        input->rotation().pitch = pitch->value;
}
