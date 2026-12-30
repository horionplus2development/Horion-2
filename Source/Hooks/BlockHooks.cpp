#include "BlockHooks.h"
#include "HookManager.h"
#include <Memory/Access.h>
#include <Memory/VtableIndices.h>
#include <Render/Search.h>

void BlockHooks::install(BlockSource* region, Search* observer) {
    if (search) return;
    search = observer;
    const uintptr_t target = reinterpret_cast<const uintptr_t*>(Memory::vtableOf(region))[VtableIndices::BlockSource::GetBlock];
    if (HookManager::create("BlockSource::getBlock", target, &getBlockDetour, &originalGetBlock)) HookManager::enable(target);
}

const Block* BlockHooks::getBlockDetour(BlockSource* region, const BlockPos* position) {
    const Block* block = originalGetBlock(region, position);
    if (block && position) search->observe(*position, *block);
    return block;
}
