#include "ToggleSneak.h"

ToggleSneak::ToggleSneak() : Module("ToggleSneak", "Press sneak once to keep sneaking and again to stop", Category::Movement) { worksOnLatest = true; }
void ToggleSneak::onEnable() { sneaking = false; }

void ToggleSneak::onDisable() {
    if (!sneaking.exchange(false)) return;
    PlayerTick::post([](LocalPlayer* player) {
        if (MoveInput* input = MoveInput::of(player)) input->hold(MoveKey::Sneak, false);
    });
}

void ToggleSneak::onTick(LocalPlayer* player) {
    const bool pressed = MovementKeys::read().up < 0.0f;
    const bool toggled = pressed && !wasPressed;
    wasPressed = pressed;
    if (Fly::cancelsSneak()) {
        sneaking = false;
        setStatus({});
        return;
    }
    if (toggled) sneaking = !sneaking;
    MoveInput* input = MoveInput::of(player);
    if (input && (sneaking || pressed)) input->hold(MoveKey::Sneak, sneaking);
    setStatus(sneaking ? "On" : "");
}
