#pragma once

#include "MeowMood.h"
#include "MeowRandom.h"
#include "MeowTokens.h"
#include <string>
#include <string_view>

class MeowChat {
public:
    static void useWords(MeowTokens::List& tokens, MeowRandom& random);
    static void typeCasually(MeowTokens::List& tokens, bool wasShouted, MeowRandom& random);
    static void makeTypos(MeowTokens::List& tokens, float cuteness, MeowRandom& random);
    static std::string finish(const MeowTokens::List& tokens, MeowMood::Kind mood, float cuteness, bool makesSounds, MeowRandom& random);

private:
    struct Swap {
        std::string_view words;
        std::string_view choices;
    };

    static constexpr int MostPhraseWords = 3;
    static constexpr size_t ShortestTypo = 5;
    static constexpr std::string_view SelfIs = "meow is";
    static constexpr std::string_view ChanEnding = "-chan";
    static constexpr std::string_view KeptApostrophes = " we're we'll she'll he'll i'll we'd he'd she'd ";

    static constexpr Swap Swaps[] = {
        { "oh my god", "omg" },
        { "oh my gosh", "omg" },
        { "what the hell", "wth" },
        { "right now", "rn" },
        { "by the way", "btw" },
        { "to be honest", "tbh" },
        { "not gonna lie", "ngl" },
        { "i dont know", "idk" },
        { "going to", "gonna" },
        { "want to", "wanna" },
        { "kind of", "kinda" },
        { "because", "bcus" },
        { "cuz", "bcus" },
        { "bc", "bcus" },
        { "you", "u|you" },
        { "your", "ur" },
        { "youre", "ur" },
        { "are you", "are u|r u" },
        { "something", "smth" },
        { "someone", "someone|some1" },
        { "though", "tho" },
        { "through", "thru" },
        { "people", "ppl" },
        { "please", "pls" },
        { "okay", "ok" },
        { "yes", "yuh|yes" },
        { "yeah", "yuh|yeah" },
        { "yep", "yuh" },
        { "no", "no|nuh uh" },
        { "haha", "heh" },
        { "hahaha", "heh" },
        { "hehe", "heh" },
        { "hello", "hi|haii" },
        { "hey", "hi|haii" },
        { "friend", "bestie" },
        { "friends", "besties" },
        { "bro", "bestie" },
        { "noob", "wuss" },
        { "noobs", "wusses" },
        { "loser", "wuss" },
        { "losers", "wusses" },
        { "coward", "wuss" },
        { "cowards", "wusses" },
        { "idiot", "dummy" },
        { "idiots", "dummies" },
        { "cringe", "corny" },
        { "thanks", "ty" },
        { "thx", "ty" },
        { "sorry", "sorryy|sry" },
    };

    static constexpr std::string_view Closers[MeowMood::Count] = {
        "heh|did u miss meow",
        "dont miss meow too much|byee",
        "heh|meow appreciates it",
        "dont be mad at meow..|heh..",
        "heh..|<3",
        "h-help meow..|meows scared..",
        "meow is sad..|pls be nice to meow..",
        "go outside wuss|ur just coping|stop being sensitive",
        "bcus meows never wrong|ur just coping|meow is just better",
        "meow wants some|give meow some",
        "meows sleepy..|zzz..",
        "meows bored..|someone entertain meow",
        "pls|for meow..|meow will be nice heh",
        "omg|lol",
        "heh|lol|omg",
        "thats so corny|meow is not happy..|thats pretty meaningless",
        "someone tell meow|meow wants to know",
        "heh..|lol|meows never wrong",
    };

    static const Swap* findSwap(std::string_view words);
    static bool isExcited(MeowMood::Kind mood);
    static void shortenSelfIs(MeowTokens::List& tokens, MeowRandom& random);
    static std::string finishEnding(std::string_view ending, MeowMood::Kind mood, float cuteness, MeowRandom& random);
};
