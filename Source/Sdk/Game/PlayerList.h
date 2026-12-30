#pragma once

#include "GameString.h"
#include <Memory/Access.h>
#include <Memory/Offsets.h>
#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

class PlayerList {
public:
    std::vector<std::string> getNames() const {
        std::vector<std::string> names;
        const void* end = Memory::field<const void*>(this, Offsets::PlayerList::End);
        const size_t count = std::min(Memory::field<size_t>(this, Offsets::PlayerList::Count), MostPlayers);
        const void* node = end ? Memory::field<const void*>(end, 0) : nullptr;
        for (size_t index = 0; index < count && node && node != end; ++index) {
            names.emplace_back(Memory::field<GameString>(node, Offsets::PlayerList::NodeName).view());
            node = Memory::field<const void*>(node, 0);
        }
        return names;
    }

private:
    static constexpr size_t MostPlayers = 1000;
};
