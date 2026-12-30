#include "DirectX12Backend.h"
#include "CommandQueues.h"
#include <Core/Logger.h>

D3D12_RESOURCE_BARRIER DirectX12Backend::transition(ID3D12Resource* resource, D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after) {
    D3D12_RESOURCE_BARRIER barrier{};
    barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barrier.Transition.pResource = resource;
    barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    barrier.Transition.StateBefore = before;
    barrier.Transition.StateAfter = after;
    return barrier;
}

DirectX12Backend::~DirectX12Backend() {
    const CommandQueues::IgnoreScope ignore;
    if (presentQueue && fence && SUCCEEDED(presentQueue->Signal(fence.Get(), ++lastFenceValue))) waitFor(lastFenceValue, ShutdownTimeoutMilliseconds);
    if (attached) ImGui_ImplDX12_Shutdown();
    if (fenceEvent) CloseHandle(fenceEvent);
}

GraphicsBackend::StartResult DirectX12Backend::start(IDXGISwapChain* swapChain) {
    if (!device && FAILED(swapChain->GetDevice(IID_PPV_ARGS(&device)))) return StartResult::Failed;
    presentQueue = CommandQueues::findFor(swapChain, device.Get());
    if (!presentQueue) return StartResult::Waiting;
    DXGI_SWAP_CHAIN_DESC description{};
    if (FAILED(swapChain->GetDesc(&description)) || !createResources()) return StartResult::Failed;
    format = description.BufferDesc.Format;
    ImGui_ImplDX12_InitInfo info;
    info.Device = device.Get();
    info.CommandQueue = uploadQueue.Get();
    info.NumFramesInFlight = FrameCount;
    info.RTVFormat = format;
    info.SrvDescriptorHeap = textureHeap.Get();
    info.SrvDescriptorAllocFn = takeDescriptor;
    info.SrvDescriptorFreeFn = returnDescriptor;
    info.UserData = this;
    attached = ImGui_ImplDX12_Init(&info);
    if (!attached || !ImGui_ImplDX12_CreateDeviceObjects()) return StartResult::Failed;
    Logger::info("Drawing with DirectX 12, {} back buffers, format {}", description.BufferCount, static_cast<int>(format));
    return StartResult::Ready;
}

bool DirectX12Backend::createResources() {
    const D3D12_DESCRIPTOR_HEAP_DESC targetDescription{ D3D12_DESCRIPTOR_HEAP_TYPE_RTV, 1, D3D12_DESCRIPTOR_HEAP_FLAG_NONE, 0 };
    const D3D12_DESCRIPTOR_HEAP_DESC textureDescription{ D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, DescriptorCount, D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE, 0 };
    const D3D12_COMMAND_QUEUE_DESC queueDescription{ D3D12_COMMAND_LIST_TYPE_DIRECT };
    if (FAILED(device->CreateDescriptorHeap(&targetDescription, IID_PPV_ARGS(&targetHeap))) ||
        FAILED(device->CreateDescriptorHeap(&textureDescription, IID_PPV_ARGS(&textureHeap))))
        return false;
    if (FAILED(device->CreateCommandQueue(&queueDescription, IID_PPV_ARGS(&uploadQueue))) || FAILED(device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence))))
        return false;
    for (Frame& frame : frames) {
        if (FAILED(device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&frame.allocator)))) return false;
    }
    if (FAILED(device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, frames[0].allocator.Get(), nullptr, IID_PPV_ARGS(&commands))) || FAILED(commands->Close()))
        return false;
    descriptorSize = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
    for (UINT index = DescriptorCount; index > 0; --index) freeDescriptors.push_back(index - 1);
    fenceEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    return fenceEvent != nullptr;
}

void DirectX12Backend::takeDescriptor(ImGui_ImplDX12_InitInfo* info, D3D12_CPU_DESCRIPTOR_HANDLE* cpu, D3D12_GPU_DESCRIPTOR_HANDLE* gpu) {
    auto* backend = static_cast<DirectX12Backend*>(info->UserData);
    const UINT index = backend->freeDescriptors.empty() ? 0 : backend->freeDescriptors.back();
    if (!backend->freeDescriptors.empty()) backend->freeDescriptors.pop_back();
    cpu->ptr = backend->textureHeap->GetCPUDescriptorHandleForHeapStart().ptr + static_cast<SIZE_T>(index) * backend->descriptorSize;
    gpu->ptr = backend->textureHeap->GetGPUDescriptorHandleForHeapStart().ptr + static_cast<UINT64>(index) * backend->descriptorSize;
}

void DirectX12Backend::returnDescriptor(ImGui_ImplDX12_InitInfo* info, D3D12_CPU_DESCRIPTOR_HANDLE cpu, D3D12_GPU_DESCRIPTOR_HANDLE) {
    auto* backend = static_cast<DirectX12Backend*>(info->UserData);
    const SIZE_T start = backend->textureHeap->GetCPUDescriptorHandleForHeapStart().ptr;
    backend->freeDescriptors.push_back(static_cast<UINT>((cpu.ptr - start) / backend->descriptorSize));
}

bool DirectX12Backend::canDrawTo(IDXGISwapChain* swapChain) {
    Microsoft::WRL::ComPtr<ID3D12Device> owner;
    const bool sameDevice = SUCCEEDED(swapChain->GetDevice(IID_PPV_ARGS(&owner))) && owner == device;
    return sameDevice && SUCCEEDED(device->GetDeviceRemovedReason()) && CommandQueues::mayOwn(presentQueue.Get(), swapChain);
}

void DirectX12Backend::beginFrame() { ImGui_ImplDX12_NewFrame(); }

bool DirectX12Backend::waitFor(UINT64 value, DWORD milliseconds) {
    if (fence->GetCompletedValue() >= value) return true;
    if (FAILED(fence->SetEventOnCompletion(value, fenceEvent))) return false;
    WaitForSingleObject(fenceEvent, milliseconds);
    return fence->GetCompletedValue() >= value;
}

void DirectX12Backend::draw(IDXGISwapChain* swapChain, ImDrawData* drawData) {
    const CommandQueues::IgnoreScope ignore;
    Frame& frame = frames[frameIndex];
    Microsoft::WRL::ComPtr<IDXGISwapChain3> swapChain3;
    Microsoft::WRL::ComPtr<ID3D12Resource> backBuffer;
    if (!waitFor(frame.fenceValue, FrameTimeoutMilliseconds) || FAILED(swapChain->QueryInterface(IID_PPV_ARGS(&swapChain3)))) return;
    if (FAILED(swapChain3->GetBuffer(swapChain3->GetCurrentBackBufferIndex(), IID_PPV_ARGS(&backBuffer))) || backBuffer->GetDesc().Format != format) return;
    if (FAILED(frame.allocator->Reset()) || FAILED(commands->Reset(frame.allocator.Get(), nullptr))) return;
    const D3D12_CPU_DESCRIPTOR_HANDLE target = targetHeap->GetCPUDescriptorHandleForHeapStart();
    device->CreateRenderTargetView(backBuffer.Get(), nullptr, target);
    const D3D12_RESOURCE_BARRIER toTarget = transition(backBuffer.Get(), D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
    const D3D12_RESOURCE_BARRIER toPresent = transition(backBuffer.Get(), D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
    commands->ResourceBarrier(1, &toTarget);
    commands->OMSetRenderTargets(1, &target, FALSE, nullptr);
    commands->SetDescriptorHeaps(1, textureHeap.GetAddressOf());
    ImGui_ImplDX12_RenderDrawData(drawData, commands.Get());
    commands->ResourceBarrier(1, &toPresent);
    if (FAILED(commands->Close())) return;
    ID3D12CommandList* lists[] = { commands.Get() };
    presentQueue->ExecuteCommandLists(1, lists);
    frame.fenceValue = ++lastFenceValue;
    presentQueue->Signal(fence.Get(), lastFenceValue);
    frameIndex = (frameIndex + 1) % frames.size();
}
