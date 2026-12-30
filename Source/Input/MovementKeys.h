#pragma once

#include <Math/Vector.h>
#include <windows.h>

struct MovementKeys {
    float forward = 0.0f;
    float left = 0.0f;
    float up = 0.0f;

    static MovementKeys read();
    static MovementKeys readHeld();
    static bool isShift(int key);
    static bool isShiftDown();

    bool isMoving() const { return forward != 0.0f || left != 0.0f; }
    Vec3 direction(float yawDegrees) const;

private:
    static float axis(bool positive, bool negative);
};
