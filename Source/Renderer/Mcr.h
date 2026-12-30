#pragma once

#include <Game/GameString.h>
#include <Math/Vector.h>
#include <Settings/ColorSetting.h>
#include <algorithm>
#include <array>
#include <cstdint>
#include <string>
#include <vector>

class LevelRenderer;

class Mcr {
public:
    static void begin(const LevelRenderer* levelRenderer, void* screenContext);
    static void addQuad(const std::array<Vec3, 4>& cornersFromCamera, const Color& color);
    static void flush();

private:
    static constexpr uint8_t QuadList = 1;
    static constexpr size_t LargestBatch = 8192;
    static constexpr uint64_t HashBasis = 0xCBF29CE484222325;
    static constexpr uint64_t HashPrime = 0x100000001B3;

    struct LatestMaterialName {
        uint64_t hash = 0;
        const char* text = nullptr;
        size_t length = 0;
        uint8_t reserved[0x10]{};
        bool isBorrowed = true;
        const void* lastMatch = nullptr;
    };

    static_assert(sizeof(LatestMaterialName) == 0x38);

    struct NoTexture {
        uint8_t reserved[0x18]{};
        uint8_t kind = 0;
    };

    struct ColorGroup {
        Color color;
        std::vector<Vec3> corners;
    };

    struct Vertex {
        Vec3 position;
        Color color;
    };

    struct MaterialName {
        uint64_t hash;
        GameString name;
        const void* lastMatch;
    };

    static_assert(sizeof(MaterialName) == 0x30);

    struct ShaderColor {
        Color color;
        bool dirty;
    };

    static uint64_t hashOf(const std::string& text);
    static const void* findMaterial();
    static const void* findLatestMaterial();
    static void drawGroup(void* tessellator, const void* material, const ColorGroup& group);
    static void flushLatest(void* tessellator);
    static ColorGroup& groupOf(const Color& color);
    static bool canDraw();
    static void submit(void* tessellator, const void* material, size_t first, size_t last);

    static inline void* activeContext = nullptr;
    static inline Vec3 cameraFromOrigin;
    static inline std::vector<Vertex> vertices;
    static inline std::vector<ColorGroup> groups;
};
