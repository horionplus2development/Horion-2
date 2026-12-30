#pragma once

#include <Modules/Module.h>

class TimeChanger : public Module {
public:
    TimeChanger();

    void onUpdate(LocalPlayer* player) override;
    int getTime() const;

private:
    SliderSetting* time;
};
