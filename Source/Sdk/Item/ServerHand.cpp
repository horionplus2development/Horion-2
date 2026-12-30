#include "ServerHand.h"
#include <Actor/LocalPlayer.h>
#include <Network/Packet.h>
#include <Network/PlayerPackets.h>

void ServerHand::hold(int slot) {
    if (slot < 0) return;
    weaponSlot = slot;
    ticksLeft = HoldTicks;
}

void ServerHand::show(LocalPlayer* player, int slot) {
    if (slot >= 0 && slot != serverSlot) PlayerPackets::sendSelectedSlot(player, slot);
}

void ServerHand::rest(LocalPlayer* player) {
    if (isLocked() && !player->isUsingItem()) show(player, weaponSlot);
}

void ServerHand::tick(LocalPlayer* player) {
    if (!player->isAlive()) serverSlot = UnknownSlot;
    if (!isLocked() || !player->isAlive() || player->isUsingItem() || !player->getInventory()) return;
    if (ticksLeft > 0) {
        --ticksLeft;
        show(player, weaponSlot);
        return;
    }
    weaponSlot = UnknownSlot;
    show(player, player->getInventory()->getSelectedSlot());
}

void ServerHand::clear() {
    weaponSlot = UnknownSlot;
    serverSlot = UnknownSlot;
    ticksLeft = 0;
}

int ServerHand::restingSlot(const LocalPlayer* player) {
    if (isLocked()) return weaponSlot;
    const PlayerInventory* inventory = player->getInventory();
    return inventory ? inventory->getSelectedSlot() : UnknownSlot;
}

bool ServerHand::blocks(Packet& packet) { return isLocked() && !PlayerPackets::isSendingSlot() && packet.as<MobEquipmentPacket>(); }

void ServerHand::remember(Packet& packet) {
    if (auto* equipment = packet.as<MobEquipmentPacket>()) {
        serverSlot = equipment->selectedSlot();
        return;
    }
    auto* transaction = packet.as<InventoryTransactionPacket>();
    const int slot = transaction ? transaction->handSlot() : UnknownSlot;
    if (slot >= 0) serverSlot = slot;
}
