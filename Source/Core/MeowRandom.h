#pragma once

#include <deque>
#include <random>
#include <string>
#include <string_view>

class MeowRandom {
public:
    bool chance(float odds);
    int roll(int lowest, int highest);
    std::string pick(std::string_view choices);
    std::string pickFresh(std::string_view choices);

private:
    static constexpr char Separator = '|';
    static constexpr int MostTries = 6;
    static constexpr size_t RememberedLines = 10;

    std::mt19937 engine{ std::random_device{}() };
    std::deque<std::string> recentLines;
};
