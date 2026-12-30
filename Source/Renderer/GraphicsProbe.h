#pragma once

#include <windows.h>
#include <d3d11.h>
#include <d3d12.h>
#include <dxgi1_4.h>
#include <wrl/client.h>
#include <cstdint>

class GraphicsProbe {
public:
    struct SwapChainAddresses {
        uintptr_t present = 0;
        uintptr_t present1 = 0;
    };

    struct Addresses {
        SwapChainAddresses directX11;
        SwapChainAddresses directX12;
        uintptr_t executeCommandLists = 0;
    };

    static Addresses find();

private:
    static constexpr UINT ProbeSize = 64;
    static constexpr const wchar_t* WindowClass = L"HorionGraphicsProbe";

    class HiddenWindow {
    public:
        HiddenWindow() {
            WNDCLASSEXW windowClass{ sizeof(WNDCLASSEXW) };
            windowClass.lpfnWndProc = DefWindowProcW;
            windowClass.hInstance = instance;
            windowClass.lpszClassName = WindowClass;
            RegisterClassExW(&windowClass);
            window = CreateWindowExW(0, WindowClass, L"", WS_OVERLAPPEDWINDOW, 0, 0, ProbeSize, ProbeSize, nullptr, nullptr, instance, nullptr);
        }

        ~HiddenWindow() {
            if (window) DestroyWindow(window);
            UnregisterClassW(WindowClass, instance);
        }

        HiddenWindow(const HiddenWindow&) = delete;
        HiddenWindow& operator=(const HiddenWindow&) = delete;

        HWND get() const { return window; }

    private:
        HINSTANCE instance = GetModuleHandleW(nullptr);
        HWND window = nullptr;
    };

    static uintptr_t virtualFunction(IUnknown* object, size_t index);
    template <typename Function> static Function libraryFunction(const wchar_t* library, const char* name);
    static Microsoft::WRL::ComPtr<IDXGIFactory2> createFactory();
    static Microsoft::WRL::ComPtr<IDXGISwapChain1> createSwapChain(IDXGIFactory2* factory, IUnknown* owner, HWND window);
    static SwapChainAddresses addressesOf(IDXGISwapChain1* swapChain);
    static SwapChainAddresses probeDirectX11(IDXGIFactory2* factory, HWND window);
    static Microsoft::WRL::ComPtr<ID3D12Device> createDirectX12Device(IDXGIFactory2* factory, bool software);
    static void probeDirectX12(IDXGIFactory2* factory, HWND window, Addresses& found);
};
