#include "Glide.h"

Glide::Glide() : Module("Glide", "Controls how fast you rise and fall without touching your walking speed", Category::Movement) {
    worksOnLatest = true;
    upSpeed = add<SliderSetting>("Up Speed", 0.4f, 0.0f, 3.0f, 0.05f);
    downSpeed = add<SliderSetting>("Down Speed", 0.4f, 0.0f, 3.0f, 0.05f);
    fallSpeed = add<SliderSetting>("Glide", 0.05f, 0.0f, 0.5f, 0.01f);
}

void Glide::onTick(LocalPlayer* player) {
    const float wanted = MovementKeys::read().up;
    if (wanted <= 0.0f && player->isOnGround()) return;
    Vec3 velocity = player->getVelocity();
    if (wanted > 0.0f)
        velocity.y = upSpeed->value;
    else
        velocity.y = wanted < 0.0f ? -downSpeed->value : -fallSpeed->value;
    player->setVelocity(velocity);
    setStatus(fallSpeed->valueText());
}
