#pragma once

#include <Game/GameString.h>
#include <Math/Vector.h>
#include <cstdint>
#include <string>
#include <vector>

class Actor;
class BlockSource;
class LocalPlayer;
class Packet;
enum class ActorEvent : uint8_t;

class FakePlayers {
public:
    static constexpr size_t LongestName = GameString::LongestInline;

    static bool add(LocalPlayer* player, const std::string& name);
    static bool remove(const std::string& name);
    static void removeAll();
    static void forgetAll();
    static bool exists(const std::string& name);
    static bool isFake(uint64_t runtimeId) { return runtimeId >= FirstRuntimeId; }
    static void tick(LocalPlayer* player);
    static bool intercept(Packet& packet);
    static void readExplosion(Packet& packet);

private:
    static constexpr uint64_t FirstRuntimeId = 0x4832000000000000;
    static constexpr uint64_t UuidVersion = 0x4000;
    static constexpr uint64_t UuidVariant = 0x8000000000000000;
    static constexpr float FullHealth = 20.0f;
    static constexpr float HealthAfterTotem = 9.0f;
    static constexpr float FistDamage = 1.0f;
    static constexpr int HurtTicks = 10;
    static constexpr int HealTicks = 20;
    static constexpr int MostMissingTicks = 40;
    static constexpr int32_t AttackAction = 1;
    static constexpr const char* TotemName = "totem_of_undying";

    struct FakePlayer {
        std::string name;
        uint64_t runtimeId = 0;
        float health = FullHealth;
        float pendingDamage = 0.0f;
        float lastDamage = 0.0f;
        int hurtTicks = 0;
        int healTicks = HealTicks;
        int missingTicks = 0;
        bool hasGear = false;
    };

    static FakePlayer* find(uint64_t runtimeId);
    static std::vector<FakePlayer>::iterator findByName(const std::string& name);
    static void despawn(uint64_t runtimeId);
    static void copyGear(LocalPlayer* player, Actor* actor);
    static float weaponDamage(int slot);
    static void takeExplosion(FakePlayer& fakePlayer, Actor* actor, BlockSource* region, const Vec3& explosion);
    static void hurt(FakePlayer& fakePlayer, Actor* actor);
    static void sendEvent(uint64_t runtimeId, ActorEvent event);

    static inline std::vector<FakePlayer> players;
    static inline std::vector<Vec3> explosions;
    static inline uint64_t nextRuntimeId = FirstRuntimeId;
};
