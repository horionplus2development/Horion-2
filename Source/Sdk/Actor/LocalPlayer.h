#pragma once

#include "Actor.h"
#include <Item/OpenContainer.h>
#include <Item/PlayerInventory.h>
#include <cstdint>
#include <string>

class GameMode;
class PacketSender;

class LocalPlayer : public Actor {
public:
    static bool initialize();
    static bool isLocalPlayer(const Actor* actor);
    static uintptr_t getVirtual(size_t index);

    void displayMessage(const std::string& message);
    PacketSender* getPacketSender() const;

    PlayerInventory* getInventory() const { return Memory::field<PlayerInventory*>(this, Offsets::Player::Inventory); }
    std::string_view getUsername() const { return Memory::field<GameString>(this, Offsets::Player::Name).view(); }
    GameMode* getGameMode() const { return Memory::field<GameMode*>(this, Offsets::Player::GameMode); }
    void setSprinting(bool sprinting) { Memory::callVirtual<void>(this, VtableIndices::Actor::SetSprinting, sprinting); }

    void swing() {
        if (GameVersion::isLatest())
            Memory::callVirtual<bool>(this, VtableIndices::Actor::Swing, 0, false);
        else
            Memory::callVirtual<void>(this, VtableIndices::Actor::Swing);
    }

    int* itemUseTicks() {
        if (!GameVersion::isLatest()) return &Memory::field<int>(this, Offsets::Player::ItemUseTicks);
        void* itemInUse = query(GameFunctions::tryGetItemInUse);
        return itemInUse ? &Memory::field<int>(itemInUse, Offsets::ItemInUse::TicksLeft) : nullptr;
    }

    void clearHurtTime() {
        int* hurtTime = GameVersion::isLatest() ? static_cast<int*>(query(GameFunctions::tryGetHurtTime)) : Memory::field<int*>(this, Offsets::Actor::HurtTime);
        if (hurtTime) *hurtTime = 0;
    }

    void setPitch(float pitch) {
        if (void* rotation = Memory::field<void*>(this, Offsets::Actor::Rotation)) Memory::field<float>(rotation, Offsets::Rotation::Pitch) = pitch;
    }

    void snapHeadYaw(float yaw) {
        if (float* headRotation = query(GameFunctions::tryGetHeadRotation)) {
            headRotation[0] = yaw;
            headRotation[1] = yaw;
        }
    }

    void snapRotation(const Rotation& wanted) {
        void* rotation = Memory::field<void*>(this, Offsets::Actor::Rotation);
        if (!rotation) return;
        Memory::field<float>(rotation, Offsets::Rotation::Pitch) = wanted.pitch;
        Memory::field<float>(rotation, Offsets::Rotation::Yaw) = wanted.yaw;
        Memory::field<float>(rotation, Offsets::Rotation::PreviousPitch) = wanted.pitch;
        Memory::field<float>(rotation, Offsets::Rotation::PreviousYaw) = wanted.yaw;
        snapHeadYaw(wanted.yaw);
    }

    bool hasContainerOpen() const {
        const void* container = Memory::field<const void*>(this, Offsets::Player::OpenContainer);
        const void* control = Memory::field<const void*>(this, Offsets::Player::OpenContainerControl);
        return container && control && Memory::field<int>(control, Offsets::SharedControl::Uses) > 0;
    }

    OpenContainer* getOpenHopper() const {
        OpenContainer* container = hasContainerOpen() ? Memory::field<OpenContainer*>(this, Offsets::Player::OpenContainer) : nullptr;
        return container && container->isHopper() ? container : nullptr;
    }

private:
    static constexpr size_t OptionalTextSize = 40;

    static inline uintptr_t vtable = 0;
};
