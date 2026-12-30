#pragma once

#include <Modules/Module.h>

class InventoryMove : public Module {
public:
    InventoryMove();

    static bool isMovingInScreen() { return movingInScreen; }

    void onDisable() override;
    void onTick(LocalPlayer* player) override;

private:
    static constexpr uint64_t ScreenCloseMilliseconds = 250;

    struct Binding {
        int key;
        MoveKey action;
    };

    static constexpr Binding Bindings[] = { { 'W', MoveKey::Forward }, { 'S', MoveKey::Backward }, { 'A', MoveKey::Left }, { 'D', MoveKey::Right },
        { VK_SPACE, MoveKey::Jump }, { VK_CONTROL, MoveKey::Sprint }, { VK_SHIFT, MoveKey::Sneak } };

    static bool isDown(int key);

    static constexpr size_t KeyCount = 7;

    void release(LocalPlayer* player);

    ToggleSetting* sneak;
    std::array<bool, KeyCount> held{};
    uint64_t lastScreenTime = 0;

    static inline std::atomic<bool> movingInScreen = false;
};
