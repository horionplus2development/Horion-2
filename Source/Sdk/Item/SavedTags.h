#pragma once

#include <cstdint>
#include <string_view>
#include <utility>
#include <vector>

class SavedTags {
public:
    static int readInt(const void* compound, std::string_view name);
    static int enchantLevel(const void* compound, int enchantId);
    static std::vector<std::pair<int, int>> enchants(const void* compound);
    static std::vector<uint8_t> copyWithout(const void* compound, std::string_view skipped);

    static constexpr std::string_view EnchantList = "ench";
    static constexpr std::string_view EnchantId = "id";
    static constexpr std::string_view EnchantLevel = "lvl";

private:
    class Writer {
    public:
        virtual ~Writer() = default;
        virtual void writeText(const std::string_view* text);
        virtual void writeLongText(const std::string_view* text) { writeText(text); }
        virtual void writeFloat(float value) { put(value); }
        virtual void writeDouble(double value) { put(value); }
        virtual void writeByte(int8_t value) { put(value); }
        virtual void writeShort(int16_t value) { put(value); }
        virtual void writeInt(int32_t value) { put(value); }
        virtual void writeLong(int64_t value) { put(value); }
        virtual void writeBytes(const void* data, size_t length);

        std::vector<uint8_t> bytes;

    private:
        template <typename Value> void put(Value value) { writeBytes(&value, sizeof(value)); }
    };

    static void copyBranch(void* node, std::string_view skipped, Writer& writer);
    static const void* find(const void* compound, std::string_view name);
    static int readShort(const void* compound, std::string_view name);
};
