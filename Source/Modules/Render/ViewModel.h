#pragma once

#include <Modules/Module.h>

class ViewModel : public Module {
public:
    enum Hand { MainHand, Offhand };

    ViewModel();

    bool isLeftHanded() const { return isEnabled() && leftHand->value; }
    void move(Matrix4& matrix, Hand hand) const;
    void moveInView(Matrix4& matrix, const Matrix4& view, Hand hand) const;
    void resize(Matrix4& matrix, Hand hand) const;

private:
    struct HandSettings {
        SliderSetting* offsetX;
        SliderSetting* offsetY;
        SliderSetting* offsetZ;
        SliderSetting* scale;
    };

    HandSettings addHand(const std::string& prefix);

    ToggleSetting* leftHand;
    HandSettings hands[2];
};
