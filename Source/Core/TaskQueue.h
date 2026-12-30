#pragma once

#include <functional>
#include <mutex>
#include <utility>
#include <vector>

template <typename... Arguments> class TaskQueue {
public:
    using Task = std::function<void(Arguments...)>;

    void post(Task task) {
        std::lock_guard lock(mutex);
        pending.push_back(std::move(task));
    }

    void runPending(Arguments... arguments) {
        std::vector<Task> tasks;
        {
            std::lock_guard lock(mutex);
            tasks.swap(pending);
        }
        for (const Task& task : tasks) task(arguments...);
    }

    void clear() {
        std::lock_guard lock(mutex);
        pending.clear();
    }

private:
    std::mutex mutex;
    std::vector<Task> pending;
};
