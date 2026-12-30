#include "CommandQueues.h"

size_t CommandQueues::readableBytes(const void* address) {
    MEMORY_BASIC_INFORMATION region{};
    if (!VirtualQuery(address, &region, sizeof(region)) || region.State != MEM_COMMIT || (region.Protect & (PAGE_NOACCESS | PAGE_GUARD))) return 0;
    return static_cast<const uint8_t*>(region.BaseAddress) + region.RegionSize - static_cast<const uint8_t*>(address);
}

void* CommandQueues::pointerAt(const void* object, size_t offset) {
    void* pointer = nullptr;
    std::memcpy(&pointer, static_cast<const uint8_t*>(object) + offset, sizeof(pointer));
    return pointer;
}

bool CommandQueues::isKnown(const void* queue) {
    return queue && std::any_of(knownQueues.begin(), knownQueues.end(), [queue](const auto& known) { return known.load(std::memory_order_relaxed) == queue; });
}

ID3D12CommandQueue* CommandQueues::ownerOf(const IDXGISwapChain* swapChain) {
    const size_t offset = queueOffset;
    if (!offset || readableBytes(swapChain) < offset + sizeof(void*)) return nullptr;
    void* owner = pointerAt(swapChain, offset);
    return isKnown(owner) ? static_cast<ID3D12CommandQueue*>(owner) : nullptr;
}

bool CommandQueues::belongsTo(ID3D12CommandQueue* queue, ID3D12Device* device) {
    Microsoft::WRL::ComPtr<ID3D12Device> owner;
    return SUCCEEDED(queue->GetDevice(IID_PPV_ARGS(&owner))) && owner.Get() == device;
}

CommandQueues::IgnoreScope::IgnoreScope() { ++ignoring; }
CommandQueues::IgnoreScope::~IgnoreScope() { --ignoring; }

void CommandQueues::learnLayout(IDXGISwapChain* swapChain, ID3D12CommandQueue* queue) {
    const size_t readable = std::min(readableBytes(swapChain), SearchedBytes);
    for (size_t offset = sizeof(void*); offset + sizeof(void*) <= readable; offset += sizeof(void*)) {
        if (pointerAt(swapChain, offset) == queue) {
            queueOffset = offset;
            return;
        }
    }
}

void CommandQueues::remember(ID3D12CommandQueue* queue) {
    if (ignoring > 0 || latestQueueOnThread == queue || queue->GetDesc().Type != D3D12_COMMAND_LIST_TYPE_DIRECT) return;
    latestQueueOnThread = queue;
    if (isKnown(queue)) return;
    for (auto& known : knownQueues) {
        ID3D12CommandQueue* empty = nullptr;
        if (known.compare_exchange_strong(empty, queue)) return;
    }
}

bool CommandQueues::mayOwn(ID3D12CommandQueue* queue, IDXGISwapChain* swapChain) {
    const ID3D12CommandQueue* owner = ownerOf(swapChain);
    return !owner || owner == queue;
}

ID3D12CommandQueue* CommandQueues::findFor(IDXGISwapChain* swapChain, ID3D12Device* device) {
    if (ID3D12CommandQueue* owner = ownerOf(swapChain)) return owner;
    return latestQueueOnThread && belongsTo(latestQueueOnThread, device) ? latestQueueOnThread : nullptr;
}
