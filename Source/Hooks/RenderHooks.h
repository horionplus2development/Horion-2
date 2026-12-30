#pragma once

#include <Movement/NoClip.h>
#include <Movement/Phase.h>
#include <Render/Fullbright.h>
#include <Render/ItemPhysics.h>
#include <Render/NoHurtcam.h>
#include <Render/NoRender.h>
#include <Render/TimeChanger.h>
#include <array>
#include <cstring>
#include <mutex>
#include <optional>

class RenderHooks {
public:
    static bool install();
    static Matrix4* worldMatrix(void* context);

private:
    static constexpr uint32_t LightTextureSide = 16;
    static constexpr size_t LightTextureBytes = LightTextureSide * LightTextureSide * 4;
    static constexpr uint8_t FullLight = 255;
    static constexpr std::string_view ElytraName = "elytra";
    using Pixels = std::array<uint8_t, LightTextureBytes>;
    static constexpr Vec3 FarAway{ 0.0f, -100000.0f, 0.0f };
    using RenderOverlay = void (*)(void*, void*, void*, void*, void*, void*, void*, void*);

    struct SharedMaterial {
        void* material;
        void* control;
    };

    static void* latestAddEffectDetour(void* engine, void* handle, const void* name, const Vec3* position, void* variables);
    static void* latestAddParticleDetour(void* level, int type, const Vec3* position, const Vec3* direction, int data, void* tag, bool isGlobal);
    static void latestSpawnEffectDetour(void* level, const void* name, const Vec3* position, void* variables);
    static void latestDrawQuadDetour(void* target, void* context, SharedMaterial* material, void* textures, void* fifth, bool sixth, bool isFire);
    static uint64_t latestExtractDetour(void* renderer, void* context, void* frame, void* fourth);
    static void latestRenderItemModelDetour(void* renderer, void* context, Actor* actor, int count, float scale, float partialTick, bool extra);
    static bool installLatest();
    static uint8_t* lightPixels(void* texture);
    static void replaceLight(void* texture);
    static void updateLightDetour(void* texture, void* renderContext);
    static void rebuildLightDetour(void* texture, void* second, void* ramp, void* clientInstance, uint64_t fifth, uint64_t skyDarken, uint64_t nightVision);
    static float timeOfDayDetour(void* dimension, int time, float partialTick);
    static void* cameraBobDetour(void* context, void* state, void* entity, float partialTick);
    static uint32_t addEffectDetour(void* engine, const void* name, const void* position, void* variables);
    static void* addParticleDetour(void* engine, int type, const void* position, const void* direction, int data, void* tag, void* extra);
    static void screenEffectsDetour(void* renderer, void* context, void* player, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth);
    static void inWallDetour(void* renderer, void* context, void* player, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth);
    static void drawQuadDetour(void* target, void* context, void* material, void* textures, void* fifth, void* sixth, void* seventh, void* eighth);
    static void* extractShadowsDetour(void* levelRenderer, void* shadows, void* context);
    static const ItemStack* getArmorDetour(void* container, int slot);
    static void hookArmorContainer(const void* container);
    static void renderDroppedItemDetour(void* renderer, void* context, void* data);
    static void renderItemModelDetour(void* renderer, void* context, Actor* actor, int count, float scale, float partialTick);
    static void renderActorDetour(void* renderer, void* context, void* data, void* extra);

    static inline void* (*originalLatestAddEffect)(void*, void*, const void*, const Vec3*, void*) = nullptr;
    static inline void* (*originalLatestAddParticle)(void*, int, const Vec3*, const Vec3*, int, void*, bool) = nullptr;
    static inline void (*originalLatestSpawnEffect)(void*, const void*, const Vec3*, void*) = nullptr;
    static inline void (*originalLatestDrawQuad)(void*, void*, SharedMaterial*, void*, void*, bool, bool) = nullptr;
    static inline uint64_t (*originalLatestExtract)(void*, void*, void*, void*) = nullptr;
    static inline void (*originalLatestRenderItemModel)(void*, void*, Actor*, int, float, float, bool) = nullptr;
    static inline uintptr_t inWallReturn = 0;
    static inline void (*originalUpdateLight)(void*, void*) = nullptr;
    static inline void (*originalRebuildLight)(void*, void*, void*, void*, uint64_t, uint64_t, uint64_t) = nullptr;
    static inline float (*originalTimeOfDay)(void*, int, float) = nullptr;
    static inline void* (*originalCameraBob)(void*, void*, void*, float) = nullptr;
    static inline uint32_t (*originalAddEffect)(void*, const void*, const void*, void*) = nullptr;
    static inline void* (*originalAddParticle)(void*, int, const void*, const void*, int, void*, void*) = nullptr;
    static inline RenderOverlay originalScreenEffects = nullptr;
    static inline RenderOverlay originalInWall = nullptr;
    static inline RenderOverlay originalDrawQuad = nullptr;
    static inline void* (*originalExtractShadows)(void*, void*, void*) = nullptr;
    static inline void (*originalRenderActor)(void*, void*, void*, void*) = nullptr;
    static inline void (*originalRenderDroppedItem)(void*, void*, void*) = nullptr;
    static inline void (*originalRenderItemModel)(void*, void*, Actor*, int, float, float) = nullptr;
    static inline const ItemStack* (*originalGetArmor)(void*, int) = nullptr;
    static inline const Fullbright* fullbright = nullptr;
    static inline ItemPhysics* itemPhysics = nullptr;
    static inline const NoClip* noClip = nullptr;
    static inline const NoHurtcam* noHurtcam = nullptr;
    static inline const NoRender* noRender = nullptr;
    static inline const Phase* phase = nullptr;
    static inline const TimeChanger* timeChanger = nullptr;
    static inline std::recursive_mutex lightMutex;
    static inline Pixels gameLight{};
    static inline bool isLightReplaced = false;
    static inline bool armorHookAttempted = false;
    static inline thread_local const void* activeEffects = nullptr;
    static inline thread_local const void* hiddenArmor = nullptr;
    static inline thread_local std::optional<Matrix4> droppedItemMatrix;
};
