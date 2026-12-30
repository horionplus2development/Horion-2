#include "ItemTags.h"
#include <Game/GameFunctions.h>
#include <algorithm>
#include <cstring>

void ItemTags::addByte(std::string_view name, int8_t value) {
    putHeader(Type::Byte, name);
    putValue(value);
}

void ItemTags::addShort(std::string_view name, int16_t value) {
    putHeader(Type::Short, name);
    putValue(value);
}

void ItemTags::addInt(std::string_view name, int32_t value) {
    putHeader(Type::Int, name);
    putValue(value);
}

void ItemTags::addText(std::string_view name, std::string_view text) {
    putHeader(Type::Text, name);
    putText(text);
}

void ItemTags::addTextList(std::string_view name, const std::vector<std::string>& texts) {
    putHeader(Type::List, name);
    putValue(Type::Text);
    putValue(static_cast<int32_t>(texts.size()));
    for (const std::string& text : texts) putText(text);
}

void ItemTags::beginCompound(std::string_view name) { putHeader(Type::Compound, name); }

void ItemTags::beginCompoundList(std::string_view name, int32_t count) {
    putHeader(Type::List, name);
    putValue(Type::Compound);
    putValue(count);
}

bool ItemTags::saveTo(ItemStack* stack) const {
    void*& userData = Memory::field<void*>(stack, Offsets::ItemStack::UserData);
    if (!userData && GameVersion::isLatest()) userData = GameFunctions::createCompoundTag();
    if (!userData || !GameFunctions::constructString) return false;
    std::vector<uint8_t> finished = bytes;
    finished.push_back(static_cast<uint8_t>(Type::End));
    Reader reader(std::move(finished));
    Result result{};
    Memory::callVirtual<void>(userData, VtableIndices::CompoundTag::Load, &result, &reader);
    return result.succeeded;
}

ItemTags::Result* ItemTags::Reader::readText(Result* result) {
    uint16_t length = 0;
    take(&length, sizeof(length));
    std::string text(length, '\0');
    take(text.data(), text.size());
    GameFunctions::constructString(result->value, text.data(), text.size());
    result->succeeded = true;
    return result;
}

ItemTags::Result* ItemTags::Reader::readBytes(Result* result, void* destination, size_t length) {
    take(destination, length);
    result->succeeded = true;
    return result;
}

void ItemTags::Reader::take(void* destination, size_t length) {
    const size_t available = std::min(length, bytesLeft());
    std::memset(destination, 0, length);
    std::memcpy(destination, bytes.data() + position, available);
    position += available;
}

void ItemTags::put(const void* data, size_t length) {
    const auto* first = static_cast<const uint8_t*>(data);
    bytes.insert(bytes.end(), first, first + length);
}

void ItemTags::putText(std::string_view text) {
    putValue(static_cast<uint16_t>(text.size()));
    put(text.data(), text.size());
}

void ItemTags::putHeader(Type type, std::string_view name) {
    putValue(type);
    putText(name);
}
