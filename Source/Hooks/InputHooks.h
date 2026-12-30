#pragma once

#include <Input/InputState.h>
#include <windows.h>
#include <bitset>
#include <cstdint>

class InputHooks {
public:
    static bool install();
    static void releaseHeldInput();

private:
    static constexpr float WheelStep = 120.0f;
    static constexpr LPARAM RepeatedPress = 1 << 30;
    static constexpr LPARAM ReleaseDetails = 0xC0000001;

    static bool isPlaying();
    static bool handleKeyPress(uint8_t key);
    static bool opensMenuOutsideWorld(uint8_t key);
    static bool isPressCancelled(MouseButton button);
    static bool isHiddenKey(uint8_t key);
    static bool takesKey(uint8_t key, bool down);
    static bool takesButton(MouseButton button, bool down);
    static bool takesKeyPress(uint8_t key, LPARAM details);
    static bool takesMessage(UINT message, WPARAM value, LPARAM details);
    static void forgetKeys();
    static BOOL CALLBACK chooseWindow(HWND window, LPARAM chosen);
    static bool installWindow();
    static void grabMouseDetour(void* minecraftGame);
    static LRESULT CALLBACK windowDetour(HWND window, UINT message, WPARAM value, LPARAM details);
    static void keyDetour(uint8_t key, int state);
    static void mouseDetour(void* device, int8_t button, int8_t action, int16_t x, int16_t y, int16_t deltaX, int16_t deltaY, bool forceMotionless);

    static inline void (*originalKey)(uint8_t, int) = nullptr;
    static inline void (*originalMouse)(void*, int8_t, int8_t, int16_t, int16_t, int16_t, int16_t, bool) = nullptr;
    static inline WNDPROC originalWindow = nullptr;
    static inline void (*originalGrabMouse)(void*) = nullptr;
    static inline HWND gameWindow = nullptr;
    static inline void* mouseDevice = nullptr;
    static inline std::bitset<InputState::KeyCount> swallowedKeys;
};
