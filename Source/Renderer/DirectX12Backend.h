#pragma once

#include "GraphicsBackend.h"
#include <d3d12.h>
#include <dxgi1_4.h>
#include <wrl/client.h>
#include <ImGui/Imgui.h>
#include <ImGui/Imgui_impl_dx12.h>
#include <array>
#include <vector>

class DirectX12Backend : public GraphicsBackend {
public:
    DirectX12Backend() = default;
    ~DirectX12Backend() override;
    DirectX12Backend(const DirectX12Backend&) = delete;
    DirectX12Backend& operator=(const DirectX12Backend&) = delete;

    StartResult start(IDXGISwapChain* swapChain) override;
    bool canDrawTo(IDXGISwapChain* swapChain) override;
    void beginFrame() override;
    void draw(IDXGISwapChain* swapChain, ImDrawData* drawData) override;

private:
    static constexpr DWORD FrameTimeoutMilliseconds = 100;
    static constexpr DWORD ShutdownTimeoutMilliseconds = 2000;

    static D3D12_RESOURCE_BARRIER transition(ID3D12Resource* resource, D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after);

    static constexpr UINT FrameCount = 4;
    static constexpr UINT DescriptorCount = 64;

    struct Frame {
        Microsoft::WRL::ComPtr<ID3D12CommandAllocator> allocator;
        UINT64 fenceValue = 0;
    };

    static void takeDescriptor(ImGui_ImplDX12_InitInfo* info, D3D12_CPU_DESCRIPTOR_HANDLE* cpu, D3D12_GPU_DESCRIPTOR_HANDLE* gpu);
    static void returnDescriptor(ImGui_ImplDX12_InitInfo* info, D3D12_CPU_DESCRIPTOR_HANDLE cpu, D3D12_GPU_DESCRIPTOR_HANDLE gpu);

    bool createResources();
    bool waitFor(UINT64 value, DWORD milliseconds);

    Microsoft::WRL::ComPtr<ID3D12Device> device;
    Microsoft::WRL::ComPtr<ID3D12CommandQueue> presentQueue;
    Microsoft::WRL::ComPtr<ID3D12CommandQueue> uploadQueue;
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> targetHeap;
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> textureHeap;
    Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> commands;
    Microsoft::WRL::ComPtr<ID3D12Fence> fence;
    HANDLE fenceEvent = nullptr;
    UINT64 lastFenceValue = 0;
    std::array<Frame, FrameCount> frames;
    size_t frameIndex = 0;
    UINT descriptorSize = 0;
    std::vector<UINT> freeDescriptors;
    DXGI_FORMAT format = DXGI_FORMAT_UNKNOWN;
    bool attached = false;
};
