#pragma once

#include "ItemStack.h"
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

class ItemTags {
public:
    enum class Type : uint8_t { End = 0, Byte = 1, Short = 2, Int = 3, Text = 8, List = 9, Compound = 10 };

    ItemTags() = default;
    explicit ItemTags(std::vector<uint8_t> existing) : bytes(std::move(existing)) {}

    void addByte(std::string_view name, int8_t value);
    void addShort(std::string_view name, int16_t value);
    void addInt(std::string_view name, int32_t value);
    void addText(std::string_view name, std::string_view text);
    void addTextList(std::string_view name, const std::vector<std::string>& texts);
    void beginCompound(std::string_view name);
    void beginCompoundList(std::string_view name, int32_t count);
    void endCompound() { putValue(Type::End); }

    bool saveTo(ItemStack* stack) const;

private:
    struct Result {
        alignas(8) uint8_t value[0x40];
        bool succeeded;
    };

    class Reader {
    public:
        explicit Reader(std::vector<uint8_t> bytes) : bytes(std::move(bytes)) {}
        virtual ~Reader() = default;
        virtual Result* readText(Result* result);
        virtual Result* readLongText(Result* result) { return readText(result); }
        virtual Result* readFloat(Result* result) { return readValue<float>(result); }
        virtual Result* readDouble(Result* result) { return readValue<double>(result); }
        virtual Result* readByte(Result* result) { return readValue<int8_t>(result); }
        virtual Result* readShort(Result* result) { return readValue<int16_t>(result); }
        virtual Result* readInt(Result* result) { return readValue<int32_t>(result); }
        virtual Result* readLong(Result* result) { return readValue<int64_t>(result); }
        virtual Result* readBytes(Result* result, void* destination, size_t length);
        virtual size_t bytesLeft() const { return bytes.size() - position; }

    private:
        void take(void* destination, size_t length);

        template <typename Value> Result* readValue(Result* result) {
            take(result->value, sizeof(Value));
            result->succeeded = true;
            return result;
        }

        std::vector<uint8_t> bytes;
        size_t position = 0;
    };

    void put(const void* data, size_t length);
    void putText(std::string_view text);
    void putHeader(Type type, std::string_view name);
    template <typename Value> void putValue(Value value) { put(&value, sizeof(value)); }

    std::vector<uint8_t> bytes;
};
