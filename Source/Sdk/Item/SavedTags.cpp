#include "SavedTags.h"
#include <Game/GameString.h>
#include <Memory/Access.h>
#include <Memory/Offsets.h>
#include <Memory/VtableIndices.h>
#include <cstdint>

const void* SavedTags::find(const void* compound, std::string_view name) {
    const void* head = compound ? Memory::field<const void*>(compound, Offsets::SavedTag::MapHead) : nullptr;
    const void* node = head ? Memory::field<const void*>(head, Offsets::SavedTag::NodeParent) : nullptr;
    while (node && !Memory::field<bool>(node, Offsets::SavedTag::NodeIsEnd)) {
        const int order = name.compare(Memory::field<GameString>(node, Offsets::SavedTag::NodeName).view());
        if (order == 0) return &Memory::field<uint8_t>(node, Offsets::SavedTag::NodeTag);
        node = Memory::field<const void*>(node, order < 0 ? Offsets::SavedTag::NodeLeft : Offsets::SavedTag::NodeRight);
    }
    return nullptr;
}

int SavedTags::readInt(const void* compound, std::string_view name) {
    const void* tag = find(compound, name);
    return tag ? Memory::field<int32_t>(tag, Offsets::SavedTag::Value) : 0;
}

int SavedTags::readShort(const void* compound, std::string_view name) {
    const void* tag = find(compound, name);
    return tag ? Memory::field<int16_t>(tag, Offsets::SavedTag::Value) : 0;
}

std::vector<std::pair<int, int>> SavedTags::enchants(const void* compound) {
    std::vector<std::pair<int, int>> found;
    const void* list = find(compound, EnchantList);
    if (!list) return found;
    const auto* enchant = Memory::field<const void* const*>(list, Offsets::SavedTag::ListBegin);
    const auto* last = Memory::field<const void* const*>(list, Offsets::SavedTag::ListEnd);
    for (; enchant && enchant < last; ++enchant) {
        if (*enchant && find(*enchant, EnchantId)) found.emplace_back(readShort(*enchant, EnchantId), readShort(*enchant, EnchantLevel));
    }
    return found;
}

int SavedTags::enchantLevel(const void* compound, int enchantId) {
    for (const auto& [id, level] : enchants(compound)) {
        if (id == enchantId) return level;
    }
    return 0;
}

void SavedTags::Writer::writeText(const std::string_view* text) {
    put(static_cast<uint16_t>(text->size()));
    writeBytes(text->data(), text->size());
}

void SavedTags::Writer::writeBytes(const void* data, size_t length) {
    const auto* first = static_cast<const uint8_t*>(data);
    bytes.insert(bytes.end(), first, first + length);
}

void SavedTags::copyBranch(void* node, std::string_view skipped, Writer& writer) {
    if (!node || Memory::field<bool>(node, Offsets::SavedTag::NodeIsEnd)) return;
    copyBranch(Memory::field<void*>(node, Offsets::SavedTag::NodeLeft), skipped, writer);
    const std::string_view name = Memory::field<GameString>(node, Offsets::SavedTag::NodeName).view();
    if (name != skipped) {
        void* tag = &Memory::field<uint8_t>(node, Offsets::SavedTag::NodeTag);
        writer.writeByte(Memory::callVirtual<int8_t>(tag, VtableIndices::CompoundTag::LatestGetType));
        writer.writeText(&name);
        Memory::callVirtual<void>(tag, VtableIndices::CompoundTag::Write, &writer);
    }
    copyBranch(Memory::field<void*>(node, Offsets::SavedTag::NodeRight), skipped, writer);
}

std::vector<uint8_t> SavedTags::copyWithout(const void* compound, std::string_view skipped) {
    Writer writer;
    void* head = compound ? Memory::field<void*>(compound, Offsets::SavedTag::MapHead) : nullptr;
    if (head) copyBranch(Memory::field<void*>(head, Offsets::SavedTag::NodeParent), skipped, writer);
    return std::move(writer.bytes);
}
