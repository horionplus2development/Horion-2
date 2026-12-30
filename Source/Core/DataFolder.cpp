#include "DataFolder.h"

#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "ole32.lib")

std::filesystem::path DataFolder::withoutPackage(const std::wstring& path) { return path.substr(0, path.find(L"\\Packages\\")); }

std::vector<std::filesystem::path> DataFolder::localAppDataFolders() {
    std::vector<std::filesystem::path> folders;
    if (const wchar_t* profile = _wgetenv(L"USERPROFILE")) folders.push_back(std::filesystem::path(profile) / L"AppData" / L"Local");
    if (const wchar_t* localAppData = _wgetenv(L"LOCALAPPDATA")) folders.push_back(withoutPackage(localAppData));
    PWSTR known = nullptr;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &known))) folders.push_back(withoutPackage(known));
    CoTaskMemFree(known);
    return folders;
}

std::filesystem::path DataFolder::findFolder() {
    std::error_code error;
    for (const std::filesystem::path& localAppData : localAppDataFolders()) {
        const std::filesystem::path roamingState = localAppData / L"Packages" / PackageName / L"RoamingState";
        if (std::filesystem::is_directory(roamingState, error)) return roamingState / ClientFolder;
    }
    if (const wchar_t* appData = _wgetenv(L"APPDATA")) return std::filesystem::path(appData) / ClientFolder;
    return std::filesystem::temp_directory_path(error) / ClientFolder;
}

const std::filesystem::path& DataFolder::path() {
    static const std::filesystem::path folder = [] {
        std::filesystem::path found = findFolder();
        std::error_code error;
        std::filesystem::create_directories(found, error);
        return found;
    }();
    return folder;
}
