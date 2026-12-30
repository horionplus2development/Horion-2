#include "Overlay.h"
#include "InterfacePainter.h"
#include <Core/Logger.h>
#include <Fonts/FontLibrary.h>
#include <Interface/ClickGuiScreen.h>
#include <Memory/GameVersion.h>
#include <Modules/ModuleManager.h>

void Overlay::createContext() {
    if (ImGui::GetCurrentContext()) return;
    ImGui::CreateContext();
    ImGui::GetIO().IniFilename = nullptr;
    ImGui::GetIO().LogFilename = nullptr;
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NoMouse | ImGuiConfigFlags_NoKeyboard;
    FontLibrary::load();
}

void Overlay::dropBackend() {
    backend.reset();
    activeSwapChain = nullptr;
}

bool Overlay::isAnotherSwapChainActive(const IDXGISwapChain* swapChain, Clock::time_point now) {
    return activeSwapChain && activeSwapChain != swapChain && now - lastFrame < SwapChainTimeout;
}

bool Overlay::prepareBackend(IDXGISwapChain* swapChain, Clock::time_point now) {
    if (backend && (activeSwapChain != swapChain || !backend->canDrawTo(swapChain))) {
        Logger::info("The game changed its graphics device, starting over");
        dropBackend();
    }
    if (backend) return true;
    if (failures >= MaxFailures || now < nextAttempt) return false;
    createContext();
    std::unique_ptr<GraphicsBackend> created = GraphicsBackend::createFor(swapChain);
    const GraphicsBackend::StartResult result = created ? created->start(swapChain) : GraphicsBackend::StartResult::Failed;
    if (result == GraphicsBackend::StartResult::Waiting) return false;
    if (result == GraphicsBackend::StartResult::Failed) {
        ++failures;
        nextAttempt = now + RetryDelay;
        Logger::error("Could not start drawing, attempt {} of {}", failures, MaxFailures);
        return false;
    }
    failures = 0;
    backend = std::move(created);
    activeSwapChain = swapChain;
    return true;
}

void Overlay::drawFrame(IDXGISwapChain* swapChain, ImVec2 size, float deltaTime) {
    ImGui::GetIO().DisplaySize = size;
    ImGui::GetIO().DeltaTime = std::clamp(deltaTime, ShortestFrame, LongestFrame);
    backend->beginFrame();
    ImGui::NewFrame();
    if (GameVersion::isLatest()) InterfacePainter::drawRecording();
    ModuleManager::dispatch(&Module::onRender);
    ClickGuiScreen::render();
    ImGui::Render();
    backend->draw(swapChain, ImGui::GetDrawData());
}

void Overlay::onPresent(IDXGISwapChain* swapChain) {
    std::lock_guard lock(mutex);
    const Clock::time_point now = Clock::now();
    if (stopped || isAnotherSwapChainActive(swapChain, now)) return;
    DXGI_SWAP_CHAIN_DESC description{};
    if (FAILED(swapChain->GetDesc(&description)) || description.BufferDesc.Width == 0 || description.BufferDesc.Height == 0) return;
    if (!prepareBackend(swapChain, now)) return;
    const float deltaTime = std::chrono::duration<float>(now - lastFrame).count();
    lastFrame = now;
    drawFrame(swapChain, ImVec2(static_cast<float>(description.BufferDesc.Width), static_cast<float>(description.BufferDesc.Height)), deltaTime);
}

void Overlay::shutdown() {
    std::lock_guard lock(mutex);
    stopped = true;
    dropBackend();
    if (ImGui::GetCurrentContext()) ImGui::DestroyContext();
}
