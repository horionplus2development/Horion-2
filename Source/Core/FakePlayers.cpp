#include "FakePlayers.h"
#include "ActorRemover.h"
#include "Client.h"
#include <Actor/ActorList.h>
#include <Actor/LocalPlayer.h>
#include <Commands/CommandManager.h>
#include <Game/ClientInstance.h>
#include <Hooks/NetworkHooks.h>
#include <Item/ItemEnchants.h>
#include <Item/OwnedItemStack.h>
#include <Math/DamageMath.h>
#include <Network/OwnedPacket.h>
#include <Network/Packet.h>

bool FakePlayers::add(LocalPlayer* player, const std::string& name) {
    const std::optional<BoundingBox> box = player->getBoundingBox();
    OwnedPacket<AddPlayerPacket> packet;
    if (!box || !packet) return false;
    const uint64_t runtimeId = ++nextRuntimeId;
    const Vec3 feet = player->getPosition();
    packet->name().setShort(name);
    packet->uuid() = { runtimeId << 16 | UuidVersion, UuidVariant | runtimeId };
    packet->uniqueId() = static_cast<int64_t>(runtimeId);
    packet->runtimeId() = runtimeId;
    packet->position() = Vec3{ feet.x, box->lower.y, feet.z };
    packet->rotation() = { 0.0f, player->getYaw() };
    packet->headYaw() = player->getYaw();
    packet->buildPlatform() = AddPlayerPacket::WindowsPlatform;
    if (!NetworkHooks::deliver(packet)) return false;
    FakePlayer added;
    added.name = name;
    added.runtimeId = runtimeId;
    players.push_back(std::move(added));
    return true;
}

bool FakePlayers::remove(const std::string& name) {
    const auto found = findByName(name);
    if (found == players.end()) return false;
    const uint64_t runtimeId = found->runtimeId;
    players.erase(found);
    despawn(runtimeId);
    return true;
}

void FakePlayers::removeAll() {
    const std::vector<FakePlayer> removed = std::move(players);
    forgetAll();
    for (const FakePlayer& fakePlayer : removed) despawn(fakePlayer.runtimeId);
}

void FakePlayers::forgetAll() {
    players.clear();
    explosions.clear();
}

bool FakePlayers::exists(const std::string& name) { return findByName(name) != players.end(); }

void FakePlayers::tick(LocalPlayer* player) {
    const std::vector<Vec3> recentExplosions = std::exchange(explosions, {});
    if (players.empty()) return;
    const std::vector<Actor*> actors = ActorList::collect(player);
    ClientInstance* clientInstance = Client::getClientInstance();
    BlockSource* region = clientInstance ? clientInstance->getRegion() : nullptr;
    for (FakePlayer& fakePlayer : players) {
        const auto found = std::find_if(actors.begin(), actors.end(), [&fakePlayer](const Actor* actor) { return actor->getRuntimeId() == fakePlayer.runtimeId; });
        if (found == actors.end()) {
            ++fakePlayer.missingTicks;
            continue;
        }
        fakePlayer.missingTicks = 0;
        if (!fakePlayer.hasGear) copyGear(player, *found);
        fakePlayer.hasGear = true;
        for (const Vec3& explosion : recentExplosions) takeExplosion(fakePlayer, *found, region, explosion);
        hurt(fakePlayer, *found);
    }
    std::erase_if(players, [](const FakePlayer& fakePlayer) { return fakePlayer.missingTicks > MostMissingTicks; });
}

bool FakePlayers::intercept(Packet& packet) {
    if (players.empty()) return false;
    if (auto* interact = packet.as<InteractPacket>()) return find(interact->runtimeId()) != nullptr;
    auto* transactionPacket = packet.as<InventoryTransactionPacket>();
    const void* transaction = transactionPacket ? transactionPacket->actorTransaction() : nullptr;
    FakePlayer* target = transaction ? find(Memory::field<uint64_t>(transaction, Offsets::ItemUseOnActorTransaction::RuntimeId)) : nullptr;
    if (!target) return false;
    if (Memory::field<int32_t>(transaction, Offsets::ItemUseOnActorTransaction::Action) == AttackAction)
        target->pendingDamage = std::max(target->pendingDamage, weaponDamage(Memory::field<int32_t>(transaction, Offsets::ItemUseOnActorTransaction::Slot)));
    return true;
}

FakePlayers::FakePlayer* FakePlayers::find(uint64_t runtimeId) {
    const auto found = std::find_if(players.begin(), players.end(), [runtimeId](const FakePlayer& fakePlayer) { return fakePlayer.runtimeId == runtimeId; });
    return found != players.end() ? &*found : nullptr;
}

std::vector<FakePlayers::FakePlayer>::iterator FakePlayers::findByName(const std::string& name) {
    const std::string wanted = CommandManager::lowercase(name);
    return std::find_if(players.begin(), players.end(), [&wanted](const FakePlayer& fakePlayer) { return CommandManager::lowercase(fakePlayer.name) == wanted; });
}

void FakePlayers::despawn(uint64_t runtimeId) { ActorRemover::remove(runtimeId); }

void FakePlayers::copyGear(LocalPlayer* player, Actor* actor) {
    for (int slot = 0; slot < Actor::ArmorSlots; ++slot) {
        const ItemStack* armor = player->getArmor(slot);
        if (armor && !armor->isEmpty()) actor->setArmor(slot, armor);
    }
    const OwnedItemStack totem(TotemName);
    actor->setOffhandItem(totem.get());
}

float FakePlayers::weaponDamage(int slot) {
    const LocalPlayer* player = Client::getLocalPlayer();
    const PlayerInventory* inventory = player ? player->getInventory() : nullptr;
    const ItemStack* weapon = inventory ? inventory->getItem(slot) : nullptr;
    if (!weapon || weapon->isEmpty()) return FistDamage;
    return FistDamage + static_cast<float>(weapon->getItem()->getAttackDamage()) + ItemEnchants::sharpnessDamage(weapon);
}

void FakePlayers::readExplosion(Packet& packet) {
    auto* removal = players.empty() ? nullptr : packet.as<RemoveActorPacket>();
    const LocalPlayer* player = removal ? Client::getLocalPlayer() : nullptr;
    if (!player) return;
    const uint64_t removedId = static_cast<uint64_t>(removal->uniqueId());
    for (const Actor* actor : ActorList::collect(player)) {
        if (actor->isEnderCrystal() && actor->getRuntimeId() == removedId) explosions.push_back(actor->getPosition());
    }
}

void FakePlayers::takeExplosion(FakePlayer& fakePlayer, Actor* actor, BlockSource* region, const Vec3& explosion) {
    const std::optional<BoundingBox> box = actor->getBoundingBox();
    if (!box) return;
    const Vec3 center = box->center();
    const Vec3 feet{ center.x, box->lower.y, center.z };
    if (feet.distanceTo(explosion) > DamageMath::CrystalReach) return;
    const float exposure = region ? region->getSeenPercent(explosion, *box) : 1.0f;
    fakePlayer.pendingDamage = std::max(fakePlayer.pendingDamage, DamageMath::fromCrystal(feet, explosion, exposure));
}

void FakePlayers::hurt(FakePlayer& fakePlayer, Actor* actor) {
    if (--fakePlayer.healTicks <= 0) {
        fakePlayer.healTicks = HealTicks;
        fakePlayer.health = std::min(FullHealth, fakePlayer.health + 1.0f);
    }
    if (fakePlayer.hurtTicks > 0 && --fakePlayer.hurtTicks == 0) fakePlayer.lastDamage = 0.0f;
    const float damage = std::exchange(fakePlayer.pendingDamage, 0.0f);
    if (damage <= fakePlayer.lastDamage) return;
    const bool isFirstHit = fakePlayer.hurtTicks == 0;
    fakePlayer.health -= DamageMath::afterArmor(damage - fakePlayer.lastDamage, actor->getArmorValue());
    fakePlayer.lastDamage = damage;
    if (isFirstHit) {
        fakePlayer.hurtTicks = HurtTicks;
        sendEvent(fakePlayer.runtimeId, ActorEvent::Hurt);
    }
    if (fakePlayer.health > 0.0f) return;
    fakePlayer.health = HealthAfterTotem;
    sendEvent(fakePlayer.runtimeId, ActorEvent::TotemUsed);
}

void FakePlayers::sendEvent(uint64_t runtimeId, ActorEvent event) {
    OwnedPacket<ActorEventPacket> packet;
    if (!packet) return;
    packet->runtimeId() = runtimeId;
    packet->event() = event;
    NetworkHooks::deliver(packet);
}
