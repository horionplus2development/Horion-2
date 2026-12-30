#include "ItemPainter.h"
#include <Game/ClientInstance.h>
#include <Game/GameFunctions.h>
#include <cstring>

void ItemPainter::drawLatest(void* interfaceContext, const ItemStack* stack, const Vec2& position, float scale) {
    auto* clientInstance = interfaceContext ? Memory::field<void*>(interfaceContext, Offsets::InterfaceContext::ClientInstance) : nullptr;
    if (!clientInstance || !stack || !GameFunctions::drawItemIcon) return;
    alignas(16) uint8_t icon[Offsets::LatestItemIcon::Size]{};
    std::memcpy(icon, static_cast<const void*>(stack), Offsets::LatestItemIcon::StackSize);
    GameFunctions::drawItemIcon(interfaceContext, clientInstance, icon, position.x, position.y, scale, IconLayer);
}

void ItemPainter::draw(void* interfaceContext, const ItemStack* stack, const Vec2& position, float scale) {
    if (GameVersion::isLatest()) return drawLatest(interfaceContext, stack, position, scale);
    if (!interfaceContext || !stack || !GameFunctions::constructItemRenderContext || !GameFunctions::renderGuiItem) return;
    auto* clientInstance = Memory::field<ClientInstance*>(interfaceContext, Offsets::InterfaceContext::ClientInstance);
    void* screenContext = Memory::field<void*>(interfaceContext, Offsets::InterfaceContext::ScreenContext);
    void* game = clientInstance ? clientInstance->getMinecraftGame() : nullptr;
    if (!game || !screenContext) return;
    RenderContextStorage storage;
    GameFunctions::constructItemRenderContext(storage.bytes, screenContext, clientInstance, game);
    if (void* itemRenderer = Memory::field<void*>(storage.bytes, Offsets::ItemRenderContext::ItemRenderer))
        GameFunctions::renderGuiItem(itemRenderer, storage.bytes, stack, DefaultMode, position.x, position.y, false, Opaque, 0.0f, scale);
    Memory::callVirtual<void*>(storage.bytes, VtableIndices::Destructor, 0);
}
