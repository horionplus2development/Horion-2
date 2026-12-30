#include "Components.h"
#include "Access.h"

const void* Components::findStorage(void* registry, uint32_t componentId) {
    if (!registry) return nullptr;
    const auto* buckets = Memory::field<const size_t*>(registry, BucketsBegin);
    const auto* bucketsEnd = Memory::field<const size_t*>(registry, BucketsEnd);
    const auto* nodes = Memory::field<const Node*>(registry, NodesBegin);
    const auto* nodesEnd = Memory::field<const Node*>(registry, NodesEnd);
    if (!buckets || !nodes || bucketsEnd <= buckets || nodesEnd <= nodes) return nullptr;
    const size_t count = static_cast<size_t>(nodesEnd - nodes);
    for (size_t index = buckets[componentId & (bucketsEnd - buckets - 1)]; index < count; index = nodes[index].next) {
        if (nodes[index].key == componentId) return nodes[index].storage;
    }
    return nullptr;
}

uint32_t Components::findIndex(const void* storage, uint32_t entityId) {
    if (!storage) return NotFound;
    const auto* pages = Memory::field<const uint32_t* const*>(storage, SparseBegin);
    const auto* pagesEnd = Memory::field<const uint32_t* const*>(storage, SparseEnd);
    const size_t position = entityId & IndexMask;
    const size_t page = position / EntitiesPerPage;
    if (!pages || page >= static_cast<size_t>(pagesEnd - pages) || !pages[page]) return NotFound;
    const uint32_t stored = pages[page][position % EntitiesPerPage];
    const bool isSameEntity = (stored & ~IndexMask) == (entityId & ~IndexMask) && (stored & IndexMask) != IndexMask;
    return isSameEntity ? stored & IndexMask : NotFound;
}

void* Components::findValue(void* registry, uint32_t entityId, uint32_t componentId, size_t size) {
    const void* storage = findStorage(registry, componentId);
    const uint32_t index = findIndex(storage, entityId);
    if (index == NotFound) return nullptr;
    uint8_t* const* pages = Memory::field<uint8_t* const*>(storage, ValuesBegin);
    uint8_t* page = pages ? pages[index / ValuesPerPage] : nullptr;
    return page ? page + index % ValuesPerPage * size : nullptr;
}

bool Components::hasFlag(void* registry, uint32_t entityId, int flag) {
    static constexpr uint32_t ActorFlags = hash("ActorDataFlagComponent");
    const auto* words = static_cast<const uint64_t*>(findValue(registry, entityId, ActorFlags, FlagsSize));
    return words && (words[flag / BitsPerWord] >> flag % BitsPerWord & 1) != 0;
}
