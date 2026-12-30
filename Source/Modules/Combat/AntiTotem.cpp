#include "AntiTotem.h"

AntiTotem::AntiTotem() : Module("AntiTotem", "Rushes people after a pop before they can hold another totem", Category::Combat) {
    worksOnLatest = true;
    duration = add<SliderSetting>("Duration", 20.0f, 1.0f, 60.0f, 1.0f);
    hits = add<SliderSetting>("Hits Per Tick", 1.0f, 0.0f, 10.0f, 1.0f);
    range = add<SliderSetting>("Range", 5.0f, 1.0f, 8.0f, 0.1f);
    rushesCrystals = add<ToggleSetting>("Crystals", true);
    crystals = add<SliderSetting>("Crystals Per Tick", 3.0f, 1.0f, 10.0f, 1.0f);
    crystals->showWhen([this] { return rushesCrystals->value.load(); });
}

void AntiTotem::onDisable() {
    GameThread::post([this] {
        if (!isEnabled()) stop();
    });
}

void AntiTotem::onTotemPop(Actor* actor) {
    LocalPlayer* player = Client::getLocalPlayer();
    if (!player || actor == player || !player->getInventory() || !player->isAlive() || !Friends::isEnemy(actor)) return;
    if (actor->getPosition().distanceTo(player->getPosition()) > DamageMath::CrystalReach) return;
    victimId = actor->getRuntimeId();
    ticksLeft = static_cast<int>(duration->value);
    if (player->isUsingItem() || CombatPause::isActive(CombatPause::Attack)) return;
    {
        HeldSlot held(player);
        hit(player, held, actor);
    }
    const bool canRush = !CombatPause::isActive(CombatPause::Break) && !CombatPause::isActive(CombatPause::Place);
    if (rushesCrystals->value && canRush) ModuleManager::get<CrystalAura>()->rush(player);
    ServerHand::rest(player);
}

void AntiTotem::onTick(LocalPlayer* player) {
    aim.reset();
    if (ticksLeft <= 0) return;
    --ticksLeft;
    Actor* victim = findVictim(player);
    if (!victim || !player->isAlive() || ticksLeft <= 0) {
        stop();
        return;
    }
    setStatus(GameText::plainName(victim->getNameTag()));
    const std::optional<BoundingBox> box = victim->getBoundingBox();
    if (box && isInReach(player, victim) && !player->isUsingItem()) aim = Angle::towards(box->center() - player->getPosition());
}

void AntiTotem::onAttack(LocalPlayer* player, HeldSlot& held) {
    const Actor* victim = isRushing() && player->getInventory() && !player->isUsingItem() ? findVictim(player) : nullptr;
    if (victim) hit(player, held, victim);
}

void AntiTotem::onSendPacket(Packet& packet, bool&) {
    auto* input = aim ? packet.as<PlayerAuthInputPacket>() : nullptr;
    if (!input) return;
    input->rotation() = *aim;
    input->headYaw() = aim->yaw;
}

Actor* AntiTotem::findVictim(const LocalPlayer* player) const {
    for (Actor* actor : ActorList::collect(player)) {
        if (actor->getRuntimeId() == victimId && actor != player) return actor->isAlive() ? actor : nullptr;
    }
    return nullptr;
}

bool AntiTotem::isInReach(const LocalPlayer* player, const Actor* actor) const {
    const std::optional<BoundingBox> box = actor->getBoundingBox();
    return box && box->distanceTo(player->getPosition()) <= range->value;
}

void AntiTotem::hit(LocalPlayer* player, HeldSlot& held, const Actor* actor) const {
    const int attacks = static_cast<int>(hits->value);
    if (attacks == 0 || !isInReach(player, actor)) return;
    if (held.getWeaponSlot() < 0) held.setWeapon(player->getInventory()->findWeapon(), false);
    ServerHand::hold(held.getWeaponSlot());
    held.useWeapon();
    for (int count = 0; count < attacks; ++count) PlayerPackets::sendAttack(player, actor->getRuntimeId(), player->getInventory()->getSelectedSlot());
}

void AntiTotem::stop() {
    ticksLeft = 0;
    victimId = 0;
    aim.reset();
    setStatus({});
}
