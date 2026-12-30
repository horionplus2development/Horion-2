#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>

enum class MouseButton : int8_t { None = 0, Left = 1, Right = 2, Middle = 3, Wheel = 4 };

class InputState {
public:
    static constexpr int KeyCount = 256;

    static void setKey(int key, bool down) { keys[static_cast<size_t>(key) % KeyCount] = down; }
    static bool isKeyDown(int key) { return keys[static_cast<size_t>(key) % KeyCount]; }

    static void setMouseButton(MouseButton button, bool down) {
        const size_t index = indexOf(button);
        if (down && !buttons[index]) ++presses[index];
        buttons[index] = down;
    }

    static bool isMouseButtonDown(MouseButton button) { return buttons[indexOf(button)]; }
    static int takePresses(MouseButton button) { return presses[indexOf(button)].exchange(0); }

    static void setMousePosition(int16_t x, int16_t y) {
        positionX = x;
        positionY = y;
    }

    static int16_t mouseX() { return positionX; }
    static int16_t mouseY() { return positionY; }
    static void addWheel(float steps) { wheel.fetch_add(steps); }
    static float takeWheel() { return wheel.exchange(0.0f); }

private:
    static constexpr size_t ButtonCount = 8;

    static size_t indexOf(MouseButton button) { return static_cast<size_t>(button) % ButtonCount; }

    static inline std::array<std::atomic<bool>, KeyCount> keys{};
    static inline std::array<std::atomic<bool>, ButtonCount> buttons{};
    static inline std::array<std::atomic<int>, ButtonCount> presses{};
    static inline std::atomic<int16_t> positionX = 0;
    static inline std::atomic<int16_t> positionY = 0;
    static inline std::atomic<float> wheel = 0.0f;
};
