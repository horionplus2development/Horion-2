#include "ItemPhysics.h"

ItemPhysics::ItemPhysics() : Module("ItemPhysics", "Dropped items tumble through the air and lie flat on the ground", Category::Render) {
    worksOnLatest = true;
    itemScale = add<SliderSetting>("Scale", 1.0f, 0.1f, 4.0f, 0.1f);
    spinSpeed = add<SliderSetting>("Spin Speed", 1.0f, 0.0f, 5.0f, 0.1f);
}

float ItemPhysics::flatPitch(float pitch, bool isSprite) {
    if (isSprite) return std::round((pitch - QuarterTurn) / HalfTurn) * HalfTurn + QuarterTurn;
    return std::round(pitch / QuarterTurn) * QuarterTurn;
}

ItemPhysics::Motion& ItemPhysics::motionOf(uint64_t id, Clock::time_point now) {
    if (motions.size() > MostRemembered) std::erase_if(motions, [now](const auto& entry) { return secondsBetween(entry.second.updated, now) > ForgetSeconds; });
    const auto [entry, isNew] = motions.try_emplace(id);
    if (isNew) entry->second = { QuarterTurn, std::fmod(static_cast<float>(id % 1024) * GoldenAngle, FullTurn), now, 0.0f, QuarterTurn };
    return entry->second;
}

bool ItemPhysics::isLying(const Actor* actor) { return actor->isResting() || actor->getPosition().distanceTo(actor->getPreviousPosition()) < SlowestFlight; }

void ItemPhysics::settle(Motion& motion, float seconds) {
    const float offset = motion.pitch - motion.restingPitch;
    const float change = (motion.speed + SettleRate * offset) * seconds;
    const float decay = std::exp(-SettleRate * seconds);
    motion.pitch = motion.restingPitch + (offset + change) * decay;
    motion.speed = (motion.speed - SettleRate * change) * decay;
}

void ItemPhysics::update(Motion& motion, const Actor* actor, bool isSprite, Clock::time_point now) const {
    const float seconds = std::min(secondsBetween(motion.updated, now), LongestStep);
    motion.updated = now;
    motion.airSeconds = std::clamp(motion.airSeconds + (isLying(actor) ? -RestWeight * seconds : seconds), 0.0f, SecondsToFly);
    if (!motion.isFlying && motion.airSeconds >= SecondsToFly) motion.isFlying = true;
    if (motion.isFlying && motion.airSeconds <= 0.0f) {
        motion.isFlying = false;
        motion.restingPitch = flatPitch(motion.pitch + motion.speed / SettleRate, isSprite);
    }
    motion.landed += ((motion.isFlying ? 0.0f : 1.0f) - motion.landed) * approach(LandRate, seconds);
    if (!motion.isFlying) {
        settle(motion, seconds);
        return;
    }
    const float slowdown = actor->isInLiquid() ? LiquidSlowdown : 1.0f;
    motion.speed += (FullTurn * spinSpeed->value * slowdown - motion.speed) * approach(SpinUpRate, seconds);
    motion.pitch = std::fmod(motion.pitch + motion.speed * seconds, FullTurn);
}

void ItemPhysics::apply(Matrix4& matrix, const Actor* actor, const ItemStack* stack, float scale) {
    const std::optional<BoundingBox> box = actor->getBoundingBox();
    const float ground = box ? box->lower.y - actor->getPosition().y : 0.0f;
    const bool isSprite = scale == SpriteScale;
    const Clock::time_point now = Clock::now();
    Motion& motion = motionOf(actor->getRuntimeId(), now);
    update(motion, actor, isSprite, now);
    const float halfHeight = isSprite ? SpriteMiddle * SpritePixel : 0.5f;
    const float halfDepth = isSprite ? 0.5f * SpritePixel : 0.5f;
    const float angle = motion.pitch * Matrix4::Pi / HalfTurn;
    const float touching = std::abs(std::cos(angle)) * halfHeight + std::abs(std::sin(angle)) * halfDepth;
    const float lift = std::lerp(halfHeight, touching, motion.landed);
    const float size = scale * itemScale->value;
    matrix.translate({ 0.0f, ground + lift * size, 0.0f });
    matrix.rotateY(motion.yaw);
    matrix.rotateX(motion.pitch);
    matrix.scale(size);
    if (!isSprite) return;
    const bool isBlock = stack->getItem() && stack->getItem()->isBlock();
    matrix.translate({ 0.0f, -(isBlock ? BlockSpriteMiddle : SpriteMiddle) * SpritePixel, halfDepth });
}
