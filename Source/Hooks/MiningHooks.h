#pragma once

#include <Actor/Actor.h>
#include <Game/GameMode.h>

class MiningHooks {
public:
    static bool install();

private:
    static bool startDestroyDetour(GameMode* gameMode, const BlockPos* position, uint8_t face, bool* destroyed);
    static void stopDestroyDetour(GameMode* gameMode, const BlockPos* position);
    static bool buildBlockDetour(GameMode* gameMode, const BlockPos* position, uint8_t face, bool simulated);
    static bool latestBuildBlockDetour(GameMode* gameMode, const BlockPos* position, uint8_t face, bool simulated, bool extra);
    static bool attackDetour(GameMode* gameMode, Actor* target, const Vec3* hitPosition);

    static inline bool (*originalStartDestroy)(GameMode*, const BlockPos*, uint8_t, bool*) = nullptr;
    static inline void (*originalStopDestroy)(GameMode*, const BlockPos*) = nullptr;
    static inline bool (*originalBuildBlock)(GameMode*, const BlockPos*, uint8_t, bool) = nullptr;
    static inline bool (*originalLatestBuildBlock)(GameMode*, const BlockPos*, uint8_t, bool, bool) = nullptr;
    static inline bool (*originalAttack)(GameMode*, Actor*, const Vec3*) = nullptr;
};
