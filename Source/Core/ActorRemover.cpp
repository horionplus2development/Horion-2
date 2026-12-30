#include "ActorRemover.h"
#include <Hooks/NetworkHooks.h>

void ActorRemover::remove(uint64_t actorId) {
    OwnedPacket<RemoveActorPacket> packet;
    if (!packet) return;
    packet->uniqueId() = static_cast<int64_t>(actorId);
    NetworkHooks::deliver(packet);
}
