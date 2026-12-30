#pragma once

#include <Game/GameString.h>
#include <Memory/Access.h>
#include <Memory/Offsets.h>
#include <algorithm>
#include <cstdint>
#include <iterator>
#include <string_view>

class Block {
public:
    const void* getLegacy() const { return Memory::field<const void*>(this, Offsets::Block::Legacy); }

    std::string_view getName() const {
        const void* legacy = getLegacy();
        return legacy ? Memory::field<GameString>(legacy, Offsets::BlockLegacy::Name).view() : std::string_view();
    }

    uint32_t getRuntimeId() const { return Memory::field<uint32_t>(this, Offsets::Block::RuntimeId); }

    bool isAir() const {
        const std::string_view name = getName();
        return name.empty() || name == "air";
    }

    bool isReplaceable() const {
        static constexpr std::string_view Replaceable[] = {
            "water",
            "flowing_water",
            "lava",
            "flowing_lava",
            "fire",
            "soul_fire",
            "short_grass",
            "tall_grass",
            "fern",
            "large_fern",
            "deadbush",
            "seagrass",
            "tall_seagrass",
            "snow_layer",
            "vine",
            "glow_lichen",
            "structure_void",
            "light_block",
            "crimson_roots",
            "warped_roots",
        };
        return isAir() || std::find(std::begin(Replaceable), std::end(Replaceable), getName()) != std::end(Replaceable);
    }
};
