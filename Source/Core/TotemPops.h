#pragma once

#include <Network/Packet.h>
#include <cstdint>
#include <unordered_map>

class Actor;
class LocalPlayer;

class TotemPops {
public:
    static void read(Packet& packet);
    static void tick(LocalPlayer* player);
    static int of(uint64_t runtimeId);
    static void clear();

private:
    static constexpr const char* TotemName = "totem_of_undying";
    static constexpr float SoundRange = 3.0f;
    static constexpr int DuplicateTicks = 5;
    static constexpr int ChestSlot = 1;

    static Actor* findPlayer(uint64_t runtimeId);
    static Actor* findPlayer(const Vec3& position);
    static void count(Actor* actor);

    static inline std::unordered_map<uint64_t, int> counts;
    static inline std::unordered_map<uint64_t, int> recentPops;
    static inline std::unordered_map<uint64_t, bool> heldTotems;
};
