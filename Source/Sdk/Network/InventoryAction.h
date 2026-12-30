#pragma once

#include <Game/GameFunctions.h>
#include <Item/ItemStack.h>
#include <cstdint>
#include <format>
#include <string>
#include <vector>

class InventoryAction {
public:
    enum class Side { From, To };
    static constexpr Side Sides[] = { Side::From, Side::To };
    static constexpr int32_t ScreenSource = 99999;
    static constexpr int8_t CraftingResult = -4;
    static constexpr int8_t AnvilInput = -10;
    static constexpr int8_t AnvilMaterial = -11;
    static constexpr int8_t AnvilResult = -12;
    static constexpr int8_t OpenScreen = -100;

    static std::vector<InventoryAction*> collect(void* transaction);

    bool isScreenAction(int8_t container) const {
        return Memory::field<int32_t>(this, Offsets::InventoryAction::SourceType) == ScreenSource &&
            Memory::field<int8_t>(this, Offsets::InventoryAction::Container) == container;
    }

    int getContainer() const { return Memory::field<int8_t>(this, Offsets::InventoryAction::Container); }
    const ItemStack* getItem(Side side) const { return &Memory::field<ItemStack>(this, itemOffset(side)); }
    void setItem(Side side, const ItemStack* stack);
    std::string describe() const;

private:
    static int itemOffset(Side side) { return side == Side::From ? Offsets::InventoryAction::FromItem : Offsets::InventoryAction::ToItem; }
    static int descriptorOffset(Side side) { return side == Side::From ? Offsets::InventoryAction::FromDescriptor : Offsets::InventoryAction::ToDescriptor; }
};
