#include "Freecam.h"

Freecam::Freecam() : Module("Freecam", "Flies the camera around while you stay where you are", Category::Misc) {
    worksOnLatest = true;
    horizontalSpeed = add<SliderSetting>("Horizontal Speed", 20.0f, 1.0f, 100.0f, 1.0f);
    verticalSpeed = add<SliderSetting>("Vertical Speed", 15.0f, 1.0f, 100.0f, 1.0f);
    instance = this;
}

Quaternion Freecam::orientationFrom(float yaw, float pitch) {
    const float yawSine = std::sin(yaw * 0.5f);
    const float yawCosine = std::cos(yaw * 0.5f);
    const float pitchSine = std::sin(pitch * 0.5f);
    const float pitchCosine = std::cos(pitch * 0.5f);
    return { pitchSine * yawCosine, yawSine * pitchCosine, -yawSine * pitchSine, yawCosine * pitchCosine };
}

bool Freecam::isActive() { return supported && instance && instance->isEnabled() && Client::getLocalPlayer(); }

bool Freecam::usesKey(int key) {
    const bool moves = key == 'W' || key == 'A' || key == 'S' || key == 'D' || key == VK_SPACE || MovementKeys::isShift(key);
    return moves && isActive();
}

void Freecam::onEnable() {
    {
        std::lock_guard lock(mutex);
        started = false;
        lookSource = nullptr;
    }
    InputHooks::releaseHeldInput();
}

void Freecam::onDisable() {
    std::lock_guard lock(mutex);
    started = false;
}

void Freecam::turnCamera(const void* source, float pitchDegrees, float yawDegrees) {
    std::lock_guard lock(instance->mutex);
    if (!instance->lookSource) instance->lookSource = source;
    if (!instance->started || source != instance->lookSource) return;
    instance->yaw = Angle::wrapRadians(instance->yaw - yawDegrees * Angle::ToRadians);
    instance->pitch = std::clamp(instance->pitch + pitchDegrees * Angle::ToRadians, -SteepestPitch, SteepestPitch);
}

void Freecam::moveCamera(CameraComponent& camera) {
    const LocalPlayer* player = Client::getLocalPlayer();
    if (!player) return;
    std::lock_guard lock(instance->mutex);
    if (!instance->started || instance->trackedPlayer != player) instance->startFrom(camera, player);
    const Clock::time_point now = Clock::now();
    const float seconds = std::min(std::chrono::duration<float>(now - instance->lastFrame).count(), LongestFrame);
    instance->lastFrame = now;
    instance->lookSource = nullptr;
    instance->position = instance->position + instance->step(seconds);
    camera.orientation() = orientationFrom(instance->yaw, instance->pitch);
    camera.position() = instance->position;
    camera.effectTransform() = Identity;
}

std::optional<FreecamView> Freecam::view() {
    if (!isActive()) return std::nullopt;
    std::lock_guard lock(instance->mutex);
    if (!instance->started) return std::nullopt;
    const float pitchDegrees = -instance->pitch * Angle::ToDegrees;
    const float yawDegrees = instance->playerYaw();
    return FreecamView{ instance->position, Angle::lookDirection(pitchDegrees, yawDegrees), pitchDegrees, yawDegrees };
}

void Freecam::holdRotation(float* rotation) {
    LocalPlayer* player = Client::getLocalPlayer();
    if (!isActive() || !player) return;
    std::lock_guard lock(instance->mutex);
    if (!instance->started || instance->trackedPlayer != player) return;
    rotation[0] = instance->heldRotation.x;
    rotation[1] = instance->heldRotation.y;
    player->snapHeadYaw(instance->heldRotation.y);
}

float Freecam::playerYaw() const { return Angle::wrapDegrees(180.0f - yaw * Angle::ToDegrees); }

void Freecam::startFrom(CameraComponent& camera, const LocalPlayer* player) {
    const Quaternion& orientation = camera.orientation();
    heldRotation = { player->getPitch(), player->getYaw() };
    position = camera.position();
    yaw = Angle::wrapRadians(2.0f * std::atan2(orientation.y, orientation.w));
    pitch = std::clamp(Angle::wrapRadians(2.0f * std::atan2(orientation.x, orientation.w)), -SteepestPitch, SteepestPitch);
    trackedPlayer = player;
    lastFrame = Clock::now();
    started = true;
}

Vec3 Freecam::step(float seconds) const {
    ClientInstance* clientInstance = Client::getClientInstance();
    if (!clientInstance || !clientInstance->isPlaying()) return {};
    const MovementKeys keys = MovementKeys::readHeld();
    const Vec3 rise{ 0.0f, keys.up * verticalSpeed->value * seconds, 0.0f };
    return keys.direction(playerYaw()) * (horizontalSpeed->value * seconds) + rise;
}
