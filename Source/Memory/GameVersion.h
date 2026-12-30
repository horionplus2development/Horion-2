#pragma once

#include <cstdint>
#include <string>

struct tagVS_FIXEDFILEINFO;

class GameVersion {
public:
    static bool detect();
    static bool isLatest() { return release == Release::Latest; }
    static std::string text();

private:
    enum class Release { Unknown, Older, Latest };

    static constexpr uint32_t OlderVersion = 1 << 16 | 21;
    static constexpr uint32_t LatestVersion = 1 << 16 | 26;
    static constexpr uint32_t OlderPatch = 2;
    static constexpr uint32_t LatestPatch = 71;
    static constexpr uint32_t InfoSignature = 0xFEEF04BD;

    static const tagVS_FIXEDFILEINFO* findInfo();

    static inline Release release = Release::Unknown;
};
