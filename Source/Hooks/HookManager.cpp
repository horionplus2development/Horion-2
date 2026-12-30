#include "HookManager.h"
#include "CameraHooks.h"
#include "ChatHooks.h"
#include "GameHooks.h"
#include "GlideHooks.h"
#include "HandHooks.h"
#include "InputHooks.h"
#include "InterfaceHooks.h"
#include "LoginHooks.h"
#include "MiningHooks.h"
#include "MovementHooks.h"
#include "NetworkHooks.h"
#include "PlayerHooks.h"
#include "PresentHooks.h"
#include "RenderHooks.h"
#include <Core/Logger.h>
#include <Memory/GameVersion.h>
#include <MinHook/MinHook.h>

bool HookManager::install() {
    if (MH_Initialize() != MH_OK) {
        Logger::error("MinHook could not start");
        return false;
    }
    const bool usable = GameHooks::install() && InputHooks::install() && PresentHooks::install();
    if (!ChatHooks::install()) Logger::error("The chat hook is missing, commands will not work");
    if (!MovementHooks::install()) Logger::error("Some movement hooks are missing, NoSlowDown may not work fully");
    if (!GlideHooks::install()) Logger::error("Some glide hooks are missing, the Packet and Bounce modes of ElytraFly may not work");
    if (!PlayerHooks::install())
        Logger::error("Some player hooks are missing, AntiImmobile, NoSwing, Swing, InventoryMove or the Strafe rotations of KillAura may not work");
    if (!MiningHooks::install()) Logger::error("Some mining hooks are missing, PacketMine may not work fully");
    if (!NetworkHooks::install())
        Logger::error(
            "Some packet receive hooks are missing, AutoTotem, PopCounter, the pops of NameTags, .fakeplayer, BreakIndicators, AntiCity and Instant Surround may not work");
    if (!CameraHooks::install()) Logger::error("Some camera hooks are missing, Freecam is off and BlockReach may not work");
    if (!RenderHooks::install()) Logger::error("Some render hooks are missing, Fullbright, TimeChanger, NoHurtcam, NoRender or ItemPhysics may not work fully");
    if (!HandHooks::install()) Logger::error("Some hand hooks are missing, ViewModel or EatBob may not work fully");
    if (!InterfaceHooks::install())
        Logger::error("Some interface hooks are missing, Watermark, ArrayList, Welcome, Interface, ChatOffset and the items of NameTags may not show correctly");
    if (!LoginHooks::install()) Logger::error("The login hooks are missing, DeviceIDSpoofer, EditionFaker and Offlog will not work");
    return MH_EnableHook(MH_ALL_HOOKS) == MH_OK && usable;
}

void HookManager::disable() { MH_DisableHook(MH_ALL_HOOKS); }
void HookManager::remove() { MH_Uninitialize(); }
bool HookManager::enable(uintptr_t target) { return MH_EnableHook(reinterpret_cast<void*>(target)) == MH_OK; }

bool HookManager::createHook(const char* name, void* target, void* detour, void** original) {
    const MH_STATUS status = target ? MH_CreateHook(target, detour, original) : MH_ERROR_NOT_EXECUTABLE;
    if (status != MH_OK) Logger::error("{} could not be hooked: {}", name, target ? MH_StatusToString(status) : "not found");
    return status == MH_OK;
}
