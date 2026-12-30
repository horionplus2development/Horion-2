#pragma once

#include "MeowMood.h"
#include "MeowNames.h"
#include "MeowRandom.h"
#include "MeowTokens.h"
#include <string>
#include <string_view>

class MeowSpeech {
public:
    struct Options {
        float cuteness;
        bool speaksLikeChat;
        bool makesTypos;
        bool usesThirdPerson;
        bool usesChan;
        bool usesBabyWords;
        bool cutensCurses;
        bool shouts;
        bool makesSounds;
        size_t longestMessage;
    };

    std::string speak(std::string_view message, const MeowNames& names, const Options& options);

private:
    static constexpr int MostNameWords = 3;
    static constexpr int FewestShoutedWords = 2;
    static constexpr size_t ShortestStretch = 3;
    static constexpr size_t ShortestShout = 4;
    static constexpr size_t ShortestStutter = 3;
    static constexpr size_t ShortestPlural = 4;
    static constexpr size_t SameStart = 3;
    static constexpr size_t LongestEcho = 5;
    static constexpr float CutenessStep = 0.2f;
    static constexpr std::string_view Self = "Meow";
    static constexpr std::string_view ChanEnding = "-chan";
    static constexpr std::string_view StretchLetters = "adeghilmnortuwyADEGHILMNORTUWY";
    static constexpr std::string_view ShortStretches = " so no oh hi me us ya ew ";
    static constexpr std::string_view SelfWords = " meow meow's ";

    static bool hasLetters(const std::string& word);
    static bool isShouted(const MeowTokens::List& tokens);
    static bool canStretch(const std::string& word, bool isLast);
    static std::string takePossessive(std::string& word);
    static std::string nameText(const MeowNames::Match& match, const std::string& ending);
    static bool mergeName(MeowTokens::List& tokens, int first, const MeowNames& names);
    static void addChan(MeowTokens::List& tokens, const MeowNames& names);
    static bool startsAlike(std::string_view first, std::string_view second);
    static void capitalize(std::string& text);

    void rewordMessage(MeowTokens::List& tokens, const MeowNames& names, const Options& options);
    void stretchWords(MeowTokens::List& tokens, float cuteness);
    void shoutWords(MeowTokens::List& tokens, float cuteness, bool wasShouted);
    void stutter(MeowTokens::List& tokens, float cuteness);
    std::string finishEnding(std::string_view text, std::string_view ending, float cuteness);
    std::string echoQuestion(const MeowTokens::List& tokens, float cuteness);
    std::string sayAsChat(MeowTokens::List& tokens, MeowMood::Kind mood, const Options& options, float cuteness, bool wasShouted);
    std::string sayOnce(std::string_view message, const MeowNames& names, const Options& options, float cuteness);

    MeowRandom random;
};
