#include "InputHooks.h"
#include "HookManager.h"
#include <Client/ClickGui.h>
#include <Core/Client.h>
#include <Game/ClientInstance.h>
#include <Input/KeyNames.h>
#include <Input/MovementKeys.h>
#include <Interface/ClickGuiScreen.h>
#include <Memory/Scanner.h>
#include <Memory/Signatures.h>
#include <Misc/Freecam.h>
#include <Modules/ModuleManager.h>
#include <Movement/ElytraFly.h>
#include <Movement/Fly.h>
#include <windowsx.h>

bool InputHooks::isPlaying() {
    ClientInstance* clientInstance = Client::getClientInstance();
    return clientInstance && clientInstance->isPlaying();
}

bool InputHooks::opensMenuOutsideWorld(uint8_t key) {
    const ClickGui* clickGui = ModuleManager::get<ClickGui>();
    return !Client::getLocalPlayer() && clickGui && key == clickGui->getKeybind() && !KeyNames::letterOf(key, false);
}

bool InputHooks::handleKeyPress(uint8_t key) {
    if (ClickGuiScreen::isOpen()) {
        const ClickGui* clickGui = ModuleManager::get<ClickGui>();
        const bool closes = key == VK_ESCAPE || (clickGui && key == clickGui->getKeybind());
        if (!ClickGuiScreen::captureKey(key) && closes) ClickGuiScreen::close();
        return true;
    }
    if (key == VK_END) {
        Client::requestUnload();
        return true;
    }
    if (isPlaying())
        ModuleManager::handleKeybind(key);
    else if (opensMenuOutsideWorld(key))
        ClickGuiScreen::open();
    return ClickGuiScreen::isOpen();
}

bool InputHooks::isPressCancelled(MouseButton button) {
    bool cancel = false;
    if (isPlaying()) ModuleManager::dispatch(&Module::onMousePress, button, cancel);
    return cancel;
}

bool InputHooks::isHiddenKey(uint8_t key) {
    const bool isUsed = Freecam::usesKey(key) || ElytraFly::usesKey(key) || (MovementKeys::isShift(key) && Fly::cancelsSneak());
    return isUsed && isPlaying();
}

bool InputHooks::takesKey(uint8_t key, bool down) {
    const bool pressed = down && !InputState::isKeyDown(key);
    InputState::setKey(key, down);
    if (pressed) swallowedKeys.set(key, handleKeyPress(key));
    if (!down) swallowedKeys.reset(key);
    return swallowedKeys.test(key) || (down && ClickGuiScreen::isOpen());
}

void InputHooks::keyDetour(uint8_t key, int state) {
    const bool down = state != 0;
    if (!takesKey(key, down)) originalKey(key, down && isHiddenKey(key) ? 0 : state);
}

void InputHooks::mouseDetour(void* device, int8_t button, int8_t action, int16_t x, int16_t y, int16_t deltaX, int16_t deltaY, bool forceMotionless) {
    mouseDevice = device;
    const auto mouseButton = static_cast<MouseButton>(button);
    if (mouseButton == MouseButton::Wheel) {
        if (ClickGuiScreen::isOpen()) InputState::addWheel(static_cast<float>(action) / WheelStep);
    } else {
        InputState::setMousePosition(x, y);
        InputState::setMouseButton(mouseButton, action != 0);
    }
    const bool isButton = mouseButton != MouseButton::None && mouseButton != MouseButton::Wheel;
    const bool releases = isButton && action == 0;
    const bool cancelled = isButton && !releases && !ClickGuiScreen::isOpen() && isPressCancelled(mouseButton);
    if (!cancelled && (!ClickGuiScreen::isOpen() || releases)) originalMouse(device, button, action, x, y, deltaX, deltaY, forceMotionless);
}

bool InputHooks::takesButton(MouseButton button, bool down) {
    InputState::setMouseButton(button, down);
    return down && (ClickGuiScreen::isOpen() || isPressCancelled(button));
}

bool InputHooks::takesKeyPress(uint8_t key, LPARAM details) {
    if (details & RepeatedPress) return swallowedKeys.test(key) || ClickGuiScreen::isOpen() || isHiddenKey(key);
    return takesKey(key, true) || isHiddenKey(key);
}

void InputHooks::forgetKeys() {
    for (int key = 0; key < InputState::KeyCount; ++key) InputState::setKey(key, false);
    swallowedKeys.reset();
}

bool InputHooks::takesMessage(UINT message, WPARAM value, LPARAM details) {
    switch (message) {
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN: return takesKeyPress(static_cast<uint8_t>(value), details);
    case WM_KEYUP:
    case WM_SYSKEYUP: return takesKey(static_cast<uint8_t>(value), false);
    case WM_LBUTTONDOWN: return takesButton(MouseButton::Left, true);
    case WM_LBUTTONUP: return takesButton(MouseButton::Left, false);
    case WM_RBUTTONDOWN: return takesButton(MouseButton::Right, true);
    case WM_RBUTTONUP: return takesButton(MouseButton::Right, false);
    case WM_MBUTTONDOWN: return takesButton(MouseButton::Middle, true);
    case WM_MBUTTONUP: return takesButton(MouseButton::Middle, false);
    case WM_MOUSEMOVE: InputState::setMousePosition(static_cast<int16_t>(GET_X_LPARAM(details)), static_cast<int16_t>(GET_Y_LPARAM(details))); break;
    case WM_MOUSEWHEEL:
        if (ClickGuiScreen::isOpen()) InputState::addWheel(static_cast<float>(GET_WHEEL_DELTA_WPARAM(value)) / WheelStep);
        break;
    case WM_CHAR:
    case WM_INPUT: break;
    case WM_KILLFOCUS: forgetKeys(); return false;
    default: return false;
    }
    return ClickGuiScreen::isOpen();
}

LRESULT CALLBACK InputHooks::windowDetour(HWND window, UINT message, WPARAM value, LPARAM details) {
    if (window != gameWindow || !takesMessage(message, value, details)) return originalWindow(window, message, value, details);
    return message == WM_INPUT ? DefWindowProcW(window, message, value, details) : 0;
}

BOOL CALLBACK InputHooks::chooseWindow(HWND window, LPARAM chosen) {
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);
    if (processId != GetCurrentProcessId() || !IsWindowVisible(window) || GetWindow(window, GW_OWNER) || GetWindowTextLengthW(window) == 0) return TRUE;
    *reinterpret_cast<HWND*>(chosen) = window;
    return FALSE;
}

void InputHooks::grabMouseDetour(void* minecraftGame) {
    if (!ClickGuiScreen::isOpen()) originalGrabMouse(minecraftGame);
}

bool InputHooks::installWindow() {
    HookManager::create("MinecraftGame::grabMouse", Scanner::find(Signatures::LatestGrabMouse), &grabMouseDetour, &originalGrabMouse);
    EnumWindows(&chooseWindow, reinterpret_cast<LPARAM>(&gameWindow));
    if (!gameWindow) return false;
    return HookManager::create("Game window", static_cast<uintptr_t>(GetWindowLongPtrW(gameWindow, GWLP_WNDPROC)), &windowDetour, &originalWindow);
}

bool InputHooks::install() {
    if (GameVersion::isLatest()) return installWindow();
    const bool keyboard = HookManager::create("Keyboard", Scanner::find(Signatures::KeyMap), &keyDetour, &originalKey);
    const bool mouse = HookManager::create("Mouse", Scanner::find(Signatures::KeyMouse), &mouseDetour, &originalMouse);
    return keyboard && mouse;
}

void InputHooks::releaseHeldInput() {
    for (int key = 0; key < InputState::KeyCount; ++key) {
        if (!InputState::isKeyDown(key)) continue;
        if (GameVersion::isLatest())
            PostMessageW(gameWindow, WM_KEYUP, static_cast<WPARAM>(key), ReleaseDetails);
        else
            originalKey(static_cast<uint8_t>(key), 0);
    }
    for (const MouseButton button : { MouseButton::Left, MouseButton::Right, MouseButton::Middle }) {
        if (mouseDevice && InputState::isMouseButtonDown(button))
            originalMouse(mouseDevice, static_cast<int8_t>(button), 0, InputState::mouseX(), InputState::mouseY(), 0, 0, false);
    }
}
