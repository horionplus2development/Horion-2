#include "GameVersion.h"
#include <windows.h>
#include <cstring>
#include <format>

const VS_FIXEDFILEINFO* GameVersion::findInfo() {
    const HMODULE game = GetModuleHandleW(nullptr);
    const HRSRC resource = FindResourceW(game, MAKEINTRESOURCEW(1), MAKEINTRESOURCEW(16));
    const HGLOBAL loaded = resource ? LoadResource(game, resource) : nullptr;
    const auto* data = loaded ? static_cast<const uint8_t*>(LockResource(loaded)) : nullptr;
    const size_t size = data ? SizeofResource(game, resource) : 0;
    for (size_t offset = 0; offset + sizeof(VS_FIXEDFILEINFO) <= size; offset += sizeof(DWORD)) {
        if (std::memcmp(data + offset, &InfoSignature, sizeof(InfoSignature)) == 0) return reinterpret_cast<const VS_FIXEDFILEINFO*>(data + offset);
    }
    return nullptr;
}

bool GameVersion::detect() {
    const VS_FIXEDFILEINFO* info = findInfo();
    if (!info) return false;
    const uint32_t patch = HIWORD(info->dwFileVersionLS);
    if (info->dwFileVersionMS == OlderVersion && patch == OlderPatch) release = Release::Older;
    if (info->dwFileVersionMS == LatestVersion && patch == LatestPatch) release = Release::Latest;
    return release != Release::Unknown;
}

std::string GameVersion::text() {
    const VS_FIXEDFILEINFO* info = findInfo();
    if (!info) return "unknown";
    return std::format("{}.{}.{}.{}", HIWORD(info->dwFileVersionMS), LOWORD(info->dwFileVersionMS), HIWORD(info->dwFileVersionLS), LOWORD(info->dwFileVersionLS));
}
