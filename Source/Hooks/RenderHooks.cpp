#include "RenderHooks.h"
#include "HookManager.h"
#include <Actor/Actor.h>
#include <Item/EmptyItemStack.h>
#include <Memory/Scanner.h>
#include <Memory/Signatures.h>
#include <Misc/Freecam.h>
#include <Modules/ModuleManager.h>
#include <intrin.h>

void* RenderHooks::latestAddEffectDetour(void* engine, void* handle, const void* name, const Vec3* position, void* variables) {
    return originalLatestAddEffect(engine, handle, name, noRender->hidesParticles() ? &FarAway : position, variables);
}

void* RenderHooks::latestAddParticleDetour(void* level, int type, const Vec3* position, const Vec3* direction, int data, void* tag, bool isGlobal) {
    return noRender->hidesParticles() ? nullptr : originalLatestAddParticle(level, type, position, direction, data, tag, isGlobal);
}

void RenderHooks::latestSpawnEffectDetour(void* level, const void* name, const Vec3* position, void* variables) {
    originalLatestSpawnEffect(level, name, noRender->hidesParticles() ? &FarAway : position, variables);
}

void RenderHooks::latestDrawQuadDetour(void* target, void* context, SharedMaterial* material, void* textures, void* fifth, bool sixth, bool isFire) {
    const bool isInWall = reinterpret_cast<uintptr_t>(_ReturnAddress()) == inWallReturn;
    const bool seesThroughWalls = Freecam::isActive() || noClip->isEnabled() || phase->isEnabled();
    if ((isFire && noRender->hidesFire()) || (isInWall && seesThroughWalls)) {
        if (material && material->control) _InterlockedDecrement(&Memory::field<long>(material->control, Offsets::SharedControl::Uses));
        return;
    }
    originalLatestDrawQuad(target, context, material, textures, fifth, sixth, isFire);
}

uint64_t RenderHooks::latestExtractDetour(void* renderer, void* context, void* frame, void* fourth) {
    if (frame && noRender->hidesMobShadows())
        Memory::field<uintptr_t>(frame, Offsets::ShadowRenderData::Last) = Memory::field<uintptr_t>(frame, Offsets::ShadowRenderData::First);
    return originalLatestExtract(renderer, context, frame, fourth);
}

void RenderHooks::latestRenderItemModelDetour(void* renderer, void* context, Actor* actor, int count, float scale, float partialTick, bool extra) {
    Matrix4* matrix = droppedItemMatrix && actor && count > 0 ? worldMatrix(context) : nullptr;
    if (matrix) {
        *matrix = *droppedItemMatrix;
        itemPhysics->apply(*matrix, actor, &Memory::field<ItemStack>(actor, Offsets::DroppedItem::Stack), scale);
    }
    originalLatestRenderItemModel(renderer, context, actor, matrix ? 1 : count, scale, partialTick, extra);
}

uint8_t* RenderHooks::lightPixels(void* texture) {
    void* image = Memory::field<void*>(texture, Offsets::BrightnessTexture::Image);
    const bool isExpected = image && Memory::field<uint32_t>(image, Offsets::Image::Width) == LightTextureSide &&
        Memory::field<uint32_t>(image, Offsets::Image::Height) == LightTextureSide && Memory::field<size_t>(image, Offsets::Image::DataSize) == LightTextureBytes;
    return isExpected ? Memory::field<uint8_t*>(image, Offsets::Image::Data) : nullptr;
}

void RenderHooks::replaceLight(void* texture) {
    uint8_t* pixels = texture ? lightPixels(texture) : nullptr;
    if (!pixels || (!fullbright->isEnabled() && !isLightReplaced)) return;
    Pixels white;
    white.fill(FullLight);
    const bool isWhite = std::memcmp(pixels, white.data(), LightTextureBytes) == 0;
    if (fullbright->isEnabled()) {
        if (isWhite) return;
        std::memcpy(gameLight.data(), pixels, LightTextureBytes);
        std::memcpy(pixels, white.data(), LightTextureBytes);
        isLightReplaced = true;
    } else {
        if (isWhite) std::memcpy(pixels, gameLight.data(), LightTextureBytes);
        isLightReplaced = false;
    }
    Memory::field<bool>(texture, Offsets::BrightnessTexture::Dirty) = true;
}

void RenderHooks::updateLightDetour(void* texture, void* renderContext) {
    std::lock_guard lock(lightMutex);
    replaceLight(texture);
    originalUpdateLight(texture, renderContext);
}

void RenderHooks::rebuildLightDetour(void* texture, void* second, void* ramp, void* clientInstance, uint64_t fifth, uint64_t skyDarken, uint64_t nightVision) {
    std::lock_guard lock(lightMutex);
    originalRebuildLight(texture, second, ramp, clientInstance, fifth, skyDarken, nightVision);
    replaceLight(texture);
}

float RenderHooks::timeOfDayDetour(void* dimension, int time, float partialTick) {
    if (timeChanger->isEnabled()) return originalTimeOfDay(dimension, timeChanger->getTime(), 0.0f);
    return originalTimeOfDay(dimension, time, partialTick);
}

void* RenderHooks::cameraBobDetour(void* context, void* state, void* entity, float partialTick) {
    void* result = originalCameraBob(context, state, entity, partialTick);
    if (result && noHurtcam->isEnabled()) Memory::field<float>(result, Offsets::CameraBobState::HurtAmount) = 0.0f;
    return result;
}

uint32_t RenderHooks::addEffectDetour(void* engine, const void* name, const void* position, void* variables) {
    return noRender->hidesParticles() ? 0 : originalAddEffect(engine, name, position, variables);
}

void* RenderHooks::addParticleDetour(void* engine, int type, const void* position, const void* direction, int data, void* tag, void* extra) {
    return noRender->hidesParticles() ? nullptr : originalAddParticle(engine, type, position, direction, data, tag, extra);
}

void RenderHooks::screenEffectsDetour(void* renderer, void* context, void* player, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth) {
    const void* outer = activeEffects;
    activeEffects = renderer;
    originalScreenEffects(renderer, context, player, fourth, fifth, sixth, seventh, eighth);
    activeEffects = outer;
}

void RenderHooks::inWallDetour(void* renderer, void* context, void* player, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth) {
    if (!Freecam::isActive() && !noClip->isEnabled() && !phase->isEnabled()) originalInWall(renderer, context, player, fourth, fifth, sixth, seventh, eighth);
}

void RenderHooks::drawQuadDetour(void* target, void* context, void* material, void* textures, void* fifth, void* sixth, void* seventh, void* eighth) {
    const bool isFire = activeEffects && material == &Memory::field<uint8_t>(activeEffects, Offsets::ScreenEffectsRenderer::FireMaterial);
    if (!isFire || !noRender->hidesFire()) originalDrawQuad(target, context, material, textures, fifth, sixth, seventh, eighth);
}

void* RenderHooks::extractShadowsDetour(void* levelRenderer, void* shadows, void* context) {
    void* result = originalExtractShadows(levelRenderer, shadows, context);
    if (result && noRender->hidesMobShadows())
        Memory::field<uintptr_t>(result, Offsets::ShadowRenderData::Last) = Memory::field<uintptr_t>(result, Offsets::ShadowRenderData::First);
    return result;
}

const ItemStack* RenderHooks::getArmorDetour(void* container, int slot) {
    const ItemStack* stack = originalGetArmor(container, slot);
    if (container != hiddenArmor || !stack || stack->isEmpty() || stack->getName() == ElytraName) return stack;
    static const auto* empty = new EmptyItemStack();
    return empty->get();
}

void RenderHooks::hookArmorContainer(const void* container) {
    if (armorHookAttempted || !GameFunctions::constructItemStack) return;
    armorHookAttempted = true;
    const uintptr_t target = reinterpret_cast<const uintptr_t*>(Memory::vtableOf(container))[VtableIndices::Container::GetItem];
    if (HookManager::create("Armor container", target, &getArmorDetour, &originalGetArmor)) HookManager::enable(target);
}

void RenderHooks::renderActorDetour(void* renderer, void* context, void* data, void* extra) {
    const Actor* actor = data && noRender->hidesArmor() ? Memory::field<const Actor*>(data, Offsets::ActorRenderData::Actor) : nullptr;
    const void* container = actor ? actor->getArmorContainer() : nullptr;
    if (container) hookArmorContainer(container);
    const void* outer = hiddenArmor;
    hiddenArmor = container;
    originalRenderActor(renderer, context, data, extra);
    hiddenArmor = outer;
}

Matrix4* RenderHooks::worldMatrix(void* context) {
    void* screenContext = Memory::field<void*>(context, Offsets::ActorRenderContext::ScreenContext);
    auto* matrices = screenContext ? Memory::field<uint8_t*>(screenContext, Offsets::ScreenContext::Matrices) : nullptr;
    if (!matrices) return nullptr;
    void* stack = matrices + Offsets::MatrixStack::World;
    const size_t count = Memory::field<size_t>(stack, Offsets::MatrixStack::Count);
    if (count == 0) return nullptr;
    const size_t last = Memory::field<size_t>(stack, Offsets::MatrixStack::First) + count - 1;
    const size_t page = last & (Memory::field<size_t>(stack, Offsets::MatrixStack::PageCount) - 1);
    Memory::field<bool>(stack, Offsets::MatrixStack::Dirty) = true;
    return Memory::field<Matrix4**>(stack, Offsets::MatrixStack::Pages)[page];
}

void RenderHooks::renderDroppedItemDetour(void* renderer, void* context, void* data) {
    const Matrix4* matrix = itemPhysics->isEnabled() && data ? worldMatrix(context) : nullptr;
    const std::optional<Matrix4> outer = droppedItemMatrix;
    droppedItemMatrix = matrix ? std::optional(*matrix) : std::nullopt;
    if (droppedItemMatrix) droppedItemMatrix->translate(Memory::field<Vec3>(data, Offsets::ActorRenderData::Position));
    originalRenderDroppedItem(renderer, context, data);
    droppedItemMatrix = outer;
}

void RenderHooks::renderItemModelDetour(void* renderer, void* context, Actor* actor, int count, float scale, float partialTick) {
    const bool changes = droppedItemMatrix && actor && count > 0 && !Memory::field<bool>(actor, Offsets::DroppedItem::InItemFrame);
    Matrix4* matrix = changes ? worldMatrix(context) : nullptr;
    if (matrix) {
        *matrix = *droppedItemMatrix;
        itemPhysics->apply(*matrix, actor, &Memory::field<ItemStack>(actor, Offsets::DroppedItem::Stack), scale);
    }
    originalRenderItemModel(renderer, context, actor, matrix ? 1 : count, scale, partialTick);
}

bool RenderHooks::installLatest() {
    const uintptr_t inWall = Scanner::find(Signatures::InWallOverlayRender);
    inWallReturn = inWall ? inWall + Offsets::SignatureMatch::LatestInWallReturn : 0;
    const bool effects = HookManager::create("Particles", Scanner::find(Signatures::ParticleSystemAddEffect), &latestAddEffectDetour, &originalLatestAddEffect);
    const bool particles = HookManager::create("Level particles", Scanner::find(Signatures::LatestAddParticle), &latestAddParticleDetour, &originalLatestAddParticle);
    const bool spawned = HookManager::create("Level effects", Scanner::find(Signatures::LatestSpawnEffect), &latestSpawnEffectDetour, &originalLatestSpawnEffect);
    const bool quads = HookManager::create("Screen quads", Scanner::find(Signatures::ScreenQuadDraw), &latestDrawQuadDetour, &originalLatestDrawQuad);
    const bool shadows = HookManager::create("Mob shadows", Scanner::find(Signatures::LevelRendererExtractShadows), &latestExtractDetour, &originalLatestExtract);
    const bool actors = HookManager::create("Actor models", Scanner::find(Signatures::DataDrivenRendererRender), &renderActorDetour, &originalRenderActor);
    const bool droppedItems = HookManager::create("Dropped items", Scanner::find(Signatures::DroppedItemRender), &renderDroppedItemDetour, &originalRenderDroppedItem);
    const bool itemModels =
        HookManager::create("Dropped item models", Scanner::find(Signatures::DroppedItemRenderModel), &latestRenderItemModelDetour, &originalLatestRenderItemModel);
    return inWall && effects && particles && spawned && quads && shadows && actors && droppedItems && itemModels;
}

bool RenderHooks::install() {
    itemPhysics = ModuleManager::get<ItemPhysics>();
    fullbright = ModuleManager::get<Fullbright>();
    noClip = ModuleManager::get<NoClip>();
    noHurtcam = ModuleManager::get<NoHurtcam>();
    noRender = ModuleManager::get<NoRender>();
    phase = ModuleManager::get<Phase>();
    timeChanger = ModuleManager::get<TimeChanger>();
    const bool updateLight =
        HookManager::create("BrightnessTexture::update", Scanner::find(Signatures::BrightnessTextureUpdate), &updateLightDetour, &originalUpdateLight);
    const bool rebuildLight =
        HookManager::create("BrightnessTexture::rebuild", Scanner::find(Signatures::BrightnessTextureRebuild), &rebuildLightDetour, &originalRebuildLight);
    const bool time = HookManager::create("Dimension::getTimeOfDay", Scanner::find(Signatures::DimensionGetTimeOfDay), &timeOfDayDetour, &originalTimeOfDay);
    if (GameVersion::isLatest()) return installLatest() && updateLight && rebuildLight && time;
    const bool cameraBob = HookManager::create("Camera hurt tilt", Scanner::find(Signatures::CameraGetBobState), &cameraBobDetour, &originalCameraBob);
    const bool effects = HookManager::create("Particle effects", Scanner::find(Signatures::ParticleSystemAddEffect), &addEffectDetour, &originalAddEffect);
    const bool particles = HookManager::create("Particles", Scanner::find(Signatures::ParticleEngineAddParticle), &addParticleDetour, &originalAddParticle);
    const bool overlays = HookManager::create("Screen effects", Scanner::find(Signatures::ScreenEffectsRender), &screenEffectsDetour, &originalScreenEffects);
    const bool inWall = HookManager::create("Wall overlay", Scanner::find(Signatures::InWallOverlayRender), &inWallDetour, &originalInWall);
    const bool quads = HookManager::create("Screen quads", Scanner::find(Signatures::ScreenQuadDraw), &drawQuadDetour, &originalDrawQuad);
    const bool shadows = HookManager::create("Mob shadows", Scanner::find(Signatures::LevelRendererExtractShadows), &extractShadowsDetour, &originalExtractShadows);
    const bool actors = HookManager::create("Actor models", Scanner::find(Signatures::DataDrivenRendererRender), &renderActorDetour, &originalRenderActor);
    const bool droppedItems = HookManager::create("Dropped items", Scanner::find(Signatures::DroppedItemRender), &renderDroppedItemDetour, &originalRenderDroppedItem);
    const bool itemModels =
        HookManager::create("Dropped item models", Scanner::find(Signatures::DroppedItemRenderModel), &renderItemModelDetour, &originalRenderItemModel);
    return updateLight && rebuildLight && time && cameraBob && effects && particles && overlays && inWall && quads && shadows && actors && droppedItems && itemModels;
}
