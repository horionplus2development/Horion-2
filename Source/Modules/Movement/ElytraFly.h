#pragma once

#include <Modules/Module.h>

class ElytraFly : public Module {
public:
    enum class GlideOverride { None, ForceOn, ForceOff };

    ElytraFly();

    void onEnable() override;
    void onDisable() override;
    void onTick(LocalPlayer* player) override;
    void onSendPacket(Packet& packet, bool& cancel) override;

    static GlideOverride getGlideOverride();
    static bool takeStartRequest() { return startRequested.exchange(false); }
    static bool takeStopRequest() { return stopRequested.exchange(false); }
    static bool usesKey(int key);

private:
    enum Mode { Control, Boost, PacketGlide, Bounce, Vanilla };
    static constexpr int ChestSlot = 1;
    static constexpr int NoElytra = -1;
    static constexpr int BrokenDurability = 1;
    static constexpr int EquipDelay = 10;
    static constexpr float JumpVelocity = 0.42f;
    static constexpr float DynamicSpeed = 1.0f;
    static constexpr float AntiKickReach = 1.0f;
    static constexpr float AntiKickStep = 0.5f;
    static constexpr std::string_view ElytraName = "elytra";
    static constexpr std::string_view FireworkName = "firework_rocket";
    static constexpr InputFlag VerticalFlags[] = { InputFlag::Ascend, InputFlag::Descend, InputFlag::NorthJump, InputFlag::JumpDown, InputFlag::Jumping,
        InputFlag::Sneaking, InputFlag::SneakDown, InputFlag::WantUp, InputFlag::WantDown, InputFlag::WantDownSlow, InputFlag::WantUpSlow, InputFlag::SneakToggleDown,
        InputFlag::PersistSneak, InputFlag::StartSneaking, InputFlag::StartJumping };

    static int durabilityOf(const ItemStack* stack);
    static bool useHotbarItem(LocalPlayer* player, int slot);
    static bool canShiftBy(LocalPlayer* player, float offset);
    static float approach(float current, float target, float blend) { return current + (target - current) * blend; }

    void resetState();
    bool isUsable(int durability) const;
    bool usesDirectControl() const { return mode->selected == Control || mode->selected == PacketGlide; }
    bool forcesGlide() const { return mode->selected == Bounce || mode->selected == PacketGlide; }
    bool isFlying(LocalPlayer* player) const { return forcedGlide || player->isGliding(); }
    bool equipElytra(LocalPlayer* player);
    bool useFirework(LocalPlayer* player);
    void startGliding();
    void stopGliding(LocalPlayer* player);
    void launch(LocalPlayer* player);
    void fly(LocalPlayer* player);
    void flyWithControl(LocalPlayer* player) const;
    void flyWithBoost(LocalPlayer* player) const;
    void showStatus(const std::string& detail);
    float nextAntiKickOffset(LocalPlayer* player);

    ModeSetting* mode;
    SliderSetting* horizontalSpeed;
    SliderSetting* verticalSpeed;
    SliderSetting* fallSpeed;
    SliderSetting* acceleration;
    ToggleSetting* dynamic;
    ToggleSetting* stopWithoutInput;
    ToggleSetting* antiKick;
    SliderSetting* boostAmount;
    SliderSetting* maxSpeed;
    SliderSetting* bouncePitch;
    ToggleSetting* lockPitch;
    SliderSetting* pitch;
    ToggleSetting* autoLaunch;
    ToggleSetting* launchFirework;
    ToggleSetting* autoFirework;
    SliderSetting* fireworkDelay;
    SliderSetting* fireworkSpeed;
    SliderSetting* minDurability;
    ToggleSetting* autoEquip;
    ToggleSetting* disableOnLow;
    ToggleSetting* stopInLiquid;

    LocalPlayer* lastPlayer = nullptr;
    std::atomic<bool> forcedGlide = false;
    bool pendingStart = false;
    bool pendingStop = false;
    bool fireworkPending = false;
    int ticksSinceFirework = 0;
    int equipTicks = 0;
    float antiKickDirection = -1.0f;
    float antiKickOffset = 0.0f;

    static inline const ElytraFly* instance = nullptr;
    static inline std::atomic<bool> startRequested = false;
    static inline std::atomic<bool> stopRequested = false;
    static inline std::atomic<bool> takesVerticalKeys = false;
};
