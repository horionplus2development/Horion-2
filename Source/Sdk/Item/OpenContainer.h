#pragma once

#include "ItemStack.h"
#include <Memory/VtableIndices.h>
#include <cstdint>

class OpenContainer {
public:
    static constexpr int HopperSize = 5;

    int8_t getId() { return Memory::callVirtual<int8_t>(this, VtableIndices::OpenContainer::GetId); }
    bool isHopper() { return Memory::callVirtual<uint8_t>(this, VtableIndices::OpenContainer::GetType) == HopperType; }
    const ItemStack* getItem(int slot) { return Memory::callVirtual<const ItemStack*>(this, VtableIndices::OpenContainer::GetItem, slot); }
    void setItem(int slot, const ItemStack* stack) { Memory::callVirtual<void>(this, VtableIndices::OpenContainer::SetItem, slot, stack, true); }

private:
    static constexpr uint8_t HopperType = 8;
};
