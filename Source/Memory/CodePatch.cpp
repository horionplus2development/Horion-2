#include "CodePatch.h"

bool CodePatch::writeCode(uintptr_t address, const uint8_t* bytes) {
    void* target = reinterpret_cast<void*>(address);
    DWORD protection = 0;
    if (!VirtualProtect(target, InstructionLength, PAGE_EXECUTE_READWRITE, &protection)) return false;
    std::memcpy(target, bytes, InstructionLength);
    VirtualProtect(target, InstructionLength, protection, &protection);
    FlushInstructionCache(GetCurrentProcess(), target, InstructionLength);
    return true;
}

bool CodePatch::remove(uintptr_t code) {
    std::memcpy(original, reinterpret_cast<const void*>(code), InstructionLength);
    if (!writeCode(code, LongNoOperation)) return false;
    address = code;
    return true;
}

bool CodePatch::skipCall(uintptr_t call) {
    if (address) return true;
    if (!call || *reinterpret_cast<const uint8_t*>(call) != CallOpcode) return false;
    return remove(call);
}

bool CodePatch::skipStore(uintptr_t store) {
    if (address) return true;
    if (!store || std::memcmp(reinterpret_cast<const void*>(store), StoreOpcode, sizeof(StoreOpcode)) != 0) return false;
    return remove(store);
}

void CodePatch::restore() {
    if (address && writeCode(address, original)) address = 0;
}
