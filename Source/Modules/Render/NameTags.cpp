#include "NameTags.h"

NameTags::NameTags() : Module("NameTags", "Shows names, armor and more above players", Category::Render) {
    worksOnLatest = true;
    armor = add<ToggleSetting>("Armor", true);
    durability = add<ToggleSetting>("Durability", true);
    itemName = add<ToggleSetting>("Item Name", false);
    invisibles = add<ToggleSetting>("Invisibles", false);
    pops = add<ToggleSetting>("Pops", true);
    burrow = add<ToggleSetting>("Burrow", true);
    sneak = add<ToggleSetting>("Sneak", true);
    id = add<ToggleSetting>("ID", false);
    scale = add<SliderSetting>("Scale", 3.0f, 1.0f, 10.0f, 0.1f);
    motion = add<ToggleSetting>("Motion", false);
    speed = add<ToggleSetting>("Speed", false);
    limitDistance = add<ToggleSetting>("Limit Distance", false);
    distance = add<SliderSetting>("Distance", 300.0f, 10.0f, 500.0f, 10.0f);
    distance->showWhen([this] { return limitDistance->value.load(); });
}

void NameTags::readItem(const ItemStack* stack, ItemReading& reading) {
    reading = {};
    if (!stack || stack->isEmpty()) return;
    reading.name.copy(stack->getName());
    reading.maxDamage = stack->getItem()->getMaxDamage();
    reading.damage = reading.maxDamage > 0 ? stack->getDamage() : 0;
}

bool NameTags::isBurrowed(BlockSource* region, const Vec3& eyes) {
    const Block* block = region ? region->getBlock(BlockPos::containing(eyes).offset(0, -1, 0)) : nullptr;
    return block && !block->isReplaceable();
}

bool NameTags::readPlayer(Actor* actor, BlockSource* region, PlayerReading& reading) {
    if (!actor->isPlayer()) return false;
    reading.nameTag.copy(actor->getNameTag());
    reading.eyes = actor->getRenderPosition();
    reading.velocity = actor->getVelocity();
    reading.runtimeId = actor->getRuntimeId();
    reading.sneaking = actor->isSneaking();
    reading.invisible = actor->isInvisible();
    reading.burrowed = isBurrowed(region, actor->getPosition());
    readItem(actor->getCarriedItem(), reading.items[0]);
    for (int slot = 0; slot < Actor::ArmorSlots; ++slot) readItem(actor->getArmor(slot), reading.items[slot + 1]);
    readItem(actor->getOffhandItem(), reading.items[5]);
    return reading.eyes.isFinite();
}

bool NameTags::readPlayerSafely(Actor* actor, BlockSource* region, PlayerReading& reading) {
    __try {
        return readPlayer(actor, region, reading);
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

void NameTags::onDisable() {
    tags.set({});
    GameThread::post([this] {
        if (!isEnabled()) items.clear();
    });
}

void NameTags::onFrameEnd(LocalPlayer* player) {
    ClientInstance* clientInstance = Client::getClientInstance();
    const CameraView camera = Camera::current();
    if (!clientInstance || !camera.valid) {
        tags.set({});
        return;
    }
    BlockSource* region = clientInstance->getRegion();
    const Vec2 size = clientInstance->getScreenSize();
    const ImVec2 screenSize(size.x, size.y);
    const bool isFreecamActive = Freecam::isActive();
    const Vec3 viewpoint = isFreecamActive ? camera.origin : player->getRenderPosition();
    std::vector<Tag> collected;
    for (Actor* actor : ActorList::collect(player)) {
        const bool isSelf = actor == player;
        PlayerReading reading;
        if ((isSelf && !isFreecamActive) || !readPlayerSafely(actor, region, reading) || (reading.invisible && !invisibles->value)) continue;
        std::string name = GameText::plainName(reading.nameTag.view());
        if (name.empty() && isSelf) name = OwnName;
        const float tagDistance = reading.eyes.distanceTo(viewpoint);
        const float farthest = limitDistance->value ? distance->value.load() : FarthestTag;
        if (name.empty() || !(tagDistance <= farthest)) continue;
        const Vec3 anchor = reading.eyes + Vec3{ 0.0f, TagLift - Actor::EyeHeight + (reading.sneaking ? SneakingOffset : StandingOffset), 0.0f };
        const Vec3 view = camera.toView(anchor);
        if (view.z < CameraView::NearestDepth) continue;
        Tag tag;
        tag.anchor = camera.toScreen(view, screenSize);
        tag.screenSize = screenSize;
        tag.distance = tagDistance;
        const float scaling = BaseScaling + scale->value / ScaleDivisor * std::max(tagDistance, CloseDistance);
        tag.unit = scaling * screenSize.y * 0.5f * camera.fieldOfView.y / std::max(view.z, ClosestDepth);
        const ImU32 color = Friends::contains(name) ? FriendColor
            : reading.burrowed && burrow->value     ? BurrowColor
            : reading.invisible                     ? InvisibleColor
            : reading.sneaking && sneak->value      ? SneakColor
                                                    : White;
        if (id->value) name += std::format(" ID: {}", reading.runtimeId);
        tag.name.push_back({ name, color });
        const int popped = TotemPops::of(reading.runtimeId);
        if (pops->value && popped > 0) tag.name.push_back({ std::format(" -{}", popped), PopColor });
        if (motion->value) {
            const Vec3 perSecond = reading.velocity * TicksPerSecond;
            tag.name.push_back({ " x: ", Gray });
            tag.name.push_back({ std::format("{:.2f}", perSecond.x), White });
            tag.name.push_back({ ", y: ", Gray });
            tag.name.push_back({ std::format("{:.2f}", perSecond.y), White });
            tag.name.push_back({ ", z: ", Gray });
            tag.name.push_back({ std::format("{:.2f}", perSecond.z), White });
        }
        if (speed->value) {
            tag.name.push_back({ std::format(" {:.1f}", reading.velocity.horizontalLength() * TicksPerSecond * KilometersPerHour), White });
            tag.name.push_back({ " km/h", Gray });
        }
        for (size_t slot = 0; slot < SlotCount; ++slot) {
            const ItemReading& item = reading.items[slot];
            Equipment& equipment = tag.equipment[slot];
            equipment.name = item.name.view();
            equipment.hasDurability = item.maxDamage > 0 && durability->value;
            if (item.maxDamage > 0) equipment.durabilityPercent = 100 * (item.maxDamage - std::clamp(item.damage, 0, item.maxDamage)) / item.maxDamage;
        }
        collected.push_back(std::move(tag));
    }
    std::sort(collected.begin(), collected.end(), [](const Tag& first, const Tag& second) { return first.distance > second.distance; });
    tags.set(std::move(collected));
}

std::vector<NameTags::Column> NameTags::layoutColumns(const Tag& tag) const {
    int count = 0;
    bool showsDurability = false;
    for (const Equipment& equipment : tag.equipment) {
        count += equipment.name.empty() ? 0 : 1;
        showsDurability |= !equipment.name.empty() && equipment.hasDurability;
    }
    std::vector<Column> columns;
    float x = -static_cast<float>(count) * ItemStep * 0.5f;
    for (size_t slot = 0; slot < SlotCount; ++slot) {
        if (tag.equipment[slot].name.empty()) continue;
        Column column{ slot, x };
        column.iconY = showsArmor() ? ArmorRowOffset : PlainRowOffset;
        const float textRow = showsArmor() ? ArmorRowOffset - ArmorRowHeight : PlainRowOffset;
        column.durabilityY = textRow * HalfScale;
        column.nameY = (showsDurability ? textRow - LineHeight : textRow) * HalfScale;
        columns.push_back(column);
        if (showsArmor() || durability->value) x += ItemStep;
    }
    return columns;
}

void NameTags::onRender() {
    const Painter painter(ImGui::GetBackgroundDrawList(), LineHeight);
    for (const Tag& tag : tags.get()) {
        if (!std::isfinite(tag.unit) || tag.unit <= 0.0f) continue;
        drawName(painter, tag);
        drawEquipment(painter, tag);
    }
}

void NameTags::drawName(const Painter& painter, const Tag& tag) const {
    const float height = LineHeight * tag.unit;
    float width = 0.0f;
    for (const Segment& segment : tag.name) width += painter.textWidth(segment.text, height);
    ImVec2 position(tag.anchor.x - width * 0.5f, tag.anchor.y - (LineHeight - 1.0f) * tag.unit);
    const ImVec2 lower(position.x - tag.unit, tag.anchor.y - height);
    const ImVec2 upper(position.x + width + tag.unit * 2.0f, tag.anchor.y + tag.unit);
    if (!tag.isVisible(lower, upper)) return;
    painter.list()->AddRectFilled(lower, upper, BoxFill);
    painter.list()->AddRect(lower, upper, BoxOutline, 0.0f, 0, std::max(1.0f, OutlineUnits * tag.unit));
    for (const Segment& segment : tag.name) {
        painter.stretchedText(position, height, segment.color, segment.text);
        position.x += painter.textWidth(segment.text, height);
    }
}

void NameTags::drawEquipment(const Painter& painter, const Tag& tag) const {
    const float height = LineHeight * HalfScale * tag.unit;
    for (const Column& column : layoutColumns(tag)) {
        const Equipment& equipment = tag.equipment[column.slot];
        const ImVec2 corner = tag.toScreen(column.x, column.durabilityY);
        if (equipment.hasDurability && tag.isVisible(corner, ImVec2(corner.x + ItemStep * tag.unit, corner.y + height))) {
            const ImU32 color = Painter::pack(Color::fromHue(static_cast<float>(equipment.durabilityPercent) / 100.0f * GreenHue));
            painter.stretchedText(corner, height, color, std::format("{}%", equipment.durabilityPercent));
        }
        if (!itemName->value || column.slot != MainHand) continue;
        const std::string title = GameText::itemTitle(equipment.name);
        const float width = painter.textWidth(title, height);
        const ImVec2 position(tag.anchor.x - width * 0.5f, tag.anchor.y + column.nameY * tag.unit);
        if (tag.isVisible(position, ImVec2(position.x + width, position.y + height))) painter.stretchedText(position, height, White, title);
    }
}

const ItemStack* NameTags::findItem(const std::string& name) {
    auto known = items.find(name);
    if (known == items.end()) {
        if (items.size() >= MostItems) return nullptr;
        known = items.emplace(name, std::make_unique<OwnedItemStack>(name)).first;
    }
    return known->second->get();
}

void NameTags::onRenderInterface(void* interfaceContext) {
    ClientInstance* clientInstance = Client::getClientInstance();
    const float guiScale = clientInstance ? clientInstance->getGuiScale() : 0.0f;
    if (!showsArmor() || !std::isfinite(guiScale) || guiScale <= 0.0f) return;
    for (const Tag& tag : tags.get()) {
        if (!std::isfinite(tag.unit) || tag.unit <= 0.0f) continue;
        const float side = ItemStep * tag.unit;
        for (const Column& column : layoutColumns(tag)) {
            const ImVec2 corner = tag.toScreen(column.x, column.iconY);
            if (!tag.isVisible(corner, ImVec2(corner.x + side, corner.y + side))) continue;
            if (const ItemStack* stack = findItem(tag.equipment[column.slot].name))
                ItemPainter::draw(interfaceContext, stack, { corner.x / guiScale, corner.y / guiScale }, side / (ItemPixels * guiScale));
        }
    }
}
