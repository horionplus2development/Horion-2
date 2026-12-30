#include "Camera.h"
#include <Game/ClientInstance.h>

bool Camera::isUsable(float fieldOfView) { return fieldOfView > SmallestFieldOfView && fieldOfView < LargestFieldOfView; }
Vec3 CameraView::toView(const Vec3& world) const { return fromCameraToView(world - origin); }

Vec3 CameraView::fromCameraToView(const Vec3& relative) const {
    const float* m = matrix.values;
    return {
        m[0] * relative.x + m[1] * relative.y + m[2] * relative.z + m[3],
        m[4] * relative.x + m[5] * relative.y + m[6] * relative.z + m[7],
        -(m[8] * relative.x + m[9] * relative.y + m[10] * relative.z + m[11]),
    };
}

Vec3 CameraView::fromViewToCamera(const Vec3& view) const {
    const float* m = matrix.values;
    const Vec3 rotated{ view.x - m[3], view.y - m[7], -view.z - m[11] };
    return {
        m[0] * rotated.x + m[4] * rotated.y + m[8] * rotated.z,
        m[1] * rotated.x + m[5] * rotated.y + m[9] * rotated.z,
        m[2] * rotated.x + m[6] * rotated.y + m[10] * rotated.z,
    };
}

ImVec2 CameraView::toScreen(const Vec3& view) const { return toScreen(view, ImGui::GetIO().DisplaySize); }

ImVec2 CameraView::toScreen(const Vec3& view, ImVec2 screenSize) const {
    const ImVec2 half(screenSize.x * 0.5f, screenSize.y * 0.5f);
    return ImVec2(half.x + half.x * view.x / view.z * fieldOfView.x, half.y - half.y * view.y / view.z * fieldOfView.y);
}

void Camera::capture(ClientInstance* clientInstance) {
    const LevelRenderer* levelRenderer = clientInstance ? clientInstance->getLevelRenderer() : nullptr;
    const std::optional<Vec3> position = levelRenderer ? levelRenderer->getCameraPosition() : std::nullopt;
    if (!position) return;
    CameraView view{ clientInstance->getViewMatrix(), clientInstance->getFieldOfView(), *position, clientInstance->getScreenSize() };
    view.valid =
        isUsable(view.fieldOfView.x) && isUsable(view.fieldOfView.y) && view.screenSize.x > 0.0f && view.screenSize.y > 0.0f && std::isfinite(position->length());
    latest.set(view);
}

CameraView Camera::current() { return latest.get(); }
