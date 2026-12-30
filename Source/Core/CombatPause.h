#pragma once

#include <algorithm>

class CombatPause {
public:
    static void hold(int ticks) { ticksLeft = std::max(ticksLeft, ticks); }
    static bool isActive() { return paused; }

    static bool advance() {
        paused = ticksLeft > 0;
        if (paused) --ticksLeft;
        return paused;
    }

private:
    static inline int ticksLeft = 0;
    static inline bool paused = false;
};
