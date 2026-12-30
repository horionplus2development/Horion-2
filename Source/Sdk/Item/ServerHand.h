#pragma once

#include <cstdint>

class LocalPlayer;
class Packet;

class ServerHand {
public:
    static void hold(int slot);
    static void show(LocalPlayer* player, int slot);
    static void rest(LocalPlayer* player);
    static void tick(LocalPlayer* player);
    static void clear();
    static void release() { ticksLeft = 0; }
    static bool isLocked() { return weaponSlot != UnknownSlot; }
    static int restingSlot(const LocalPlayer* player);
    static bool blocks(Packet& packet);
    static void remember(Packet& packet);

private:
    static constexpr int UnknownSlot = -1;
    static constexpr int HoldTicks = 20;

    static inline int weaponSlot = UnknownSlot;
    static inline int serverSlot = UnknownSlot;
    static inline int ticksLeft = 0;
};
