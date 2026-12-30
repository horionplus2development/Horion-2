#include "Pointer.h"
#include <Input/InputState.h>

Pointer Pointer::read() {
    Pointer pointer;
    pointer.position = ImVec2(InputState::mouseX(), InputState::mouseY());
    pointer.leftPressed = InputState::takePresses(MouseButton::Left) > 0;
    pointer.rightPressed = InputState::takePresses(MouseButton::Right) > 0;
    pointer.leftDown = InputState::isMouseButtonDown(MouseButton::Left);
    pointer.wheel = InputState::takeWheel();
    return pointer;
}
