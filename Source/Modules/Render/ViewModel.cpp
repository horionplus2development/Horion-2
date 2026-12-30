#include "ViewModel.h"

ViewModel::ViewModel() : Module("ViewModel", "Moves and resizes the items in your hands", Category::Render) {
    worksOnLatest = true;
    leftHand = add<ToggleSetting>("Left Hand", false);
    hands[MainHand] = addHand("");
    hands[Offhand] = addHand("Offhand ");
    add<ButtonSetting>("Reset", [this] { resetSliders(); });
}

ViewModel::HandSettings ViewModel::addHand(const std::string& prefix) {
    HandSettings hand{};
    hand.offsetX = add<SliderSetting>(prefix + "Offset X", 0.0f, -2.0f, 2.0f, 0.05f);
    hand.offsetY = add<SliderSetting>(prefix + "Offset Y", 0.0f, -2.0f, 2.0f, 0.05f);
    hand.offsetZ = add<SliderSetting>(prefix + "Offset Z", 0.0f, -2.0f, 2.0f, 0.05f);
    hand.scale = add<SliderSetting>(prefix + "Scale", 1.0f, 0.1f, 3.0f, 0.05f);
    return hand;
}

void ViewModel::move(Matrix4& matrix, Hand hand) const {
    const HandSettings& settings = hands[hand];
    matrix.translate({ settings.offsetX->value, settings.offsetY->value, settings.offsetZ->value });
    if (leftHand->value) matrix.mirrorX();
}

void ViewModel::moveInView(Matrix4& matrix, const Matrix4& view, Hand hand) const {
    const HandSettings& settings = hands[hand];
    const float* camera = view.values;
    for (int column = 0; leftHand->value && column < 4; ++column) {
        float* moved = matrix.values + column * 4;
        float side = 0.0f;
        for (int row = 0; row < 3; ++row) side += camera[row] * (moved[row] - camera[12 + row] * moved[3]);
        for (int row = 0; row < 3; ++row) moved[row] -= 2.0f * side * camera[row];
    }
    for (int row = 0; row < 3; ++row)
        matrix.values[12 + row] += camera[row] * settings.offsetX->value + camera[4 + row] * settings.offsetY->value + camera[8 + row] * settings.offsetZ->value;
}

void ViewModel::resize(Matrix4& matrix, Hand hand) const { matrix.scale(hands[hand].scale->value); }
