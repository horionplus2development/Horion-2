#pragma once

#include "Pointer.h"
#include <windows.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <map>
#include <memory>
#include <string>
#include <vector>

class CategoryPanel;
class ClientInstance;
class LocalPlayer;
class Module;
class TextSetting;

class ClickGuiScreen {
public:
    static bool isOpen();
    static void open();
    static void close();
    static void render();
    static void onGameUpdate(ClientInstance* clientInstance, LocalPlayer* player);

    static void startCapture(Module* module);
    static bool isCapturing(const Module* module);
    static bool captureKey(int key);

    static void startTyping(TextSetting* setting) { typingSetting = setting; }
    static bool isTyping(const TextSetting* setting) { return typingSetting == setting; }

    static std::map<std::string, std::string> saveLayout();
    static void loadLayout(const std::map<std::string, std::string>& layout);

private:
    enum class MouseRequest { None, Release, Grab };
    using Clock = std::chrono::steady_clock;
    using PanelList = std::vector<std::unique_ptr<CategoryPanel>>;

    static constexpr std::chrono::seconds GreetingLength{ 10 };

    static void typeKey(TextSetting& setting, int key);
    static const PanelList& panels();
    static std::vector<CategoryPanel*>& drawingOrder();
    static CategoryPanel* panelUnder(const Pointer& pointer);
    static void drawDescription(ImDrawList* drawList, const std::string& description);
    static void drawGreeting();

    static inline std::atomic<bool> opened = false;
    static inline bool hadPlayer = false;
    static inline std::atomic<MouseRequest> mouseRequest = MouseRequest::None;
    static inline std::atomic<Module*> capturingModule = nullptr;
    static inline std::atomic<TextSetting*> typingSetting = nullptr;
};
