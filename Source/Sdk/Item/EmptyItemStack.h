#pragma once

#include "ItemStack.h"
#include <Game/GameFunctions.h>
#include <cstdint>

class EmptyItemStack {
public:
    EmptyItemStack() { GameFunctions::constructItemStack(storage); }
    ~EmptyItemStack() { Memory::callVirtual<void*>(storage, VtableIndices::Destructor, 0); }
    EmptyItemStack(const EmptyItemStack&) = delete;
    EmptyItemStack& operator=(const EmptyItemStack&) = delete;

    const ItemStack* get() const { return reinterpret_cast<const ItemStack*>(storage); }

private:
    alignas(16) uint8_t storage[Offsets::ItemStack::Size]{};
};
