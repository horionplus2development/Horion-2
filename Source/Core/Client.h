#pragma once

#include <windows.h>
#include <atomic>
#include <memory>

class ClientInstance;
class LocalPlayer;

class Client {
public:
    static constexpr const char* Name = "Horion+2";

    static DWORD WINAPI threadMain(LPVOID module);
    static void run(HMODULE module);
    static void requestUnload() { unloadRequested = true; }
    static void setClientInstance(ClientInstance* instance) { clientInstance = instance; }
    static ClientInstance* getClientInstance() { return clientInstance; }
    static void setLocalPlayer(LocalPlayer* player) { localPlayer = player; }
    static LocalPlayer* getLocalPlayer() { return localPlayer; }

private:
    static constexpr DWORD PollMilliseconds = 50;
    static constexpr DWORD SaveMilliseconds = 5000;
    static constexpr DWORD DisableTimeoutMilliseconds = 2000;
    static constexpr DWORD HookDrainMilliseconds = 250;

    static bool start();
    static void waitForUnload();
    static void stop();

    static inline std::atomic<bool> unloadRequested = false;
    static inline std::atomic<ClientInstance*> clientInstance = nullptr;
    static inline std::atomic<LocalPlayer*> localPlayer = nullptr;
};
