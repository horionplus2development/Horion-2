#include "PacketMine.h"

PacketMine::PacketMine() : Module("PacketMine", "Mines a block with packets while you do something else", Category::World) {
    worksOnLatest = true;
    speed = add<SliderSetting>("Speed", 1.0f, 0.1f, 2.0f, 0.05f);
    range = add<SliderSetting>("Range", 6.0f, 1.0f, 12.0f, 0.5f);
    eatStop = add<ToggleSetting>("Eat Stop", true);
    placeStop = add<ToggleSetting>("Place Stop", true);
    breakStop = add<ToggleSetting>("Break Stop", true);
    attackStop = add<ToggleSetting>("Attack Stop", true);
    startColor = add<ColorSetting>("Start Color", 0.0f, 1.0f, 1.0f);
    endColor = add<ColorSetting>("End Color", 0.333f, 1.0f, 1.0f);
    fill = add<SliderSetting>("Fill", 0.15f, 0.0f, 1.0f, 0.05f);
}

const Block* PacketMine::blockAt(const BlockPos& position) {
    ClientInstance* clientInstance = Client::getClientInstance();
    BlockSource* region = clientInstance ? clientInstance->getRegion() : nullptr;
    return region ? region->getBlock(position) : nullptr;
}

float PacketMine::speedFactor(std::string_view blockName) {
    if (blockName == "web") return 0.82f;
    if (blockName == "sand") return 0.65f;
    if (blockName == "ender_chest") return 1.47f;
    return 1.0f;
}

bool PacketMine::breaksInstantly(const Block* block) { return block && block->getName() == "netherrack"; }

bool PacketMine::isEating(LocalPlayer* player) {
    if (player->isUsingItem()) return true;
    const PlayerInventory* inventory = player->getInventory();
    const ItemStack* held = inventory ? inventory->getSelectedItem() : nullptr;
    return InputState::isMouseButtonDown(MouseButton::Right) && held && !held->isEmpty() && held->getItem()->isFood();
}

void PacketMine::setDestroyProgress(LocalPlayer* player, float amount) {
    if (GameMode* gameMode = player ? player->getGameMode() : nullptr) gameMode->destroyProgress() = amount;
}

void PacketMine::sendStopMining(const BlockPos& position) {
    LocalPlayer* player = Client::getLocalPlayer();
    if (!player) return;
    if (GameMode* gameMode = player->getGameMode()) {
        gameMode->stopDestroyBlock(position);
        gameMode->destroyProgress() = 0.0f;
    }
    OwnedPacket<PlayerActionPacket> packet;
    if (!packet) return;
    packet->runtimeId() = player->getRuntimeId();
    packet->action() = PlayerAction::StopDestroyBlock;
    packet->position() = position;
    packet->resultPosition() = position;
    packet->face() = 0;
    PlayerPackets::send(player, packet.get());
}

void PacketMine::onEnable() {
    reset();
    targetRuntimeId = 0;
    serverSlot = UnknownSlot;
    breakSlot = UnknownSlot;
    eating = false;
    heldWhileEating.reset();
}

void PacketMine::onDisable() {
    onEnable();
    published.set({});
    setStatus({});
    PlayerTick::post([this](LocalPlayer* player) {
        if (!isEnabled()) showHandToServer(player);
    });
}

void PacketMine::reset() {
    target.reset();
    pending.reset();
    progress = 0.0f;
    progressPerTick = 0.0f;
    awaitingBreak = false;
    confirmTicks = 0;
    retries = 0;
    watchdogTicks = 0;
    dormant = true;
    toolSlot = UnknownSlot;
    usedItem = false;
    setDestroyProgress(Client::getLocalPlayer(), 0.0f);
}

bool PacketMine::isTargetGone() const {
    const Block* block = target ? blockAt(target->position) : nullptr;
    return !block || block->isAir() || block->getRuntimeId() != targetRuntimeId;
}

std::optional<BlockPos> PacketMine::getTarget() const {
    if (pending) return pending->target.position;
    if (target) return target->position;
    return heldWhileEating ? std::optional(heldWhileEating->position) : std::nullopt;
}

std::optional<int> PacketMine::getTicksLeft() const {
    if (!target || progressPerTick <= 0.0f) return std::nullopt;
    return static_cast<int>(std::ceil((1.0f - progress) / progressPerTick));
}

bool PacketMine::canMine(LocalPlayer* player, const BlockPos& position) const {
    if (position.toVec3().distanceTo(player->getPosition()) > range->value) return false;
    const Block* block = blockAt(position);
    return block && block->getName() != "bedrock" && !block->isReplaceable();
}

bool PacketMine::stopsOn(CombatPause::Phase phase) const {
    if (phase == CombatPause::Attack) return attackStop->value;
    return phase == CombatPause::Break ? breakStop->value : placeStop->value;
}

void PacketMine::pauseCombat(int ticks) const {
    for (const CombatPause::Phase phase : { CombatPause::Attack, CombatPause::Break, CombatPause::Place }) {
        if (stopsOn(phase)) CombatPause::hold(phase, ticks);
    }
}

void PacketMine::pauseAfterBreak(const BlockPos& position) const {
    if (ModuleManager::get<AutoCity>()->getCityWall() != position) pauseCombat(CombatPauseTicks);
}

PacketMine::Tool PacketMine::chooseTool(LocalPlayer* player) const {
    PlayerInventory* inventory = player->getInventory();
    GameMode* gameMode = player->getGameMode();
    const Block* block = blockAt(target->position);
    if (!inventory || !gameMode || !block) return { serverSlot, 0.0f };
    const int selected = inventory->getSelectedSlot();
    const int current = toolSlot != UnknownSlot ? toolSlot : selected;
    inventory->setSelectedSlot(current);
    Tool best{ current, gameMode->getDestroyRate(block) };
    for (int slot = 0; slot < PlayerInventory::HotbarSize; ++slot) {
        inventory->setSelectedSlot(slot);
        const float rate = gameMode->getDestroyRate(block);
        if (rate > best.rate) best = { slot, rate };
    }
    inventory->setSelectedSlot(selected);
    return best;
}

void PacketMine::showToolToServer(LocalPlayer* player, int slot) {
    toolSlot = slot;
    handHidden = true;
    if (serverSlot == slot) return;
    PlayerPackets::sendSelectedSlot(player, slot);
    serverSlot = slot;
}

void PacketMine::showHandToServer(LocalPlayer* player) {
    const PlayerInventory* inventory = player->getInventory();
    if (std::exchange(handHidden, false) && inventory) PlayerPackets::sendSelectedSlot(player, ServerHand::restingSlot(player));
}

void PacketMine::breakBlock(LocalPlayer* player, int times) {
    serverSlot = UnknownSlot;
    breakRepeatedly(player, times);
    ModuleManager::dispatch(&Module::onBreakSent, player, target->position);
}

void PacketMine::breakRepeatedly(LocalPlayer* player, int times) {
    const Target broken = *target;
    const int slot = chooseTool(player).slot;
    HeldSlot held(player);
    held.use(slot, false);
    showToolToServer(player, slot);
    breakSlot = slot;
    for (int count = 0; count < times; ++count) player->getGameMode()->destroyBlock(broken.position, broken.face);
}

void PacketMine::awaitConfirmation() {
    awaitingBreak = true;
    confirmTicks = ConfirmTicks;
    retries = 0;
    watchdogTicks = WatchdogTicks;
}

void PacketMine::begin(LocalPlayer* player, const Target& wanted) {
    if (!canMine(player, wanted.position)) return;
    dormant = false;
    target = Target{ wanted.position, wanted.face <= HighestFace ? wanted.face : uint8_t{ 0 } };
    const Block* block = blockAt(wanted.position);
    targetRuntimeId = block->getRuntimeId();
    startSlot = player->getInventory() ? player->getInventory()->getSelectedSlot() : UnknownSlot;
    if (breaksInstantly(block)) setDestroyProgress(player, 1.0f);
    breakBlock(player, BurstCount + 1);
    setDestroyProgress(player, 0.0f);
    progress = 0.0f;
    progressPerTick = 0.0f;
    awaitConfirmation();
}

void PacketMine::mine(LocalPlayer* player) {
    if (isTargetGone()) return;
    const Block* block = blockAt(target->position);
    const Tool tool = chooseTool(player);
    progressPerTick = tool.rate * speed->value * speedFactor(block->getName());
    progress = breaksInstantly(block) ? 1.0f : std::clamp(progress + progressPerTick, 0.0f, 1.0f);
    setDestroyProgress(player, progress);
    showToolToServer(player, tool.slot);
    if (!awaitingBreak) {
        breakRepeatedly(player, KeepAliveCount);
        if (progress >= NearlyBroken) ModuleManager::dispatch(&Module::onBreakSent, player, target->position);
    }
    if (progress >= 1.0f) finish(player);
}

void PacketMine::finish(LocalPlayer* player) {
    if (!target || awaitingBreak || watchdogTicks > 0 || (eatStop->value && player->getItemUseDuration() > 0)) return;
    if (const Block* block = blockAt(target->position)) targetRuntimeId = block->getRuntimeId();
    breakBlock(player, BurstCount + 1);
    pauseAfterBreak(target->position);
    awaitConfirmation();
}

void PacketMine::onBroken() {
    const BlockPos position = target->position;
    reset();
    sendStopMining(position);
    pauseAfterBreak(position);
}

void PacketMine::confirmBreak(LocalPlayer* player) {
    if (!target || (!awaitingBreak && watchdogTicks <= 0)) return;
    if (isTargetGone()) {
        onBroken();
        return;
    }
    if (!awaitingBreak) {
        if (--watchdogTicks == 0) {
            breakBlock(player, BurstCount + 1);
            watchdogTicks = WatchdogRepeatTicks;
        }
        return;
    }
    if (confirmTicks > 0) {
        --confirmTicks;
        return;
    }
    if (retries < MaxRetries) {
        ++retries;
        breakBlock(player, BurstCount);
        confirmTicks = ConfirmTicks;
        return;
    }
    breakBlock(player, BurstCount + 1);
    awaitingBreak = false;
    retries = 0;
    watchdogTicks = WatchdogAfterRetriesTicks;
}

void PacketMine::restartLater(const Target& restarted) {
    pending = PendingTarget{ restarted, RestartDelayTicks, true };
    ++restarts;
}

bool PacketMine::pauseWhileEating(LocalPlayer* player) {
    if (eatStop->value && isEating(player)) {
        if (target) {
            heldWhileEating = target;
            reset();
            sendStopMining(heldWhileEating->position);
        } else if (pending) {
            heldWhileEating = pending->target;
            reset();
        }
        eating = true;
        handHidden = false;
        return true;
    }
    if (!eating) return false;
    eating = false;
    if (heldWhileEating) restartLater(*heldWhileEating);
    heldWhileEating.reset();
    return true;
}

bool PacketMine::advancePending(LocalPlayer* player) {
    if (!pending) return false;
    setDestroyProgress(player, 0.0f);
    progress = 0.0f;
    if (--pending->ticks > 0) return true;
    const PendingTarget next = *pending;
    pending.reset();
    if (next.restarts && canMine(player, next.target.position))
        player->getGameMode()->startDestroyBlock(next.target.position, next.target.face);
    else
        begin(player, next.target);
    return true;
}

void PacketMine::onTick(LocalPlayer* player) {
    if (!player->getGameMode()) return;
    if (usedItem.exchange(false) && !isEating(player)) interrupt();
    if (!pauseWhileEating(player) && !advancePending(player)) {
        if (target) mine(player);
        confirmBreak(player);
    }
    if (const std::optional<BlockPos> mined = getTarget()) {
        MinedBlocks::startOwn(*mined);
        if (!eating && canMine(player, *mined)) pauseCombat(1);
    }
    if (!hidesHand()) showHandToServer(player);
    publishProgress(player);
}

void PacketMine::onStartMining(GameMode& gameMode, const BlockPos& position, uint8_t face, bool& cancel) {
    LocalPlayer* player = Client::getLocalPlayer();
    if (!player || player->getGameMode() != &gameMode) return;
    const PlayerInventory* inventory = player->getInventory();
    if (inventory && target && target->position == position && !isTargetGone() && inventory->getSelectedSlot() != startSlot) {
        cancel = true;
        return;
    }
    if (!target || target->position == position) {
        begin(player, { position, face });
        return;
    }
    stoppingOldTarget = true;
    gameMode.stopDestroyBlock(BlockPos(target->position));
    stoppingOldTarget = false;
    reset();
    pending = PendingTarget{ { position, face }, SwitchDelayTicks, false };
}

void PacketMine::onStopMining(const BlockPos& position, bool& cancel) { cancel |= !stoppingOldTarget && target && target->position == position; }

void PacketMine::onInteract(CombatPause::Phase phase) {
    if (stopsOn(phase)) interrupt();
}

void PacketMine::interrupt() {
    if (eating) return;
    if (pending) {
        restartLater(pending->target);
        return;
    }
    if (!target) return;
    const Target interrupted = *target;
    reset();
    sendStopMining(interrupted.position);
    restartLater(interrupted);
}

void PacketMine::onInputSent(LocalPlayer* player) {
    breakSlot = UnknownSlot;
    if (!hidesHand()) showHandToServer(player);
}

void PacketMine::onSendPacket(Packet& packet, bool& cancel) {
    if (packet.as<PlayerAuthInputPacket>()) {
        LocalPlayer* player = Client::getLocalPlayer();
        if (player && breakSlot != UnknownSlot) ServerHand::show(player, breakSlot);
        return;
    }
    if (auto* equipment = packet.as<MobEquipmentPacket>()) {
        const int slot = equipment->selectedSlot();
        if (hidesHand() && slot != (breakSlot != UnknownSlot ? breakSlot : toolSlot)) {
            cancel = true;
            handHidden = true;
        } else
            serverSlot = slot;
        return;
    }
    if (auto* transaction = packet.as<InventoryTransactionPacket>()) {
        if (target && transaction->isUsingAir()) usedItem = true;
        cancel |= target && transaction->isBreaking(target->position) && transaction->usedSlot() != toolSlot;
        return;
    }
    auto* packetAction = packet.as<PlayerActionPacket>();
    if (!packetAction) return;
    const BlockPos position = packetAction->position();
    const PlayerAction action = packetAction->action();
    if (action == PlayerAction::AbortDestroyBlock || action == PlayerAction::StopDestroyBlock) {
        dormant = false;
        cancel |= target && target->position == position;
        return;
    }
    if (action != PlayerAction::StartDestroyBlock) return;
    cancel = true;
    LocalPlayer* player = Client::getLocalPlayer();
    if (!player || !player->getGameMode() || dormant || (target && target->position == position)) return;
    if (target) reset();
    begin(player, { position, static_cast<uint8_t>(packetAction->face()) });
}

void PacketMine::publishProgress(LocalPlayer* player) {
    const float amount = std::clamp(player->getGameMode()->destroyProgress(), 0.0f, 1.0f);
    published.set(target ? Progress{ true, target->position, amount, restarts } : Progress{});
    setStatus(target ? std::format("{:.0f}%", amount * 100.0f) : std::string());
}

void PacketMine::onRenderWorld() {
    const auto now = std::chrono::steady_clock::now();
    const float seconds = std::chrono::duration<float>(now - shownAt).count();
    const Progress current = published.get();
    const bool sameBlock = shown.active && shown.position == current.position && shown.restarts == current.restarts;
    const float previous = sameBlock ? shown.amount : 0.0f;
    const float step = std::clamp(seconds * GrowSpeed, 0.0f, 1.0f);
    shown = current;
    shownAt = now;
    shown.amount = std::lerp(previous, current.amount, step);
    if (!shown.active || shown.amount < SmallestShownProgress) return;
    const Color outline = Color::mix(startColor->get(), endColor->get(), shown.amount);
    Color inside = outline;
    inside.alpha *= fill->value;
    WorldBox::draw(shown.position.center(), { shown.amount, shown.amount, shown.amount }, inside, outline);
}
