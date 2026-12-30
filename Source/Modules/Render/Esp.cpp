#include "Esp.h"

Esp::Esp() : Module("ESP", "Draws boxes around players and mobs through walls", Category::Render) {
    worksOnLatest = true;
    mode = add<ModeSetting>("Mode", std::vector<std::string>{ "3D", "2D" });
    mobs = add<ToggleSetting>("Mobs", false);
    playerColor = add<ColorSetting>("Player Color", 0.0f, 0.0f, 1.0f);
    friendColor = add<ColorSetting>("Friend Color", 0.5f, 0.6f, 1.0f);
    mobColor = add<ColorSetting>("Mob Color", 0.0f, 0.65f, 1.0f);
    fill = add<SliderSetting>("Fill", 0.15f, 0.0f, 1.0f, 0.05f);
    mobColor->showWhen([this] { return mobs->value.load(); });
}

void Esp::onDisable() { entities.set({}); }
void Esp::onFrameEnd(LocalPlayer* player) { entities.set(EntityView::collect(player, mobs->value)); }

void Esp::onRenderWorld() {
    if (mode->selected == ThreeDimensional) drawEntities(&WorldBox::draw);
}

void Esp::onRender() {
    if (mode->selected == Flat) drawEntities(&WorldBox::drawFlat);
}

void Esp::drawEntities(DrawBox drawBox) const {
    for (const EntityView& entity : entities.get()) {
        const ColorSetting* color = entity.isFriend ? friendColor : entity.isPlayer ? playerColor : mobColor;
        const Color outline = color->get();
        Color inside = outline;
        inside.alpha *= fill->value;
        drawBox(entity.center, entity.size, inside, outline);
    }
}
