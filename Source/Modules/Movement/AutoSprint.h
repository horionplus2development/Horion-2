#pragma once

#include <Modules/Module.h>

class AutoSprint : public Module {
public:
    AutoSprint();

    void onDisable() override;
    void onTick(LocalPlayer* player) override;

private:
    static void holdSprint(LocalPlayer* player, bool held);

    void sprintWithKey(LocalPlayer* player, bool wanted);

    std::atomic<bool> holding = false;
};
