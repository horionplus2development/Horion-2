#pragma once

#include <Modules/Module.h>

class HoleEsp : public Module {
public:
    HoleEsp();

    void onEnable() override;
    void onDisable() override;
    void onTick(LocalPlayer* player) override;
    void onRenderWorld() override;

private:
    enum Wall { WeakWall, ObsidianWall, BedrockWall };
    static constexpr int ScanTicks = 4;
    static constexpr int VerticalRange = 5;
    static constexpr int ClearBlocks = 3;
    static constexpr BlockPos Walls[] = { { 0, -1, 0 }, { 1, 0, 0 }, { -1, 0, 0 }, { 0, 0, 1 }, { 0, 0, -1 } };

    struct Hole {
        BlockPos position;
        Wall wall;
    };

    static Wall wallAt(BlockSource* region, const BlockPos& position);
    static Wall findHole(BlockSource* region, const BlockPos& position);

    SliderSetting* radius;
    SliderSetting* height;
    ColorSetting* bedrockColor;
    ColorSetting* obsidianColor;
    SliderSetting* fill;

    std::vector<Hole> holes;
    int ticksUntilScan = 0;
};
