#include "AutoSneak.h"

AutoSneak::AutoSneak() : Module("AutoSneak", "Sneaks for you, Silent only sneaks for the server", Category::Movement) {
    worksOnLatest = true;
    instance = this;
    mode = add<ModeSetting>("Mode", std::vector<std::string>{ "Silent", "Normal" }, Silent);
}

void AutoSneak::holdSneak(LocalPlayer* player, bool held) {
    if (MoveInput* input = MoveInput::of(player)) input->hold(MoveKey::Sneak, held);
}

void AutoSneak::onEnable() { ticksUntilStart = 0; }

void AutoSneak::onDisable() {
    const bool wasHolding = holding.exchange(false);
    PlayerTick::post([this, wasHolding](LocalPlayer* player) {
        if (isEnabled()) return;
        holdSneak(player, !wasHolding);
        if (!wasHolding) PlayerTick::post([](LocalPlayer* player) { holdSneak(player, false); });
    });
}

void AutoSneak::onTick(LocalPlayer* player) {
    setStatus(mode->current());
    if (mode->selected == Normal) {
        holding = !Fly::cancelsSneak();
        if (holding) holdSneak(player, true);
        return;
    }
    if (holding.exchange(false)) holdSneak(player, false);
}

void AutoSneak::onSendPacket(Packet& packet, bool&) {
    auto* input = mode->selected == Silent ? packet.as<PlayerAuthInputPacket>() : nullptr;
    if (!input) return;
    const bool starts = ticksUntilStart <= 0;
    ticksUntilStart = starts ? RepeatTicks : ticksUntilStart - 1;
    input->setFlag(InputFlag::Sneaking, true);
    input->setFlag(InputFlag::SneakDown, true);
    input->setFlag(InputFlag::StartSneaking, starts);
    input->setFlag(InputFlag::StopSneaking, false);
}
