#include "DirectX11Backend.h"
#include <Core/Logger.h>

DirectX11Backend::~DirectX11Backend() {
    if (attached) ImGui_ImplDX11_Shutdown();
}

GraphicsBackend::StartResult DirectX11Backend::start(IDXGISwapChain* swapChain) {
    if (FAILED(swapChain->GetDevice(IID_PPV_ARGS(&device)))) return StartResult::Failed;
    device->GetImmediateContext(&context);
    attached = ImGui_ImplDX11_Init(device.Get(), context.Get());
    if (!attached || !ImGui_ImplDX11_CreateDeviceObjects()) return StartResult::Failed;
    Logger::info("Drawing with DirectX 11, feature level 0x{:X}", static_cast<int>(device->GetFeatureLevel()));
    return StartResult::Ready;
}

bool DirectX11Backend::canDrawTo(IDXGISwapChain* swapChain) {
    Microsoft::WRL::ComPtr<ID3D11Device> owner;
    return SUCCEEDED(device->GetDeviceRemovedReason()) && SUCCEEDED(swapChain->GetDevice(IID_PPV_ARGS(&owner))) && owner == device;
}

void DirectX11Backend::beginFrame() { ImGui_ImplDX11_NewFrame(); }

void DirectX11Backend::draw(IDXGISwapChain* swapChain, ImDrawData* drawData) {
    Microsoft::WRL::ComPtr<ID3D11Texture2D> backBuffer;
    Microsoft::WRL::ComPtr<ID3D11RenderTargetView> target;
    if (FAILED(swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer))) || FAILED(device->CreateRenderTargetView(backBuffer.Get(), nullptr, &target))) return;
    const RenderTargetScope scope(context.Get(), target.Get());
    ImGui_ImplDX11_RenderDrawData(drawData);
}
