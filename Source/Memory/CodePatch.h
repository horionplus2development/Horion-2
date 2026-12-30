#pragma once

#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

class CodePatch {
public:
    CodePatch() = default;
    ~CodePatch() { restore(); }
    CodePatch(const CodePatch&) = delete;
    CodePatch& operator=(const CodePatch&) = delete;

    bool skipCall(uintptr_t call);
    bool skipStore(uintptr_t store);
    void restore();

private:
    static constexpr uint8_t CallOpcode = 0xE8;
    static constexpr uint8_t StoreOpcode[] = { 0x41, 0x0F, 0x11 };
    static constexpr uint8_t LongNoOperation[] = { 0x0F, 0x1F, 0x44, 0x00, 0x00 };

    static bool writeCode(uintptr_t address, const uint8_t* bytes);
    bool remove(uintptr_t code);

    static constexpr size_t InstructionLength = sizeof(LongNoOperation);

    uintptr_t address = 0;
    uint8_t original[InstructionLength]{};
};
