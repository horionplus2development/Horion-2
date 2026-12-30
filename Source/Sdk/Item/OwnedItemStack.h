#pragma once

#include "ItemStack.h"
#include <atomic>
#include <cstdint>
#include <string>

class OwnedItemStack {
public:
    explicit OwnedItemStack(const std::string& itemName);
    ~OwnedItemStack();
    OwnedItemStack(const OwnedItemStack&) = delete;
    OwnedItemStack& operator=(const OwnedItemStack&) = delete;

    const ItemStack* get() const;

private:
    static constexpr const char* Namespace = "minecraft:";

    struct SharedReference {
        void* object = nullptr;
        void* control = nullptr;
    };

    struct alignas(16) NameView {
        const char* text;
        size_t size;
    };

    void createLatest(const std::string& fullName);
    static bool dropReference(void* control, int counter);
    static void releaseWeak(const SharedReference& reference);
    static void releaseShared(const SharedReference& reference);
    static void* findItemHandle(const std::string& fullName, int& aux);
    static bool canCreateItems();

    alignas(16) uint8_t storage[Offsets::ItemStack::Size]{};
    bool constructed = false;
};
