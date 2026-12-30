#include "MovementKeys.h"
#include "InputState.h"
#include <Core/Client.h>
#include <Game/ClientInstance.h>
#include <Math/Angle.h>
#include <Misc/Freecam.h>
#include <Movement/InventoryMove.h>

float MovementKeys::axis(bool positive, bool negative) { return (positive ? 1.0f : 0.0f) - (negative ? 1.0f : 0.0f); }
bool MovementKeys::isShift(int key) { return key == VK_SHIFT || key == VK_LSHIFT || key == VK_RSHIFT; }
bool MovementKeys::isShiftDown() { return InputState::isKeyDown(VK_SHIFT) || InputState::isKeyDown(VK_LSHIFT) || InputState::isKeyDown(VK_RSHIFT); }

MovementKeys MovementKeys::readHeld() {
    return {
        axis(InputState::isKeyDown('W'), InputState::isKeyDown('S')),
        axis(InputState::isKeyDown('A'), InputState::isKeyDown('D')),
        axis(InputState::isKeyDown(VK_SPACE), isShiftDown()),
    };
}

MovementKeys MovementKeys::read() {
    ClientInstance* clientInstance = Client::getClientInstance();
    const bool canMove = clientInstance && (clientInstance->isPlaying() || InventoryMove::isMovingInScreen());
    return canMove && !Freecam::isActive() ? readHeld() : MovementKeys{};
}

Vec3 MovementKeys::direction(float yawDegrees) const {
    if (!isMoving()) return {};
    const float sine = std::sin(yawDegrees * Angle::ToRadians);
    const float cosine = std::cos(yawDegrees * Angle::ToRadians);
    const Vec3 wanted{ cosine * left - sine * forward, 0.0f, cosine * forward + sine * left };
    return wanted * (1.0f / wanted.horizontalLength());
}
