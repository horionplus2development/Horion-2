#pragma once

#include <Modules/Module.h>

class ChatOffset : public Module {
public:
    ChatOffset();

    static Vec2 current();

private:
    SliderSetting* offsetX;
    SliderSetting* offsetY;
};
