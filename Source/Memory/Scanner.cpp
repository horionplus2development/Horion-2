#include "Scanner.h"

const Scanner::GameImage& Scanner::gameImage() {
    static const GameImage image = [] {
        const auto* base = reinterpret_cast<const uint8_t*>(GetModuleHandleW(nullptr));
        const auto* dosHeader = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
        const auto* ntHeaders = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dosHeader->e_lfanew);
        const Scanner::Bytes whole(base, ntHeaders->OptionalHeader.SizeOfImage);
        const IMAGE_SECTION_HEADER* section = IMAGE_FIRST_SECTION(ntHeaders);
        for (WORD index = 0; index < ntHeaders->FileHeader.NumberOfSections; ++index, ++section) {
            if (std::memcmp(section->Name, ".text", sizeof(".text")) == 0) return GameImage{ whole, whole.subspan(section->VirtualAddress, section->Misc.VirtualSize) };
        }
        return GameImage{ whole, whole };
    }();
    return image;
}

Scanner::Pattern Scanner::parse(std::string_view signature) {
    Pattern pattern;
    for (size_t position = 0; position < signature.size();) {
        const size_t end = std::min(signature.find(' ', position), signature.size());
        const std::string_view token = signature.substr(position, end - position);
        position = end + 1;
        if (token.empty()) continue;
        uint8_t value = 0;
        const bool wildcard = token.front() == '?';
        if (!wildcard) std::from_chars(token.data(), token.data() + token.size(), value, 16);
        pattern.push_back(wildcard ? std::nullopt : std::optional(value));
    }
    return pattern;
}

size_t Scanner::rarestByte(const Pattern& pattern) {
    size_t fallback = pattern.size();
    for (size_t index = 0; index < pattern.size(); ++index) {
        if (!pattern[index]) continue;
        if (std::find(std::begin(CommonBytes), std::end(CommonBytes), *pattern[index]) == std::end(CommonBytes)) return index;
        fallback = std::min(fallback, index);
    }
    return fallback;
}

bool Scanner::matches(const uint8_t* start, const Pattern& pattern) {
    for (size_t index = 0; index < pattern.size(); ++index) {
        if (pattern[index] && start[index] != *pattern[index]) return false;
    }
    return true;
}

bool Scanner::isCode(uintptr_t address) {
    const auto start = reinterpret_cast<uintptr_t>(gameImage().code.data());
    return address >= start && address < start + gameImage().code.size();
}

std::vector<uintptr_t> Scanner::callsFrom(uintptr_t start, size_t length) {
    std::vector<uintptr_t> calls;
    for (uintptr_t address = start; address + CallLength <= start + length; ++address) {
        if (*reinterpret_cast<const uint8_t*>(address) != CallOpcode) continue;
        const uintptr_t target = Scanner::resolveRelative(address, 1, CallLength);
        if (!isCode(target)) continue;
        calls.push_back(target);
        address += CallLength - 1;
    }
    return calls;
}

uintptr_t Scanner::storedVtable(uintptr_t start, size_t length) {
    static const Pattern storesVtable = parse("48 8D 0D ? ? ? ? 48 89 08");
    for (uintptr_t address = start; address + storesVtable.size() <= start + length; ++address) {
        if (matches(reinterpret_cast<const uint8_t*>(address), storesVtable)) return Scanner::resolveRelative(address, LoadDisplacement, LoadLength);
    }
    return 0;
}

uintptr_t Scanner::findText(std::string_view text) {
    const Scanner::Bytes image = gameImage().whole;
    std::vector<uint8_t> wanted(text.size() + 2, 0);
    std::copy(text.begin(), text.end(), wanted.begin() + 1);
    const uint8_t* end = image.data() + image.size() - wanted.size();
    for (const uint8_t* cursor = image.data() + 1; cursor < end; ++cursor) {
        cursor = static_cast<const uint8_t*>(std::memchr(cursor, wanted[1], end - cursor));
        if (!cursor) return 0;
        if (std::memcmp(cursor - 1, wanted.data(), wanted.size()) == 0) return reinterpret_cast<uintptr_t>(cursor);
    }
    return 0;
}

uintptr_t Scanner::findLoadOf(uintptr_t target) {
    const Scanner::Bytes code = gameImage().code;
    const uint8_t* end = code.data() + code.size() - LoadLength;
    for (const uint8_t* cursor = code.data() + 1; cursor < end; ++cursor) {
        cursor = static_cast<const uint8_t*>(std::memchr(cursor, 0x8D, end - cursor));
        if (!cursor) return 0;
        const bool loadsAddress = (cursor[-1] == 0x48 || cursor[-1] == 0x4C) && (cursor[1] & 0xC7) == 0x05;
        const uintptr_t instruction = reinterpret_cast<uintptr_t>(cursor - 1);
        if (loadsAddress && Scanner::resolveRelative(instruction, LoadDisplacement, LoadLength) == target) return instruction;
    }
    return 0;
}

const uint8_t* Scanner::findPattern(Bytes range, std::string_view signature) {
    const Pattern pattern = parse(signature);
    const size_t anchor = rarestByte(pattern);
    if (anchor >= pattern.size() || range.size() < pattern.size()) return nullptr;
    const uint8_t* cursor = range.data() + anchor;
    const uint8_t* end = range.data() + range.size() - pattern.size() + anchor + 1;
    while (cursor < end) {
        cursor = static_cast<const uint8_t*>(std::memchr(cursor, *pattern[anchor], end - cursor));
        if (!cursor) return nullptr;
        if (matches(cursor - anchor, pattern)) return cursor - anchor;
        ++cursor;
    }
    return nullptr;
}

uintptr_t Scanner::find(std::string_view signature) { return reinterpret_cast<uintptr_t>(findPattern(gameImage().code, signature)); }

uintptr_t Scanner::findCallTarget(std::string_view signature, int callOffset) {
    const uintptr_t match = find(signature);
    return match ? resolveRelative(match + callOffset, 1, CallLength) : 0;
}

uintptr_t Scanner::findVtable(std::string_view signature, int loadOffset) {
    const uintptr_t match = find(signature);
    return match ? resolveRelative(match + loadOffset, LoadDisplacement, LoadLength) : 0;
}

uintptr_t Scanner::findSystemVtable(std::string_view systemName) {
    const uintptr_t name = findText(systemName);
    const uintptr_t registration = name ? findLoadOf(name) : 0;
    if (!registration) return 0;
    const std::vector<uintptr_t> registrationCalls = callsFrom(registration + LoadLength, RegistrationSearchLength);
    if (registrationCalls.size() < 2) return 0;
    uintptr_t factory = registrationCalls[1];
    for (int depth = 0; depth < FactoryDepth && factory; ++depth) {
        if (const uintptr_t vtable = storedVtable(factory, FactorySearchLength)) return vtable;
        const std::vector<uintptr_t> inner = callsFrom(factory, FactorySearchLength);
        factory = inner.empty() ? 0 : inner.front();
    }
    return 0;
}

uintptr_t Scanner::resolveRelative(uintptr_t instruction, int displacementOffset, int instructionLength) {
    int32_t displacement = 0;
    std::memcpy(&displacement, reinterpret_cast<const void*>(instruction + displacementOffset), sizeof(displacement));
    return instruction + instructionLength + displacement;
}
