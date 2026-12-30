#include "Client.h"
#include "DataFolder.h"
#include "FakePlayers.h"
#include "Friends.h"
#include "GameThread.h"
#include "Logger.h"
#include <Actor/LocalPlayer.h>
#include <Commands/CommandManager.h>
#include <Config/ConfigFile.h>
#include <Game/GameFunctions.h>
#include <Hooks/HookManager.h>
#include <Interface/ClickGuiScreen.h>
#include <Memory/GameVersion.h>
#include <Modules/ModuleManager.h>
#include <Renderer/Overlay.h>

DWORD WINAPI Client::threadMain(LPVOID module) {
    run(static_cast<HMODULE>(module));
    return 0;
}

void Client::run(HMODULE module) {
    if (start())
        waitForUnload();
    else
        Logger::error("Could not start, unloading");
    stop();
    FreeLibraryAndExitThread(module, 0);
}

bool Client::start() {
    Logger::open(DataFolder::path() / "Log.txt");
    Logger::info("{} is starting", Name);
    if (!GameVersion::detect()) {
        Logger::error("Minecraft {} is not supported, use 1.21.2 or 26.71", GameVersion::text());
        return false;
    }
    Logger::info("Minecraft {} found", GameVersion::text());
    if (!LocalPlayer::initialize()) {
        Logger::error("LocalPlayer was not found, this Minecraft build is not supported");
        return false;
    }
    GameFunctions::initialize();
    ModuleManager::initialize();
    CommandManager::initialize();
    Friends::load();
    ConfigFile::load();
    if (!HookManager::install()) return false;
    Logger::info("Loaded. Insert opens the menu, End unloads the client, .help lists the commands");
    return true;
}

void Client::waitForUnload() {
    DWORD sinceSave = 0;
    while (!unloadRequested) {
        Sleep(PollMilliseconds);
        sinceSave += PollMilliseconds;
        if (sinceSave < SaveMilliseconds) continue;
        ConfigFile::saveIfChanged();
        sinceSave = 0;
    }
    ConfigFile::saveIfChanged();
}

void Client::stop() {
    Logger::info("Unloading");
    ClickGuiScreen::close();
    const auto disabled = std::make_shared<std::atomic<bool>>(false);
    GameThread::post([disabled] {
        ModuleManager::disableAll();
        FakePlayers::removeAll();
        *disabled = true;
    });
    for (DWORD waited = 0; !*disabled && waited < DisableTimeoutMilliseconds; waited += PollMilliseconds) Sleep(PollMilliseconds);
    Sleep(HookDrainMilliseconds);
    HookManager::disable();
    Sleep(HookDrainMilliseconds);
    Overlay::shutdown();
    HookManager::remove();
    Logger::info("Unloaded");
    Logger::close();
}
