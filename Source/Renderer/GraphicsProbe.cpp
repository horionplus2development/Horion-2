#include "GraphicsProbe.h"
#include "CommandQueues.h"
#include <Core/Logger.h>
#include <Memory/VtableIndices.h>

uintptr_t GraphicsProbe::virtualFunction(IUnknown* object, size_t index) { return (*reinterpret_cast<const uintptr_t* const*>(object))[index]; }

template <typename Function> Function GraphicsProbe::libraryFunction(const wchar_t* library, const char* name) {
    const HMODULE module = LoadLibraryW(library);
    return module ? reinterpret_cast<Function>(GetProcAddress(module, name)) : nullptr;
}

Microsoft::WRL::ComPtr<IDXGIFactory2> GraphicsProbe::createFactory() {
    Microsoft::WRL::ComPtr<IDXGIFactory2> factory;
    if (const auto create = libraryFunction<decltype(&CreateDXGIFactory1)>(L"dxgi.dll", "CreateDXGIFactory1")) create(IID_PPV_ARGS(&factory));
    return factory;
}

Microsoft::WRL::ComPtr<IDXGISwapChain1> GraphicsProbe::createSwapChain(IDXGIFactory2* factory, IUnknown* owner, HWND window) {
    DXGI_SWAP_CHAIN_DESC1 description{};
    description.Width = ProbeSize;
    description.Height = ProbeSize;
    description.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    description.SampleDesc.Count = 1;
    description.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    description.BufferCount = 2;
    description.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
    Microsoft::WRL::ComPtr<IDXGISwapChain1> swapChain;
    if (window && SUCCEEDED(factory->CreateSwapChainForHwnd(owner, window, &description, nullptr, nullptr, &swapChain))) return swapChain;
    factory->CreateSwapChainForComposition(owner, &description, nullptr, &swapChain);
    return swapChain;
}

GraphicsProbe::SwapChainAddresses GraphicsProbe::addressesOf(IDXGISwapChain1* swapChain) {
    if (!swapChain) return {};
    return { virtualFunction(swapChain, VtableIndices::SwapChain::Present), virtualFunction(swapChain, VtableIndices::SwapChain::Present1) };
}

GraphicsProbe::SwapChainAddresses GraphicsProbe::probeDirectX11(IDXGIFactory2* factory, HWND window) {
    const auto createDevice = libraryFunction<PFN_D3D11_CREATE_DEVICE>(L"d3d11.dll", "D3D11CreateDevice");
    if (!createDevice) return {};
    for (const D3D_DRIVER_TYPE driver : { D3D_DRIVER_TYPE_HARDWARE, D3D_DRIVER_TYPE_WARP }) {
        Microsoft::WRL::ComPtr<ID3D11Device> device;
        if (FAILED(createDevice(nullptr, driver, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0, D3D11_SDK_VERSION, &device, nullptr, nullptr))) continue;
        if (const Microsoft::WRL::ComPtr<IDXGISwapChain1> swapChain = createSwapChain(factory, device.Get(), window)) return addressesOf(swapChain.Get());
    }
    return {};
}

Microsoft::WRL::ComPtr<ID3D12Device> GraphicsProbe::createDirectX12Device(IDXGIFactory2* factory, bool software) {
    const auto createDevice = libraryFunction<PFN_D3D12_CREATE_DEVICE>(L"d3d12.dll", "D3D12CreateDevice");
    Microsoft::WRL::ComPtr<ID3D12Device> device;
    if (!createDevice) return device;
    Microsoft::WRL::ComPtr<IDXGIAdapter> adapter;
    Microsoft::WRL::ComPtr<IDXGIFactory4> softwareFactory;
    if (software && (FAILED(factory->QueryInterface(IID_PPV_ARGS(&softwareFactory))) || FAILED(softwareFactory->EnumWarpAdapter(IID_PPV_ARGS(&adapter))))) return device;
    createDevice(adapter.Get(), D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&device));
    return device;
}

void GraphicsProbe::probeDirectX12(IDXGIFactory2* factory, HWND window, GraphicsProbe::Addresses& found) {
    for (const bool software : { false, true }) {
        const Microsoft::WRL::ComPtr<ID3D12Device> device = createDirectX12Device(factory, software);
        const D3D12_COMMAND_QUEUE_DESC description{ D3D12_COMMAND_LIST_TYPE_DIRECT };
        Microsoft::WRL::ComPtr<ID3D12CommandQueue> queue;
        if (!device || FAILED(device->CreateCommandQueue(&description, IID_PPV_ARGS(&queue)))) continue;
        const Microsoft::WRL::ComPtr<IDXGISwapChain1> swapChain = createSwapChain(factory, queue.Get(), window);
        if (!swapChain) continue;
        CommandQueues::learnLayout(swapChain.Get(), queue.Get());
        found.directX12 = addressesOf(swapChain.Get());
        found.executeCommandLists = virtualFunction(queue.Get(), VtableIndices::CommandQueue::ExecuteCommandLists);
        return;
    }
}

GraphicsProbe::Addresses GraphicsProbe::find() {
    Addresses found;
    const Microsoft::WRL::ComPtr<IDXGIFactory2> factory = createFactory();
    if (!factory) return found;
    {
        const HiddenWindow window;
        found.directX11 = probeDirectX11(factory.Get(), window.get());
    }
    {
        const HiddenWindow window;
        probeDirectX12(factory.Get(), window.get(), found);
    }
    Logger::info("DirectX 11 {}, DirectX 12 {}", found.directX11.present ? "available" : "missing", found.directX12.present ? "available" : "missing");
    return found;
}
