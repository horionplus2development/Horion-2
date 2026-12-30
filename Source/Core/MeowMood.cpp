#include "MeowMood.h"
#include "MeowWords.h"
#include <algorithm>
#include <iterator>

MeowMood::Kind MeowMood::find(const std::vector<std::string>& words, bool isQuestion) {
    int scores[Count]{};
    for (size_t index = 0; index < words.size(); ++index) {
        addScore(words, index, scores);
        addStory(words, index, scores);
    }
    if (isQuestion) scores[Curious] += 1;
    const auto best = std::max_element(std::begin(scores), std::end(scores));
    return *best > 0 ? static_cast<Kind>(std::distance(std::begin(scores), best)) : Calm;
}

bool MeowMood::isAfter(const std::vector<std::string>& words, size_t index, std::string_view earlier) {
    for (size_t back = 1; back <= Reach && back <= index; ++back) {
        if (MeowWords::contains(earlier, words[index - back])) return true;
    }
    return false;
}

void MeowMood::addScore(const std::vector<std::string>& words, size_t index, int (&scores)[Count]) {
    const bool isNegated = isAfter(words, index, MeowWords::Negations);
    const bool isAboutSelf = isAfter(words, index, " im i'm ");
    for (size_t kind = 0; kind < Count; ++kind) {
        if (!MeowWords::contains(Moods[kind].triggers, words[index])) continue;
        const bool isPleasant = kind == Happy || kind == Love || kind == Food;
        const size_t felt = isNegated && isPleasant ? Annoyed : kind == Insult && isAboutSelf ? Sad : kind;
        if (!isNegated || isPleasant) scores[felt] += Moods[kind].weight;
    }
}

void MeowMood::addStory(const std::vector<std::string>& words, size_t index, int (&scores)[Count]) {
    const std::string before = index > 0 ? words[index - 1] : std::string();
    const std::string after = index + 1 < words.size() ? words[index + 1] : std::string();
    const bool isVictory = MeowWords::contains(Victories, words[index]);
    if (isVictory && MeowWords::contains(SelfWords, before)) scores[Fight] += StoryWeight;
    if (isVictory && (after == "me" || MeowWords::contains(Passives, before))) scores[Sad] += StoryWeight * 2;
    if (MeowWords::contains(Jabs, words[index]) && isAfter(words, index, YouWords) && !isAfter(words, index, MeowWords::Negations)) scores[Insult] += StoryWeight;
    if (MeowWords::contains(Defeats, words[index]) && isAfter(words, index, SelfWords)) scores[Sad] += StoryWeight;
}
