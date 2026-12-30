#pragma once

#include "Packet.h"
#include <Game/GameFunctions.h>
#include <atomic>

template <typename Type> class OwnedPacket {
public:
    OwnedPacket() : OwnedPacket(Type::Id) {}

    explicit OwnedPacket(PacketId id) {
        if (GameFunctions::createPacket) GameFunctions::createPacket(&shared, static_cast<int>(id));
    }

    ~OwnedPacket() {
        if (!shared.control || !dropReference(Offsets::SharedControl::Uses)) return;
        Memory::callVirtual<void>(shared.control, VtableIndices::SharedControl::DestroyObject);
        if (dropReference(Offsets::SharedControl::Weaks)) Memory::callVirtual<void>(shared.control, VtableIndices::SharedControl::DestroyControl);
    }

    OwnedPacket(const OwnedPacket&) = delete;
    OwnedPacket& operator=(const OwnedPacket&) = delete;

    explicit operator bool() const { return shared.packet != nullptr; }
    Type* get() const { return static_cast<Type*>(shared.packet); }
    const void* getShared() const { return &shared; }
    Type* operator->() const { return get(); }

private:
    struct SharedPacket {
        Packet* packet = nullptr;
        void* control = nullptr;
    };

    bool dropReference(int counter) { return Memory::field<std::atomic<int32_t>>(shared.control, counter).fetch_sub(1) == 1; }

    SharedPacket shared;
};
