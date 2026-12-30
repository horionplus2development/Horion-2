#pragma once

#include <mutex>
#include <utility>

template <typename Value> class Shared {
public:
    void set(Value updated) {
        std::lock_guard lock(mutex);
        value = std::move(updated);
    }

    Value get() const {
        std::lock_guard lock(mutex);
        return value;
    }

private:
    mutable std::mutex mutex;
    Value value{};
};
