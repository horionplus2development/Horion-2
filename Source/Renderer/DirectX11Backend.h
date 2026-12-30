#pragma once

#include "GraphicsBackend.h"
#include <d3d11.h>
#include <wrl/client.h>
#include <ImGui/Imgui.h>
#include <ImGui/Imgui_impl_dx11.h>
#include <array>

class DirectX11Backend : public GraphicsBackend {
public:
    ~DirectX11Backend() override;

    StartResult start(IDXGISwapChain* swapChain) override;
    bool canDrawTo(IDXGISwapChain* swapChain) override;
    void beginFrame() override;
    void draw(IDXGISwapChain* swapChain, ImDrawData* drawData) override;

private:
    class RenderTargetScope {
    public:
        RenderTargetScope(ID3D11DeviceContext* context, ID3D11RenderTargetView* target) : context(context) {
            context->OMGetRenderTargets(static_cast<UINT>(previousTargets.size()), previousTargets.data(), &previousDepth);
            context->OMSetRenderTargets(1, &target, nullptr);
        }

        ~RenderTargetScope() {
            context->OMSetRenderTargets(static_cast<UINT>(previousTargets.size()), previousTargets.data(), previousDepth.Get());
            for (ID3D11RenderTargetView* previous : previousTargets) {
                if (previous) previous->Release();
            }
        }

        RenderTargetScope(const RenderTargetScope&) = delete;
        RenderTargetScope& operator=(const RenderTargetScope&) = delete;

    private:
        ID3D11DeviceContext* context;
        std::array<ID3D11RenderTargetView*, D3D11_SIMULTANEOUS_RENDER_TARGET_COUNT> previousTargets{};
        Microsoft::WRL::ComPtr<ID3D11DepthStencilView> previousDepth;
    };

    Microsoft::WRL::ComPtr<ID3D11Device> device;
    Microsoft::WRL::ComPtr<ID3D11DeviceContext> context;
    bool attached = false;
};
