#include "MeowGrammar.h"
#include <algorithm>

void MeowGrammar::talkAsMeow(MeowTokens::List& tokens) {
    addDroppedSelf(tokens);
    for (int index = 0; index < static_cast<int>(tokens.size()); ++index) {
        if (tokens[index].kind != MeowTokens::Kind::Word || tokens[index].isDone) continue;
        const bool isSelf = MeowTokens::wordAt(tokens, index) == "i";
        if (isSelf && !isShared(tokens, index) && !changeQuestion(tokens, index)) changeVerb(tokens, index);
        const std::string changed = isSelf ? std::string(Self) : changedWord(tokens, index);
        if (!changed.empty()) MeowTokens::change(tokens[index], changed);
    }
    nameMeowbahh(tokens);
}

std::string MeowGrammar::changedWord(const MeowTokens::List& tokens, int index) {
    const std::string word = MeowTokens::wordAt(tokens, index);
    const std::string previous = MeowTokens::wordAt(tokens, MeowTokens::neighborWord(tokens, index, -1));
    const std::string next = MeowTokens::wordAt(tokens, MeowTokens::neighborWord(tokens, index, 1));
    if (word == "my" && previous == "oh") return {};
    if (const Change* change = find(SelfChanges, word)) return std::string(change->to);
    const bool feelsIll = MeowWords::contains(MeowWords::BeWords, previous) || next.empty() || MeowWords::contains(MeowWords::NotVerbs, next);
    if (word == "ill" && !feelsIll) return "Meow will";
    if (word == "id" && MeowWords::contains(MeowWords::WouldVerbs, next)) return "Meow would";
    const bool ownsIt = MeowWords::contains(MeowWords::OwnWords, previous) || previous == "all";
    if (word == "mine" && ownsIt && (next.empty() || MeowWords::contains(AfterMine, next))) return "Meow's";
    return {};
}

void MeowGrammar::addDroppedSelf(MeowTokens::List& tokens) {
    for (int index = 0; index < static_cast<int>(tokens.size()); ++index) {
        if (tokens[index].kind != MeowTokens::Kind::Word || tokens[index].isDone || !MeowTokens::startsSentence(tokens, index) || MeowTokens::isQuestion(tokens, index))
            continue;
        const std::string word = MeowTokens::wordAt(tokens, index);
        const Change* dropped = find(DroppedStarts, word);
        const int next = MeowTokens::neighborWord(tokens, index, 1);
        const bool fits = dropped && next != MeowTokens::None && (dropped->to.empty() || MeowWords::contains(dropped->to, MeowTokens::wordAt(tokens, next)));
        if (!fits) continue;
        const std::string verb = word == "going" ? "is going" : word == "cant" ? "can't" : conjugate(word);
        MeowTokens::change(tokens[index], std::string(Self) + ' ' + verb);
        changeJoinedVerbs(tokens, index);
    }
}

bool MeowGrammar::isShared(const MeowTokens::List& tokens, int index) {
    const int joiner = MeowTokens::neighborWord(tokens, index, -1);
    if (MeowTokens::wordAt(tokens, joiner) != "and") return false;
    const std::string other = MeowTokens::wordAt(tokens, MeowTokens::neighborWord(tokens, joiner, -1));
    return MeowWords::has(other, ChanEnding) || MeowWords::contains(SharedSubjects, other);
}

bool MeowGrammar::changeQuestion(MeowTokens::List& tokens, int selfIndex) {
    const int previous = MeowTokens::neighborWord(tokens, selfIndex, -1);
    if (previous == MeowTokens::None || tokens[previous].isDone) return false;
    const std::string before = MeowTokens::wordAt(tokens, previous);
    if (const Change* change = find(QuestionChanges, before)) {
        MeowTokens::change(tokens[previous], std::string(change->to));
        return true;
    }
    return MeowWords::contains(MeowWords::Modals, before);
}

int MeowGrammar::skipAdverbs(const MeowTokens::List& tokens, int index) {
    int word = MeowTokens::neighborWord(tokens, index, 1);
    for (int skipped = 0; skipped < MostAdverbs && word != MeowTokens::None && MeowWords::contains(MeowWords::Adverbs, MeowTokens::wordAt(tokens, word)); ++skipped)
        word = MeowTokens::neighborWord(tokens, word, 1);
    return word;
}

void MeowGrammar::changeVerb(MeowTokens::List& tokens, int selfIndex) {
    const int verb = skipAdverbs(tokens, selfIndex);
    if (verb == MeowTokens::None || tokens[verb].isDone) return;
    const std::string word = MeowWords::normalize(MeowTokens::wordAt(tokens, verb));
    const std::string changed = conjugate(word);
    if (changed == word) return;
    MeowTokens::rewrite(tokens[verb], changed);
    changeJoinedVerbs(tokens, verb);
}

void MeowGrammar::changeJoinedVerbs(MeowTokens::List& tokens, int verbIndex) {
    if (MeowTokens::wordAt(tokens, verbIndex).ends_with(" to") || MeowTokens::wordAt(tokens, verbIndex).ends_with("n't") ||
        MeowTokens::wordAt(tokens, verbIndex).ends_with("gonna"))
        return;
    for (int index = MeowTokens::neighborWord(tokens, verbIndex, 1); index != MeowTokens::None; index = MeowTokens::neighborWord(tokens, index, 1)) {
        const std::string word = MeowTokens::wordAt(tokens, index);
        const bool leadsToPlace = MeowWords::contains(MeowWords::Articles, MeowTokens::wordAt(tokens, MeowTokens::neighborWord(tokens, index, 1)));
        if ((word == "to" && !leadsToPlace) || word == "let" || MeowWords::contains(MeowWords::Subjects, word)) return;
        if (!MeowWords::contains(Joiners, word)) continue;
        const int joined = skipAdverbs(tokens, index);
        if (joined == MeowTokens::None || tokens[joined].isDone || !MeowWords::contains(MeowWords::Verbs, MeowTokens::wordAt(tokens, joined))) continue;
        MeowTokens::rewrite(tokens[joined], conjugate(MeowTokens::wordAt(tokens, joined)));
        index = joined;
    }
}

std::string MeowGrammar::conjugate(const std::string& verb) {
    if (const Change* change = find(VerbChanges, verb)) return std::string(change->to);
    const bool isPast = verb.ends_with("ed") && !verb.ends_with("eed");
    const bool isGoing = verb.ends_with("ing") && !MeowWords::contains(MeowWords::IngVerbs, verb);
    const bool isPlainWord = std::all_of(verb.begin(), verb.end(), MeowWords::isLetter);
    if (!isPlainWord || isPast || isGoing || MeowWords::contains(MeowWords::Modals, verb) || MeowWords::contains(MeowWords::NotVerbs, verb) ||
        MeowWords::contains(MeowWords::Adverbs, verb) || MeowWords::contains(MeowWords::UnchangedVerbs, verb) || verb == "better")
        return verb;
    constexpr std::string_view Vowels = "aeiou";
    if (verb.size() > 1 && verb.ends_with('y') && !MeowWords::has(Vowels, verb[verb.size() - 2])) return verb.substr(0, verb.size() - 1) + "ies";
    const bool needsLongEnding = verb.ends_with('s') || verb.ends_with('x') || verb.ends_with('z') || verb.ends_with('o') || verb.ends_with("ch") || verb.ends_with("sh");
    return verb + (needsLongEnding ? "es" : "s");
}

void MeowGrammar::nameMeowbahh(MeowTokens::List& tokens) {
    for (int index = 0; index < static_cast<int>(tokens.size()); ++index) {
        const int previous = MeowTokens::neighborWord(tokens, index, -1);
        const std::string before = MeowTokens::wordAt(tokens, previous);
        const std::string beforeThat = MeowTokens::wordAt(tokens, MeowTokens::neighborWord(tokens, previous, -1));
        if (tokens[index].text == Self && (before == "meow is" || (before == "is" && beforeThat == "meow"))) tokens[index].text = FullSelf;
    }
}
