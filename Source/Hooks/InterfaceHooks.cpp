#include "InterfaceHooks.h"
#include "HookManager.h"
#include <Game/GameFunctions.h>
#include <Game/GameString.h>
#include <Memory/Access.h>
#include <Memory/Offsets.h>
#include <Memory/Scanner.h>
#include <Memory/Signatures.h>
#include <Memory/VtableIndices.h>
#include <Misc/NameSpoofer.h>
#include <Modules/ModuleManager.h>
#include <Render/ChatOffset.h>
#include <Renderer/InterfacePainter.h>
#include <algorithm>
#include <cstring>

void* InterfaceHooks::findVisualTree(void* screenView) {
    __try {
        void* visualTree = Memory::field<void*>(screenView, Offsets::ScreenView::VisualTree);
        const void* root = visualTree ? Memory::field<const void*>(visualTree, Offsets::VisualTree::Root) : nullptr;
        const bool isHud = root && Memory::field<GameString>(root, Offsets::InterfaceControl::Name).view().find(HudName) != std::string_view::npos;
        return isHud ? visualTree : nullptr;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return nullptr; }
}

bool InterfaceHooks::wantsInterface() {
    const auto& modules = ModuleManager::getModules();
    return std::any_of(modules.begin(), modules.end(),
        [](const auto& module) { return module->isEnabled() && (GameVersion::isLatest() ? module->drawsItems() : module->drawsInterface()); });
}

void InterfaceHooks::drawInterface(void* context) {
    if (!awaitsInterface || !context) return;
    awaitsInterface = false;
    drewInterface = true;
    if (GameVersion::isLatest()) {
        InterfacePainter::beginItems();
        ModuleManager::dispatch(&Module::onRenderItems, context);
        InterfacePainter::endItems();
        return;
    }
    InterfacePainter::begin(context);
    ModuleManager::dispatch(&Module::onRenderInterface, context);
    InterfacePainter::end();
}

void InterfaceHooks::moveChat(void* hudTree, const Vec2& offset) {
    void* root = Memory::field<void*>(hudTree, Offsets::VisualTree::Root);
    if (!root || !invalidatePosition) return;
    chatOffset = offset;
    invalidatePosition(root);
    Memory::field<bool>(hudTree, Offsets::VisualTree::Dirty) = true;
}

void InterfaceHooks::updatePositionDetour(void* control) {
    originalUpdatePosition(control);
    if ((chatOffset.x == 0.0f && chatOffset.y == 0.0f) || Memory::field<GameString>(control, Offsets::InterfaceControl::Name).view() != ChatPanelName) return;
    Vec2& position = Memory::field<Vec2>(control, Offsets::InterfaceControl::Position);
    position.x += chatOffset.x;
    position.y += chatOffset.y;
}

void InterfaceHooks::renderScreenDetour(void* screenView, void* context) {
    const bool wantsDrawing = wantsInterface();
    const Vec2 wantedOffset = ChatOffset::current();
    const bool movesChat = wantedOffset.x != chatOffset.x || wantedOffset.y != chatOffset.y;
    void* hudTree = screenView && (wantsDrawing || drewInterface || movesChat) ? findVisualTree(screenView) : nullptr;
    if (hudTree && movesChat) moveChat(hudTree, wantedOffset);
    if (hudTree) {
        Memory::field<bool>(hudTree, Offsets::VisualTree::Dirty) = true;
        drewInterface = false;
    }
    awaitsInterface = hudTree && wantsDrawing;
    originalRenderScreen(screenView, context);
    awaitsInterface = false;
}

bool InterfaceHooks::isEdited(const void* caret) { return caret && Memory::field<int>(caret, 0) >= 0; }

void InterfaceHooks::setText(GameString& destination, const std::string& text) {
    if (!GameFunctions::constructString) return;
    void* storage = &destination;
    std::memset(storage, 0, sizeof(GameString));
    GameFunctions::constructString(storage, text.data(), text.size());
}

GameString InterfaceHooks::ownedText(const std::string& text) {
    GameString owned(text);
    setText(owned, text);
    return owned;
}

void InterfaceHooks::renderNameTagDetour(void* renderer, void* interfaceContext, void* clientInstance, void* control, int pass, void* area) {
    GameString& name = Memory::field<GameString>(renderer, Offsets::NameTagRenderer::Name);
    GameString& shownName = Memory::field<GameString>(renderer, Offsets::NameTagRenderer::ShownName);
    const std::optional<std::string> fakeName = NameSpoofer::getFakeName();
    if (fakeName) {
        const std::string realName = NameSpoofer::getRealName();
        if (name.view().empty() && !realName.empty()) setText(name, realName);
        if (!name.view().empty() && shownName.view() != *fakeName) setText(shownName, *fakeName);
        lastFakeName = *fakeName;
    } else if (!lastFakeName.empty() && shownName.view() == lastFakeName)
        name.forget();
    originalRenderNameTag(renderer, interfaceContext, clientInstance, control, pass, area);
    if (!name.view().empty()) NameSpoofer::learnProfileName(name.view());
}

void InterfaceHooks::renderHungerDetour(void* renderer, void* interfaceContext, void* clientInstance, void* control, int pass, void* area) {
    originalRenderHunger(renderer, interfaceContext, clientInstance, control, pass, area);
    if (control) InterfacePainter::setHungerCorner(Memory::field<Vec2>(control, Offsets::InterfaceControl::Position));
}

float InterfaceHooks::textWidthDetour(void* context, void* font, const GameString* text, float scale, bool showsColorCodes) {
    const std::optional<std::string> spoofed = text ? NameSpoofer::spoof(text->view()) : std::nullopt;
    if (!spoofed) return originalTextWidth(context, font, text, scale, showsColorCodes);
    const GameString replacement(*spoofed);
    return originalTextWidth(context, font, &replacement, scale, showsColorCodes);
}

void InterfaceHooks::drawTextDetour(
    void* context, void* font, const void* area, const GameString* text, const void* color, float alpha, int alignment, const void* measure, const void* caret) {
    InterfacePainter::captureFont(font);
    const std::optional<std::string> spoofed = text && !isEdited(caret) ? NameSpoofer::spoof(text->view()) : std::nullopt;
    if (spoofed) {
        const GameString replacement(*spoofed);
        originalDrawText(context, font, area, &replacement, color, alpha, alignment, measure, caret);
    } else
        originalDrawText(context, font, area, text, color, alpha, alignment, measure, caret);
    drawInterface(context);
}

void InterfaceHooks::latestDrawTextDetour(
    void* context, void* font, const void* area, GameString* text, const void* color, float alpha, int alignment, const void* measure, const void* caret) {
    const std::optional<std::string> spoofed = text && !isEdited(caret) ? NameSpoofer::spoof(text->view()) : std::nullopt;
    if (spoofed) {
        GameString replacement = ownedText(*spoofed);
        originalLatestDrawText(context, font, area, &replacement, color, alpha, alignment, measure, caret);
    } else
        originalLatestDrawText(context, font, area, text, color, alpha, alignment, measure, caret);
    drawInterface(context);
}

void InterfaceHooks::drawTextViewDetour(
    void* context, void* font, const void* area, const std::string_view* text, const void* color, float alpha, int alignment, const void* measure, const void* caret) {
    const std::optional<std::string> spoofed = text && !isEdited(caret) ? NameSpoofer::spoof(*text) : std::nullopt;
    if (spoofed) {
        GameString replacement = ownedText(*spoofed);
        originalLatestDrawText(context, font, area, &replacement, color, alpha, alignment, measure, caret);
    } else
        originalDrawTextView(context, font, area, text, color, alpha, alignment, measure, caret);
    drawInterface(context);
}

void InterfaceHooks::drawPlainTextDetour(
    void* context, const void* area, GameString* text, const void* color, float alpha, int alignment, const void* measure, const void* caret) {
    const std::optional<std::string> spoofed = text && !isEdited(caret) ? NameSpoofer::spoof(text->view()) : std::nullopt;
    if (spoofed) {
        GameString replacement = ownedText(*spoofed);
        originalDrawPlainText(context, area, &replacement, color, alpha, alignment, measure, caret);
    } else
        originalDrawPlainText(context, area, text, color, alpha, alignment, measure, caret);
    drawInterface(context);
}

void InterfaceHooks::drawImageDetour(void* context, const void* texture, const void* position, const void* size, void* fifth, void* sixth, void* seventh, void* eighth) {
    originalDrawImage(context, texture, position, size, fifth, sixth, seventh, eighth);
    drawInterface(context);
}

bool InterfaceHooks::installPositions() {
    invalidatePosition = reinterpret_cast<void (*)(void*)>(Scanner::find(Signatures::InterfaceControlInvalidatePosition));
    return HookManager::create("Interface positions", Scanner::find(Signatures::InterfaceControlUpdatePosition), &updatePositionDetour, &originalUpdatePosition) &&
        invalidatePosition;
}

bool InterfaceHooks::installLatest() {
    using Context = VtableIndices::RenderContext;
    const auto* vtable = reinterpret_cast<const uintptr_t*>(Scanner::findVtable(Signatures::MinecraftUIRenderContextVtable));
    if (!vtable || !GameFunctions::constructString) return false;
    const bool screen =
        HookManager::create("ScreenView::setupAndRender", Scanner::find(Signatures::ScreenViewSetupAndRender), &renderScreenDetour, &originalRenderScreen);
    const bool text = HookManager::create("Interface text", vtable[Context::Text], &latestDrawTextDetour, &originalLatestDrawText);
    const bool view = text && HookManager::create("Interface text views", vtable[Context::LatestTextView], &drawTextViewDetour, &originalDrawTextView);
    const bool plain = HookManager::create("Interface plain text", vtable[Context::LatestPlainText], &drawPlainTextDetour, &originalDrawPlainText);
    const bool width = HookManager::create("Interface text width", vtable[Context::TextWidth], &textWidthDetour, &originalTextWidth);
    const bool image = HookManager::create("Interface images", vtable[Context::Image], &drawImageDetour, &originalDrawImage);
    const bool nameTag = HookManager::create("Menu name tag", Scanner::find(Signatures::LatestNameTagRender), &renderNameTagDetour, &originalRenderNameTag);
    const bool hunger = HookManager::create("Hunger bar", Scanner::find(Signatures::HungerRendererRender), &renderHungerDetour, &originalRenderHunger);
    const bool positions = installPositions();
    return screen && view && plain && width && image && nameTag && hunger && positions;
}

bool InterfaceHooks::install() {
    if (GameVersion::isLatest()) return installLatest();
    const auto* vtable = reinterpret_cast<const uintptr_t*>(Scanner::findVtable(Signatures::MinecraftUIRenderContextVtable));
    if (!vtable) return false;
    const bool screen =
        HookManager::create("ScreenView::setupAndRender", Scanner::find(Signatures::ScreenViewSetupAndRender), &renderScreenDetour, &originalRenderScreen);
    const bool text = HookManager::create("Interface text", vtable[VtableIndices::RenderContext::Text], &drawTextDetour, &originalDrawText);
    const bool width = HookManager::create("Interface text width", vtable[VtableIndices::RenderContext::TextWidth], &textWidthDetour, &originalTextWidth);
    const bool image = HookManager::create("Interface images", vtable[VtableIndices::RenderContext::Image], &drawImageDetour, &originalDrawImage);
    const auto* nameTagVtable = reinterpret_cast<const uintptr_t*>(Scanner::findVtable(Signatures::NameTagRendererConstructor));
    const bool nameTag =
        nameTagVtable && HookManager::create("Menu name tag", nameTagVtable[VtableIndices::NameTagRenderer::Render], &renderNameTagDetour, &originalRenderNameTag);
    const bool hunger = HookManager::create("Hunger bar", Scanner::find(Signatures::HungerRendererRender), &renderHungerDetour, &originalRenderHunger);
    const bool positions = installPositions();
    return screen && text && width && image && nameTag && hunger && positions;
}
