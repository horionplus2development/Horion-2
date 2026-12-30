#include "Tracers.h"

Tracers::Tracers() : Module("Tracers", "Draws lines to players and mobs", Category::Render) {
    worksOnLatest = true;
    mobs = add<ToggleSetting>("Mobs", false);
    playerColor = add<ColorSetting>("Player Color", 0.0f, 0.0f, 1.0f);
    friendColor = add<ColorSetting>("Friend Color", 0.5f, 0.6f, 1.0f);
    mobColor = add<ColorSetting>("Mob Color", 0.0f, 0.65f, 1.0f);
    thickness = add<SliderSetting>("Thickness", 1.5f, 1.0f, 5.0f, 0.5f);
    mobColor->showWhen([this] { return mobs->value.load(); });
}

void Tracers::onDisable() { entities.set({}); }
void Tracers::onFrameEnd(LocalPlayer* player) { entities.set(EntityView::collect(player, mobs->value)); }

void Tracers::onRenderWorld() {
    for (const EntityView& entity : entities.get()) {
        const ColorSetting* color = entity.isFriend ? friendColor : entity.isPlayer ? playerColor : mobColor;
        WorldBox::drawTracer(entity.center, color->get(), thickness->value);
    }
}
