#include <Core/Client.h>
#include <windows.h>

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        if (HANDLE thread = CreateThread(nullptr, 0, &Client::threadMain, module, 0, nullptr)) CloseHandle(thread);
    }
    return TRUE;
}
