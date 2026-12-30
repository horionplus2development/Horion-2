#include "GlideHooks.h"
#include "HookManager.h"
#include <Actor/LocalPlayer.h>
#include <Core/Client.h>
#include <Memory/Offsets.h>
#include <Memory/Scanner.h>
#include <Memory/Signatures.h>
#include <Movement/ElytraFly.h>
#include <utility>

bool GlideHooks::isLocalEntity(const uint32_t* entity) {
    const LocalPlayer* player = Client::getLocalPlayer();
    return entity && player && player->getEntityId() == *entity;
}

void GlideHooks::startIntentDetour(void* entity, void* input, void* abilities, uint64_t* intent, uint8_t* glideState) {
    const ElytraFly::GlideOverride glideOverride = ElytraFly::getGlideOverride();
    lastIntent = intent;
    lastGlideState = glideState;
    if (glideOverride == ElytraFly::GlideOverride::ForceOff) return;
    originalStartIntent(entity, input, abilities, intent, glideState);
    const bool wantsStart = ElytraFly::takeStartRequest() || glideOverride == ElytraFly::GlideOverride::ForceOn;
    if (!wantsStart || !intent || !glideState || glideState[Offsets::Glide::Active] || glideState[Offsets::Glide::Blocked]) return;
    *intent |= Offsets::Glide::StartIntent;
    glideState[Offsets::Glide::Active] = 1;
}

void GlideHooks::stopIntentDetour(void* first, void* second, void* third, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth, int* ninth, void* tenth,
    void* eleventh, void* twelfth, void* thirteenth, uint64_t* intent, uint8_t* glideState, void* sixteenth) {
    if (ElytraFly::getGlideOverride() == ElytraFly::GlideOverride::ForceOn) return;
    originalStopIntent(first, second, third, fourth, fifth, sixth, seventh, eighth, ninth, tenth, eleventh, twelfth, thirteenth, intent, glideState, sixteenth);
    finishStop(intent, glideState);
}

void GlideHooks::stopSystemDetour(void* system, void* context) {
    uint64_t* intent = std::exchange(lastIntent, nullptr);
    uint8_t* glideState = std::exchange(lastGlideState, nullptr);
    if (ElytraFly::getGlideOverride() == ElytraFly::GlideOverride::ForceOn) return;
    originalStopSystem(system, context);
    finishStop(intent, glideState);
}

void GlideHooks::finishStop(uint64_t* intent, uint8_t* glideState) {
    const bool wantsStop = ElytraFly::takeStopRequest() || ElytraFly::getGlideOverride() == ElytraFly::GlideOverride::ForceOff;
    if (!wantsStop || !intent || !glideState || !glideState[Offsets::Glide::Active]) return;
    glideState[Offsets::Glide::Active] = 0;
    *intent |= Offsets::Glide::StopIntent;
}

uint64_t GlideHooks::stopActionDetour(uint32_t* entity, uint32_t* intent, uint64_t* flags, uint64_t* dirty, void* context) {
    if (intent && flags && dirty && isLocalEntity(entity)) {
        const ElytraFly::GlideOverride glideOverride = ElytraFly::getGlideOverride();
        const bool isGliding = (*flags & Offsets::Glide::GlidingFlag) != 0;
        if (glideOverride == ElytraFly::GlideOverride::ForceOn) *intent &= ~static_cast<uint32_t>(Offsets::Glide::StopIntent);
        if (glideOverride == ElytraFly::GlideOverride::ForceOn && !isGliding) {
            *flags |= Offsets::Glide::GlidingFlag;
            *dirty |= Offsets::Glide::FlagsDirty;
        }
        if (glideOverride == ElytraFly::GlideOverride::ForceOff && isGliding) *intent |= static_cast<uint32_t>(Offsets::Glide::StopIntent);
    }
    return originalStopAction(entity, intent, flags, dirty, context);
}

bool GlideHooks::install() {
    const bool start = HookManager::create("Start gliding", Scanner::find(Signatures::StartGlidingIntent), &startIntentDetour, &originalStartIntent);
    const bool stop = GameVersion::isLatest() ? HookManager::create("Stop gliding", Scanner::find(Signatures::LatestStopGliding), &stopSystemDetour, &originalStopSystem)
                                              : HookManager::create("Stop gliding", Scanner::find(Signatures::StopGlidingIntent), &stopIntentDetour, &originalStopIntent);
    const bool action = HookManager::create("Stop gliding action", Scanner::find(Signatures::StopGlidingActionClient), &stopActionDetour, &originalStopAction);
    return start && stop && action;
}
