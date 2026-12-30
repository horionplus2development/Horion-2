#pragma once

#include <Modules/Module.h>

class ChunkBorders : public Module {
public:
    ChunkBorders();

    void onDisable() override;
    void onFrameEnd(LocalPlayer* player) override;
    void onRenderWorld() override;

private:
    static constexpr int ChunkSize = 16;
    static constexpr float FloorGap = 0.02f;

    static BlockPos chunkOf(const BlockPos& block);

    void drawNearby(const Vec3& corner) const;
    void drawCurrent(const Vec3& corner) const;

    SliderSetting* radius;
    SliderSetting* height;
    SliderSetting* spacing;
    SliderSetting* thickness;
    ColorSetting* currentColor;
    ColorSetting* nearbyColor;

    Shared<std::optional<BlockPos>> feet;
};
