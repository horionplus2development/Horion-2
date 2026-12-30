#pragma once

#include <cstddef>
#include <cstdint>

class Memory {
public:
    template <typename Value> static Value& field(void* object, ptrdiff_t offset) { return *reinterpret_cast<Value*>(static_cast<uint8_t*>(object) + offset); }

    template <typename Value> static const Value& field(const void* object, ptrdiff_t offset) {
        return *reinterpret_cast<const Value*>(static_cast<const uint8_t*>(object) + offset);
    }

    template <typename Result, typename... Arguments> static Result callVirtual(void* object, size_t index, Arguments... arguments) {
        using Function = Result (*)(void*, Arguments...);
        return (*static_cast<Function**>(object))[index](object, arguments...);
    }

    static uintptr_t vtableOf(const void* object) { return *static_cast<const uintptr_t*>(object); }
};
