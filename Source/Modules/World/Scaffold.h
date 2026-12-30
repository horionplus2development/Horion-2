#pragma once

#include <Modules/Module.h>

class Scaffold : public Module {
public:
    Scaffold();

    void onEnable() override;
    void onDisable() override;
    void onTick(LocalPlayer* player) override;
    void onRenderWorld() override;

private:
    static constexpr int SupportRadius = 3;
    static constexpr int StepsPerPosition = SupportRadius * 2 + 1;
    static constexpr int VisibleTicks = 10;
    static constexpr size_t LongestPath = 64;
    static constexpr float LayerTolerance = 0.001f;
    static constexpr float LargestMotion = 2.0f;

    static constexpr std::string_view UsableNames[] = { "chest", "shulker_box", "barrel", "hopper", "dispenser", "dropper", "crafter", "furnace", "smoker",
        "brewing_stand", "table", "anvil", "beacon", "loom", "stonecutter", "grindstone", "composter", "cauldron", "campfire", "jukebox", "noteblock", "lectern",
        "command_block", "structure_block", "jigsaw", "respawn_anchor", "lodestone", "bee_nest", "beehive", "door", "fence_gate", "button", "lever", "comparator",
        "repeater", "daylight_detector", "flower_pot", "bookshelf", "candle", "cake", "sign", "bell", "vault" };

    static bool isUsable(std::string_view name);
    static int findBlockSlot(const PlayerInventory& inventory);
    static float ticksUntilEdge(float start, float motion, int cell);
    static std::vector<BlockPos> cellsBetween(const Vec3& from, const Vec3& to, int layer);

    struct PlacedBlock {
        BlockPos position;
        int ticksLeft = 0;
    };

    std::vector<BlockPos> choosePath(LocalPlayer* player);
    bool placeTowards(LocalPlayer* player, BlockSource* region, const BlockPos& target);
    bool place(LocalPlayer* player, BlockSource* region, const BlockPos& position);
    void fadePlacedBlocks();

    SliderSetting* blocksPerTick;
    SliderSetting* predict;
    ToggleSetting* down;
    ToggleSetting* keepHeight;
    ToggleSetting* render;
    ColorSetting* color;
    SliderSetting* fill;

    std::atomic<bool> restarted = true;
    std::optional<Vec3> lastFeet;
    std::optional<int> groundLayer;
    std::vector<PlacedBlock> placedBlocks;
    Shared<std::vector<PlacedBlock>> published;
};
