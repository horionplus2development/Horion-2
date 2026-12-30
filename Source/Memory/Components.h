#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

class Components {
public:
    static constexpr uint32_t hash(std::string_view name) {
        uint32_t result = 2166136261u;
        for (const char letter : name) result = (result ^ static_cast<uint8_t>(letter)) * 16777619u;
        return result;
    }

    static const void* findStorage(void* registry, uint32_t componentId);

    template <uint32_t ComponentId, typename Value, size_t Size = sizeof(Value)> static Value* find(void* registry, const uint32_t* entityId) {
        return static_cast<Value*>(findValue(registry, *entityId, ComponentId, Size));
    }

    template <uint32_t ComponentId> static bool has(void* registry, const uint32_t* entityId) {
        return findIndex(findStorage(registry, ComponentId), *entityId) != NotFound;
    }

    static bool hasFlag(void* registry, uint32_t entityId, int flag);

private:
    struct Node {
        size_t next;
        uint32_t key;
        const void* storage;
        const void* control;
    };

    static constexpr uint32_t IndexMask = 0x3FFFF;
    static constexpr uint32_t NotFound = 0xFFFFFFFF;
    static constexpr size_t EntitiesPerPage = 2048;
    static constexpr size_t ValuesPerPage = 128;
    static constexpr size_t FlagsSize = 24;
    static constexpr int BitsPerWord = 64;
    static constexpr int BucketsBegin = 0x48;
    static constexpr int BucketsEnd = 0x50;
    static constexpr int NodesBegin = 0x68;
    static constexpr int NodesEnd = 0x70;
    static constexpr int SparseBegin = 0x8;
    static constexpr int SparseEnd = 0x10;
    static constexpr int ValuesBegin = 0x50;

    static uint32_t findIndex(const void* storage, uint32_t entityId);
    static void* findValue(void* registry, uint32_t entityId, uint32_t componentId, size_t size);
};
