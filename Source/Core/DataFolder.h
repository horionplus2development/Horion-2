#pragma once

#include <windows.h>
#include <knownfolders.h>
#include <objbase.h>
#include <shlobj.h>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>

class DataFolder {
public:
    static const std::filesystem::path& path();

private:
    static constexpr const wchar_t* PackageName = L"Microsoft.MinecraftUWP_8wekyb3d8bbwe";
    static constexpr const wchar_t* ClientFolder = L"Horion+2";

    static std::filesystem::path withoutPackage(const std::wstring& path);
    static std::vector<std::filesystem::path> localAppDataFolders();
    static std::filesystem::path findFolder();
};
