#include "OwnedItemStack.h"
#include <Game/GameFunctions.h>

OwnedItemStack::OwnedItemStack(const std::string& itemName) {
    if (GameVersion::isLatest()) {
        createLatest(Namespace + itemName);
        return;
    }
    if (!canCreateItems()) return;
    int aux = 0;
    void* handle = findItemHandle(Namespace + itemName, aux);
    if (!handle) return;
    if (const void* item = Memory::field<const void*>(handle, 0)) {
        GameFunctions::constructItemStack(storage);
        constructed = true;
        GameFunctions::initItemStack(storage, item, 1, aux, nullptr);
    }
    dropReference(handle, Offsets::SharedControl::Weaks);
}

void OwnedItemStack::createLatest(const std::string& fullName) {
    if (!GameFunctions::constructItemStack) return;
    GameFunctions::constructItemStack(storage);
    constructed = true;
    const NameView name{ fullName.data(), fullName.size() };
    Memory::callVirtual<void>(storage, VtableIndices::ItemStack::LatestSetByName, &name, 1, 0);
}

bool OwnedItemStack::dropReference(void* control, int counter) { return Memory::field<std::atomic<int32_t>>(control, counter).fetch_sub(1) == 1; }

void OwnedItemStack::releaseWeak(const SharedReference& reference) {
    if (reference.control && dropReference(reference.control, Offsets::SharedControl::Weaks))
        Memory::callVirtual<void>(reference.control, VtableIndices::SharedControl::DestroyControl);
}

void OwnedItemStack::releaseShared(const SharedReference& reference) {
    if (!reference.control || !dropReference(reference.control, Offsets::SharedControl::Uses)) return;
    Memory::callVirtual<void>(reference.control, VtableIndices::SharedControl::DestroyObject);
    releaseWeak(reference);
}

void* OwnedItemStack::findItemHandle(const std::string& fullName, int& aux) {
    SharedReference registryReference;
    GameFunctions::getItemRegistry(&registryReference);
    SharedReference registry;
    GameFunctions::lockItemRegistry(&registryReference, &registry);
    void* handle = nullptr;
    if (registry.object) {
        const NameView name{ fullName.data(), fullName.size() };
        GameFunctions::lookupItemByName(registry.object, &handle, &aux, &name);
    }
    releaseShared(registry);
    releaseWeak(registryReference);
    return handle;
}

bool OwnedItemStack::canCreateItems() {
    return GameFunctions::getItemRegistry && GameFunctions::lockItemRegistry && GameFunctions::lookupItemByName && GameFunctions::constructItemStack &&
        GameFunctions::initItemStack;
}

OwnedItemStack::~OwnedItemStack() {
    if (constructed) Memory::callVirtual<void*>(storage, VtableIndices::Destructor, 0);
}

const ItemStack* OwnedItemStack::get() const {
    const auto* stack = reinterpret_cast<const ItemStack*>(storage);
    return constructed && !stack->isEmpty() ? stack : nullptr;
}
