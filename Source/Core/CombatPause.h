#pragma once

#include <algorithm>
#include <array>

class CombatPause {
public:
    enum Phase { Attack, Break, Place, PhaseCount };

    static void hold(Phase phase, int ticks) { ticksLeft[phase] = std::max(ticksLeft[phase], ticks); }

    static void hold(int ticks) {
        for (int& left : ticksLeft) left = std::max(left, ticks);
    }

    static bool isActive(Phase phase) { return paused[phase]; }

    static void advance() {
        for (int phase = 0; phase < PhaseCount; ++phase) {
            paused[phase] = ticksLeft[phase] > 0;
            if (paused[phase]) --ticksLeft[phase];
        }
    }

private:
    static inline std::array<int, PhaseCount> ticksLeft{};
    static inline std::array<bool, PhaseCount> paused{};
};
