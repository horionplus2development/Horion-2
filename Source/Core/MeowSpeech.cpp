#include "MeowSpeech.h"
#include "MeowChat.h"
#include "MeowGrammar.h"
#include "MeowSlang.h"
#include "MeowWords.h"
#include <algorithm>
#include <iterator>
#include <optional>
#include <utility>
#include <vector>

std::string MeowSpeech::speak(std::string_view message, const MeowNames& names, const Options& options) {
    for (float cuteness = options.cuteness; cuteness > 0.0f; cuteness -= CutenessStep) {
        std::string spoken = sayOnce(message, names, options, cuteness);
        if (spoken.size() <= options.longestMessage) return spoken;
    }
    std::string plain = sayOnce(message, names, options, 0.0f);
    return plain.size() <= options.longestMessage ? plain : std::string(message);
}

std::string MeowSpeech::sayOnce(std::string_view message, const MeowNames& names, const Options& options, float cuteness) {
    if (!message.empty() && message.find_first_not_of('?') == std::string_view::npos) return "Nya?!";
    MeowTokens::List tokens = MeowTokens::split(message);
    const std::vector<std::string> words = MeowTokens::collectWords(tokens);
    if (words.empty()) return MeowTokens::join(tokens);
    if (std::none_of(words.begin(), words.end(), hasLetters)) return std::string(message);
    const bool wasShouted = isShouted(tokens);
    if (MeowWords::isEnglish(words)) MeowTokens::markQuestions(tokens);
    const MeowMood::Kind kind = MeowMood::find(words, MeowTokens::isQuestion(tokens, 0));
    const MeowMood::Mood& mood = MeowMood::get(kind);
    if (MeowWords::isEnglish(words))
        rewordMessage(tokens, names, options);
    else if (options.usesChan)
        addChan(tokens, names);
    if (options.speaksLikeChat) return sayAsChat(tokens, kind, options, cuteness, wasShouted);
    if (options.makesSounds && MeowMood::isShy(kind)) stutter(tokens, cuteness);
    std::string spoken;
    for (auto first = tokens.begin(); first != tokens.end();) {
        const auto last = std::find_if(first, tokens.end(), [](const MeowTokens::Token& token) { return token.kind == MeowTokens::Kind::Ending; });
        const std::string ending = last != tokens.end() ? last->text : std::string();
        MeowTokens::List sentence(std::make_move_iterator(first), std::make_move_iterator(last));
        first = last != tokens.end() ? std::next(last) : last;
        const std::string echo = MeowWords::has(ending, '?') ? echoQuestion(sentence, cuteness) : std::string();
        stretchWords(sentence, cuteness);
        if (options.shouts || wasShouted) shoutWords(sentence, cuteness, wasShouted);
        std::string text = MeowTokens::join(sentence);
        if (text.empty()) continue;
        capitalize(text);
        const bool endsFixed = sentence.back().kind == MeowTokens::Kind::Fixed;
        if (!spoken.empty()) spoken += ' ';
        spoken += text + (endsFixed ? std::string() : finishEnding(text, ending, cuteness)) + echo;
    }
    const std::string opener = options.makesSounds && random.chance(cuteness * 0.6f) ? random.pickFresh(mood.openers) : std::string();
    if (!opener.empty() && !startsAlike(opener, spoken)) spoken = opener + ' ' + spoken;
    if (options.makesSounds && random.chance(cuteness * 0.8f)) spoken += ' ' + random.pickFresh(mood.closers);
    return spoken;
}

std::string MeowSpeech::sayAsChat(MeowTokens::List& tokens, MeowMood::Kind mood, const Options& options, float cuteness, bool wasShouted) {
    MeowChat::typeCasually(tokens, wasShouted, random);
    if (options.makesTypos) MeowChat::makeTypos(tokens, cuteness, random);
    if (options.makesSounds) stutter(tokens, MeowMood::isShy(mood) ? cuteness : cuteness * 0.3f);
    return MeowChat::finish(tokens, mood, cuteness, options.makesSounds, random);
}

void MeowSpeech::rewordMessage(MeowTokens::List& tokens, const MeowNames& names, const Options& options) {
    const MeowSlang::Options slang{ options.usesBabyWords && !options.speaksLikeChat, options.cutensCurses };
    if (options.usesChan) addChan(tokens, names);
    MeowSlang::usePhrases(tokens, slang, random);
    if (options.usesThirdPerson) MeowGrammar::talkAsMeow(tokens);
    MeowSlang::useWords(tokens, slang, random);
    if (options.speaksLikeChat && options.usesBabyWords) MeowChat::useWords(tokens, random);
    MeowSlang::fixArticles(tokens);
}

bool MeowSpeech::hasLetters(const std::string& word) { return std::any_of(word.begin(), word.end(), MeowWords::isLetter); }

bool MeowSpeech::isShouted(const MeowTokens::List& tokens) {
    int count = 0;
    for (const MeowTokens::Token& token : tokens) {
        if (token.kind != MeowTokens::Kind::Word || !hasLetters(token.text)) continue;
        if (token.text != MeowWords::uppercase(token.text)) return false;
        count += token.text.size() > 1;
    }
    return count >= FewestShoutedWords;
}

std::string MeowSpeech::takePossessive(std::string& word) {
    if (word.size() < 3 || !MeowWords::lowercase(word).ends_with("'s")) return {};
    std::string ending = word.substr(word.size() - 2);
    word.erase(word.size() - 2);
    return ending;
}

std::string MeowSpeech::nameText(const MeowNames::Match& match, const std::string& ending) {
    return (match.isSelf ? std::string(Self) : match.nickname + std::string(ChanEnding)) + ending;
}

bool MeowSpeech::mergeName(MeowTokens::List& tokens, int first, const MeowNames& names) {
    std::string joined = tokens[first].text;
    bool hasRareWord = !MeowWords::isCommon(MeowTokens::wordAt(tokens, first));
    std::string best;
    int bestLast = first;
    int last = first;
    for (int count = 2; count <= MostNameWords; ++count) {
        last = MeowTokens::neighborWord(tokens, last, 1);
        if (last == MeowTokens::None) break;
        std::string word = tokens[last].text;
        const std::string ending = takePossessive(word);
        joined += word;
        hasRareWord |= !MeowWords::isCommon(MeowWords::lowercase(word));
        const auto match = names.findJoined(joined, hasRareWord);
        if (!match) continue;
        best = nameText(*match, ending);
        bestLast = last;
    }
    if (best.empty()) return false;
    MeowTokens::merge(tokens, first, bestLast, best);
    return true;
}

void MeowSpeech::addChan(MeowTokens::List& tokens, const MeowNames& names) {
    for (int index = 0; index < static_cast<int>(tokens.size()); ++index) {
        if (tokens[index].kind != MeowTokens::Kind::Word || !tokens[index].plain.empty() || mergeName(tokens, index, names)) continue;
        const std::string next = MeowTokens::wordAt(tokens, MeowTokens::neighborWord(tokens, index, 1));
        const std::string markAfter = MeowTokens::markAt(tokens, index + 1);
        const bool hasHonorific = markAfter == "-" && MeowWords::contains(MeowWords::Honorifics, MeowTokens::wordAt(tokens, index + 2));
        if (hasHonorific || MeowWords::contains(MeowWords::Honorifics, next)) continue;
        const bool starts = MeowTokens::startsSentence(tokens, index);
        const MeowNames::Place place{ .previous = MeowTokens::wordAt(tokens, MeowTokens::neighborWord(tokens, index, -1)),
            .next = next,
            .hasAt = MeowTokens::markAt(tokens, index - 1) == "@",
            .startsSentence = starts,
            .isAlone = starts && MeowTokens::endsSentence(tokens, index),
            .isFollowedByComma = markAfter == "," };
        std::string word = tokens[index].text;
        const std::string ending = takePossessive(word);
        if (const auto match = names.find(word, place)) {
            MeowTokens::change(tokens[index], nameText(*match, ending));
            continue;
        }
        const bool ownsNext = word.ends_with('s') && word.size() > ShortestPlural && !next.empty() && !MeowWords::contains(MeowWords::AfterNames, next);
        if (!ownsNext || !ending.empty() || MeowWords::isKnown(MeowWords::lowercase(word))) continue;
        word.pop_back();
        if (const auto match = names.find(word, place)) MeowTokens::change(tokens[index], nameText(*match, "'s"));
    }
}

bool MeowSpeech::canStretch(const std::string& word, bool isLast) {
    if (MeowWords::has(word, ChanEnding) || MeowWords::has(word, '\'') || !MeowWords::has(StretchLetters, word.back())) return false;
    if (word.size() < ShortestStretch) return MeowWords::contains(ShortStretches, word);
    const bool isStretched = word[word.size() - 2] == word.back() && word[word.size() - 3] == word.back();
    return !isStretched && std::none_of(word.begin(), word.end(), MeowWords::isDigit) && (isLast || !MeowWords::contains(MeowWords::NotStretched, word));
}

void MeowSpeech::stretchWords(MeowTokens::List& tokens, float cuteness) {
    for (int index = 0; index < static_cast<int>(tokens.size()); ++index) {
        MeowTokens::Token& token = tokens[index];
        const std::string word = MeowTokens::wordAt(tokens, index);
        const bool isLast = MeowTokens::endsSentence(tokens, index);
        if (token.kind != MeowTokens::Kind::Word || !token.plain.empty() || !canStretch(word, isLast)) continue;
        const float odds = isLast ? 0.75f : MeowWords::contains(SelfWords, word) ? 0.03f : 0.12f;
        if (random.chance(cuteness * odds)) token.text.append(static_cast<size_t>(random.roll(2, isLast ? 5 : 3)), token.text.back());
    }
}

void MeowSpeech::shoutWords(MeowTokens::List& tokens, float cuteness, bool wasShouted) {
    const auto wordCount = std::count_if(tokens.begin(), tokens.end(), [](const MeowTokens::Token& token) { return token.kind == MeowTokens::Kind::Word; });
    const bool shoutsAll = wasShouted || random.chance(cuteness * (wordCount <= 4 ? 0.3f : 0.1f));
    for (MeowTokens::Token& token : tokens) {
        const bool canShout = token.kind == MeowTokens::Kind::Word && !MeowWords::has(token.text, ChanEnding);
        if (canShout && (shoutsAll || (token.text.size() >= ShortestShout && random.chance(cuteness * 0.08f)))) token.text = MeowWords::uppercase(token.text);
    }
}

void MeowSpeech::stutter(MeowTokens::List& tokens, float cuteness) {
    const auto first = std::find_if(tokens.begin(), tokens.end(), [](const MeowTokens::Token& token) { return token.kind == MeowTokens::Kind::Word; });
    if (first == tokens.end() || first->text.size() < ShortestStutter || !MeowWords::isLetter(first->text.front()) || !random.chance(cuteness * 0.5f)) return;
    if (!MeowWords::has(first->text, ChanEnding)) first->text = first->text.substr(0, 1) + '-' + first->text;
}

std::string MeowSpeech::finishEnding(std::string_view text, std::string_view ending, float cuteness) {
    if (cuteness <= 0.0f) return std::string(ending);
    if (MeowWords::has(ending, '?')) return random.chance(cuteness * 0.4f) ? "?!?!" : "?!";
    if (text.ends_with('~')) return MeowWords::has(ending, '!') ? "!!" : "";
    if (ending.size() > 1 && ending.find_first_not_of('.') == std::string_view::npos) return std::string("...") + (random.chance(cuteness * 0.6f) ? " nya~!!" : "");
    if (MeowWords::lowercase(text).ends_with("nya")) return "~!!";
    if (random.chance(cuteness * 0.35f)) return ", nya~!!";
    return random.chance(cuteness * 0.2f) ? "!!!" : "!!";
}

std::string MeowSpeech::echoQuestion(const MeowTokens::List& tokens, float cuteness) {
    const std::vector<std::string> words = MeowTokens::collectWords(tokens);
    if (words.size() < 2 || !random.chance(cuteness * 0.7f)) return {};
    const bool asks = MeowWords::contains(MeowWords::QuestionStarts, words[0]) || MeowWords::contains(MeowWords::AskingBe, words[0]);
    if (asks && (words[1] == "you" || words[1] == "u")) return ' ' + MeowWords::uppercase(words[0]) + " YOUUUU?!";
    return words.size() <= LongestEcho && random.chance(0.4f) ? ' ' + MeowWords::uppercase(MeowTokens::join(tokens)) + "?!?!" : std::string();
}

bool MeowSpeech::startsAlike(std::string_view first, std::string_view second) {
    return MeowWords::lowercase(first.substr(0, SameStart)) == MeowWords::lowercase(second.substr(0, SameStart));
}

void MeowSpeech::capitalize(std::string& text) {
    if (text.front() >= 'a' && text.front() <= 'z') text.front() = MeowWords::uppercase(text.substr(0, 1)).front();
}
