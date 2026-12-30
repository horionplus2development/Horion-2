#pragma once

#include <cstdint>

class HookManager {
public:
    static bool install();
    static void disable();
    static void remove();

    template <typename Function> static bool create(const char* name, uintptr_t target, Function detour, Function* original) {
        return createHook(name, reinterpret_cast<void*>(target), reinterpret_cast<void*>(detour), reinterpret_cast<void**>(original));
    }

    static bool enable(uintptr_t target);

private:
    static bool createHook(const char* name, void* target, void* detour, void** original);
};
