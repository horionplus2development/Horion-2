#pragma once

#include "GameVersion.h"
#include <cstddef>
#include <string_view>

template <typename Value> class Versioned {
public:
    constexpr Versioned(Value older, Value latest) : older(older), latest(latest) {}
    operator Value() const { return GameVersion::isLatest() ? latest : older; }

private:
    Value older;
    Value latest;
};

using Offset = Versioned<int>;
using Index = Versioned<size_t>;
using Signature = Versioned<std::string_view>;
