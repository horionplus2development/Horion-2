#include "WorldBox.h"
#include "Mcr.h"
#include "Painter.h"
#include "ScreenScale.h"

bool WorldBox::isVisible(const Vec3& point) { return point.z >= CameraView::NearestDepth; }

Vec3 WorldBox::cutAtCamera(const Vec3& from, const Vec3& to) {
    const Vec3 cut = from + (to - from) * ((CameraView::NearestDepth - from.z) / (to.z - from.z));
    return { cut.x, cut.y, CameraView::NearestDepth };
}

std::vector<Vec3> WorldBox::visiblePart(const std::vector<Vec3>& shape) {
    std::vector<Vec3> visible;
    for (size_t index = 0; index < shape.size(); ++index) {
        const Vec3& from = shape[index];
        const Vec3& to = shape[(index + 1) % shape.size()];
        if (isVisible(from)) visible.push_back(from);
        if (isVisible(from) != isVisible(to)) visible.push_back(cutAtCamera(from, to));
    }
    return visible;
}

bool WorldBox::facesCamera(const Vec3& first, const Vec3& second, const Vec3& third) {
    const Vec3 a = second - first;
    const Vec3 b = third - first;
    const Vec3 inward{ a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };
    return inward.dot(first) > 0.0f;
}

WorldBox::Corners WorldBox::cornersFromCamera(const CameraView& camera, const Vec3& center, const Vec3& size) {
    const Vec3 middle = center - camera.origin;
    Corners corners;
    for (int index = 0; index < 8; ++index) {
        const float x = index == 1 || index == 2 || index == 5 || index == 6 ? 0.5f : -0.5f;
        const float y = index >= 4 ? 0.5f : -0.5f;
        const float z = index % 4 >= 2 ? 0.5f : -0.5f;
        corners[index] = middle + Vec3{ size.x * x, size.y * y, size.z * z };
    }
    return corners;
}

WorldBox::Corners WorldBox::toView(const CameraView& camera, Corners corners) {
    for (Vec3& corner : corners) corner = camera.fromCameraToView(corner);
    return corners;
}

void WorldBox::addLine(const CameraView& camera, const Vec3& from, const Vec3& to, const Color& color, float thickness) {
    const std::vector<Vec3> line = visiblePart({ from, to });
    if (line.size() < 2) return;
    const ImVec2 screen(camera.screenSize.x, camera.screenSize.y);
    const ImVec2 start = camera.toScreen(line[0], screen);
    const ImVec2 end = camera.toScreen(line[1], screen);
    const float length = std::hypot(end.x - start.x, end.y - start.y);
    if (length < ShortestLine) return;
    const float reach = ScreenScale::pixelsOn(camera.screenSize, thickness) / length;
    const float sideX = -(end.y - start.y) * reach / (screen.x * camera.fieldOfView.x);
    const float sideY = -(end.x - start.x) * reach / (screen.y * camera.fieldOfView.y);
    const Vec3 startSide = Vec3{ sideX, sideY, 0.0f } * line[0].z;
    const Vec3 endSide = Vec3{ sideX, sideY, 0.0f } * line[1].z;
    Mcr::addQuad({ camera.fromViewToCamera(line[0] - startSide), camera.fromViewToCamera(line[1] - endSide), camera.fromViewToCamera(line[1] + endSide),
                     camera.fromViewToCamera(line[0] + startSide) },
        color);
}

void WorldBox::draw(const Vec3& center, const Vec3& size, const Color& fill, const Color& outline) {
    const CameraView camera = Camera::current();
    if (!camera.valid) return;
    const Corners corners = cornersFromCamera(camera, center, size);
    for (const auto& face : Faces) {
        if (facesCamera(corners[face[0]], corners[face[1]], corners[face[2]]))
            Mcr::addQuad({ corners[face[0]], corners[face[1]], corners[face[2]], corners[face[3]] }, fill);
    }
    const Corners view = toView(camera, corners);
    for (const auto& edge : Edges) addLine(camera, view[edge[0]], view[edge[1]], outline, LineUnits);
}

void WorldBox::drawFlat(const Vec3& center, const Vec3& size, const Color& fill, const Color& outline) {
    const CameraView camera = Camera::current();
    if (!camera.valid) return;
    const Corners corners = toView(camera, cornersFromCamera(camera, center, size));
    ImVec2 lowest(FLT_MAX, FLT_MAX);
    ImVec2 highest(-FLT_MAX, -FLT_MAX);
    for (const auto& edge : Edges) {
        for (const Vec3& point : visiblePart({ corners[edge[0]], corners[edge[1]] })) {
            const ImVec2 screen = camera.toScreen(point);
            lowest = ImVec2(std::min(lowest.x, screen.x), std::min(lowest.y, screen.y));
            highest = ImVec2(std::max(highest.x, screen.x), std::max(highest.y, screen.y));
        }
    }
    if (lowest.x > highest.x) return;
    ImDrawList* drawList = ImGui::GetBackgroundDrawList();
    drawList->AddRectFilled(lowest, highest, Painter::pack(fill));
    drawList->AddRect(lowest, highest, Painter::pack(outline), 0.0f, 0, ScreenScale::pixels(LineUnits));
}

void WorldBox::drawLine(const Vec3& from, const Vec3& to, const Color& color, float thickness) {
    const CameraView camera = Camera::current();
    if (camera.valid) addLine(camera, camera.toView(from), camera.toView(to), color, thickness);
}

void WorldBox::drawTracer(const Vec3& target, const Color& color, float thickness) {
    const CameraView camera = Camera::current();
    if (!camera.valid) return;
    addLine(camera, { 0.0f, 0.0f, TracerStartDepth }, camera.toView(target), color, thickness);
}
