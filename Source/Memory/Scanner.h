#pragma once

#include <windows.h>
#include <algorithm>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <optional>
#include <span>
#include <string_view>
#include <vector>

class Scanner {
public:
    using Bytes = std::span<const uint8_t>;

    static const uint8_t* findPattern(Bytes range, std::string_view signature);

    static uintptr_t find(std::string_view signature);
    static uintptr_t findCallTarget(std::string_view signature, int callOffset = 0);
    static uintptr_t findVtable(std::string_view signature, int loadOffset = 0);
    static uintptr_t findSystemVtable(std::string_view systemName);
    static uintptr_t resolveRelative(uintptr_t instruction, int displacementOffset, int instructionLength);

private:
    static constexpr uint8_t CallOpcode = 0xE8;
    static constexpr int CallLength = 5;
    static constexpr int LoadDisplacement = 3;
    static constexpr int LoadLength = 7;
    static constexpr size_t RegistrationSearchLength = 0x40;
    static constexpr size_t FactorySearchLength = 0x180;
    static constexpr int FactoryDepth = 2;
    static constexpr uint8_t CommonBytes[] = { 0x00, 0x01, 0x08, 0x0F, 0x10, 0x20, 0x24, 0x40, 0x41, 0x44, 0x48, 0x49, 0x4C, 0x89, 0x8B, 0x8D, 0xC0, 0xCC, 0xE8, 0xFF };
    using Pattern = std::vector<std::optional<uint8_t>>;

    struct GameImage {
        Bytes whole;
        Bytes code;
    };

    static const GameImage& gameImage();
    static Pattern parse(std::string_view signature);
    static size_t rarestByte(const Pattern& pattern);
    static bool matches(const uint8_t* start, const Pattern& pattern);
    static bool isCode(uintptr_t address);
    static std::vector<uintptr_t> callsFrom(uintptr_t start, size_t length);
    static uintptr_t storedVtable(uintptr_t start, size_t length);
    static uintptr_t findText(std::string_view text);
    static uintptr_t findLoadOf(uintptr_t target);
};
