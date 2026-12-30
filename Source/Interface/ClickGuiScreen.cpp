#include "ClickGuiScreen.h"
#include "CategoryPanel.h"
#include "Theme.h"
#include <Client/ClickGui.h>
#include <Game/ClientInstance.h>
#include <Hooks/InputHooks.h>
#include <Input/KeyNames.h>
#include <Input/MovementKeys.h>
#include <Modules/ModuleManager.h>

const ClickGuiScreen::PanelList& ClickGuiScreen::panels() {
    static const PanelList created = [] {
        PanelList list;
        for (const auto& [category, title] : Categories) {
            list.push_back(std::make_unique<CategoryPanel>(category, title));
            list.back()->setDefaultPosition(static_cast<int>(list.size()) - 1);
        }
        return list;
    }();
    return created;
}

std::vector<CategoryPanel*>& ClickGuiScreen::drawingOrder() {
    static std::vector<CategoryPanel*> order = [] {
        std::vector<CategoryPanel*> pointers;
        for (const auto& panel : panels()) pointers.push_back(panel.get());
        return pointers;
    }();
    return order;
}

CategoryPanel* ClickGuiScreen::panelUnder(const Pointer& pointer) {
    std::vector<CategoryPanel*>& order = drawingOrder();
    const auto holding = std::find_if(order.rbegin(), order.rend(), [](const CategoryPanel* panel) { return panel->isHolding(); });
    if (holding != order.rend()) return *holding;
    const auto hovered = std::find_if(order.rbegin(), order.rend(), [&pointer](const CategoryPanel* panel) { return pointer.isOver(panel->bounds()); });
    return hovered != order.rend() ? *hovered : nullptr;
}

void ClickGuiScreen::drawDescription(ImDrawList* drawList, const std::string& description) {
    const Painter painter(drawList, Theme::pixels(Theme::TextUnits));
    const float padding = Theme::pixels(Theme::PaddingUnits);
    const float bottom = ImGui::GetIO().DisplaySize.y - padding;
    const Box box{ ImVec2(padding, bottom - Theme::pixels(Theme::RowUnits)), ImVec2(padding * 3.0f + painter.textWidth(description), bottom) };
    painter.fill(box, Theme::colors().header);
    drawList->AddRect(box.min, box.max, Theme::colors().accent, 0.0f, 0, Theme::pixels(Theme::LineUnits));
    painter.text(ImVec2(box.min.x + padding, std::floor(box.min.y + (box.height() - painter.textSize()) * 0.5f)), Theme::colors().title, description);
}

bool ClickGuiScreen::isOpen() { return opened; }

void ClickGuiScreen::open() {
    if (opened) return;
    InputHooks::releaseHeldInput();
    Pointer::read();
    opened = true;
    mouseRequest = MouseRequest::Release;
}

void ClickGuiScreen::close() {
    if (!opened.exchange(false)) return;
    capturingModule = nullptr;
    typingSetting = nullptr;
    mouseRequest = MouseRequest::Grab;
}

void ClickGuiScreen::onGameUpdate(ClientInstance* clientInstance, LocalPlayer* player) {
    const bool hasPlayer = player != nullptr;
    if (hasPlayer != hadPlayer) close();
    hadPlayer = hasPlayer;
    const MouseRequest request = mouseRequest.exchange(MouseRequest::None);
    if (request == MouseRequest::Release)
        clientInstance->releaseMouse();
    else if (request == MouseRequest::Grab && player)
        clientInstance->grabMouse();
}

void ClickGuiScreen::drawGreeting() {
    static const Clock::time_point firstFrame = Clock::now();
    const ClickGui* clickGui = ModuleManager::get<ClickGui>();
    if (!clickGui || Clock::now() - firstFrame > GreetingLength) return;
    drawDescription(ImGui::GetForegroundDrawList(), "Horion+2 is loaded, press " + KeyNames::nameOf(clickGui->getKeybind()) + " to open the menu");
}

void ClickGuiScreen::render() {
    if (!opened) {
        for (const auto& panel : panels()) panel->release();
        drawGreeting();
        return;
    }
    const Pointer pointer = Pointer::read();
    ImDrawList* drawList = ImGui::GetForegroundDrawList();
    drawList->AddRectFilled(ImVec2(0.0f, 0.0f), ImGui::GetIO().DisplaySize, Theme::Backdrop);
    if (pointer.leftPressed || pointer.rightPressed) typingSetting = nullptr;
    CategoryPanel* active = panelUnder(pointer);
    std::vector<CategoryPanel*>& order = drawingOrder();
    if (active && (pointer.leftPressed || pointer.rightPressed))
        std::stable_partition(order.begin(), order.end(), [active](const CategoryPanel* panel) { return panel != active; });
    for (CategoryPanel* panel : order) panel->draw(drawList, panel == active ? pointer : Pointer::absent());
    if (active && !active->getHoveredDescription().empty()) drawDescription(drawList, active->getHoveredDescription());
}

void ClickGuiScreen::startCapture(Module* module) { capturingModule = capturingModule == module ? nullptr : module; }
bool ClickGuiScreen::isCapturing(const Module* module) { return capturingModule == module; }

void ClickGuiScreen::typeKey(TextSetting& setting, int key) {
    if (key == VK_RETURN || key == VK_ESCAPE)
        typingSetting = nullptr;
    else if (key == VK_BACK)
        setting.eraseLast();
    else if (key == VK_DELETE)
        setting.clear();
    else if (const std::optional<char> letter = KeyNames::letterOf(key, MovementKeys::isShiftDown()))
        setting.type(*letter);
}

bool ClickGuiScreen::captureKey(int key) {
    if (TextSetting* setting = typingSetting) {
        typeKey(*setting, key);
        return true;
    }
    Module* module = capturingModule.exchange(nullptr);
    if (!module) return false;
    const bool clears = key == VK_ESCAPE || key == VK_DELETE || key == VK_BACK;
    if (!clears)
        module->setKeybind(key);
    else if (!dynamic_cast<ClickGui*>(module))
        module->setKeybind(0);
    return true;
}

std::map<std::string, std::string> ClickGuiScreen::saveLayout() {
    std::map<std::string, std::string> layout;
    for (const auto& panel : panels()) layout[panel->getTitle()] = panel->serialize();
    return layout;
}

void ClickGuiScreen::loadLayout(const std::map<std::string, std::string>& layout) {
    for (const auto& panel : panels()) {
        const auto saved = layout.find(panel->getTitle());
        if (saved != layout.end()) panel->deserialize(saved->second);
    }
}
