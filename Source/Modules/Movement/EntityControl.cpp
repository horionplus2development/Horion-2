#include "EntityControl.h"

EntityControl::EntityControl() : Module("EntityControl", "Gives you better control of the animal you are riding", Category::Movement) {
    worksOnLatest = true;
    steerWithoutStick = add<ToggleSetting>("Hold Stick Silently", true);
    fullSpeed = add<ToggleSetting>("Full Speed Everywhere", true);
}

std::string_view EntityControl::stickFor(const Actor& animal) {
    if (animal.isKind(Offsets::ActorType::Pig)) return "carrot_on_a_stick";
    if (animal.isKind(Offsets::ActorType::Strider)) return "warped_fungus_on_a_stick";
    return {};
}

void EntityControl::holdStick(LocalPlayer* player, const Actor* animal) {
    const PlayerInventory* inventory = player->getInventory();
    if (!inventory) return;
    const std::string_view stick = animal && steerWithoutStick->value ? stickFor(*animal) : std::string_view();
    const int heldSlot = inventory->getSelectedSlot();
    const int slot = stick.empty() ? -1 : inventory->chooseHotbarSlot(stick, heldSlot, true);
    const int wanted = slot == heldSlot ? -1 : slot;
    if (stickSlot.exchange(wanted) != wanted) PlayerPackets::sendSelectedSlot(player, wanted < 0 ? heldSlot : wanted);
}

void EntityControl::onDisable() {
    riding = false;
    PlayerTick::post([this](LocalPlayer* player) {
        if (!isEnabled()) holdStick(player, nullptr);
    });
}

void EntityControl::onTick(LocalPlayer* player) {
    const Actor* vehicle = player->getVehicle();
    const Actor* animal = vehicle && vehicle->isMob() ? vehicle : nullptr;
    riding = animal != nullptr;
    yaw = player->getYaw();
    setStatus(animal ? "Riding" : "");
    holdStick(player, animal);
}

void EntityControl::onSendPacket(Packet& packet, bool&) {
    if (!riding) return;
    if (auto* equipment = packet.as<MobEquipmentPacket>()) {
        if (equipment->selectedSlot() != stickSlot) stickSlot = -1;
        return;
    }
    auto* input = fullSpeed->value ? packet.as<PlayerAuthInputPacket>() : nullptr;
    const MovementKeys keys = MovementKeys::read();
    if (!input || !keys.isMoving()) return;
    input->rotation().yaw = Angle::towards(keys.direction(yaw)).yaw;
    input->moveVector() = { 0.0f, 1.0f };
}
