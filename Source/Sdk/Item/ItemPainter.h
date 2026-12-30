#pragma once

#include <Math/Vector.h>
#include <Memory/Offsets.h>
#include <cstdint>

class ItemStack;

class ItemPainter {
public:
    static void draw(void* interfaceContext, const ItemStack* stack, const Vec2& position, float scale);

private:
    static void drawLatest(void* interfaceContext, const ItemStack* stack, const Vec2& position, float scale);

    static constexpr int IconLayer = 0;
    static constexpr int DefaultMode = 0;
    static constexpr float Opaque = 1.0f;

    struct alignas(16) RenderContextStorage {
        uint8_t bytes[Offsets::ItemRenderContext::Size]{};
    };
};
