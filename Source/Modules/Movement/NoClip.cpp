#include "NoClip.h"

NoClip::NoClip() : Module("NoClip", "Flies you straight through blocks", Category::Movement) {
    worksOnLatest = true;
    horizontalSpeed = add<SliderSetting>("Horizontal Speed", 0.5f, 0.05f, 5.0f, 0.05f);
    verticalSpeed = add<SliderSetting>("Vertical Speed", 0.5f, 0.05f, 5.0f, 0.05f);
}

void NoClip::onEnable() { restarted = true; }

void NoClip::onDisable() {
    PlayerTick::post([this](LocalPlayer* player) {
        if (isEnabled()) return;
        player->setVelocity({});
        if (Abilities* abilities = Abilities::of(player)) {
            for (const Ability ability : granted) abilities->set(ability, false);
        }
        granted.clear();
    });
}

void NoClip::onTick(LocalPlayer* player) {
    if (Abilities* abilities = Abilities::of(player)) {
        for (const Ability ability : SpectatorAbilities) {
            if (abilities->grant(ability) && std::find(granted.begin(), granted.end(), ability) == granted.end()) granted.push_back(ability);
        }
    }
    const Vec3 position = player->getPosition();
    if (restarted.exchange(false) || !anchor || anchor->distanceTo(position) > TeleportDistance) anchor = position;
    const MovementKeys keys = MovementKeys::read();
    const Vec3 rise{ 0.0f, keys.up * verticalSpeed->value, 0.0f };
    anchor = *anchor + keys.direction(player->getYaw()) * horizontalSpeed->value + rise;
    player->setVelocity({});
    player->slideBy(*anchor - position);
    setStatus(horizontalSpeed->valueText());
}
