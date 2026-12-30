#include "LoginHooks.h"
#include "HookManager.h"
#include <Memory/Access.h>
#include <Memory/Offsets.h>
#include <Memory/Scanner.h>
#include <Memory/Signatures.h>
#include <Memory/VtableIndices.h>
#include <Modules/ModuleManager.h>

int LoginHooks::deviceOsDetour(void* platform) { return isLoggingIn && editionFaker->isEnabled() ? editionFaker->getDeviceOs() : originalDeviceOs(platform); }

void* LoginHooks::findPlatform() {
    const uintptr_t locator = Scanner::findCallTarget(Signatures::AppPlatformCall);
    if (!locator) return nullptr;
    const uintptr_t global =
        Scanner::resolveRelative(locator + Offsets::SignatureMatch::AppPlatformLoad, Offsets::SignatureMatch::LoadDisplacement, Offsets::SignatureMatch::LoadLength);
    void* const* reference = global ? *reinterpret_cast<void* const* const*>(global) : nullptr;
    return reference ? *reference : nullptr;
}

void* LoginHooks::latestPlatform(uint64_t reference) {
    return reference ? Memory::field<void*>(reinterpret_cast<void*>(reference), Offsets::LoginKeys::LatestPlatform) : nullptr;
}

void LoginHooks::hookDeviceOs(void* platform) {
    if (deviceOsHookAttempted || !platform) return;
    deviceOsHookAttempted = true;
    const uintptr_t target = reinterpret_cast<const uintptr_t*>(Memory::vtableOf(platform))[VtableIndices::AppPlatform::GetDeviceOs];
    if (HookManager::create("AppPlatform::getDeviceOs", target, &deviceOsDetour, &originalDeviceOs)) HookManager::enable(target);
}

void LoginHooks::replaceDeviceId(uint64_t argument) {
    auto* deviceId = reinterpret_cast<DeviceIdText*>(argument);
    if (!deviceId || !deviceIdSpoofer->isEnabled()) return;
    char* text = deviceId->capacity >= InlineTextCapacity ? deviceId->heapText : deviceId->inlineText;
    DeviceIdSpoofer::randomize(text, deviceId->length);
}

uint64_t LoginHooks::chooseCertificate(uint64_t certificate, uint64_t loginKeys) {
    if (!offlog->isEnabled() || !loginKeys) return certificate;
    const uint64_t selfSigned = Memory::field<uint64_t>(reinterpret_cast<void*>(loginKeys), Offsets::LoginKeys::SelfSignedCertificate);
    return selfSigned ? selfSigned : certificate;
}

bool LoginHooks::install() {
    deviceIdSpoofer = ModuleManager::get<DeviceIdSpoofer>();
    editionFaker = ModuleManager::get<EditionFaker>();
    offlog = ModuleManager::get<Offlog>();
    return HookManager::create("Login request", Scanner::find(Signatures::BuildConnectionRequest), &LoginRequestHook::detour, &LoginRequestHook::original);
}
