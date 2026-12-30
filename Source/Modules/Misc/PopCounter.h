#pragma once

#include <Modules/Module.h>

class PopCounter : public Module {
public:
    PopCounter();

    void onTotemPop(Actor* actor) override;

private:
    ToggleSetting* friends;
};
