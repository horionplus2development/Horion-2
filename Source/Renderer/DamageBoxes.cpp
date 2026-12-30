#include "DamageBoxes.h"

void DamageBoxes::show(const BlockPos& block, float damage) {
    std::erase_if(boxes, [&block](const DamageBox& box) { return box.block == block; });
    boxes.push_back({ block, damage, Clock::now(), 1.0f });
}

void DamageBoxes::clear() {
    boxes.clear();
    labels.set({});
}

void DamageBoxes::update(bool showsDamage, float seconds) {
    const Clock::time_point now = Clock::now();
    for (DamageBox& box : boxes) box.opacity = 1.0f - std::chrono::duration<float>(now - box.shown).count() / seconds;
    std::erase_if(boxes, [](const DamageBox& box) { return box.opacity <= 0.0f; });
    const CameraView camera = Camera::current();
    std::vector<Label> visible;
    for (const DamageBox& box : boxes) {
        const Vec3 view = camera.toView(box.block.center());
        if (!showsDamage || !camera.valid || view.z < CameraView::NearestDepth) continue;
        const ImVec2 screen(camera.screenSize.x, camera.screenSize.y);
        const float blockHeight = screen.y * 0.5f * camera.fieldOfView.y / view.z;
        const float height =
            std::clamp(blockHeight * TextPerBlock, ScreenScale::pixelsOn(camera.screenSize, SmallestText), ScreenScale::pixelsOn(camera.screenSize, LargestText));
        visible.push_back({ camera.toScreen(view, screen), height, std::format("{:.1f}", box.damage) });
    }
    labels.set(std::move(visible));
}

void DamageBoxes::drawBoxes(const Color& color, float fill) const {
    for (const DamageBox& box : boxes) {
        Color outline = color;
        outline.alpha *= box.opacity;
        Color inside = outline;
        inside.alpha *= fill;
        WorldBox::draw(box.block.center(), { 1.0f, 1.0f, 1.0f }, inside, outline);
    }
}

void DamageBoxes::drawDamage() const {
    const Painter painter(ImGui::GetBackgroundDrawList(), SmallestText);
    for (const Label& label : labels.get()) {
        const ImVec2 corner(label.center.x - painter.textWidth(label.text, label.height) * 0.5f, label.center.y - label.height * 0.5f);
        painter.stretchedText(corner, label.height, White, label.text);
    }
}
