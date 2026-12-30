#pragma once

#include <Math/Vector.h>

class Block;
class BlockSource;
class Search;

class BlockHooks {
public:
    static void install(BlockSource* region, Search* observer);

private:
    static const Block* getBlockDetour(BlockSource* region, const BlockPos* position);

    static inline const Block* (*originalGetBlock)(BlockSource*, const BlockPos*) = nullptr;
    static inline Search* search = nullptr;
};
