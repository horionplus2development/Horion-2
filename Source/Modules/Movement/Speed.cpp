#include "Speed.h"

Speed::Speed() : Module("Speed", "Raises your vanilla movement speed", Category::Movement) {
    worksOnLatest = true;
    multiplier = add<SliderSetting>("Multiplier", 1.5f, 1.0f, 8.0f, 0.1f);
}

void Speed::onDisable() {
    PlayerTick::post([this](LocalPlayer* player) {
        if (isEnabled()) return;
        float* speed = player->getMovementSpeed();
        if (speed && *speed == changedSpeed) *speed = normalSpeed;
        changedSpeed = -1.0f;
    });
}

void Speed::onTick(LocalPlayer* player) {
    setStatus(multiplier->valueText());
    float* speed = player->getMovementSpeed();
    if (!speed) return;
    if (*speed != changedSpeed) normalSpeed = *speed;
    changedSpeed = normalSpeed * multiplier->value;
    *speed = changedSpeed;
}
