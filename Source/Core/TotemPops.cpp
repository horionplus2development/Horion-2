#include "TotemPops.h"
#include "Client.h"
#include <Actor/ActorList.h>
#include <Actor/LocalPlayer.h>
#include <Modules/ModuleManager.h>

void TotemPops::read(Packet& packet) {
    if (auto* actorEvent = packet.as<ActorEventPacket>()) {
        if (actorEvent->event() == ActorEvent::TotemUsed) count(findPlayer(actorEvent->runtimeId()));
        if (actorEvent->event() == ActorEvent::Death) counts.erase(actorEvent->runtimeId());
        return;
    }
    auto* levelEvent = packet.as<LevelEventPacket>();
    if (levelEvent && levelEvent->event() == LevelEvent::TotemSound) count(findPlayer(levelEvent->position()));
}

void TotemPops::tick(LocalPlayer* player) {
    for (auto& [runtimeId, ticksLeft] : recentPops) --ticksLeft;
    std::erase_if(recentPops, [](const auto& pop) { return pop.second <= 0; });
    std::unordered_map<uint64_t, bool> current;
    for (Actor* actor : ActorList::collect(player)) {
        if (actor == player || !actor->isPlayer()) continue;
        const uint64_t runtimeId = actor->getRuntimeId();
        const ItemStack* offhand = actor->getOffhandItem();
        const ItemStack* chest = actor->getArmor(ChestSlot);
        const auto previous = heldTotems.find(runtimeId);
        const bool hadTotem = previous != heldTotems.end() && previous->second;
        const bool isEmpty = offhand && offhand->isEmpty();
        current[runtimeId] = offhand && offhand->getName() == TotemName;
        if (hadTotem && isEmpty && chest && !chest->isEmpty()) count(actor);
    }
    heldTotems = std::move(current);
}

int TotemPops::of(uint64_t runtimeId) {
    const auto found = counts.find(runtimeId);
    return found == counts.end() ? 0 : found->second;
}

void TotemPops::clear() {
    counts.clear();
    recentPops.clear();
    heldTotems.clear();
}

Actor* TotemPops::findPlayer(uint64_t runtimeId) {
    const LocalPlayer* player = Client::getLocalPlayer();
    if (!player) return nullptr;
    for (Actor* actor : ActorList::collect(player)) {
        if (actor->getRuntimeId() == runtimeId && actor->isPlayer()) return actor;
    }
    return nullptr;
}

Actor* TotemPops::findPlayer(const Vec3& position) {
    const LocalPlayer* player = Client::getLocalPlayer();
    if (!player) return nullptr;
    Actor* nearest = nullptr;
    float shortest = SoundRange;
    for (Actor* actor : ActorList::collect(player)) {
        const Vec3 feet = actor->getPosition() - Vec3{ 0.0f, Actor::EyeHeight, 0.0f };
        const float distance = feet.distanceTo(position);
        if (distance >= shortest || !actor->isPlayer()) continue;
        nearest = actor;
        shortest = distance;
    }
    return nearest;
}

void TotemPops::count(Actor* actor) {
    if (!actor) return;
    const uint64_t runtimeId = actor->getRuntimeId();
    if (!recentPops.emplace(runtimeId, DuplicateTicks).second) return;
    ++counts[runtimeId];
    ModuleManager::dispatch(&Module::onTotemPop, actor);
}
