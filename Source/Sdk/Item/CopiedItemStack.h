#pragma once

#include "ItemStack.h"
#include <Game/GameFunctions.h>
#include <cstdint>

class CopiedItemStack {
public:
    explicit CopiedItemStack(const ItemStack* original) { GameFunctions::copyItemStack(storage, original); }
    ~CopiedItemStack() { Memory::callVirtual<void*>(storage, VtableIndices::Destructor, 0); }
    CopiedItemStack(const CopiedItemStack&) = delete;
    CopiedItemStack& operator=(const CopiedItemStack&) = delete;

    ItemStack* edit() { return reinterpret_cast<ItemStack*>(storage); }
    const ItemStack* get() const { return reinterpret_cast<const ItemStack*>(storage); }

private:
    alignas(16) uint8_t storage[Offsets::ItemStack::Size]{};
};
