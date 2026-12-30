#pragma once

#include <Modules/Module.h>

class BreakIndicators : public Module {
public:
    BreakIndicators();

    void onDisable() override;
    void onTick(LocalPlayer* player) override;
    void onReceivePacket(Packet& packet, bool& cancel) override;
    void onFrameEnd(LocalPlayer* player) override;
    void onRenderWorld() override;
    void onRender() override;

private:
    using Clock = std::chrono::steady_clock;
    static constexpr float FullCrack = 65535.0f;
    static constexpr float TicksPerSecond = 20.0f;
    static constexpr float LongestReach = 10.0f;
    static constexpr float SlowestTool = 2.0f;
    static constexpr float FinishedSeconds = 5.0f;
    static constexpr float TextPerBlock = 0.2f;
    static constexpr float SmallestText = 10.0f;
    static constexpr ImU32 White = IM_COL32(255, 255, 255, 255);

    struct BreakingBlock {
        BlockPos position;
        uint64_t playerId;
        std::string playerName;
        Clock::time_point started;
        float seconds;
    };

    struct Label {
        ImVec2 center;
        float height;
        std::string name;
        std::string progress;
    };

    static float secondsSince(Clock::time_point time) { return std::chrono::duration<float>(Clock::now() - time).count(); }
    static Actor* findBreaker(const LocalPlayer* player, const BlockPos& position);
    static bool holdsTool(Actor* actor, const Block* block);
    static void drawLine(const Painter& painter, const std::string& text, const ImVec2& center, float top, float height);

    void forgetMissingPlayers(const LocalPlayer* player);
    void forget(const BlockPos& position);

    ColorSetting* color;
    SliderSetting* fill;
    SliderSetting* textScale;

    std::vector<BreakingBlock> breakingBlocks;
    Shared<std::vector<Label>> labels;
};
