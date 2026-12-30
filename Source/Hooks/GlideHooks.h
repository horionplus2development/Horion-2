#pragma once

#include <cstdint>

class GlideHooks {
public:
    static bool install();

private:
    using StartIntent = void (*)(void* entity, void* input, void* abilities, uint64_t* intent, uint8_t* glideState);
    using StopIntent = void (*)(void* first, void* second, void* third, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth, int* ninth, void* tenth,
        void* eleventh, void* twelfth, void* thirteenth, uint64_t* intent, uint8_t* glideState, void* sixteenth);
    using StopSystem = void (*)(void* system, void* context);
    using StopAction = uint64_t (*)(uint32_t* entity, uint32_t* intent, uint64_t* flags, uint64_t* dirty, void* context);

    static bool isLocalEntity(const uint32_t* entity);
    static void startIntentDetour(void* entity, void* input, void* abilities, uint64_t* intent, uint8_t* glideState);
    static void stopIntentDetour(void* first, void* second, void* third, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth, int* ninth, void* tenth,
        void* eleventh, void* twelfth, void* thirteenth, uint64_t* intent, uint8_t* glideState, void* sixteenth);
    static void stopSystemDetour(void* system, void* context);
    static void finishStop(uint64_t* intent, uint8_t* glideState);
    static uint64_t stopActionDetour(uint32_t* entity, uint32_t* intent, uint64_t* flags, uint64_t* dirty, void* context);

    static inline StartIntent originalStartIntent = nullptr;
    static inline StopIntent originalStopIntent = nullptr;
    static inline StopSystem originalStopSystem = nullptr;
    static inline StopAction originalStopAction = nullptr;
    static inline uint64_t* lastIntent = nullptr;
    static inline uint8_t* lastGlideState = nullptr;
};
