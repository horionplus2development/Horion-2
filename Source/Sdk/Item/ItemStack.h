#pragma once

#include "Item.h"
#include "SavedTags.h"
#include <Game/GameFunctions.h>
#include <cstdint>
#include <string_view>
#include <utility>

class ItemStack {
public:
    Item* getItem() const {
        Item* const* handle = Memory::field<Item* const*>(this, Offsets::ItemStack::Item);
        return handle ? *handle : nullptr;
    }

    const Block* getBlock() const { return Memory::field<const Block*>(this, Offsets::ItemStack::Block); }
    int getVariant() const { return Memory::field<int16_t>(this, Offsets::ItemStack::Variant); }
    void swapItemWith(ItemStack* other) { std::swap(Memory::field<void*>(this, Offsets::ItemStack::Item), Memory::field<void*>(other, Offsets::ItemStack::Item)); }
    void setCount(int count) { Memory::field<uint8_t>(this, Offsets::ItemStack::Count) = static_cast<uint8_t>(count); }
    int getCount() const { return Memory::field<uint8_t>(this, Offsets::ItemStack::Count); }
    bool hasUserData() const { return Memory::field<const void*>(this, Offsets::ItemStack::UserData) != nullptr; }
    bool isEmpty() const { return !Memory::field<bool>(this, Offsets::ItemStack::Valid) || !getItem() || getCount() == 0; }
    std::string_view getName() const { return isEmpty() ? std::string_view() : getItem()->getName(); }

    float getDestroySpeed(const Block* block) const { return block && !isEmpty() && GameFunctions::getDestroySpeed ? GameFunctions::getDestroySpeed(this, block) : 1.0f; }

    int getDamage() const {
        const void* userData = Memory::field<const void*>(this, Offsets::ItemStack::UserData);
        if (GameVersion::isLatest()) return SavedTags::readInt(userData, DamageTag);
        return userData && GameFunctions::getDamageValue ? GameFunctions::getDamageValue(getItem(), userData) : 0;
    }

    int getEnchantLevel(int enchantId) const { return SavedTags::enchantLevel(Memory::field<const void*>(this, Offsets::ItemStack::UserData), enchantId); }

private:
    static constexpr std::string_view DamageTag = "Damage";
};
