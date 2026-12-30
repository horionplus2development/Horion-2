#pragma once

#include <Modules/Module.h>

class AutoTotem : public Module {
public:
    AutoTotem();

    void onEnable() override;
    void onPriorityTick(LocalPlayer* player) override;
    void onReceivePacket(Packet& packet, bool& cancel) override;

private:
    static constexpr std::string_view TotemName = "totem_of_undying";
    static constexpr int RetryTicks = 3;
    static constexpr int ReplyTicks = 40;
    static constexpr int PopTicks = 20;
    static constexpr int DangerTicks = 60;
    static constexpr int PopMoves = 3;
    static constexpr int SettleTicks = 3;
    enum Mode { Normal, SpoofedInventory };

    static bool isTotem(const ItemStack* stack);
    static std::vector<int> findTotems(const PlayerInventory& inventory);
    static std::vector<int> findEmptySlots(const PlayerInventory& inventory);
    static bool canPrepare();
    static void sendTotem(LocalPlayer* player, int slot, int spareSlot, int alreadyUsed);

    void moveTotems(LocalPlayer* player, int moves);
    void sendTotems(LocalPlayer* player, const std::vector<int>& slots, int moves);
    void onPop(LocalPlayer* player);
    void forgetSpoofedInventories();

    ModeSetting* mode;
    SliderSetting* delay;

    int waitedTicks = 0;
    int retryTicks = 0;
    int busyTicks = 0;
    int dangerTicks = 0;
    size_t sentTotems = 0;
    int replyTicks = 0;
    int unansweredOpens = 0;
    std::set<int8_t> spoofedContainers;
};
