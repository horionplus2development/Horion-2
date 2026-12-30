#pragma once

#include "ItemEnchants.h"
#include "ItemStack.h"
#include <atomic>
#include <string_view>

class PlayerInventory {
public:
    static constexpr int HotbarSize = 9;
    static constexpr int Size = 36;
    static constexpr int NoSlot = -1;

    static void pauseSlot(int slot) { pausedSlot = slot; }

    int getSelectedSlot() const { return Memory::field<int>(this, Offsets::PlayerInventory::SelectedSlot); }

    void setSelectedSlot(int slot) {
        if (slot >= 0 && slot < HotbarSize) Memory::field<int>(this, Offsets::PlayerInventory::SelectedSlot) = slot;
    }

    const ItemStack* getItem(int slot) const {
        void* container = Memory::field<void*>(this, Offsets::PlayerInventory::Container);
        if (!container || slot < 0 || slot >= Size) return nullptr;
        return Memory::callVirtual<const ItemStack*>(container, VtableIndices::Container::GetItem, slot);
    }

    void setItem(int slot, const ItemStack* stack) {
        void* container = Memory::field<void*>(this, Offsets::PlayerInventory::Container);
        if (container && slot >= 0 && slot < Size) Memory::callVirtual<void>(container, VtableIndices::Container::SetItem, slot, stack);
    }

    const ItemStack* getSelectedItem() const {
        const bool holdsInventoryItem = Memory::field<uint8_t>(this, Offsets::PlayerInventory::SelectedContainer) == 0;
        return holdsInventoryItem ? getItem(getSelectedSlot()) : nullptr;
    }

    int findItem(std::string_view name, int fewest = 1) const {
        for (int slot = 0; slot < Size; ++slot) {
            const ItemStack* stack = getItem(slot);
            if (stack && stack->getName() == name && stack->getCount() >= fewest) return slot;
        }
        return -1;
    }

    int findEmptySlot() const {
        for (int slot = 0; slot < Size; ++slot) {
            const ItemStack* stack = getItem(slot);
            if (stack && stack->isEmpty()) return slot;
        }
        return -1;
    }

    int findLastEmptySlot() const {
        for (int slot = Size - 1; slot >= 0; --slot) {
            const ItemStack* stack = getItem(slot);
            if (stack && stack->isEmpty()) return slot;
        }
        return -1;
    }

    int chooseHotbarSlot(std::string_view name, int heldSlot, bool maySwitch) const {
        const auto isUsable = [this, name](int slot) {
            const ItemStack* stack = getItem(slot);
            return slot != pausedSlot && stack && stack->getName() == name;
        };
        if (isUsable(heldSlot)) return heldSlot;
        for (int slot = 0; maySwitch && slot < HotbarSize; ++slot) {
            if (isUsable(slot)) return slot;
        }
        return NoSlot;
    }

    int findWeapon() const {
        int weaponSlot = -1;
        float highestDamage = 0.0f;
        for (int slot = 0; slot < HotbarSize; ++slot) {
            const ItemStack* stack = getItem(slot);
            const float damage = stack && !stack->isEmpty() ? static_cast<float>(stack->getItem()->getAttackDamage()) + ItemEnchants::sharpnessDamage(stack) : 0.0f;
            if (damage <= highestDamage) continue;
            weaponSlot = slot;
            highestDamage = damage;
        }
        return weaponSlot;
    }

    int countItem(std::string_view name) const {
        int total = 0;
        for (int slot = 0; slot < Size; ++slot) {
            const ItemStack* stack = getItem(slot);
            if (stack && stack->getName() == name) total += stack->getCount();
        }
        return total;
    }

private:
    static inline std::atomic<int> pausedSlot = NoSlot;
};
