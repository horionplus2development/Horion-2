#include "MovementHooks.h"
#include "HookManager.h"
#include <Actor/LocalPlayer.h>
#include <Core/Client.h>
#include <Memory/Scanner.h>
#include <Memory/Signatures.h>
#include <Modules/ModuleManager.h>
#include <Movement/AutoSneak.h>
#include <utility>

void MovementHooks::itemSlowdownDetour(void* system, void* context) {
    if (!noSlowDown->skipsItems()) originalItemSlowdown(system, context);
}

void MovementHooks::blockSlowdownDetour(void* system, void* context) {
    if (!noSlowDown->skipsBlocks()) originalBlockSlowdown(system, context);
}

void MovementHooks::groundFrictionDetour(
    void* system, void* movement, void* third, void* fourth, void* fifth, void* sixth, float* modifier, void* flags, void* stateVector) {
    const LocalPlayer* player = Client::getLocalPlayer();
    const bool slowsPlayer = modifier && *modifier < 1.0f && player && player->ownsStateVector(stateVector);
    if (!slowsPlayer || !noSlowDown->skipsBlocks()) {
        originalGroundFriction(system, movement, third, fourth, fifth, sixth, modifier, flags, stateVector);
        return;
    }
    const float slowdown = *modifier;
    *modifier = 1.0f;
    originalGroundFriction(system, movement, third, fourth, fifth, sixth, modifier, flags, stateVector);
    *modifier = slowdown;
}

void MovementHooks::moveVectorDetour(
    void* first, const uint8_t* flight, void* third, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth, void* ninth, void* tenth, void* eleventh) {
    originalMoveVector(first, keepsSneakSpeed() ? &Flying : flight, third, fourth, fifth, sixth, seventh, eighth, ninth, tenth, eleventh);
}

bool MovementHooks::keepsSneakSpeed() { return noSlowDown->skipsSneaking() || AutoSneak::isSilent(); }

void MovementHooks::latestItemDetour(void* entity, void* modifier, void* moveInput, void* sprintTrigger) {
    if (!noSlowDown->skipsItems()) originalLatestItem(entity, modifier, moveInput, sprintTrigger);
}

void MovementHooks::latestBlockDetour(Vec3* multiplier, void* moveRequest, void* stateVector) {
    if (noSlowDown->skipsBlocks())
        *multiplier = {};
    else
        originalLatestBlock(multiplier, moveRequest, stateVector);
}

void MovementHooks::latestFrictionDetour(void* entity, void* movement, void* lava, void* entityModifier, void* surface, void* flags, void* stateVector) {
    const LocalPlayer* player = Client::getLocalPlayer();
    float* modifier = surface ? &Memory::field<float>(surface, Offsets::SurfaceFriction::Modifier) : nullptr;
    const bool skipsSlowdown = noSlowDown->skipsBlocks() && modifier && *modifier < FullSpeed && player && player->ownsStateVector(stateVector);
    if (!skipsSlowdown) {
        originalLatestFriction(entity, movement, lava, entityModifier, surface, flags, stateVector);
        return;
    }
    const float slowdown = std::exchange(*modifier, FullSpeed);
    originalLatestFriction(entity, movement, lava, entityModifier, surface, flags, stateVector);
    *modifier = slowdown;
}

void* MovementHooks::latestMoveVectorDetour(void* result, const void* input, bool flying, const void* flags, bool inWater, const float* sneakSpeed) {
    return originalLatestMoveVector(result, input, flying, flags, inWater, keepsSneakSpeed() ? &FullSpeed : sneakSpeed);
}

uintptr_t MovementHooks::systemTick(std::string_view name) {
    const uintptr_t vtable = Scanner::findSystemVtable(name);
    return vtable ? reinterpret_cast<const uintptr_t*>(vtable)[VtableIndices::System::Tick] : 0;
}

bool MovementHooks::installLatest() {
    const bool items = HookManager::create("Item slowdown", Scanner::find(Signatures::LatestItemSlowdown), &latestItemDetour, &originalLatestItem);
    const bool blocks = HookManager::create("Block slowdown", Scanner::find(Signatures::LatestBlockSlowdown), &latestBlockDetour, &originalLatestBlock);
    const bool friction = HookManager::create("Ground friction", Scanner::find(Signatures::LatestGroundFriction), &latestFrictionDetour, &originalLatestFriction);
    const bool sneaking = HookManager::create("Sneak slowdown", Scanner::find(Signatures::LatestMoveVector), &latestMoveVectorDetour, &originalLatestMoveVector);
    return items && blocks && friction && sneaking;
}

bool MovementHooks::install() {
    noSlowDown = ModuleManager::get<NoSlowDown>();
    if (GameVersion::isLatest()) return installLatest();
    const bool items = HookManager::create("Item slowdown", systemTick(SystemNames::ItemUseSlowdown), &itemSlowdownDetour, &originalItemSlowdown);
    const bool blocks = HookManager::create("Block slowdown", systemTick(SystemNames::BlockSlowdown), &blockSlowdownDetour, &originalBlockSlowdown);
    const bool friction = HookManager::create("Ground friction", Scanner::find(Signatures::ApplyGroundFriction), &groundFrictionDetour, &originalGroundFriction);
    const bool sneaking = HookManager::create("Sneak slowdown", Scanner::find(Signatures::UpdateMoveVector), &moveVectorDetour, &originalMoveVector);
    return items && blocks && friction && sneaking;
}
