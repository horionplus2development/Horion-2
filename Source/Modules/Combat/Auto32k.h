#pragma once

#include <Modules/Module.h>

class Auto32k : public Module {
public:
    Auto32k();

    void onEnable() override;
    void onDisable() override;
    void onPriorityTick(LocalPlayer* player) override;

private:
    enum class Stage { PlaceHopper, PlaceShulker, OpenHopper };
    static constexpr std::string_view HopperName = "hopper";
    static constexpr std::string_view ShulkerEnding = "shulker_box";
    static constexpr std::string_view SwordEnding = "_sword";
    static constexpr int NormalSharpness = 5;
    static constexpr int RetryTicks = 10;
    static constexpr int SneakTicks = 3;
    static constexpr float PlaceReach = 4.5f;
    static constexpr int SearchBlocks = 4;
    static constexpr uint8_t TopFace = 1;

    static bool isShulker(std::string_view name) { return name.ends_with(ShulkerEnding); }
    static bool isBuilt(BlockSource* region, const BlockPos& cell);
    static bool isInReach(const LocalPlayer* player, const BlockPos& cell);
    static int findSword(const PlayerInventory* inventory);
    static int findSpace(const PlayerInventory* inventory);
    static int findShulker(const PlayerInventory* inventory);
    static std::optional<BlockPos> findSpot(LocalPlayer* player, BlockSource* region);
    static std::vector<Actor*> findTargets(const LocalPlayer* player, float range);
    static void holdSneak(LocalPlayer* player, bool held);

    void build(LocalPlayer* player);
    void enter(Stage next);
    void click(LocalPlayer* player, BlockSource* region, const BlockPos& base, int slot);
    void takeSword(LocalPlayer* player, OpenContainer* hopper);
    void attack(LocalPlayer* player, int slot);
    void releaseSneak(LocalPlayer* player);

    ToggleSetting* autoPlace;
    SliderSetting* range;
    SliderSetting* delay;
    ToggleSetting* swing;

    std::optional<BlockPos> spot;
    Stage stage = Stage::PlaceHopper;
    int ticksInStage = 0;
    int ticksUntilClick = 0;
    int ticksUntilTake = 0;
    int ticksUntilAttack = 0;
    bool isSneaking = false;
    bool wasOpen = false;
};
