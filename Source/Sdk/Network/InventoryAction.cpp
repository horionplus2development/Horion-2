#include "InventoryAction.h"

std::vector<InventoryAction*> InventoryAction::collect(void* transaction) {
    std::vector<InventoryAction*> actions;
    void* data = static_cast<uint8_t*>(transaction) + Offsets::InventoryTransaction::Data;
    void* end = Memory::field<void*>(data, Offsets::InventoryTransaction::ActionGroups);
    if (!end) return actions;
    for (void* group = Memory::field<void*>(end, 0); group && group != end; group = Memory::field<void*>(group, 0)) {
        auto* action = Memory::field<uint8_t*>(group, Offsets::InventoryTransaction::GroupActionsBegin);
        const auto* last = Memory::field<uint8_t*>(group, Offsets::InventoryTransaction::GroupActionsEnd);
        for (; action < last; action += Offsets::InventoryAction::Size) actions.push_back(reinterpret_cast<InventoryAction*>(action));
    }
    return actions;
}

void InventoryAction::setItem(Side side, const ItemStack* stack) {
    void* item = &Memory::field<uint8_t>(this, itemOffset(side));
    void* descriptor = &Memory::field<uint8_t>(this, descriptorOffset(side));
    Memory::callVirtual<void*>(item, VtableIndices::Destructor, 0);
    GameFunctions::copyItemStack(item, stack);
    Memory::callVirtual<void*>(descriptor, VtableIndices::Destructor, 0);
    GameFunctions::constructItemDescriptor(descriptor, stack);
}

std::string InventoryAction::describe() const {
    const ItemStack* from = getItem(Side::From);
    const ItemStack* to = getItem(Side::To);
    return std::format("source {} container {} slot {}: {} x{} -> {} x{}", Memory::field<int32_t>(this, Offsets::InventoryAction::SourceType), getContainer(),
        Memory::field<int32_t>(this, Offsets::InventoryAction::Slot), from->isEmpty() ? "empty" : from->getName(), from->getCount(),
        to->isEmpty() ? "empty" : to->getName(), to->getCount());
}
