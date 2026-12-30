#pragma once

#include "HookManager.h"
#include <Renderer/GraphicsProbe.h>
#include <Renderer/Overlay.h>
#include <d3d12.h>
#include <dxgi1_4.h>

class PresentHooks {
public:
    static bool install();

private:
    class PresentScope {
    public:
        PresentScope(IDXGISwapChain* swapChain, UINT flags) {
            if (presentDepth++ == 0 && !(flags & DXGI_PRESENT_TEST)) Overlay::onPresent(swapChain);
        }

        ~PresentScope() { --presentDepth; }
        PresentScope(const PresentScope&) = delete;
        PresentScope& operator=(const PresentScope&) = delete;
    };

    template <size_t Slot> struct SwapChainHooks {
        using Present = HRESULT(STDMETHODCALLTYPE*)(IDXGISwapChain*, UINT, UINT);
        using Present1 = HRESULT(STDMETHODCALLTYPE*)(IDXGISwapChain1*, UINT, UINT, const DXGI_PRESENT_PARAMETERS*);

        static inline Present originalPresent = nullptr;
        static inline Present1 originalPresent1 = nullptr;

        static HRESULT STDMETHODCALLTYPE presentDetour(IDXGISwapChain* swapChain, UINT interval, UINT flags) {
            const PresentScope scope(swapChain, flags);
            return originalPresent(swapChain, interval, flags);
        }

        static HRESULT STDMETHODCALLTYPE present1Detour(IDXGISwapChain1* swapChain, UINT interval, UINT flags, const DXGI_PRESENT_PARAMETERS* parameters) {
            const PresentScope scope(swapChain, flags);
            return originalPresent1(swapChain, interval, flags, parameters);
        }

        static bool install(const GraphicsProbe::SwapChainAddresses& addresses) {
            HookManager::create("SwapChain::Present1", addresses.present1, &present1Detour, &originalPresent1);
            return HookManager::create("SwapChain::Present", addresses.present, &presentDetour, &originalPresent);
        }
    };

    static void STDMETHODCALLTYPE executeDetour(ID3D12CommandQueue* queue, UINT count, ID3D12CommandList* const* lists);

    static inline thread_local int presentDepth = 0;
    static inline void(STDMETHODCALLTYPE* originalExecute)(ID3D12CommandQueue*, UINT, ID3D12CommandList* const*) = nullptr;
};
