#pragma once

#include <windows.h>
#include <d3d12.h>
#include <dxgi.h>
#include <wrl/client.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <cstring>

class CommandQueues {
public:
    class IgnoreScope {
    public:
        IgnoreScope();
        ~IgnoreScope();
        IgnoreScope(const IgnoreScope&) = delete;
        IgnoreScope& operator=(const IgnoreScope&) = delete;
    };

    static void learnLayout(IDXGISwapChain* swapChain, ID3D12CommandQueue* queue);
    static void remember(ID3D12CommandQueue* queue);
    static bool mayOwn(ID3D12CommandQueue* queue, IDXGISwapChain* swapChain);
    static ID3D12CommandQueue* findFor(IDXGISwapChain* swapChain, ID3D12Device* device);

private:
    static constexpr size_t SearchedBytes = 0x800;
    static constexpr size_t MaxKnownQueues = 32;

    static size_t readableBytes(const void* address);
    static void* pointerAt(const void* object, size_t offset);
    static bool isKnown(const void* queue);
    static ID3D12CommandQueue* ownerOf(const IDXGISwapChain* swapChain);
    static bool belongsTo(ID3D12CommandQueue* queue, ID3D12Device* device);

    static inline std::atomic<size_t> queueOffset = 0;
    static inline std::array<std::atomic<ID3D12CommandQueue*>, MaxKnownQueues> knownQueues{};
    static inline thread_local ID3D12CommandQueue* latestQueueOnThread = nullptr;
    static inline thread_local int ignoring = 0;
};
