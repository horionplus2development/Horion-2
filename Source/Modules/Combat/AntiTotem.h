#pragma once

#include <Modules/Module.h>

class AntiTotem : public Module {
public:
    AntiTotem();

    void onDisable() override;
    void onTotemPop(Actor* actor) override;
    void onTick(LocalPlayer* player) override;
    void onAttack(LocalPlayer* player, HeldSlot& held) override;
    void onSendPacket(Packet& packet, bool& cancel) override;

    bool isRushing() const { return isEnabled() && ticksLeft > 0; }
    bool usesCrystals() const { return rushesCrystals->value; }
    int getCrystals() const { return static_cast<int>(crystals->value); }

private:
    Actor* findVictim(const LocalPlayer* player) const;
    bool isInReach(const LocalPlayer* player, const Actor* actor) const;
    void hit(LocalPlayer* player, HeldSlot& held, const Actor* actor) const;
    void stop();

    SliderSetting* duration;
    SliderSetting* hits;
    SliderSetting* range;
    ToggleSetting* rushesCrystals;
    SliderSetting* crystals;

    std::atomic<int> ticksLeft = 0;
    uint64_t victimId = 0;
    std::optional<Rotation> aim;
};
