#pragma once

#include <Modules/Module.h>

class MidClick : public Module {
public:
    MidClick();

    void onEnable() override;
    void onTick(LocalPlayer* player) override;
    void onMousePress(MouseButton button, bool& cancel) override;

private:
    static constexpr float Range = 100.0f;
    static constexpr float HitboxMargin = 0.2f;

    static std::optional<std::string> findAimedPlayer(const LocalPlayer* player);

    std::atomic<bool> requested = false;
};
