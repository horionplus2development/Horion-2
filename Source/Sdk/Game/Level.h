#pragma once

#include "HitResult.h"
#include "PlayerList.h"
#include <Memory/Access.h>
#include <Memory/VtableIndices.h>
#include <Network/PacketSender.h>

class Level {
public:
    PacketSender* getPacketSender() { return Memory::callVirtual<PacketSender*>(this, VtableIndices::Level::GetPacketSender); }
    PlayerList* getPlayerList() { return Memory::callVirtual<PlayerList*>(this, VtableIndices::Level::GetPlayerList); }
    HitResult* getHitResult() { return Memory::callVirtual<HitResult*>(this, VtableIndices::Level::GetHitResult); }
    HitResult* getLiquidHitResult() { return Memory::callVirtual<HitResult*>(this, VtableIndices::Level::GetLiquidHitResult); }
};
