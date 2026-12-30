#pragma once

#include "Camera.h"
#include <Math/Vector.h>
#include <Settings/ColorSetting.h>
#include <ImGui/Imgui.h>
#include <algorithm>
#include <array>
#include <cfloat>
#include <cmath>
#include <vector>

class WorldBox {
public:
    static void draw(const Vec3& center, const Vec3& size, const Color& fill, const Color& outline);
    static void drawFlat(const Vec3& center, const Vec3& size, const Color& fill, const Color& outline);
    static void drawLine(const Vec3& from, const Vec3& to, const Color& color, float thickness);
    static void drawTracer(const Vec3& target, const Color& color, float thickness);

private:
    using Corners = std::array<Vec3, 8>;
    static constexpr float LineUnits = 1.5f;
    static constexpr float ShortestLine = 0.01f;
    static constexpr float TracerStartDepth = 1.0f;

    static constexpr int Faces[6][4] = { { 0, 3, 2, 1 }, { 4, 5, 6, 7 }, { 0, 1, 5, 4 }, { 2, 3, 7, 6 }, { 0, 4, 7, 3 }, { 1, 2, 6, 5 } };

    static constexpr int Edges[12][2] = { { 0, 1 }, { 1, 2 }, { 2, 3 }, { 3, 0 }, { 4, 5 }, { 5, 6 }, { 6, 7 }, { 7, 4 }, { 0, 4 }, { 1, 5 }, { 2, 6 }, { 3, 7 } };

    static bool isVisible(const Vec3& point);
    static Vec3 cutAtCamera(const Vec3& from, const Vec3& to);
    static std::vector<Vec3> visiblePart(const std::vector<Vec3>& shape);
    static bool facesCamera(const Vec3& first, const Vec3& second, const Vec3& third);
    static Corners cornersFromCamera(const CameraView& camera, const Vec3& center, const Vec3& size);
    static Corners toView(const CameraView& camera, Corners corners);
    static void addLine(const CameraView& camera, const Vec3& from, const Vec3& to, const Color& color, float thickness);
};
