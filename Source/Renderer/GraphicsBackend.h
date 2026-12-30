#pragma once

#include <memory>

struct IDXGISwapChain;
struct ImDrawData;

class GraphicsBackend {
public:
    enum class StartResult { Ready, Waiting, Failed };

    virtual ~GraphicsBackend() = default;

    virtual StartResult start(IDXGISwapChain* swapChain) = 0;
    virtual bool canDrawTo(IDXGISwapChain* swapChain) = 0;
    virtual void beginFrame() = 0;
    virtual void draw(IDXGISwapChain* swapChain, ImDrawData* drawData) = 0;

    static std::unique_ptr<GraphicsBackend> createFor(IDXGISwapChain* swapChain);
};
