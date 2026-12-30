#include "InventoryMove.h"

InventoryMove::InventoryMove() : Module("InventoryMove", "Lets you walk, jump and sprint while an inventory is open", Category::Movement) {
    worksOnLatest = true;
    static_assert(std::size(Bindings) == KeyCount);
    sneak = add<ToggleSetting>("Sneak", false);
}

bool InventoryMove::isDown(int key) { return key == VK_SHIFT ? MovementKeys::isShiftDown() : InputState::isKeyDown(key); }

void InventoryMove::onDisable() {
    movingInScreen = false;
    PlayerTick::post([this](LocalPlayer* player) {
        if (!isEnabled()) release(player);
    });
}

void InventoryMove::release(LocalPlayer* player) {
    movingInScreen = false;
    MoveInput* input = MoveInput::of(player);
    for (size_t index = 0; index < KeyCount; ++index) {
        if (held[index] && input) input->hold(Bindings[index].action, false);
        held[index] = false;
    }
}

void InventoryMove::onTick(LocalPlayer* player) {
    MoveInput* input = MoveInput::of(player);
    ClientInstance* clientInstance = Client::getClientInstance();
    if (!input || !clientInstance || ClickGuiScreen::isOpen() || Freecam::isActive()) {
        release(player);
        return;
    }
    const bool isPlaying = clientInstance->isPlaying();
    const bool screenOpen = !isPlaying && player->hasContainerOpen();
    const uint64_t now = GetTickCount64();
    if (screenOpen) lastScreenTime = now;
    const bool keepsHolding = isPlaying || now - lastScreenTime < ScreenCloseMilliseconds;
    movingInScreen = screenOpen;
    for (size_t index = 0; index < KeyCount; ++index) {
        const Binding& binding = Bindings[index];
        const bool startsInScreen = screenOpen && (binding.action != MoveKey::Sneak || (sneak->value && !Fly::cancelsSneak()));
        const bool pressed = (startsInScreen || (keepsHolding && held[index])) && isDown(binding.key);
        if (pressed || held[index]) input->hold(binding.action, pressed);
        held[index] = pressed;
    }
}
