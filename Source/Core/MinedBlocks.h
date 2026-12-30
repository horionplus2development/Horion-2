#pragma once

#include <Math/Vector.h>
#include <Network/Packet.h>
#include <algorithm>
#include <vector>

class MinedBlocks {
public:
    static void read(Packet& packet) {
        auto* levelEvent = packet.as<LevelEventPacket>();
        if (!levelEvent || levelEvent->event() != LevelEvent::StartCracking) return;
        const BlockPos position = BlockPos::containing(levelEvent->position());
        if (!isIn(ownBlocks, position)) remember(blocks, position);
    }

    static void startOwn(const BlockPos& position) { remember(ownBlocks, position); }
    static bool contains(const BlockPos& position) { return isIn(blocks, position); }
    static bool isOwn(const BlockPos& position) { return isIn(ownBlocks, position); }

    static void tick(bool isMining) {
        if (isMining && !ownBlocks.empty()) ownBlocks.back().ticksLeft = RememberedTicks;
        age(blocks);
        age(ownBlocks);
    }

    static void clear() {
        blocks.clear();
        ownBlocks.clear();
    }

private:
    static constexpr int RememberedTicks = 100;

    struct MinedBlock {
        BlockPos position;
        int ticksLeft;
    };

    static bool isIn(const std::vector<MinedBlock>& list, const BlockPos& position) {
        return std::any_of(list.begin(), list.end(), [&position](const MinedBlock& block) { return block.position == position; });
    }

    static void remember(std::vector<MinedBlock>& list, const BlockPos& position) {
        std::erase_if(list, [&position](const MinedBlock& block) { return block.position == position; });
        list.push_back({ position, RememberedTicks });
    }

    static void age(std::vector<MinedBlock>& list) {
        for (MinedBlock& block : list) --block.ticksLeft;
        std::erase_if(list, [](const MinedBlock& block) { return block.ticksLeft <= 0; });
    }

    static inline std::vector<MinedBlock> blocks;
    static inline std::vector<MinedBlock> ownBlocks;
};
