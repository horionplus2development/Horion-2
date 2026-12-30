#pragma once

#include "TaskQueue.h"

class GameThread {
public:
    static inline TaskQueue<> tasks;

    static void post(std::function<void()> task) { tasks.post(std::move(task)); }
    static void runPending() { tasks.runPending(); }
};
