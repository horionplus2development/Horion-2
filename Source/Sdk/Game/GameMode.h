#pragma once

#include "GameFunctions.h"
#include <Item/CopiedItemStack.h>
#include <Math/Vector.h>
#include <Memory/Access.h>
#include <Memory/Offsets.h>
#include <Memory/VtableIndices.h>
#include <cstdint>

class Actor;
class ItemStack;

class GameMode {
public:
    void startDestroyBlock(const BlockPos& position, uint8_t face) {
        bool destroyed = false;
        Memory::callVirtual<bool>(this, VtableIndices::GameMode::StartDestroyBlock, &position, face, &destroyed);
    }

    void destroyBlock(const BlockPos& position, uint8_t face) { Memory::callVirtual<bool>(this, VtableIndices::GameMode::DestroyBlock, &position, face); }

    void buildBlock(const BlockPos& position, uint8_t face) {
        if (GameVersion::isLatest())
            Memory::callVirtual<bool>(this, VtableIndices::GameMode::BuildBlock, &position, face, false, false);
        else
            Memory::callVirtual<bool>(this, VtableIndices::GameMode::BuildBlock, &position, face, false);
    }

    void stopDestroyBlock(const BlockPos& position) { Memory::callVirtual<void>(this, VtableIndices::GameMode::StopDestroyBlock, &position); }

    bool useItem(const ItemStack* stack) {
        const bool isLatest = GameVersion::isLatest();
        if (!stack || (!isLatest && !GameFunctions::useItem) || !GameFunctions::copyItemStack) return false;
        CopiedItemStack used(stack);
        if (isLatest) {
            UseResult result;
            Memory::callVirtual<void*>(this, VtableIndices::GameMode::LatestUseItem, &result, used.edit(), false);
            return result.succeeded;
        }
        return GameFunctions::useItem(this, used.edit());
    }

    void attack(Actor* target) {
        static constexpr Vec3 HitPosition{};
        if (GameVersion::isLatest())
            Memory::callVirtual<bool>(this, VtableIndices::GameMode::Attack, target, &HitPosition);
        else
            Memory::callVirtual<bool>(this, VtableIndices::GameMode::Attack, target);
    }

    float& destroyProgress() { return Memory::field<float>(this, Offsets::GameMode::DestroyProgress); }
    float getDestroyRate(const Block* block) { return block && GameFunctions::getDestroyRate ? GameFunctions::getDestroyRate(this, block) : 0.0f; }

private:
    struct UseResult {
        int kind = 0;
        bool succeeded = false;
    };
};
