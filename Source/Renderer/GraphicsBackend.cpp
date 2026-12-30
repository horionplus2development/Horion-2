#include "GraphicsBackend.h"
#include "DirectX11Backend.h"
#include "DirectX12Backend.h"

std::unique_ptr<GraphicsBackend> GraphicsBackend::createFor(IDXGISwapChain* swapChain) {
    Microsoft::WRL::ComPtr<ID3D12Device> directX12;
    if (SUCCEEDED(swapChain->GetDevice(IID_PPV_ARGS(&directX12)))) return std::make_unique<DirectX12Backend>();
    Microsoft::WRL::ComPtr<ID3D11Device> directX11;
    if (SUCCEEDED(swapChain->GetDevice(IID_PPV_ARGS(&directX11)))) return std::make_unique<DirectX11Backend>();
    return nullptr;
}
