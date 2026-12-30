#include "MeowWords.h"
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <iterator>

bool MeowWords::contains(std::string_view list, std::string_view word) { return !word.empty() && list.find(' ' + std::string(word) + ' ') != std::string_view::npos; }

bool MeowWords::isCommon(std::string_view word) {
    for (const std::string_view list : { Common, Slang, NotVerbs, UnchangedVerbs, Modals, Adverbs, Verbs }) {
        if (contains(list, word)) return true;
    }
    if (findSwap(word) || findCurse(word)) return true;
    for (const std::string_view ending : { "s", "es", "ed", "d", "ing" }) {
        if (word.size() > ending.size() + 2 && word.ends_with(ending) && contains(Common, word.substr(0, word.size() - ending.size()))) return true;
    }
    return false;
}

bool MeowWords::isLetter(char letter) { return std::isalpha(static_cast<unsigned char>(letter)) != 0; }
bool MeowWords::isUpper(char letter) { return letter >= 'A' && letter <= 'Z'; }
bool MeowWords::isDigit(char letter) { return letter >= '0' && letter <= '9'; }

std::string MeowWords::lowercase(std::string_view text) {
    std::string lowered(text);
    for (char& letter : lowered) letter = isUpper(letter) ? static_cast<char>(letter + ('a' - 'A')) : letter;
    return lowered;
}

std::string MeowWords::uppercase(std::string_view text) {
    std::string raised(text);
    for (char& letter : raised) letter = letter >= 'a' && letter <= 'z' ? static_cast<char>(letter - ('a' - 'A')) : letter;
    return raised;
}

bool MeowWords::isKnown(std::string_view word) { return isCommon(word) || contains(NameLike, word) || findCurse(word); }

std::string MeowWords::shortenRuns(std::string_view word, size_t longest, size_t shortened) {
    std::string shorter;
    for (size_t index = 0; index < word.size();) {
        const size_t end = std::min(word.find_first_not_of(word[index], index), word.size());
        const size_t length = end - index;
        shorter.append(length > longest ? shortened : length, word[index]);
        index = end;
    }
    return shorter;
}

char MeowWords::undisguise(char letter) {
    const auto* disguise = std::find_if(std::begin(Disguises), std::end(Disguises), [letter](const auto& pair) { return pair.first == letter; });
    return disguise != std::end(Disguises) ? disguise->second : letter;
}

bool MeowWords::isEnglish(const std::vector<std::string>& words) {
    const auto known = std::count_if(words.begin(), words.end(), [](const std::string& word) { return isKnown(word); });
    return words.size() < FewWords || static_cast<size_t>(known) * 3 >= words.size();
}

std::string MeowWords::findLaugh(std::string_view word) {
    if (word.size() < ShortestLaugh) return {};
    if (word.find_first_not_of("ha") == std::string_view::npos && has(word, "ha")) return "hahaha";
    if (word.find_first_not_of("he") == std::string_view::npos && has(word, "heh")) return "hehe";
    return word.find_first_not_of("lo") == std::string_view::npos && word.starts_with("lo") && has(word, "ol") ? "lol" : std::string();
}

std::string MeowWords::normalize(std::string_view word) {
    if (isKnown(word)) return std::string(word);
    if (const std::string laugh = findLaugh(word); !laugh.empty()) return laugh;
    for (std::string shorter : { shortenRuns(word, 2, 2), shortenRuns(word, 2, 1), shortenRuns(word, 1, 1) }) {
        if (isKnown(shorter)) return shorter;
    }
    return std::string(word);
}

bool MeowWords::looksLike(std::string_view typed, std::string_view word) {
    if (typed.size() != word.size() || typed.empty()) return false;
    for (size_t index = 0; index < typed.size(); ++index) {
        const char letter = typed[index];
        const bool isDisguised =
            std::any_of(std::begin(Disguises), std::end(Disguises), [&](const auto& disguise) { return disguise.first == letter && disguise.second == word[index]; });
        const bool isBlank = index > 0 && has(Blanks, letter);
        if (letter != word[index] && !isDisguised && !isBlank) return false;
    }
    return true;
}

std::string MeowWords::uncensor(std::string_view typed) {
    const std::string lowered = lowercase(typed);
    const auto letterCount = std::count_if(lowered.begin(), lowered.end(), isLetter);
    if (lowered.size() < 3 || letterCount == 0 || letterCount == static_cast<std::ptrdiff_t>(lowered.size())) return {};
    for (const Swap& curse : Curses) {
        if (looksLike(lowered, curse.words)) return std::string(curse.words);
    }
    for (size_t start = 1; start < Disguised.size();) {
        const size_t end = Disguised.find(' ', start);
        const std::string_view word = Disguised.substr(start, end - start);
        if (looksLike(lowered, word)) return std::string(word);
        start = end + 1;
    }
    return {};
}

std::string_view MeowWords::findEmoticon(std::string_view typed) {
    const auto* found = std::find_if(std::begin(Emoticons), std::end(Emoticons), [typed](const Emoticon& emoticon) { return emoticon.typed == typed; });
    return found != std::end(Emoticons) ? found->cute : std::string_view();
}
