#include "MeowRandom.h"
#include <algorithm>

bool MeowRandom::chance(float odds) { return std::uniform_real_distribution<float>(0.0f, 1.0f)(engine) < odds; }
int MeowRandom::roll(int lowest, int highest) { return std::uniform_int_distribution<int>(lowest, highest)(engine); }

std::string MeowRandom::pick(std::string_view choices) {
    const auto count = static_cast<int>(std::count(choices.begin(), choices.end(), Separator));
    for (int skipped = roll(0, count); skipped > 0; --skipped) choices.remove_prefix(choices.find(Separator) + 1);
    return std::string(choices.substr(0, choices.find(Separator)));
}

std::string MeowRandom::pickFresh(std::string_view choices) {
    std::string line = pick(choices);
    for (int tries = 1; tries < MostTries && std::find(recentLines.begin(), recentLines.end(), line) != recentLines.end(); ++tries) line = pick(choices);
    recentLines.push_back(line);
    if (recentLines.size() > RememberedLines) recentLines.pop_front();
    return line;
}
