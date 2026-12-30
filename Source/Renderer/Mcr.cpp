#include "Mcr.h"
#include <Game/GameFunctions.h>
#include <Game/LevelRenderer.h>
#include <Memory/Access.h>
#include <Memory/Offsets.h>
#include <Memory/VtableIndices.h>

uint64_t Mcr::hashOf(const std::string& text) {
    uint64_t hash = HashBasis;
    for (const char letter : text) hash = (hash * HashPrime) ^ static_cast<uint8_t>(letter);
    return hash;
}

const void* Mcr::findMaterial() {
    static const void* material = nullptr;
    if (!material && GameFunctions::materialGroup) {
        static const std::string text = "fullscreen_cube_overlay_blend";
        const MaterialName name{ hashOf(text), GameString(text), nullptr };
        material = Memory::callVirtual<const void*>(GameFunctions::materialGroup, VtableIndices::MaterialGroup::GetMaterial, &name);
    }
    return material;
}

const void* Mcr::findLatestMaterial() {
    static const void* material[2]{};
    if (!material[0] && GameFunctions::materialGroup) {
        static constexpr std::string_view Text = "name_tag_with_backface";
        const LatestMaterialName name{ .hash = hashOf(std::string(Text)), .text = Text.data(), .length = Text.size() };
        Memory::callVirtual<void*>(GameFunctions::materialGroup, VtableIndices::MaterialGroup::GetMaterial, &material, &name);
    }
    return material[0] ? &material : nullptr;
}

bool Mcr::canDraw() {
    if (GameVersion::isLatest()) return GameFunctions::beginLatestMesh && GameFunctions::addMeshVertex && GameFunctions::renderLatestMesh;
    return GameFunctions::beginMesh && GameFunctions::addMeshVertex && GameFunctions::setMeshColor && GameFunctions::renderMesh;
}

Mcr::ColorGroup& Mcr::groupOf(const Color& color) {
    const auto isSame = [&color](const ColorGroup& group) {
        return group.color.red == color.red && group.color.green == color.green && group.color.blue == color.blue && group.color.alpha == color.alpha;
    };
    const auto found = std::find_if(groups.begin(), groups.end(), isSame);
    if (found != groups.end()) return *found;
    groups.push_back({ color, {} });
    return groups.back();
}

void Mcr::drawGroup(void* tessellator, const void* material, const ColorGroup& group) {
    auto* shaderColor = Memory::field<ShaderColor*>(activeContext, Offsets::ScreenContext::ShaderColor);
    if (!shaderColor) return;
    for (size_t first = 0; first < group.corners.size(); first += LargestBatch) {
        const size_t last = std::min(first + LargestBatch, group.corners.size());
        *shaderColor = { group.color, true };
        GameFunctions::beginLatestMesh(tessellator, nullptr, QuadList, static_cast<int>(last - first), false);
        for (size_t index = first; index < last; ++index)
            GameFunctions::addMeshVertex(tessellator, group.corners[index].x, group.corners[index].y, group.corners[index].z);
        NoTexture texture;
        GameFunctions::renderLatestMesh(activeContext, tessellator, material, &texture);
    }
}

void Mcr::flushLatest(void* tessellator) {
    const void* material = tessellator ? findLatestMaterial() : nullptr;
    if (!material) return;
    for (const ColorGroup& group : groups) drawGroup(tessellator, material, group);
    if (auto* shaderColor = Memory::field<ShaderColor*>(activeContext, Offsets::ScreenContext::ShaderColor)) *shaderColor = { Color{}, true };
}

void Mcr::submit(void* tessellator, const void* material, size_t first, size_t last) {
    GameFunctions::beginMesh(tessellator, QuadList, static_cast<int>(last - first), false);
    for (size_t index = first; index < last; ++index) {
        const Vertex& vertex = vertices[index];
        GameFunctions::setMeshColor(tessellator, vertex.color.red, vertex.color.green, vertex.color.blue, vertex.color.alpha);
        GameFunctions::addMeshVertex(tessellator, vertex.position.x, vertex.position.y, vertex.position.z);
    }
    GameFunctions::renderMesh(activeContext, tessellator, material);
}

void Mcr::begin(const LevelRenderer* levelRenderer, void* screenContext) {
    vertices.clear();
    groups.clear();
    const std::optional<Vec3> camera = levelRenderer ? levelRenderer->getCameraPosition() : std::nullopt;
    const std::optional<Vec3> origin = levelRenderer ? levelRenderer->getRenderOrigin() : std::nullopt;
    activeContext = camera && origin ? screenContext : nullptr;
    if (activeContext) cameraFromOrigin = *camera - *origin;
}

void Mcr::addQuad(const std::array<Vec3, 4>& cornersFromCamera, const Color& color) {
    if (color.alpha <= 0.0f) return;
    if (GameVersion::isLatest()) {
        ColorGroup& group = groupOf(color);
        for (const Vec3& corner : cornersFromCamera) group.corners.push_back(corner + cameraFromOrigin);
        return;
    }
    for (auto corner = cornersFromCamera.begin(); corner != cornersFromCamera.end(); ++corner) vertices.push_back({ *corner + cameraFromOrigin, color });
    for (auto corner = cornersFromCamera.rbegin(); corner != cornersFromCamera.rend(); ++corner) vertices.push_back({ *corner + cameraFromOrigin, color });
}

void Mcr::flush() {
    if (GameVersion::isLatest()) {
        if (activeContext && !groups.empty() && canDraw()) flushLatest(Memory::field<void*>(activeContext, Offsets::ScreenContext::Tessellator));
        groups.clear();
        activeContext = nullptr;
        return;
    }
    void* tessellator = activeContext && !vertices.empty() && canDraw() ? Memory::field<void*>(activeContext, Offsets::ScreenContext::Tessellator) : nullptr;
    const void* material = tessellator ? findMaterial() : nullptr;
    if (material) {
        if (auto* shaderColor = Memory::field<ShaderColor*>(activeContext, Offsets::ScreenContext::ShaderColor)) *shaderColor = { Color{}, true };
        for (size_t first = 0; first < vertices.size(); first += LargestBatch) submit(tessellator, material, first, std::min(first + LargestBatch, vertices.size()));
    }
    vertices.clear();
    activeContext = nullptr;
}
