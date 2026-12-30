#pragma once

#include <Renderer/Painter.h>

struct Pointer {
    ImVec2 position{ -1.0f, -1.0f };
    bool leftDown = false;
    bool leftPressed = false;
    bool rightPressed = false;
    float wheel = 0.0f;

    static Pointer read();
    static Pointer absent() { return {}; }
    bool isOver(const Box& box) const { return box.contains(position); }
};
