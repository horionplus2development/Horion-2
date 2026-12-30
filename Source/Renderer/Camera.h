#pragma once

#include <Core/Shared.h>
#include <Math/Vector.h>
#include <ImGui/Imgui.h>
#include <cmath>

class ClientInstance;

struct CameraView {
    static constexpr float NearestDepth = 0.05f;

    Matrix4 matrix{};
    Vec2 fieldOfView{};
    Vec3 origin{};
    Vec2 screenSize{};
    bool valid = false;

    Vec3 toView(const Vec3& world) const;
    Vec3 fromCameraToView(const Vec3& relative) const;
    Vec3 fromViewToCamera(const Vec3& view) const;
    ImVec2 toScreen(const Vec3& view) const;
    ImVec2 toScreen(const Vec3& view, ImVec2 screenSize) const;
};

class Camera {
public:
    static void capture(ClientInstance* clientInstance);
    static CameraView current();

private:
    static constexpr float SmallestFieldOfView = 0.1f;
    static constexpr float LargestFieldOfView = 20.0f;

    static bool isUsable(float fieldOfView);

    static inline Shared<CameraView> latest;
};
