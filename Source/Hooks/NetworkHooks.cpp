#include "NetworkHooks.h"
#include <Exploit/Blink.h>
#include <Memory/Scanner.h>
#include <Memory/Signatures.h>
#include <Modules/ModuleManager.h>

void NetworkHooks::rememberHandler(void* handler) {
    if (handler && Memory::vtableOf(handler) == handlerVtable) clientHandler = handler;
}

void NetworkHooks::sendDetour(PacketSender* sender, Packet* packet) {
    if (packet && FakePlayers::intercept(*packet)) return;
    if (packet && ServerHand::blocks(*packet)) return;
    bool cancel = false;
    if (packet) ModuleManager::dispatch(&Module::onSendPacket, *packet, cancel);
    if (packet && !cancel) ServerHand::remember(*packet);
    if (cancel || (packet && Blink::intercept(sender, *packet))) return;
    const bool isInput = packet && packet->as<PlayerAuthInputPacket>();
    PacketSender::originalSend(sender, packet);
    LocalPlayer* player = isInput ? Client::getLocalPlayer() : nullptr;
    if (player) ModuleManager::dispatch(&Module::onInputSent, player);
}

bool NetworkHooks::install() {
    const auto* vtable = reinterpret_cast<const uintptr_t*>(Scanner::findVtable(Signatures::ClientNetworkHandlerVtable));
    if (!vtable) return false;
    handlerVtable = reinterpret_cast<uintptr_t>(vtable);
    const bool actorEvent = ReceiveHook<ActorEventPacket>::install(vtable);
    const bool levelEvent = ReceiveHook<LevelEventPacket>::install(vtable);
    const bool removeActor = ReceiveHook<RemoveActorPacket>::install(vtable);
    const bool addActor = ReceiveHook<AddActorPacket>::install(vtable);
    const bool open = ReceiveHook<ContainerOpenPacket>::install(vtable);
    const bool close = ReceiveHook<ContainerClosePacket>::install(vtable);
    const bool time = ReceiveHook<PlainPacket<PacketId::SetTime>>::install(vtable);
    const bool actorData = ReceiveHook<PlainPacket<PacketId::SetActorData>>::install(vtable);
    return open && close && actorEvent && levelEvent && time && addActor && removeActor && actorData;
}

void NetworkHooks::hookSender(const LocalPlayer* player) {
    PacketSender* sender = !senderHooked && player ? player->getPacketSender() : nullptr;
    if (!sender) return;
    senderHooked = true;
    const size_t index = VtableIndices::PacketSender::Send;
    const uintptr_t target = reinterpret_cast<const uintptr_t*>(Memory::vtableOf(sender))[index];
    if (HookManager::create("PacketSender::send", target, &sendDetour, &PacketSender::originalSend)) HookManager::enable(target);
}
