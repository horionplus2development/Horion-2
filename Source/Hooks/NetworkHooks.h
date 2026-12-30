#pragma once

#include "HookManager.h"
#include <Core/FakePlayers.h>
#include <Core/MinedBlocks.h>
#include <Core/TotemPops.h>
#include <Memory/Access.h>
#include <Modules/Module.h>
#include <Network/OwnedPacket.h>
#include <Network/PacketSender.h>
#include <atomic>
#include <cstring>

class NetworkHooks {
public:
    static bool install();
    static void hookSender(const LocalPlayer* player);
    static void forgetHandler() { clientHandler = nullptr; }
    static bool canDeliver() { return clientHandler != nullptr; }

    template <typename Type> static bool deliver(const OwnedPacket<Type>& packet) {
        void* handler = clientHandler;
        void* dispatcher = handler && packet ? Memory::field<void*>(packet.get(), Offsets::Packet::Dispatcher) : nullptr;
        if (!dispatcher) return false;
        alignas(16) const uint8_t source[Offsets::NetworkIdentifier::Size]{};
        Memory::callVirtual<void>(dispatcher, VtableIndices::PacketDispatcher::Handle, static_cast<const void*>(source), handler, packet.getShared());
        return true;
    }

private:
    static constexpr uint8_t DispatchCode[] = { 0x49, 0x8B, 0x00, 0x49, 0x8B, 0xC8, 0x4D, 0x8B, 0x01, 0x48, 0x8B };
    static constexpr uint8_t LatestDispatchCode[] = { 0x4C, 0x89, 0xC1, 0x4D, 0x8B, 0x01, 0x48, 0x8B, 0x01, 0x48, 0x8B };
    static_assert(sizeof(DispatchCode) == sizeof(LatestDispatchCode));
    static constexpr uint8_t ShortDisplacement = 0x40;
    static constexpr uint8_t LongDisplacement = 0x80;
    using HandlePacket = void (*)(void* handler, const void* source, Packet* packet);

    template <typename Type> struct ReceiveHook {
        static inline HandlePacket original = nullptr;

        static void detour(void* handler, const void* source, Packet* packet) {
            rememberHandler(handler);
            bool cancel = false;
            if (packet) TotemPops::read(*packet);
            if (packet) FakePlayers::readExplosion(*packet);
            if (packet) MinedBlocks::read(*packet);
            if (packet) ModuleManager::dispatch(&Module::onReceivePacket, *packet, cancel);
            if (!cancel) original(handler, source, packet);
        }

        static size_t handlerIndex() {
            const OwnedPacket<Type> packet;
            const void* dispatcher = packet ? Memory::field<const void*>(packet.get(), Offsets::Packet::Dispatcher) : nullptr;
            if (!dispatcher) return 0;
            const auto* code =
                reinterpret_cast<const uint8_t*>(reinterpret_cast<const uintptr_t*>(Memory::vtableOf(dispatcher))[VtableIndices::PacketDispatcher::Handle]);
            if (std::memcmp(code, GameVersion::isLatest() ? LatestDispatchCode : DispatchCode, sizeof(DispatchCode)) != 0) return 0;
            int32_t displacement = 0;
            const uint8_t kind = code[Offsets::PacketDispatcher::DisplacementKind];
            if (kind == LongDisplacement)
                std::memcpy(&displacement, code + Offsets::PacketDispatcher::Displacement, sizeof(displacement));
            else if (kind == ShortDisplacement)
                displacement = static_cast<int8_t>(code[Offsets::PacketDispatcher::Displacement]);
            const size_t index = displacement > 0 ? static_cast<size_t>(displacement) / sizeof(uintptr_t) : 0;
            return index < Offsets::ClientNetworkHandler::VirtualCount ? index : 0;
        }

        static bool install(const uintptr_t* vtable) {
            const size_t index = handlerIndex();
            return index && HookManager::create("Packet handler", vtable[index], &detour, &original);
        }
    };

    static void rememberHandler(void* handler);
    static void sendDetour(PacketSender* sender, Packet* packet);

    static inline std::atomic<void*> clientHandler = nullptr;
    static inline uintptr_t handlerVtable = 0;
    static inline bool senderHooked = false;
};
