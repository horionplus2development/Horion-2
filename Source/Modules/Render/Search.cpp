#include "Search.h"

Search::Search() : Module("Search", "Highlights the blocks on your .search list through walls", Category::Render) {
    worksOnLatest = true;
    radius = add<SliderSetting>("Radius", 64.0f, 24.0f, 256.0f, 8.0f);
    tracers = add<ToggleSetting>("Tracers", true);
    fill = add<SliderSetting>("Fill", 0.2f, 0.0f, 1.0f, 0.05f);
    tracerOpacity = add<SliderSetting>("Tracer Opacity", 1.0f, 0.0f, 1.0f, 0.05f);
    tracerOpacity->showWhen([this] { return tracers->value.load(); });
    blocks = add<ListSetting>("Blocks", std::vector<std::string>{ "chest", "ender_chest", "shulker_box", "barrel", "hopper", "furnace", "blast_furnace", "smoker" });
}

void Search::onEnable() { needsRestart = true; }

void Search::onDisable() {
    visible.set({});
    std::lock_guard lock(foundMutex);
    found.clear();
}

void Search::onTick(LocalPlayer* player) {
    ClientInstance* clientInstance = Client::getClientInstance();
    BlockSource* region = clientInstance ? clientInstance->getRegion() : nullptr;
    if (!region) return;
    BlockHooks::install(region, this);
    const bool changed = region != lastRegion || blocks->getVersion() != lastVersion;
    if (needsRestart.exchange(false) || changed) restart(region, player->getPosition());
    scan(region);
    updateVisible(player->getPosition());
    if (isDue(ticksUntilCheck)) {
        ticksUntilCheck = CheckTicks;
        removeBroken(region);
    }
}

void Search::onRenderWorld() {
    for (const FoundBlock& block : visible.get()) {
        Color inside = block.color;
        inside.alpha = fill->value;
        WorldBox::draw(block.center, { 1.0f, 1.0f, 1.0f }, inside, block.color);
        if (!tracers->value) continue;
        Color line = block.color;
        line.alpha = tracerOpacity->value;
        WorldBox::drawTracer(block.center, line, 1.0f);
    }
}

void Search::observe(const BlockPos& position, const Block& block) {
    const auto type = reinterpret_cast<uintptr_t>(block.getLegacy());
    if (!isEnabled() || !type) return;
    std::atomic<uintptr_t>& checked = checkedTypes[(type * HashFactor) >> (64 - CheckIndexBits)];
    if (checked.load(std::memory_order_relaxed) == type) return;
    std::lock_guard lock(foundMutex);
    const std::optional<Color> color = match(block.getName());
    checked.store(color ? type | MatchBit : type, std::memory_order_relaxed);
    if (color) found.insert_or_assign(Key{ position.x, position.y, position.z }, *color);
}

std::vector<Search::Column> Search::columnsByDistance() {
    std::vector<Column> columns;
    for (int x = -ScanRadius; x <= ScanRadius; ++x) {
        for (int z = -ScanRadius; z <= ScanRadius; ++z) columns.push_back({ x, z });
    }
    std::sort(columns.begin(), columns.end(),
        [](const Column& first, const Column& second) { return first.x * first.x + first.z * first.z < second.x * second.x + second.z * second.z; });
    return columns;
}

Color Search::colorOf(std::string_view name) {
    const auto known = std::find_if(std::begin(BlockColors), std::end(BlockColors), [name](const NamedColor& named) { return named.name == name; });
    return known != std::end(BlockColors) ? known->color : Color{};
}

std::optional<Color> Search::match(std::string_view blockName) const {
    const std::string_view plainName = blockName.starts_with(LitPrefix) ? blockName.substr(LitPrefix.size()) : blockName;
    for (const std::string& wanted : blocks->getAll()) {
        if (blockName == wanted || plainName == wanted || (wanted == ShulkerName && blockName.ends_with(ShulkerName))) return colorOf(plainName);
    }
    return std::nullopt;
}

void Search::restart(BlockSource* region, const Vec3& position) {
    lastRegion = region;
    lastVersion = blocks->getVersion();
    scanCenter = BlockPos::containing(position);
    scannedColumns = 0;
    std::lock_guard lock(foundMutex);
    found.clear();
    for (std::atomic<uintptr_t>& checked : checkedTypes) checked.store(0, std::memory_order_relaxed);
}

void Search::scan(BlockSource* region) {
    const size_t end = std::min(scannedColumns + ColumnsPerTick, columns.size());
    for (; scannedColumns < end; ++scannedColumns) {
        const Column& column = columns[scannedColumns];
        for (int y = -VerticalRange; y <= VerticalRange; ++y) region->getBlock(scanCenter.offset(column.x, y, column.z));
    }
}

void Search::removeBroken(BlockSource* region) {
    for (const FoundBlock& block : visible.get()) {
        const BlockPos position = BlockPos::containing(block.center);
        const Block* current = region->getBlock(position);
        std::lock_guard lock(foundMutex);
        if (!current || !match(current->getName())) found.erase(Key{ position.x, position.y, position.z });
    }
}

void Search::updateVisible(const Vec3& position) {
    std::vector<FoundBlock> nearby;
    const float range = radius->value;
    {
        std::lock_guard lock(foundMutex);
        for (const auto& [key, color] : found) {
            const Vec3 center = BlockPos{ std::get<0>(key), std::get<1>(key), std::get<2>(key) }.center();
            const Vec3 away = center - position;
            if (std::abs(away.x) <= range && std::abs(away.z) <= range && std::abs(away.y) <= VerticalRange) nearby.push_back({ center, color });
        }
    }
    visible.set(std::move(nearby));
}
