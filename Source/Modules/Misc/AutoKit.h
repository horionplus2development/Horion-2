#pragma once

#include <Modules/Module.h>

class AutoKit : public Module {
public:
    AutoKit();

    void onEnable() override;
    void onDisable() override;
    void onTick(LocalPlayer* player) override;

private:
    using ItemCounts = std::map<std::pair<std::string, int>, int>;
    static constexpr int TypingTicks = 40;
    static constexpr int ArrivalTicks = 40;
    static constexpr int SettleTicks = 5;

    static ItemCounts countItems(const LocalPlayer* player);
    static bool hasMore(const ItemCounts& counts, const ItemCounts& others);
    static bool isFull(const LocalPlayer* player);

    void forgetKit();
    void watchArrival(const ItemCounts& carried);
    bool isKitted(const LocalPlayer* player, const ItemCounts& carried) const;

    TextSetting* kitName;
    SliderSetting* delay;

    std::string lastName;
    ItemCounts beforeKit;
    ItemCounts fullKit;
    int ticksUntilKit = 0;
    int watchTicks = 0;
    bool hasSent = false;
    bool isArriving = false;
};
