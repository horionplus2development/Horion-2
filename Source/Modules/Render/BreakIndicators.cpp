#include "BreakIndicators.h"

BreakIndicators::BreakIndicators() : Module("BreakIndicators", "Shows which blocks other players are breaking", Category::Render) {
    worksOnLatest = true;
    color = add<ColorSetting>("Color", 0.0f, 0.7f, 1.0f);
    fill = add<SliderSetting>("Fill", 0.2f, 0.0f, 1.0f, 0.05f);
    textScale = add<SliderSetting>("Text Scale", 1.0f, 0.5f, 3.0f, 0.1f);
}

void BreakIndicators::onDisable() {
    labels.set({});
    GameThread::post([this] {
        if (!isEnabled()) breakingBlocks.clear();
    });
}

void BreakIndicators::onReceivePacket(Packet& packet, bool&) {
    auto* levelEvent = packet.as<LevelEventPacket>();
    const LocalPlayer* player = Client::getLocalPlayer();
    if (!levelEvent || !player) return;
    const BlockPos position = BlockPos::containing(levelEvent->position());
    if (levelEvent->event() == LevelEvent::StopCracking) forget(position);
    if (levelEvent->event() != LevelEvent::StartCracking || MinedBlocks::isOwn(position)) return;
    Actor* breaker = findBreaker(player, position);
    if (!breaker) return;
    const uint64_t playerId = breaker->getRuntimeId();
    std::erase_if(breakingBlocks, [&](const BreakingBlock& block) { return block.position == position || block.playerId == playerId; });
    const float seconds = FullCrack / static_cast<float>(std::max(1, levelEvent->data())) / TicksPerSecond;
    breakingBlocks.push_back({ position, playerId, GameText::plainName(breaker->getNameTag()), Clock::now(), seconds });
}

void BreakIndicators::onTick(LocalPlayer* player) {
    if (!breakingBlocks.empty()) forgetMissingPlayers(player);
    ClientInstance* clientInstance = Client::getClientInstance();
    BlockSource* region = clientInstance ? clientInstance->getRegion() : nullptr;
    std::erase_if(breakingBlocks, [region](const BreakingBlock& breaking) {
        const Block* block = region ? region->getBlock(breaking.position) : nullptr;
        return !block || block->isAir() || secondsSince(breaking.started) > breaking.seconds + FinishedSeconds;
    });
    setStatus(breakingBlocks.empty() ? std::string() : std::to_string(breakingBlocks.size()));
}

void BreakIndicators::forgetMissingPlayers(const LocalPlayer* player) {
    std::set<uint64_t> present;
    for (const Actor* actor : ActorList::collect(player)) {
        if (actor->isPlayer()) present.insert(actor->getRuntimeId());
    }
    std::erase_if(breakingBlocks, [&present](const BreakingBlock& block) { return !present.contains(block.playerId); });
}

void BreakIndicators::forget(const BlockPos& position) {
    std::erase_if(breakingBlocks, [&position](const BreakingBlock& block) { return block.position == position; });
}

bool BreakIndicators::holdsTool(Actor* actor, const Block* block) {
    const ItemStack* held = actor->getCarriedItem();
    return held && held->getDestroySpeed(block) >= SlowestTool;
}

Actor* BreakIndicators::findBreaker(const LocalPlayer* player, const BlockPos& position) {
    ClientInstance* clientInstance = Client::getClientInstance();
    BlockSource* region = clientInstance ? clientInstance->getRegion() : nullptr;
    const Block* block = region ? region->getBlock(position) : nullptr;
    Actor* breaker = nullptr;
    float shortest = LongestReach;
    bool hasTool = false;
    for (Actor* actor : ActorList::collect(player)) {
        if (actor == player || !actor->isPlayer()) continue;
        const float distance = actor->getPosition().distanceTo(position.center());
        if (distance > LongestReach) continue;
        const bool holds = holdsTool(actor, block);
        if (breaker && (holds != hasTool ? hasTool : distance >= shortest)) continue;
        breaker = actor;
        shortest = distance;
        hasTool = holds;
    }
    return breaker;
}

void BreakIndicators::onFrameEnd(LocalPlayer*) {
    const CameraView camera = Camera::current();
    std::vector<Label> visible;
    for (const BreakingBlock& block : breakingBlocks) {
        const Vec3 view = camera.toView(block.position.center());
        if (!camera.valid || view.z < CameraView::NearestDepth) continue;
        const ImVec2 screen(camera.screenSize.x, camera.screenSize.y);
        const float blockHeight = screen.y * 0.5f * camera.fieldOfView.y / view.z;
        const float smallest = ScreenScale::pixelsOn(camera.screenSize, SmallestText);
        const float height = std::clamp(blockHeight * TextPerBlock, smallest, smallest * 4.0f) * textScale->value;
        const int percent = static_cast<int>(std::min(1.0f, secondsSince(block.started) / block.seconds) * 100.0f);
        visible.push_back({ camera.toScreen(view, screen), height, block.playerName, std::format("{}%", percent) });
    }
    labels.set(std::move(visible));
}

void BreakIndicators::onRenderWorld() {
    const Color outline = color->get();
    Color inside = outline;
    inside.alpha *= fill->value;
    for (const BreakingBlock& block : breakingBlocks) WorldBox::draw(block.position.center(), { 1.0f, 1.0f, 1.0f }, inside, outline);
}

void BreakIndicators::drawLine(const Painter& painter, const std::string& text, const ImVec2& center, float top, float height) {
    painter.stretchedText(ImVec2(center.x - painter.textWidth(text, height) * 0.5f, top), height, White, text);
}

void BreakIndicators::onRender() {
    const Painter painter(ImGui::GetBackgroundDrawList(), SmallestText);
    for (const Label& label : labels.get()) {
        drawLine(painter, label.name, label.center, label.center.y - label.height, label.height);
        drawLine(painter, label.progress, label.center, label.center.y, label.height);
    }
}
