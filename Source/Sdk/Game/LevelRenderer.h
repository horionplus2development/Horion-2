#pragma once

#include <Math/Vector.h>
#include <Memory/Access.h>
#include <Memory/Offsets.h>
#include <optional>

class LevelRenderer {
public:
    std::optional<Vec3> getCameraPosition() const { return readPosition(Offsets::LevelRendererPlayer::CameraPosition); }
    std::optional<Vec3> getRenderOrigin() const { return readPosition(Offsets::LevelRendererPlayer::RenderOrigin); }

    Vec2 getFieldOfView() const {
        const void* player = Memory::field<const void*>(this, Offsets::LevelRenderer::RendererPlayer);
        if (!player) return {};
        return { Memory::field<float>(player, Offsets::LevelRendererPlayer::LatestFieldOfViewX),
            Memory::field<float>(player, Offsets::LevelRendererPlayer::LatestFieldOfViewY) };
    }

private:
    std::optional<Vec3> readPosition(int offset) const {
        const void* player = Memory::field<const void*>(this, Offsets::LevelRenderer::RendererPlayer);
        if (!player) return std::nullopt;
        return Memory::field<Vec3>(player, offset);
    }
};
