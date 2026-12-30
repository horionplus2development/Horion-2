#pragma once

#include "PlayerInventory.h"

class LocalPlayer;

class HeldSlot {
public:
    explicit HeldSlot(LocalPlayer* player);
    ~HeldSlot();
    HeldSlot(const HeldSlot&) = delete;
    HeldSlot& operator=(const HeldSlot&) = delete;

    void setWeapon(int slot, bool staysHeld);
    void useWeapon();
    void use(int slot, bool staysHeld);
    int getRestingSlot() const { return restingSlot; }
    int getWeaponSlot() const { return weaponSlot; }

private:
    LocalPlayer* player;
    PlayerInventory* inventory;
    int restingSlot;
    int weaponSlot = -1;
    bool weaponStaysHeld = false;
};
