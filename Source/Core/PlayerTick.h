#pragma once

#include "TaskQueue.h"

class LocalPlayer;

class PlayerTick {
public:
    static inline TaskQueue<LocalPlayer*> tasks;

    static void post(std::function<void(LocalPlayer*)> task) { tasks.post(std::move(task)); }
    static void runPending(LocalPlayer* player) { tasks.runPending(player); }
    static void clear() { tasks.clear(); }
};
