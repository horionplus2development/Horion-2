#include "ItemEnchants.h"
#include "ItemTags.h"
#include "SavedTags.h"

void ItemEnchants::readSaved(const ItemStack* stack) {
    const std::vector<std::pair<int, int>> saved = SavedTags::enchants(Memory::field<const void*>(stack, Offsets::ItemStack::UserData));
    if (saved.empty()) return;
    auto* all = new Enchant[saved.size()];
    for (size_t index = 0; index < saved.size(); ++index) all[index] = { static_cast<uint8_t>(saved[index].first), saved[index].second };
    groups[0] = { all, all + saved.size(), all + saved.size() };
}

void ItemEnchants::writeSaved(ItemStack* stack, const std::vector<Enchant>& wanted) {
    ItemTags tags(SavedTags::copyWithout(Memory::field<const void*>(stack, Offsets::ItemStack::UserData), SavedTags::EnchantList));
    tags.beginCompoundList(SavedTags::EnchantList, static_cast<int32_t>(wanted.size()));
    for (const Enchant& enchant : wanted) {
        tags.addShort(SavedTags::EnchantId, static_cast<int16_t>(enchant.id));
        tags.addShort(SavedTags::EnchantLevel, static_cast<int16_t>(enchant.level));
        tags.endCompound();
    }
    tags.saveTo(stack);
}
