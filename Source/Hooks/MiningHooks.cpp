#include "MiningHooks.h"
#include "HookManager.h"
#include <Core/MinedBlocks.h>
#include <Memory/Scanner.h>
#include <Memory/Signatures.h>
#include <Modules/ModuleManager.h>

bool MiningHooks::startDestroyDetour(GameMode* gameMode, const BlockPos* position, uint8_t face, bool* destroyed) {
    if (position) MinedBlocks::startOwn(*position);
    bool cancel = false;
    if (position) ModuleManager::dispatch(&Module::onStartMining, *gameMode, *position, face, cancel);
    if (cancel) return false;
    return originalStartDestroy(gameMode, position, face, destroyed);
}

void MiningHooks::stopDestroyDetour(GameMode* gameMode, const BlockPos* position) {
    bool cancel = false;
    if (position) ModuleManager::dispatch(&Module::onStopMining, *position, cancel);
    if (!cancel) originalStopDestroy(gameMode, position);
}

bool MiningHooks::buildBlockDetour(GameMode* gameMode, const BlockPos* position, uint8_t face, bool simulated) {
    const bool built = originalBuildBlock(gameMode, position, face, simulated);
    if (built && !simulated) ModuleManager::dispatch(&Module::onInteract, CombatPause::Place);
    return built;
}

bool MiningHooks::latestBuildBlockDetour(GameMode* gameMode, const BlockPos* position, uint8_t face, bool simulated, bool extra) {
    const bool built = originalLatestBuildBlock(gameMode, position, face, simulated, extra);
    if (built && !simulated) ModuleManager::dispatch(&Module::onInteract, CombatPause::Place);
    return built;
}

bool MiningHooks::attackDetour(GameMode* gameMode, Actor* target, const Vec3* hitPosition) {
    const CombatPause::Phase phase = target && target->isEnderCrystal() ? CombatPause::Break : CombatPause::Attack;
    LocalPlayer* player = Client::getLocalPlayer();
    const int switchedSlot = ModuleManager::get<Switcher>()->getSlot(player);
    bool attacked = false;
    if (switchedSlot >= 0) {
        HeldSlot held(player);
        held.setWeapon(switchedSlot, false);
        held.useWeapon();
        attacked = originalAttack(gameMode, target, hitPosition);
    } else
        attacked = originalAttack(gameMode, target, hitPosition);
    if (attacked) ModuleManager::dispatch(&Module::onInteract, phase);
    return attacked;
}

bool MiningHooks::install() {
    const auto* vtable = reinterpret_cast<const uintptr_t*>(Scanner::findVtable(Signatures::GameModeVtable));
    if (!vtable) return false;
    const bool start = HookManager::create("GameMode::startDestroyBlock", vtable[VtableIndices::GameMode::StartDestroyBlock], &startDestroyDetour, &originalStartDestroy);
    const bool stop = HookManager::create("GameMode::stopDestroyBlock", vtable[VtableIndices::GameMode::StopDestroyBlock], &stopDestroyDetour, &originalStopDestroy);
    const uintptr_t buildBlock = vtable[VtableIndices::GameMode::BuildBlock];
    const bool build = GameVersion::isLatest() ? HookManager::create("GameMode::buildBlock", buildBlock, &latestBuildBlockDetour, &originalLatestBuildBlock)
                                               : HookManager::create("GameMode::buildBlock", buildBlock, &buildBlockDetour, &originalBuildBlock);
    const bool attack = HookManager::create("GameMode::attack", vtable[VtableIndices::GameMode::Attack], &attackDetour, &originalAttack);
    return start && stop && build && attack;
}
