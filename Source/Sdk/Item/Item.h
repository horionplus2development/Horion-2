#pragma once

#include <Game/GameString.h>
#include <Memory/Access.h>
#include <Memory/Offsets.h>
#include <Memory/VtableIndices.h>
#include <cstdint>
#include <string_view>

class Item {
public:
    std::string_view getName() const {
        const std::string_view fullName = Memory::field<GameString>(this, Offsets::Item::FullName).view();
        return fullName.substr(fullName.find(':') + 1);
    }

    bool isBlock() const {
        const void* const* handle = Memory::field<const void* const*>(this, Offsets::Item::Block);
        return handle && *handle;
    }

    int getMaxDamage() { return Memory::callVirtual<int16_t>(this, VtableIndices::Item::GetMaxDamage); }
    int getAttackDamage() { return Memory::callVirtual<int>(this, VtableIndices::Item::GetAttackDamage); }
    int getMaxUseDuration(const void* stack) { return Memory::callVirtual<int>(this, VtableIndices::Item::GetMaxUseDuration, stack); }

    bool isEatenOrDrunk() const {
        const uint8_t animation = Memory::field<uint8_t>(this, Offsets::Item::UseAnimation);
        return animation == EatAnimation || animation == DrinkAnimation;
    }

    bool isFood() {
        if (GameVersion::isLatest()) return Memory::field<uint8_t>(this, Offsets::Item::UseAnimation) == EatAnimation;
        return Memory::callVirtual<bool>(this, VtableIndices::Item::IsFood);
    }

private:
    static constexpr uint8_t EatAnimation = 1;
    static constexpr uint8_t DrinkAnimation = 2;
};
