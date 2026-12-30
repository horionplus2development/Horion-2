#pragma once

#include "MeowTokens.h"
#include "MeowWords.h"
#include <string>
#include <string_view>

class MeowGrammar {
public:
    static constexpr std::string_view Self = "Meow";

    static void talkAsMeow(MeowTokens::List& tokens);

private:
    struct Change {
        std::string_view from;
        std::string_view to;
    };

    static constexpr int MostAdverbs = 3;
    static constexpr std::string_view FullSelf = "Meowbahh";
    static constexpr std::string_view ChanEnding = "-chan";
    static constexpr std::string_view Joiners = " and then or & ";
    static constexpr std::string_view SharedSubjects = " he she you u they him her ";
    static constexpr std::string_view AfterMine = " now too lol lmao tho again bro nya forever ";

    static constexpr Change SelfChanges[] = { { "i'm", "Meow is" }, { "im", "Meow is" }, { "i've", "Meow has" }, { "ive", "Meow has" }, { "i'll", "Meow will" },
        { "i'd", "Meow would" }, { "me", "Meow" }, { "my", "Meow's" }, { "myself", "Meow" }, { "imma", "Meow is gonna" }, { "ima", "Meow is gonna" },
        { "iirc", "if Meow remembers" }, { "idek", "Meow doesn't even know" }, { "idts", "Meow doesn't think so" }, { "iwtk", "Meow wants to know" } };

    static constexpr Change VerbChanges[] = { { "am", "is" }, { "are", "is" }, { "be", "is" }, { "have", "has" }, { "do", "does" }, { "go", "goes" },
        { "dont", "doesn't" }, { "don't", "doesn't" }, { "havent", "hasn't" }, { "haven't", "hasn't" }, { "aint", "isn't" }, { "ain't", "isn't" },
        { "wanna", "wants to" }, { "gotta", "has to" }, { "gonna", "is gonna" }, { "tryna", "is trying to" }, { "finna", "is gonna" }, { "boutta", "is about to" },
        { "bouta", "is about to" }, { "were", "was" }, { "weren't", "wasn't" }, { "werent", "wasn't" } };

    static constexpr Change QuestionChanges[] = { { "am", "is" }, { "do", "does" }, { "have", "has" }, { "dont", "doesn't" }, { "don't", "doesn't" },
        { "havent", "hasn't" }, { "haven't", "hasn't" }, { "were", "was" } };

    static constexpr Change DroppedStarts[] = { { "am", "" }, { "gonna", "" }, { "gotta", "" }, { "tryna", "" }, { "going", " to afk back home there now offline " },
        { "need", " a an some help more to someone this that the food gapples totems crystals " }, { "have", " to " }, { "cant", "" }, { "can't", "" },
        { "dont", " know care think want have need remember understand like " }, { "don't", " know care think want have need remember understand like " },
        { "just", " got died killed lost won found joined left made crafted finished woke logged broke saw " }, { "love", " it this that when how my u you " },
        { "hate", " it this that when how my u you " }, { "think", " so its it's he she they ill i we thats " }, { "guess", " so ill i its " },
        { "wish", " i you u he she they it we " }, { "miss", " it this that u you when my " }, { "died", " to again in from lol " }, { "lost", " my it everything all " },
        { "forgot", " my to the it how " } };

    template <size_t Count> static const Change* find(const Change (&changes)[Count], std::string_view word) {
        for (const Change& change : changes) {
            if (change.from == word) return &change;
        }
        return nullptr;
    }

    static void addDroppedSelf(MeowTokens::List& tokens);
    static std::string changedWord(const MeowTokens::List& tokens, int index);
    static bool isShared(const MeowTokens::List& tokens, int index);
    static bool changeQuestion(MeowTokens::List& tokens, int selfIndex);
    static void changeVerb(MeowTokens::List& tokens, int selfIndex);
    static void changeJoinedVerbs(MeowTokens::List& tokens, int verbIndex);
    static int skipAdverbs(const MeowTokens::List& tokens, int index);
    static std::string conjugate(const std::string& verb);
    static void nameMeowbahh(MeowTokens::List& tokens);
};
