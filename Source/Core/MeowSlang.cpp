#include "MeowSlang.h"
#include <algorithm>
#include <utility>

std::string MeowSlang::phraseWord(const MeowTokens::List& tokens, int index) {
    std::string word = MeowWords::normalize(MeowTokens::wordAt(tokens, index));
    std::erase(word, '\'');
    for (const Spelling& spelling : Spellings) {
        if (spelling.typed == word) return std::string(spelling.full);
    }
    return word;
}

bool MeowSlang::isPhraseWord(const MeowTokens::List& tokens, int index) {
    return index != MeowTokens::None && tokens[index].kind == MeowTokens::Kind::Word && !tokens[index].isDone;
}

const MeowWords::Swap* MeowSlang::findPhrase(const std::string& words, const Options& options) {
    const MeowWords::Swap* curse = options.cutensCurses ? MeowWords::findCursePhrase(words) : nullptr;
    return !curse && options.usesBabyWords ? MeowWords::findPhrase(words) : curse;
}

const MeowWords::Swap* MeowSlang::findWord(const std::string& word, const Options& options) {
    const MeowWords::Swap* curse = options.cutensCurses ? MeowWords::findCurse(word) : nullptr;
    return !curse && options.usesBabyWords ? MeowWords::findSwap(word) : curse;
}

bool MeowSlang::isShortReply(const MeowTokens::List& tokens, int index) {
    int count = 0;
    for (const MeowTokens::Token& token : tokens) count += token.kind == MeowTokens::Kind::Word;
    return count <= LongestReply ||
        (MeowTokens::startsSentence(tokens, index) && (MeowTokens::markAt(tokens, index + 1) == "," || MeowTokens::endsSentence(tokens, index)));
}

bool MeowSlang::followsBe(const MeowTokens::List& tokens, int index) {
    const int next = MeowTokens::neighborWord(tokens, index, 1);
    if (next != MeowTokens::None && !MeowWords::contains(MeowWords::NotVerbs, MeowTokens::wordAt(tokens, next))) return false;
    const int previous = MeowTokens::neighborWord(tokens, index, -1);
    const std::string before = MeowTokens::lastWordAt(tokens, previous);
    if (MeowWords::contains(MeowWords::Negations, before)) return false;
    if (MeowWords::contains(MeowWords::BeWords, before)) return true;
    const std::string beforeThat = MeowTokens::lastWordAt(tokens, MeowTokens::neighborWord(tokens, previous, -1));
    return MeowWords::contains(MeowWords::QuestionSubjects, before) && MeowWords::contains(MeowWords::AskingBe, beforeThat);
}

bool MeowSlang::expandYour(MeowTokens::List& tokens, int index) {
    const std::string word = MeowTokens::wordAt(tokens, index);
    const std::string next = MeowTokens::wordAt(tokens, MeowTokens::neighborWord(tokens, index, 1));
    if ((word != "ur" && word != "your") || !MeowWords::contains(MeowWords::YoureFollowers, next)) return false;
    MeowTokens::change(tokens[index], matchStyle("you're", tokens[index].text));
    return true;
}

std::string MeowSlang::fitIntensifier(std::string cute, const std::string& previous, const std::string& typed) {
    if (!MeowWords::contains(MeowWords::Intensifiers, previous)) return cute;
    if (cute.starts_with("such ") || cute.starts_with("a ")) return typed;
    for (const std::string_view doubled : { "so ", "super " }) {
        if (cute.starts_with(doubled)) return cute.substr(doubled.size());
    }
    return cute;
}

bool MeowSlang::fits(const MeowTokens::List& tokens, int first, int last, MeowWords::When when) {
    switch (when) {
    case MeowWords::When::AfterBe: return followsBe(tokens, first);
    case MeowWords::When::Reply: return isShortReply(tokens, first);
    case MeowWords::When::AtStart: return MeowTokens::startsSentence(tokens, first);
    case MeowWords::When::AtEnd: return MeowTokens::endsSentence(tokens, last);
    default: return true;
    }
}

bool MeowSlang::isShouted(std::string_view text) { return text.size() > 1 && MeowWords::isLetter(text.front()) && text == MeowWords::uppercase(text); }

bool MeowSlang::isDrawnOut(std::string_view text) {
    return text.size() >= LongRun && text.substr(text.size() - LongRun).find_first_not_of(text.back()) == std::string_view::npos && MeowWords::isLetter(text.back());
}

void MeowSlang::dropMiddleNya(std::string& cute, bool isLast) {
    const size_t start = cute.rfind(Nya);
    if (!isLast && start != std::string::npos && start + Nya.size() + 1 >= cute.size()) cute.erase(start);
}

std::string MeowSlang::matchStyle(std::string cute, std::string_view typed) {
    if (isDrawnOut(typed) && MeowWords::isLetter(cute.back())) cute.append(2, cute.back());
    return isShouted(typed) ? MeowWords::uppercase(cute) : cute;
}

void MeowSlang::usePhrases(MeowTokens::List& tokens, const Options& options, MeowRandom& random) {
    for (int first = 0; first < static_cast<int>(tokens.size()); ++first) {
        const MeowWords::Swap* best = nullptr;
        int bestLast = first;
        std::string words;
        int last = first;
        for (int count = 1; count <= MostPhraseWords && isPhraseWord(tokens, last); ++count) {
            words += phraseWord(tokens, last);
            const MeowWords::Swap* phrase = count > 1 ? findPhrase(words, options) : nullptr;
            if (phrase && fits(tokens, first, last, phrase->when)) {
                best = phrase;
                bestLast = last;
            }
            words += ' ';
            last = MeowTokens::neighborWord(tokens, last, 1);
        }
        if (!best) continue;
        std::string cute = random.pick(best->choices);
        dropMiddleNya(cute, MeowTokens::endsSentence(tokens, bestLast));
        MeowTokens::merge(tokens, first, bestLast, matchStyle(std::move(cute), tokens[first].text));
    }
}

void MeowSlang::useWords(MeowTokens::List& tokens, const Options& options, MeowRandom& random) {
    for (int index = 0; index < static_cast<int>(tokens.size()); ++index) {
        if (!isPhraseWord(tokens, index)) continue;
        if (options.usesBabyWords && expandYour(tokens, index)) continue;
        const std::string word = MeowWords::normalize(MeowTokens::wordAt(tokens, index));
        const MeowWords::Swap* swap = findWord(word, options);
        const bool isRepeated = MeowTokens::lastWordAt(tokens, MeowTokens::neighborWord(tokens, index, 1)) == word;
        if (!swap || isRepeated || !fits(tokens, index, index, swap->when)) continue;
        const std::string typed = tokens[index].text;
        const std::string previous = MeowTokens::lastWordAt(tokens, MeowTokens::neighborWord(tokens, index, -1));
        std::string cute = fitIntensifier(random.pick(swap->choices), previous, typed);
        dropMiddleNya(cute, MeowTokens::endsSentence(tokens, index));
        MeowTokens::change(tokens[index], matchStyle(std::move(cute), typed));
    }
}

void MeowSlang::fixArticles(MeowTokens::List& tokens) {
    for (int index = 0; index < static_cast<int>(tokens.size()); ++index) {
        const std::string article = MeowTokens::wordAt(tokens, index);
        const int next = MeowTokens::neighborWord(tokens, index, 1);
        if (tokens[index].kind != MeowTokens::Kind::Word || (article != "a" && article != "an") || next == MeowTokens::None || !tokens[next].isDone) continue;
        const std::string following = MeowTokens::wordAt(tokens, next);
        const bool startsWithVowel =
            MeowWords::has("aeiou", following.front()) && !MeowWords::contains(MeowWords::SilentVowelStarts, following.substr(0, following.find(' ')));
        const std::string fixed = startsWithVowel ? "an" : "a";
        if (fixed != article) tokens[index].text = MeowWords::isUpper(tokens[index].text.front()) ? (startsWithVowel ? "An" : "A") : fixed;
    }
}
