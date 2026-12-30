#include "MeowChat.h"
#include "MeowWords.h"
#include <algorithm>
#include <iterator>
#include <utility>

const MeowChat::Swap* MeowChat::findSwap(std::string_view words) {
    const auto* found = std::find_if(std::begin(Swaps), std::end(Swaps), [words](const Swap& swap) { return swap.words == words; });
    return found != std::end(Swaps) ? found : nullptr;
}

bool MeowChat::isExcited(MeowMood::Kind mood) {
    return mood == MeowMood::Greeting || mood == MeowMood::Love || mood == MeowMood::Fight || mood == MeowMood::Surprised || mood == MeowMood::Happy;
}

void MeowChat::useWords(MeowTokens::List& tokens, MeowRandom& random) {
    for (int first = 0; first < static_cast<int>(tokens.size()); ++first) {
        const Swap* best = nullptr;
        int bestLast = first;
        std::string words;
        int last = first;
        for (int count = 1; count <= MostPhraseWords; ++count) {
            if (last == MeowTokens::None || tokens[last].kind != MeowTokens::Kind::Word || tokens[last].isDone) break;
            std::string word = MeowWords::normalize(MeowTokens::wordAt(tokens, last));
            std::erase(word, '\'');
            words += word;
            if (const Swap* swap = findSwap(words)) {
                best = swap;
                bestLast = last;
            }
            words += ' ';
            last = MeowTokens::neighborWord(tokens, last, 1);
        }
        if (best) MeowTokens::merge(tokens, first, bestLast, random.pick(best->choices));
    }
}

void MeowChat::shortenSelfIs(MeowTokens::List& tokens, MeowRandom& random) {
    for (int index = 0; index < static_cast<int>(tokens.size()); ++index) {
        const int next = MeowTokens::neighborWord(tokens, index, 1);
        if (tokens[index].kind == MeowTokens::Kind::Word && tokens[index].text == "meow" && MeowTokens::wordAt(tokens, next) == "is")
            MeowTokens::merge(tokens, index, next, std::string(SelfIs));
        const bool hasMore = tokens[index].text.size() > SelfIs.size() || MeowTokens::neighborWord(tokens, index, 1) != MeowTokens::None;
        if (tokens[index].text.starts_with(SelfIs) && hasMore && random.chance(0.6f)) tokens[index].text.replace(0, SelfIs.size(), "meows");
    }
}

void MeowChat::typeCasually(MeowTokens::List& tokens, bool wasShouted, MeowRandom& random) {
    for (MeowTokens::Token& token : tokens) {
        if (token.kind != MeowTokens::Kind::Word) continue;
        token.text = MeowWords::lowercase(token.text);
        if (!MeowWords::contains(KeptApostrophes, token.text)) std::erase(token.text, '\'');
    }
    shortenSelfIs(tokens, random);
    if (!wasShouted) return;
    for (MeowTokens::Token& token : tokens) {
        if (token.kind == MeowTokens::Kind::Word) token.text = MeowWords::uppercase(token.text);
    }
}

void MeowChat::makeTypos(MeowTokens::List& tokens, float cuteness, MeowRandom& random) {
    for (MeowTokens::Token& token : tokens) {
        const bool isPlainWord = std::all_of(token.text.begin(), token.text.end(), MeowWords::isLetter);
        if (token.kind != MeowTokens::Kind::Word || token.text.size() < ShortestTypo || !isPlainWord || !random.chance(cuteness * 0.07f)) continue;
        const auto place = static_cast<size_t>(random.roll(1, static_cast<int>(token.text.size()) - 3));
        if (random.chance(0.5f))
            std::swap(token.text[place], token.text[place + 1]);
        else
            token.text.insert(place, 1, token.text[place]);
    }
}

std::string MeowChat::finishEnding(std::string_view ending, MeowMood::Kind mood, float cuteness, MeowRandom& random) {
    if (cuteness <= 0.0f) return std::string(ending);
    if (MeowWords::has(ending, '?')) return ending.size() > 1 ? "???" : "?";
    if (MeowWords::has(ending, '!')) return random.chance(cuteness * 0.6f) ? "!!!!" : "!";
    if (ending.size() > 1) return "..";
    if (isExcited(mood)) return random.chance(cuteness * 0.4f) ? "!!!!" : "";
    return random.chance(cuteness * 0.5f) ? ".." : "";
}

std::string MeowChat::finish(const MeowTokens::List& tokens, MeowMood::Kind mood, float cuteness, bool makesSounds, MeowRandom& random) {
    MeowTokens::List typed;
    bool endsFixed = false;
    bool endsSentence = false;
    for (const MeowTokens::Token& token : tokens) {
        typed.push_back(token);
        endsSentence = token.kind == MeowTokens::Kind::Ending || (endsSentence && token.kind == MeowTokens::Kind::Gap);
        if (token.kind == MeowTokens::Kind::Ending) typed.back().text = finishEnding(token.text, mood, cuteness, random);
        if (token.kind != MeowTokens::Kind::Gap) endsFixed = token.kind == MeowTokens::Kind::Fixed;
    }
    std::string text = MeowTokens::join(typed);
    if (!endsSentence && !endsFixed) text += finishEnding({}, mood, cuteness, random);
    if (makesSounds && random.chance(cuteness * 0.4f)) text += ' ' + random.pickFresh(Closers[mood]);
    return text;
}
