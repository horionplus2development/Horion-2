#pragma once

#include <Item/ItemStack.h>
#include <Render/EatBob.h>
#include <Render/ViewModel.h>
#include <optional>

class HandHooks {
public:
    static bool install();

private:
    struct HandMatrix {
        void* stack;
        Matrix4* matrix;
    };

    struct LatestHand {
        LatestHand(void* context, ViewModel::Hand hand);
        ~LatestHand();
        LatestHand(const LatestHand&) = delete;
        LatestHand& operator=(const LatestHand&) = delete;

        std::optional<Matrix4> view;
        Matrix4* matrix = nullptr;
        Matrix4 saved{};
    };

    static int bobDuration(const ItemStack& stack);
    static void latestHandsDetour(void* renderer, void* context, uint64_t third, uint64_t fourth);
    static uint64_t latestMainHandDetour(
        void* renderer, void* context, uint64_t third, uint64_t fourth, uint64_t fifth, uint64_t sixth, uint64_t seventh, uint64_t eighth);
    static uint64_t latestOffhandDetour(
        void* renderer, void* context, uint64_t third, uint64_t fourth, uint64_t fifth, uint64_t sixth, uint64_t seventh, uint64_t eighth);
    static uint64_t latestOffhandBlockDetour(void* renderer, void* context, uint64_t third, uint64_t fourth, uint64_t fifth);
    static void latestItemUseDetour(void* context, Actor* player, bool isOffhand, HandMatrix* hand, float partialTick);
    static bool installLatest();
    static void mainHandDetour(void* renderer, void* context, void* player, HandMatrix* hand, float partialTick, bool centered);
    static void itemUseDetour(void* renderer, void* context, Actor* player, HandMatrix* hand, float partialTick);
    static Vec3* offhandPositionDetour(void* renderer, Vec3* position, void* player, void* context);
    static void offhandItemDetour(void* renderer, HandMatrix* hand);
    static void offhandBlockDetour(void* renderer, HandMatrix* hand, void* stack, float partialTick);

    static inline void (*originalLatestHands)(void*, void*, uint64_t, uint64_t) = nullptr;
    static inline uint64_t (*originalLatestMainHand)(void*, void*, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t) = nullptr;
    static inline uint64_t (*originalLatestOffhand)(void*, void*, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t) = nullptr;
    static inline uint64_t (*originalLatestOffhandBlock)(void*, void*, uint64_t, uint64_t, uint64_t) = nullptr;
    static inline void (*originalLatestItemUse)(void*, Actor*, bool, HandMatrix*, float) = nullptr;
    static inline void (*originalMainHand)(void*, void*, void*, HandMatrix*, float, bool) = nullptr;
    static inline void (*originalItemUse)(void*, void*, Actor*, HandMatrix*, float) = nullptr;
    static inline Vec3* (*originalOffhandPosition)(void*, Vec3*, void*, void*) = nullptr;
    static inline void (*originalOffhandItem)(void*, HandMatrix*) = nullptr;
    static inline void (*originalOffhandBlock)(void*, HandMatrix*, void*, float) = nullptr;
    static inline const EatBob* eatBob = nullptr;
    static inline const ViewModel* viewModel = nullptr;
    static inline std::optional<Matrix4> handView;
};
