#pragma once

#include <Game/GameString.h>
#include <Math/Angle.h>
#include <Math/Vector.h>
#include <Memory/Access.h>
#include <Memory/Offsets.h>
#include <Memory/VtableIndices.h>
#include <cstdint>
#include <string_view>

enum class PacketId : int {
    SetTime = 0x0A,
    AddPlayer = 0x0C,
    AddActor = 0x0D,
    RemoveActor = 0x0E,
    MovePlayer = 0x13,
    LevelEvent = 0x19,
    ActorEvent = 0x1B,
    UpdateAttributes = 0x1D,
    InventoryTransaction = 0x1E,
    MobEquipment = 0x1F,
    Interact = 0x21,
    PlayerAction = 0x24,
    SetActorData = 0x27,
    ContainerOpen = 0x2E,
    ContainerClose = 0x2F,
    CommandRequest = 0x4D,
    PlayerAuthInput = 0x90,
};

class Packet {
public:
    PacketId getId() { return static_cast<PacketId>(Memory::callVirtual<int>(this, VtableIndices::Packet::GetId)); }
    template <typename Type> Type* as() { return getId() == Type::Id ? static_cast<Type*>(this) : nullptr; }

protected:
    template <typename Value> Value& field(int offset) { return Memory::field<Value>(this, offset); }
};

template <PacketId PacketNumber> class PlainPacket : public Packet {
public:
    static constexpr PacketId Id = PacketNumber;
};

class AddPlayerPacket : public Packet {
public:
    static constexpr PacketId Id = PacketId::AddPlayer;
    static constexpr int WindowsPlatform = 7;

    struct Uuid {
        uint64_t high;
        uint64_t low;
    };

    GameString& name() { return field<GameString>(Offsets::AddPlayerPacket::Name); }
    Uuid& uuid() { return field<Uuid>(Offsets::AddPlayerPacket::Uuid); }
    int64_t& uniqueId() { return field<int64_t>(Offsets::AddPlayerPacket::UniqueId); }
    uint64_t& runtimeId() { return field<uint64_t>(Offsets::AddPlayerPacket::RuntimeId); }
    Vec3& position() { return field<Vec3>(Offsets::AddPlayerPacket::Position); }
    Rotation& rotation() { return field<Rotation>(Offsets::AddPlayerPacket::Rotation); }
    float& headYaw() { return field<float>(Offsets::AddPlayerPacket::HeadYaw); }
    int32_t& buildPlatform() { return field<int32_t>(Offsets::AddPlayerPacket::BuildPlatform); }
};

class AddActorPacket : public Packet {
public:
    static constexpr PacketId Id = PacketId::AddActor;

    Vec3& position() { return field<Vec3>(Offsets::AddActorPacket::Position); }
    uint64_t& runtimeId() { return field<uint64_t>(Offsets::AddActorPacket::RuntimeId); }
    bool isEnderCrystal() { return field<GameString>(Offsets::AddActorPacket::FullName).view().find("ender_crystal") != std::string_view::npos; }
};

class RemoveActorPacket : public Packet {
public:
    static constexpr PacketId Id = PacketId::RemoveActor;

    int64_t& uniqueId() { return field<int64_t>(Offsets::RemoveActorPacket::UniqueId); }
};

class InventoryTransactionPacket : public Packet {
public:
    static constexpr PacketId Id = PacketId::InventoryTransaction;

    void* normalTransaction() {
        void* transaction = field<void*>(Offsets::InventoryTransactionPacket::Transaction);
        return transaction && Memory::field<int32_t>(transaction, Offsets::InventoryTransaction::Type) == Normal ? transaction : nullptr;
    }

    const void* useTransaction() {
        const void* transaction = field<const void*>(Offsets::InventoryTransactionPacket::Transaction);
        return transaction && Memory::field<int32_t>(transaction, Offsets::InventoryTransaction::Type) == UseItem ? transaction : nullptr;
    }

    bool isUsingAir() { return hasUseAction(UseAirAction); }
    bool isPlacing() { return hasUseAction(PlaceAction); }

    bool isBreaking(const BlockPos& position) {
        return hasUseAction(BreakAction) && Memory::field<BlockPos>(useTransaction(), Offsets::ItemUseTransaction::BlockPosition) == position;
    }

    int usedSlot() { return Memory::field<int32_t>(useTransaction(), Offsets::ItemUseTransaction::Slot); }

    int handSlot() {
        if (useTransaction()) return usedSlot();
        const void* transaction = actorTransaction();
        return transaction ? Memory::field<int32_t>(transaction, Offsets::ItemUseOnActorTransaction::Slot) : -1;
    }

    const void* actorTransaction() {
        const void* transaction = field<const void*>(Offsets::InventoryTransactionPacket::Transaction);
        return transaction && Memory::field<int32_t>(transaction, Offsets::InventoryTransaction::Type) == UseOnActor ? transaction : nullptr;
    }

private:
    static constexpr int32_t Normal = 0;
    static constexpr int32_t UseItem = 2;
    static constexpr int32_t UseOnActor = 3;
    static constexpr int32_t PlaceAction = 0;
    static constexpr int32_t UseAirAction = 1;
    static constexpr int32_t BreakAction = 2;

    bool hasUseAction(int32_t action) {
        const void* transaction = useTransaction();
        return transaction && Memory::field<int32_t>(transaction, Offsets::ItemUseTransaction::Action) == action;
    }
};

class MovePlayerPacket : public Packet {
public:
    static constexpr PacketId Id = PacketId::MovePlayer;

    Vec3& position() { return field<Vec3>(Offsets::MovePlayerPacket::Position); }
};

enum class InputFlag : int {
    Ascend = 0,
    Descend = 1,
    NorthJump = 2,
    JumpDown = 3,
    Jumping = 6,
    Sneaking = 8,
    SneakDown = 9,
    WantUp = 16,
    WantDown = 17,
    WantDownSlow = 18,
    WantUpSlow = 19,
    SneakToggleDown = 23,
    PersistSneak = 24,
    StartSneaking = 27,
    StopSneaking = 28,
    StartJumping = 31,
    StartGliding = 32,
    StopGliding = 33,
    ItemInteraction = 34,
    BlockActions = 35,
    ItemStackRequest = 36,
    InVehicle = 45,
};

class PlayerAuthInputPacket : public Packet {
public:
    static constexpr PacketId Id = PacketId::PlayerAuthInput;

    Rotation& rotation() { return field<Rotation>(Offsets::PlayerAuthInputPacket::Rotation); }
    Vec3& position() { return field<Vec3>(Offsets::PlayerAuthInputPacket::Position); }
    float& headYaw() { return field<float>(Offsets::PlayerAuthInputPacket::HeadYaw); }
    Vec3& positionDelta() { return field<Vec3>(Offsets::PlayerAuthInputPacket::PositionDelta); }

    Vec2& moveVector() { return field<Vec2>(Offsets::PlayerAuthInputPacket::MoveVector); }
    uint64_t& flags() { return field<uint64_t>(Offsets::PlayerAuthInputPacket::Flags); }
    bool hasFlag(InputFlag flag) { return (flags() & bitOf(flag)) != 0; }
    void setFlag(InputFlag flag, bool state) { flags() = state ? flags() | bitOf(flag) : flags() & ~bitOf(flag); }

private:
    static uint64_t bitOf(InputFlag flag) { return uint64_t{ 1 } << static_cast<int>(flag); }
};

class MobEquipmentPacket : public Packet {
public:
    static constexpr PacketId Id = PacketId::MobEquipment;

    int selectedSlot() { return field<uint8_t>(Offsets::MobEquipmentPacket::SelectedSlot); }
};

class InteractPacket : public Packet {
public:
    static constexpr PacketId Id = PacketId::Interact;
    static constexpr uint8_t LeaveVehicle = 3;
    static constexpr uint8_t OpenInventory = 6;

    uint8_t& action() { return field<uint8_t>(Offsets::InteractPacket::Action); }
    uint64_t& runtimeId() { return field<uint64_t>(Offsets::InteractPacket::RuntimeId); }
};

class ContainerOpenPacket : public Packet {
public:
    static constexpr PacketId Id = PacketId::ContainerOpen;
    static constexpr int8_t Inventory = -1;

    int8_t& containerId() { return field<int8_t>(Offsets::ContainerPacket::ContainerId); }
    int8_t& type() { return field<int8_t>(Offsets::ContainerPacket::Type); }
};

class ContainerClosePacket : public Packet {
public:
    static constexpr PacketId Id = PacketId::ContainerClose;
    static constexpr int8_t NoContainer = -1;

    int8_t& containerId() { return field<int8_t>(Offsets::ContainerPacket::ContainerId); }
};

class CommandRequestPacket : public Packet {
public:
    static constexpr PacketId Id = PacketId::CommandRequest;

    GameString& command() { return field<GameString>(Offsets::CommandRequestPacket::Command); }
};

enum class LevelEvent : int32_t { TotemSound = 1052, StartCracking = 3600, StopCracking = 3601 };

class LevelEventPacket : public Packet {
public:
    static constexpr PacketId Id = PacketId::LevelEvent;

    LevelEvent& event() { return field<LevelEvent>(Offsets::LevelEventPacket::Event); }
    Vec3& position() { return field<Vec3>(Offsets::LevelEventPacket::Position); }
    int32_t& data() { return field<int32_t>(Offsets::LevelEventPacket::Data); }
};

enum class ActorEvent : uint8_t { Hurt = 2, Death = 3, TotemUsed = 65 };

class ActorEventPacket : public Packet {
public:
    static constexpr PacketId Id = PacketId::ActorEvent;

    uint64_t& runtimeId() { return field<uint64_t>(Offsets::ActorEventPacket::RuntimeId); }
    ActorEvent& event() { return field<ActorEvent>(Offsets::ActorEventPacket::Event); }
};

enum class PlayerAction : int32_t { StartDestroyBlock = 0, AbortDestroyBlock = 1, StopDestroyBlock = 2 };

class PlayerActionPacket : public Packet {
public:
    static constexpr PacketId Id = PacketId::PlayerAction;

    BlockPos& position() { return field<BlockPos>(Offsets::PlayerActionPacket::Position); }
    BlockPos& resultPosition() { return field<BlockPos>(Offsets::PlayerActionPacket::ResultPosition); }
    int32_t& face() { return field<int32_t>(Offsets::PlayerActionPacket::Face); }
    PlayerAction& action() { return field<PlayerAction>(Offsets::PlayerActionPacket::Action); }
    uint64_t& runtimeId() { return field<uint64_t>(Offsets::PlayerActionPacket::RuntimeId); }
};
