#pragma once

#include "MeowRandom.h"
#include "MeowTokens.h"
#include "MeowWords.h"
#include <string>
#include <string_view>

class MeowSlang {
public:
    struct Options {
        bool usesBabyWords;
        bool cutensCurses;
    };

    static void usePhrases(MeowTokens::List& tokens, const Options& options, MeowRandom& random);
    static void useWords(MeowTokens::List& tokens, const Options& options, MeowRandom& random);
    static void fixArticles(MeowTokens::List& tokens);

private:
    static constexpr int MostPhraseWords = 5;
    static constexpr int LongestReply = 2;
    static constexpr std::string_view Nya = ", nya";
    static constexpr size_t LongRun = 3;

    struct Spelling {
        std::string_view typed;
        std::string_view full;
    };

    static constexpr Spelling Spellings[] = { { "u", "you" }, { "ur", "your" }, { "r", "are" }, { "urself", "yourself" } };

    static std::string phraseWord(const MeowTokens::List& tokens, int index);
    static bool isPhraseWord(const MeowTokens::List& tokens, int index);
    static const MeowWords::Swap* findPhrase(const std::string& words, const Options& options);
    static const MeowWords::Swap* findWord(const std::string& word, const Options& options);
    static bool fits(const MeowTokens::List& tokens, int first, int last, MeowWords::When when);
    static bool isShortReply(const MeowTokens::List& tokens, int index);
    static bool isShouted(std::string_view text);
    static bool isDrawnOut(std::string_view text);
    static bool followsBe(const MeowTokens::List& tokens, int index);
    static bool expandYour(MeowTokens::List& tokens, int index);
    static std::string fitIntensifier(std::string cute, const std::string& previous, const std::string& typed);
    static void dropMiddleNya(std::string& cute, bool isLast);
    static std::string matchStyle(std::string cute, std::string_view typed);
};
