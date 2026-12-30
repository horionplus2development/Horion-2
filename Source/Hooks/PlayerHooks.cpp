#include "PlayerHooks.h"
#include "HookManager.h"
#include <Actor/LocalPlayer.h>
#include <Core/Client.h>
#include <Memory/Scanner.h>
#include <Memory/Signatures.h>
#include <Misc/Freecam.h>
#include <Modules/ModuleManager.h>
#include <Movement/InventoryMove.h>

bool PlayerHooks::isImmobileDetour(Actor* actor) {
    if (antiImmobile->isEnabled() && LocalPlayer::isLocalPlayer(actor)) return false;
    return originalIsImmobile(actor);
}

void PlayerHooks::swingDetour(Actor* actor) {
    if (!noSwing->isEnabled() || !LocalPlayer::isLocalPlayer(actor)) originalSwing(actor);
}

bool PlayerHooks::latestSwingDetour(Actor* actor, int source, bool isOffhand) {
    if (noSwing->isEnabled() && LocalPlayer::isLocalPlayer(actor)) return false;
    return originalLatestSwing(actor, source, isOffhand);
}

int PlayerHooks::swingDurationDetour(Actor* actor, uint64_t hand) {
    const int ticks = originalSwingDuration(actor, hand);
    return swingSpeed->isEnabled() && LocalPlayer::isLocalPlayer(actor) ? swingSpeed->changeDuration(ticks) : ticks;
}

bool PlayerHooks::inputAllowedDetour(void* externalData) { return InventoryMove::isMovingInScreen() || originalInputAllowed(externalData); }

void PlayerHooks::updateRotationDetour(const void* moveInput, float* rotation) {
    if (Freecam::isActive()) {
        Freecam::holdRotation(rotation);
        return;
    }
    originalUpdateRotation(moveInput, rotation);
    if (const std::optional<Rotation> strafe = killAura->getStrafeRotation()) {
        rotation[0] = strafe->pitch;
        rotation[1] = strafe->yaw;
    }
}

void* PlayerHooks::rotateFromCameraDetour(void* camera, void* settings, Actor* actor) {
    void* result = originalRotateFromCamera(camera, settings, actor);
    if (LocalPlayer::isLocalPlayer(actor)) turnToTarget(actor);
    return result;
}

void PlayerHooks::turnToTarget(Actor* actor) {
    cameraRotation.reset();
    const std::optional<Rotation> strafe = Freecam::isActive() ? std::nullopt : killAura->getStrafeRotation();
    if (strafe) {
        auto* player = static_cast<LocalPlayer*>(actor);
        cameraRotation = Rotation{ player->getPitch(), player->getYaw() };
        player->snapRotation(*strafe);
    }
}

std::optional<Rotation> PlayerHooks::replacedRotation() { return cameraRotation; }

bool PlayerHooks::install() {
    const bool input = HookManager::create("Movement input check", Scanner::find(Signatures::IsMovementInputAllowed), &inputAllowedDetour, &originalInputAllowed);
    antiImmobile = ModuleManager::get<AntiImmobile>();
    killAura = ModuleManager::get<KillAura>();
    noSwing = ModuleManager::get<NoSwing>();
    swingSpeed = ModuleManager::get<Swing>();
    const bool immobile = HookManager::create("Actor::isImmobile", LocalPlayer::getVirtual(VtableIndices::Actor::IsImmobile), &isImmobileDetour, &originalIsImmobile);
    const bool duration = HookManager::create("Swing duration", Scanner::find(Signatures::SwingDuration), &swingDurationDetour, &originalSwingDuration);
    const uintptr_t swingTarget = LocalPlayer::getVirtual(VtableIndices::Actor::Swing);
    const uintptr_t headTarget = Scanner::find(GameVersion::isLatest() ? Signatures::LatestRotationFromCamera : Signatures::ActorRotationFromCamera);
    const bool head = HookManager::create("Player head rotation", headTarget, &rotateFromCameraDetour, &originalRotateFromCamera);
    if (GameVersion::isLatest()) return immobile && duration && input && head && HookManager::create("Mob::swing", swingTarget, &latestSwingDetour, &originalLatestSwing);
    const bool swing = HookManager::create("Mob::swing", swingTarget, &swingDetour, &originalSwing);
    const bool rotation = HookManager::create("Player rotation", Scanner::find(Signatures::PlayerRotationUpdate), &updateRotationDetour, &originalUpdateRotation);
    return immobile && swing && duration && input && rotation && head;
}
