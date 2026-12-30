#pragma once

#include <Modules/Module.h>

class PacketMine : public Module {
public:
    PacketMine();

    void onEnable() override;
    void onDisable() override;
    void onTick(LocalPlayer* player) override;
    void onRenderWorld() override;
    void onSendPacket(Packet& packet, bool& cancel) override;
    void onInputSent(LocalPlayer* player) override;
    void onStartMining(GameMode& gameMode, const BlockPos& position, uint8_t face, bool& cancel) override;
    void onStopMining(const BlockPos& position, bool& cancel) override;
    void onInteract(CombatPause::Phase phase) override;

    std::optional<BlockPos> getTarget() const;
    std::optional<int> getTicksLeft() const;
    bool canMine(LocalPlayer* player, const BlockPos& position) const;
    void pauseCombat(int ticks) const;

private:
    static constexpr int RestartDelayTicks = 3;
    static constexpr int SwitchDelayTicks = 1;
    static constexpr int ConfirmTicks = 2;
    static constexpr int MaxRetries = 4;
    static constexpr int BurstCount = 3;
    static constexpr int WatchdogTicks = 32;
    static constexpr int WatchdogAfterRetriesTicks = 18;
    static constexpr int WatchdogRepeatTicks = 12;
    static constexpr int KeepAliveCount = 3;
    static constexpr int CombatPauseTicks = 3;
    static constexpr int UnknownSlot = -1;
    static constexpr uint8_t HighestFace = 5;
    static constexpr float NearlyBroken = 0.9f;
    static constexpr float GrowSpeed = 10.0f;
    static constexpr float SmallestShownProgress = 0.01f;

    static const Block* blockAt(const BlockPos& position);
    static float speedFactor(std::string_view blockName);
    static bool breaksInstantly(const Block* block);
    static bool isEating(LocalPlayer* player);
    static void setDestroyProgress(LocalPlayer* player, float amount);
    static void sendStopMining(const BlockPos& position);

    struct Target {
        BlockPos position;
        uint8_t face = 0;
    };

    struct PendingTarget {
        Target target;
        int ticks = 0;
        bool restarts = false;
    };

    struct Progress {
        bool active = false;
        BlockPos position;
        float amount = 0.0f;
        int restarts = 0;
    };

    struct Tool {
        int slot = 0;
        float rate = 0.0f;
    };

    void reset();
    void begin(LocalPlayer* player, const Target& wanted);
    void mine(LocalPlayer* player);
    void finish(LocalPlayer* player);
    void confirmBreak(LocalPlayer* player);
    void breakBlock(LocalPlayer* player, int times);
    void breakRepeatedly(LocalPlayer* player, int times);
    void awaitConfirmation();
    void onBroken();
    void pauseAfterBreak(const BlockPos& position) const;
    void interrupt();
    bool stopsOn(CombatPause::Phase phase) const;
    bool pauseWhileEating(LocalPlayer* player);
    bool advancePending(LocalPlayer* player);
    void restartLater(const Target& restarted);
    void publishProgress(LocalPlayer* player);

    bool isTargetGone() const;
    Tool chooseTool(LocalPlayer* player) const;
    void showToolToServer(LocalPlayer* player, int slot);
    void showHandToServer(LocalPlayer* player);
    bool hidesHand() const { return target || pending || breakSlot != UnknownSlot; }

    SliderSetting* speed;
    SliderSetting* range;
    ToggleSetting* eatStop;
    ToggleSetting* placeStop;
    ToggleSetting* breakStop;
    ToggleSetting* attackStop;
    ColorSetting* startColor;
    ColorSetting* endColor;
    SliderSetting* fill;

    std::optional<Target> target;
    std::optional<PendingTarget> pending;
    std::optional<Target> heldWhileEating;
    uint32_t targetRuntimeId = 0;
    float progress = 0.0f;
    float progressPerTick = 0.0f;
    bool eating = false;
    bool dormant = false;
    bool stoppingOldTarget = false;
    bool awaitingBreak = false;
    int confirmTicks = 0;
    int retries = 0;
    int watchdogTicks = 0;
    int serverSlot = UnknownSlot;
    int toolSlot = UnknownSlot;
    int breakSlot = UnknownSlot;
    int startSlot = UnknownSlot;
    bool handHidden = false;
    std::atomic<bool> usedItem = false;
    int restarts = 0;

    Shared<Progress> published;
    Progress shown;
    std::chrono::steady_clock::time_point shownAt;
};
