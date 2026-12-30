#include "Velocity.h"

Velocity::Velocity() : Module("Velocity", "Reduces the knockback you take", Category::Movement) {
    worksOnLatest = true;
    horizontal = add<SliderSetting>("Horizontal", 0.0f, 0.0f, 100.0f, 1.0f);
    vertical = add<SliderSetting>("Vertical", 0.0f, 0.0f, 100.0f, 1.0f);
}

void Velocity::onUpdate(LocalPlayer*) { setStatus(std::format("{}% {}%", horizontal->valueText(), vertical->valueText())); }

void Velocity::onKnockback(LocalPlayer* player, Vec3& motion) {
    const Vec3 current = player->getVelocity();
    motion.x = std::lerp(current.x, motion.x, horizontal->value / 100.0f);
    motion.y = std::lerp(current.y, motion.y, vertical->value / 100.0f);
    motion.z = std::lerp(current.z, motion.z, horizontal->value / 100.0f);
}
