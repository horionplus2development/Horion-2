#include "CameraHooks.h"
#include "HookManager.h"
#include "PlayerHooks.h"
#include <Actor/ActorList.h>
#include <Actor/LocalPlayer.h>
#include <Core/Client.h>
#include <Game/ClientInstance.h>
#include <Game/Level.h>
#include <Memory/Scanner.h>
#include <Memory/Signatures.h>
#include <Misc/Freecam.h>
#include <Modules/ModuleManager.h>
#include <intrin.h>

void CameraHooks::restoreCamera(void* clientInstance) {
    CameraComponent* camera = savedCamera && clientInstance ? getRenderCamera(clientInstance) : nullptr;
    if (camera) {
        camera->orientation() = savedCamera->orientation;
        camera->position() = savedCamera->position;
        camera->effectTransform() = savedCamera->effectTransform;
    }
    savedCamera.reset();
}

uint64_t CameraHooks::setupCameraDetour(void* levelRendererPlayer, void* screenContext, float colorScale) {
    ClientInstance* clientInstance = Client::getClientInstance();
    CameraComponent* camera = clientInstance && Freecam::isActive() ? getRenderCamera(clientInstance) : nullptr;
    if (camera) {
        if (GameVersion::isLatest() && !savedCamera) savedCamera = SavedCamera{ camera->orientation(), camera->position(), camera->effectTransform() };
        Freecam::moveCamera(*camera);
    }
    return originalSetupCamera(levelRendererPlayer, screenContext, colorScale);
}

void CameraHooks::directLookDetour(void* context, void* camera, float* look, const float* delta) {
    if (Freecam::isActive())
        Freecam::turnCamera(look, delta[0], delta[1]);
    else
        originalDirectLook(context, camera, look, delta);
}

void CameraHooks::orbitLookDetour(void* context, void* camera, float* look, const float* delta) {
    if (!Freecam::isActive()) originalOrbitLook(context, camera, look, delta);
}

void* CameraHooks::syncRotationDetour(void* context, void* camera, void* settings, void* player, bool* updated) {
    return Freecam::isActive() ? updated : originalSyncRotation(context, camera, settings, player, updated);
}

bool CameraHooks::rendersPlayerDetour(void* clientInstance) {
    if (activeAim) return false;
    return Freecam::isActive() || originalRendersPlayer(clientInstance);
}

bool CameraHooks::rendersHandDetour(void* gameRenderer) { return !Freecam::isActive() && originalRendersHand(gameRenderer); }
void* CameraHooks::applyTurnDetour(void* turn, void* entity) { return Freecam::isActive() ? nullptr : originalApplyTurn(turn, entity); }
float CameraHooks::reachOf(void* gameRenderer) { return blockReach->extend(originalPickRange(gameRenderer)); }
float CameraHooks::latestPickRangeDetour(void* gameMode, const int* inputMode, bool isVirtualReality) {
    return blockReach->extend(originalLatestPickRange(gameMode, inputMode, isVirtualReality));
}

float CameraHooks::pickRangeDetour(void* gameRenderer) { return activeAim ? activeAim->range : reachOf(gameRenderer); }

Vec3* CameraHooks::eyePositionDetour(Vec3* result, const Actor* actor, float partialTick) {
    if (!activeAim || activeAim->player != actor) return originalEyePosition(result, actor, partialTick);
    *result = activeAim->origin;
    return result;
}

float CameraHooks::rangeFromCamera(const FreecamView& view, const Vec3& eyes, float reach) {
    const float along = std::max(0.0f, (eyes - view.position).dot(view.direction));
    const Vec3 nearest = view.position + view.direction * along;
    return nearest.distanceTo(eyes) <= reach ? along + reach : NoReach;
}

void CameraHooks::discardOutOfReach(HitResult* hit, const Vec3& eyes, float reach) {
    if (hit && hit->isBlock() && hit->getPosition().distanceTo(eyes) > reach) hit->discard();
}

std::optional<CameraHooks::AimedActor> CameraHooks::findAimedActor(const LocalPlayer* player, const FreecamView& view, const Vec3& eyes, float limit) {
    std::optional<AimedActor> aimed;
    for (Actor* actor : ActorList::collect(player)) {
        const std::optional<BoundingBox> box = actor != player ? actor->getBoundingBox() : std::nullopt;
        if (!box || box->distanceTo(eyes) > AttackReach) continue;
        const std::optional<float> distance = box->expanded(HitboxMargin).rayDistance(view.position, view.direction);
        if (!distance || *distance >= limit || !actor->isPickable()) continue;
        limit = *distance;
        aimed = AimedActor{ actor, view.position + view.direction * *distance };
    }
    return aimed;
}

void CameraHooks::finishAim(LocalPlayer* player, const FreecamView& view, const Vec3& eyes, float reach, float range) {
    Level* level = player->getLevel();
    HitResult* hit = level ? level->getHitResult() : nullptr;
    if (!hit) return;
    const float blockDistance = hit->isBlock() ? hit->getPosition().distanceTo(view.position) : std::numeric_limits<float>::max();
    discardOutOfReach(hit, eyes, reach);
    discardOutOfReach(level->getLiquidHitResult(), eyes, reach);
    const std::optional<AimedActor> aimed = findAimedActor(player, view, eyes, blockDistance);
    if (!aimed || hit->holdsEntity()) return;
    const Vec3 end = view.position + view.direction * range;
    constructEntityHit(hit, &view.position, &end, aimed->actor, &aimed->position);
}

bool CameraHooks::isPick(const void* returnAddress) {
    return pickStart && reinterpret_cast<uintptr_t>(returnAddress) - pickStart < static_cast<uintptr_t>(Offsets::SignatureMatch::LatestPickLength);
}

Vec3* CameraHooks::latestEyePositionDetour(Vec3* result, const Actor* actor, float partialTick) {
    const std::optional<FreecamView> view = isPick(_ReturnAddress()) ? Freecam::view() : std::nullopt;
    if (!view) return originalEyePosition(result, actor, partialTick);
    *result = view->position;
    return result;
}

Vec3* CameraHooks::latestDirectionDetour(const Actor* actor, Vec3* result, float partialTick) {
    const bool isAiming = isPick(_ReturnAddress());
    const std::optional<FreecamView> view = isAiming ? Freecam::view() : std::nullopt;
    const std::optional<Rotation> camera = isAiming && !view ? PlayerHooks::replacedRotation() : std::nullopt;
    if (!view && !camera) return originalLatestDirection(actor, result, partialTick);
    *result = view ? view->direction : Angle::lookDirection(camera->pitch, camera->yaw);
    return result;
}

float CameraHooks::latestReachDetour(LocalPlayer* player) {
    const std::optional<FreecamView> view = isPick(_ReturnAddress()) ? Freecam::view() : std::nullopt;
    const float reach = originalLatestReach(player);
    return view ? rangeFromCamera(*view, player->getRenderPosition(), reach) : reach;
}

uint64_t CameraHooks::latestPickDetour(void* gameRenderer, void* level, void* cameraEntity, void* origin) {
    const uint64_t result = originalLatestPick(gameRenderer, level, cameraEntity, origin);
    LocalPlayer* player = Client::getLocalPlayer();
    const std::optional<FreecamView> view = player ? Freecam::view() : std::nullopt;
    if (!view) return result;
    const Vec3 eyes = player->getRenderPosition();
    const float reach = originalLatestReach(player);
    finishAim(player, *view, eyes, reach, rangeFromCamera(*view, eyes, reach));
    return result;
}

uint64_t CameraHooks::pickFromPlayer(void* gameRenderer, void* frame, LocalPlayer* player) {
    const std::optional<Rotation> camera = PlayerHooks::replacedRotation();
    float* rotation = player && camera ? Memory::field<float*>(player, Offsets::Actor::Rotation) : nullptr;
    if (!rotation) return originalPick(gameRenderer, frame);
    const float heldRotation[] = { rotation[0], rotation[1], rotation[2], rotation[3] };
    const float cameraRotation[] = { camera->pitch, camera->yaw, camera->pitch, camera->yaw };
    std::copy(std::begin(cameraRotation), std::end(cameraRotation), rotation);
    const uint64_t result = originalPick(gameRenderer, frame);
    std::copy(std::begin(heldRotation), std::end(heldRotation), rotation);
    return result;
}

uint64_t CameraHooks::pickDetour(void* gameRenderer, void* frame) {
    LocalPlayer* player = Client::getLocalPlayer();
    const std::optional<FreecamView> view = Freecam::view();
    float* rotation = player && view ? Memory::field<float*>(player, Offsets::Actor::Rotation) : nullptr;
    const std::optional<BoundingBox> box = rotation ? player->getBoundingBox() : std::nullopt;
    if (!box) return pickFromPlayer(gameRenderer, frame, player);
    const Vec3 eyes = player->getRenderPosition();
    const float reach = reachOf(gameRenderer);
    const FreecamAim aim{ player, view->position, rangeFromCamera(*view, eyes, reach) };
    const float heldRotation[] = { rotation[0], rotation[1], rotation[2], rotation[3] };
    const float cameraRotation[] = { view->playerPitch, view->playerYaw, view->playerPitch, view->playerYaw };
    activeAim = &aim;
    std::copy(std::begin(cameraRotation), std::end(cameraRotation), rotation);
    player->setBoundingBox(EmptySpace);
    const uint64_t result = originalPick(gameRenderer, frame);
    player->setBoundingBox(*box);
    std::copy(std::begin(heldRotation), std::end(heldRotation), rotation);
    activeAim = nullptr;
    finishAim(player, *view, eyes, reach, aim.range);
    return result;
}

bool CameraHooks::installCamera() {
    getRenderCamera = reinterpret_cast<decltype(getRenderCamera)>(Scanner::find(Signatures::GetRenderCamera));
    constructEntityHit = reinterpret_cast<decltype(constructEntityHit)>(Scanner::find(Signatures::EntityHitResultConstructor));
    if (!getRenderCamera || !constructEntityHit) return false;
    const bool camera = HookManager::create("Camera setup", Scanner::find(Signatures::SetupCamera), &setupCameraDetour, &originalSetupCamera);
    const bool directLook = HookManager::create("Camera look", Scanner::find(Signatures::CameraDirectLookInput), &directLookDetour, &originalDirectLook);
    const bool orbitLook = HookManager::create("Camera orbit", Scanner::find(Signatures::CameraOrbitLookInput), &orbitLookDetour, &originalOrbitLook);
    const bool model = HookManager::create("Player model check", Scanner::find(Signatures::ShouldRenderPlayerModel), &rendersPlayerDetour, &originalRendersPlayer);
    const bool hand = HookManager::create("Hand check", Scanner::find(Signatures::ShouldRenderHand), &rendersHandDetour, &originalRendersHand);
    return camera && directLook && orbitLook && model && hand;
}

bool CameraHooks::installLatestFreecam() {
    pickStart = Scanner::find(Signatures::GameRendererPick);
    const bool pick = HookManager::create("GameRenderer::pick", pickStart, &latestPickDetour, &originalLatestPick);
    const bool eyes = HookManager::create("Eye position", Scanner::find(Signatures::InterpolatedEyePosition), &latestEyePositionDetour, &originalEyePosition);
    const bool direction = HookManager::create("View direction", Scanner::find(Signatures::LatestViewDirection), &latestDirectionDetour, &originalLatestDirection);
    const bool reach = HookManager::create("Pick range", Scanner::find(Signatures::GameRendererPickRange), &latestReachDetour, &originalLatestReach);
    return pick && eyes && direction && reach && installCamera();
}

bool CameraHooks::installFreecam() {
    const bool rotation = HookManager::create("Camera rotation sync", Scanner::find(Signatures::UpdatePlayerFromCamera), &syncRotationDetour, &originalSyncRotation);
    const bool turn = HookManager::create("Player turn", Scanner::find(Signatures::ApplyTurnDelta), &applyTurnDetour, &originalApplyTurn);
    const bool pick = HookManager::create("GameRenderer::pick", Scanner::find(Signatures::GameRendererPick), &pickDetour, &originalPick);
    const bool eyes = HookManager::create("Eye position", Scanner::find(Signatures::InterpolatedEyePosition), &eyePositionDetour, &originalEyePosition);
    return rotation && turn && pick && eyes && installCamera();
}

bool CameraHooks::install() {
    blockReach = ModuleManager::get<BlockReach>();
    if (GameVersion::isLatest()) {
        const bool isReady = installLatestFreecam();
        Freecam::setSupported(isReady);
        return HookManager::create("Block reach", Scanner::find(Signatures::LatestBlockReach), &latestPickRangeDetour, &originalLatestPickRange) && isReady;
    }
    const bool pickRange = HookManager::create("GameRenderer::getPickRange", Scanner::find(Signatures::GameRendererPickRange), &pickRangeDetour, &originalPickRange);
    const bool freecam = pickRange && installFreecam();
    Freecam::setSupported(freecam);
    return freecam;
}
