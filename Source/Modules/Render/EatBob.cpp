#include "EatBob.h"

EatBob::EatBob() : Module("EatBob", "Changes how your hand moves while you eat or drink", Category::Render) {
    worksOnLatest = true;
    bobHeight = add<SliderSetting>("Bob Height", 0.1f, 0.0f, 1.0f, 0.01f);
    bobSpeed = add<SliderSetting>("Bob Speed", 1.0f, 0.0f, 5.0f, 0.1f);
    offsetX = add<SliderSetting>("Offset X", 0.55f, -2.0f, 2.0f, 0.05f);
    offsetY = add<SliderSetting>("Offset Y", -0.5f, -2.0f, 2.0f, 0.05f);
    offsetZ = add<SliderSetting>("Offset Z", 0.0f, -2.0f, 2.0f, 0.05f);
    rotationX = add<SliderSetting>("Rotation X", 10.0f, -180.0f, 180.0f, 1.0f);
    rotationY = add<SliderSetting>("Rotation Y", 90.0f, -180.0f, 180.0f, 1.0f);
    rotationZ = add<SliderSetting>("Rotation Z", 30.0f, -180.0f, 180.0f, 1.0f);
    add<ButtonSetting>("Reset", [this] { resetSliders(); });
}

void EatBob::apply(Matrix4& matrix, float ticksLeft, float duration) const {
    const float remaining = std::clamp(ticksLeft / duration, 0.0f, 1.0f);
    const float raised = 1.0f - std::pow(remaining, RaisePower);
    const float bob = 1.0f - remaining > BobStart ? std::abs(std::cos(ticksLeft / TicksPerBob * Matrix4::Pi * bobSpeed->value)) * bobHeight->value : 0.0f;
    matrix.translate({ 0.0f, bob, 0.0f });
    matrix.translate(Vec3{ offsetX->value, offsetY->value, offsetZ->value } * raised);
    matrix.rotateY(rotationY->value * raised);
    matrix.rotateX(rotationX->value * raised);
    matrix.rotateZ(rotationZ->value * raised);
}
