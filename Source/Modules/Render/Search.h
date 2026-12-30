#pragma once

#include <Modules/Module.h>

class Search : public Module {
public:
    Search();

    void onEnable() override;
    void onDisable() override;
    void onTick(LocalPlayer* player) override;
    void onRenderWorld() override;

    void observe(const BlockPos& position, const Block& block);
    ListSetting& getBlocks() { return *blocks; }

private:
    using Key = std::tuple<int, int, int>;

    struct NamedColor {
        std::string_view name;
        Color color;
    };

    struct FoundBlock {
        Vec3 center;
        Color color;
    };

    struct Column {
        int x = 0;
        int z = 0;
    };

    static constexpr std::string_view ShulkerName = "shulker_box";
    static constexpr std::string_view LitPrefix = "lit_";
    static constexpr NamedColor BlockColors[] = { { "chest", { 1.0f, 0.65f, 0.0f } }, { "ender_chest", { 1.0f, 0.0f, 1.0f } }, { "barrel", { 0.61f, 0.29f, 0.0f } },
        { "hopper", { 0.5f, 0.5f, 0.5f } }, { "furnace", { 0.27f, 0.27f, 0.27f } }, { "blast_furnace", { 0.27f, 0.27f, 0.27f } }, { "smoker", { 0.27f, 0.27f, 0.27f } } };
    static constexpr int VerticalRange = 128;
    static constexpr int ScanRadius = 64;
    static constexpr int ColumnsPerTick = 40;
    static constexpr int CheckTicks = 20;
    static constexpr int CheckIndexBits = 16;
    static constexpr uint64_t HashFactor = 0x9E3779B97F4A7C15;
    static constexpr uintptr_t MatchBit = 1;

    static std::vector<Column> columnsByDistance();
    static Color colorOf(std::string_view name);

    std::optional<Color> match(std::string_view blockName) const;
    void restart(BlockSource* region, const Vec3& position);
    void scan(BlockSource* region);
    void removeBroken(BlockSource* region);
    void updateVisible(const Vec3& position);

    SliderSetting* radius;
    ToggleSetting* tracers;
    SliderSetting* fill;
    SliderSetting* tracerOpacity;
    ListSetting* blocks;

    const std::vector<Column> columns = columnsByDistance();
    std::array<std::atomic<uintptr_t>, size_t{ 1 } << CheckIndexBits> checkedTypes{};
    std::mutex foundMutex;
    std::map<Key, Color> found;
    Shared<std::vector<FoundBlock>> visible;
    std::atomic<bool> needsRestart = true;
    const BlockSource* lastRegion = nullptr;
    int lastVersion = 0;
    BlockPos scanCenter;
    size_t scannedColumns = 0;
    int ticksUntilCheck = 0;
};
