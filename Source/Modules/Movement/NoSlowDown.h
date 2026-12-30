#pragma once

#include <Modules/Module.h>

class NoSlowDown : public Module {
public:
    NoSlowDown();

    bool skipsItems() const { return isEnabled() && items->value; }
    bool skipsBlocks() const { return isEnabled() && blocks->value; }
    bool skipsSneaking() const { return isEnabled() && sneaking->value; }

private:
    ToggleSetting* items;
    ToggleSetting* blocks;
    ToggleSetting* sneaking;
};
