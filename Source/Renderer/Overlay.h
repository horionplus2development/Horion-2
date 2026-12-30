#pragma once

#include "GraphicsBackend.h"
#include <ImGui/Imgui.h>
#include <windows.h>
#include <dxgi.h>
#include <algorithm>
#include <chrono>
#include <mutex>

class Overlay {
public:
    static void onPresent(IDXGISwapChain* swapChain);
    static void shutdown();

private:
    using Clock = std::chrono::steady_clock;
    static constexpr int MaxFailures = 10;
    static constexpr std::chrono::seconds RetryDelay{ 2 };
    static constexpr std::chrono::seconds SwapChainTimeout{ 1 };
    static constexpr float LongestFrame = 0.1f;
    static constexpr float ShortestFrame = 0.0001f;

    static void createContext();
    static void dropBackend();
    static bool isAnotherSwapChainActive(const IDXGISwapChain* swapChain, Clock::time_point now);
    static bool prepareBackend(IDXGISwapChain* swapChain, Clock::time_point now);
    static void drawFrame(IDXGISwapChain* swapChain, ImVec2 size, float deltaTime);

    static inline std::mutex mutex;
    static inline std::unique_ptr<GraphicsBackend> backend;
    static inline const void* activeSwapChain = nullptr;
    static inline Clock::time_point lastFrame;
    static inline Clock::time_point nextAttempt;
    static inline int failures = 0;
    static inline bool stopped = false;
};
