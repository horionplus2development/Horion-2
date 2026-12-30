#include "Jetpack.h"

Jetpack::Jetpack() : Module("Jetpack", "Flies you in the direction you are looking", Category::Movement) {
    worksOnLatest = true;
    horizontalSpeed = add<SliderSetting>("Horizontal Speed", 1.0f, 0.1f, 5.0f, 0.1f);
    verticalSpeed = add<SliderSetting>("Vertical Speed", 1.0f, 0.1f, 5.0f, 0.1f);
    hold = add<ToggleSetting>("Hold", false);
}

void Jetpack::onDisable() {
    PlayerTick::post([](LocalPlayer* player) { player->setVelocity({}); });
}

void Jetpack::onTick(LocalPlayer* player) {
    if (hold->value && getKeybind() && !InputState::isKeyDown(getKeybind())) {
        setEnabled(false);
        return;
    }
    ClientInstance* clientInstance = Client::getClientInstance();
    const bool isPlaying = clientInstance && clientInstance->isPlaying();
    const Vec3 direction = isPlaying ? player->getLookDirection() : Vec3{};
    player->setVelocity({ direction.x * horizontalSpeed->value, direction.y * verticalSpeed->value, direction.z * horizontalSpeed->value });
    setStatus(horizontalSpeed->valueText());
}
