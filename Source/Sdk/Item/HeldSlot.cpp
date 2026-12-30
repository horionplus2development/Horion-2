#include "HeldSlot.h"
#include "ServerHand.h"
#include <Actor/LocalPlayer.h>

HeldSlot::HeldSlot(LocalPlayer* player) : player(player), inventory(player->getInventory()), restingSlot(inventory ? inventory->getSelectedSlot() : -1) {}

HeldSlot::~HeldSlot() {
    if (inventory && inventory->getSelectedSlot() != restingSlot) inventory->setSelectedSlot(restingSlot);
}

void HeldSlot::setWeapon(int slot, bool staysHeld) {
    weaponSlot = slot;
    weaponStaysHeld = staysHeld;
}

void HeldSlot::useWeapon() {
    if (weaponSlot < 0) {
        use(restingSlot, false);
        return;
    }
    ServerHand::show(player, weaponSlot);
    use(weaponSlot, weaponStaysHeld);
}

void HeldSlot::use(int slot, bool staysHeld) {
    if (!inventory) return;
    inventory->setSelectedSlot(slot);
    if (staysHeld) restingSlot = slot;
}
