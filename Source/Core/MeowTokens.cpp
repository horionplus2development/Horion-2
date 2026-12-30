#include "MeowTokens.h"
#include "MeowWords.h"
#include <algorithm>
#include <iterator>
#include <utility>

bool MeowTokens::isEndingMark(char letter) { return letter == '.' || letter == '!' || letter == '?'; }

bool MeowTokens::isWordLetter(std::string_view text, size_t index) {
    const char letter = text[index];
    if (MeowWords::isLetter(letter) || MeowWords::isDigit(letter) || letter == '_' || static_cast<unsigned char>(letter) >= 0x80) return true;
    return letter == '\'' && index > 0 && index + 1 < text.size() && MeowWords::isLetter(text[index - 1]) && MeowWords::isLetter(text[index + 1]);
}

bool MeowTokens::isLink(std::string_view chunk) {
    if (MeowWords::has(chunk, "://") || chunk.starts_with("www.")) return true;
    for (size_t index = 1; index + 1 < chunk.size(); ++index) {
        if (chunk[index] == '.' && !isEndingMark(chunk[index - 1]) && !isEndingMark(chunk[index + 1])) return true;
    }
    return false;
}

MeowTokens::List MeowTokens::split(std::string_view message) {
    List tokens;
    while (!message.empty()) {
        const size_t gap = std::min(message.find_first_not_of(' '), message.size());
        if (gap > 0) tokens.push_back({ Kind::Gap, " " });
        message.remove_prefix(gap);
        const size_t length = std::min(message.find(' '), message.size());
        splitChunk(message.substr(0, length), tokens);
        message.remove_prefix(length);
    }
    fixQuotes(tokens);
    return tokens;
}

void MeowTokens::splitChunk(std::string_view chunk, List& tokens) {
    if (chunk.empty()) return;
    const std::string_view emoticon = MeowWords::findEmoticon(chunk);
    if (!emoticon.empty() || isLink(chunk)) {
        tokens.push_back({ Kind::Fixed, std::string(emoticon.empty() ? chunk : emoticon) });
        return;
    }
    const size_t coreLength = chunk.find_last_not_of(".!?,") + 1;
    if (std::string plain = MeowWords::uncensor(chunk.substr(0, coreLength)); !plain.empty()) {
        tokens.push_back({ Kind::Word, std::string(chunk.substr(0, coreLength)), std::move(plain) });
        chunk.remove_prefix(coreLength);
    }
    for (size_t index = 0; index < chunk.size();) {
        const size_t start = index;
        if (isWordLetter(chunk, index)) {
            while (index < chunk.size() && isWordLetter(chunk, index)) ++index;
            tokens.push_back({ Kind::Word, std::string(chunk.substr(start, index - start)) });
        } else if (isEndingMark(chunk[index])) {
            while (index < chunk.size() && isEndingMark(chunk[index])) ++index;
            tokens.push_back({ index == chunk.size() ? Kind::Ending : Kind::Mark, std::string(chunk.substr(start, index - start)) });
        } else {
            tokens.push_back({ Kind::Mark, std::string(1, chunk[index++]) });
        }
    }
}

void MeowTokens::fixQuotes(List& tokens) {
    const auto isQuote = [](const Token& token) { return token.kind == Kind::Mark && token.text.front() == Quote; };
    auto remaining = std::count_if(tokens.begin(), tokens.end(), isQuote);
    bool isInside = false;
    for (Token& token : tokens) {
        if (isQuote(token)) {
            isInside = !isInside && --remaining > 0;
            continue;
        }
        if (isInside && token.kind != Kind::Gap) token.kind = Kind::Fixed;
    }
}

bool MeowTokens::looksLikeQuestion(const std::vector<std::string>& words) {
    if (words.empty()) return false;
    const std::string second = words.size() > 1 ? words[1] : std::string();
    const bool startsAsking = MeowWords::contains(MeowWords::QuestionStarts, words[0]) || MeowWords::contains(MeowWords::AskingBe, words[0]);
    const std::string_view subjects = MeowWords::contains(MeowWords::OrderWords, words[0]) ? MeowWords::Persons : MeowWords::QuestionSubjects;
    if (startsAsking && MeowWords::contains(subjects, second)) return true;
    if (words.size() > 2 && MeowWords::contains(MeowWords::AskingBe, words[0]) && !MeowWords::isCommon(second)) return true;
    if (!MeowWords::contains(MeowWords::QuestionWords, words[0])) return false;
    if (second.empty() || words[0] == "why" || words[0].ends_with('s') || (words[0].starts_with('w') && words[0].size() == 3 && words[0] != "who")) return true;
    return MeowWords::contains(MeowWords::QuestionStarts, second) || MeowWords::contains(MeowWords::AskingBe, second);
}

void MeowTokens::markQuestions(List& tokens) {
    std::vector<std::string> words;
    for (Token& token : tokens) {
        if (token.kind == Kind::Word) words.push_back(MeowWords::normalize(token.plain.empty() ? MeowWords::lowercase(token.text) : token.plain));
        if (token.kind != Kind::Ending) continue;
        if (looksLikeQuestion(words) && token.text.find_first_not_of('.') == std::string::npos) token.text = "?";
        words.clear();
    }
    if (looksLikeQuestion(words) && tokens.back().kind != Kind::Fixed) tokens.push_back({ Kind::Ending, "?" });
}

int MeowTokens::neighborWord(const List& tokens, int index, int step) {
    for (int other = index + step; other >= 0 && other < static_cast<int>(tokens.size()); other += step) {
        if (tokens[other].kind == Kind::Word) return other;
        if (tokens[other].kind != Kind::Gap) return None;
    }
    return None;
}

std::string MeowTokens::wordAt(const List& tokens, int index) {
    if (index < 0 || index >= static_cast<int>(tokens.size())) return {};
    return tokens[index].plain.empty() ? MeowWords::lowercase(tokens[index].text) : tokens[index].plain;
}

std::string MeowTokens::lastWordAt(const List& tokens, int index) {
    const std::string words = wordAt(tokens, index);
    return MeowWords::normalize(std::string_view(words).substr(words.rfind(' ') + 1));
}

std::string MeowTokens::markAt(const List& tokens, int index) {
    const bool isMark = index >= 0 && index < static_cast<int>(tokens.size()) && tokens[index].kind == Kind::Mark;
    return isMark ? tokens[index].text : std::string();
}

bool MeowTokens::startsSentence(const List& tokens, int index) {
    for (int other = index - 1; other >= 0 && tokens[other].kind != Kind::Ending; --other) {
        if (tokens[other].kind == Kind::Word || tokens[other].kind == Kind::Fixed) return false;
    }
    return true;
}

bool MeowTokens::endsSentence(const List& tokens, int index) {
    for (int other = index + 1; other < static_cast<int>(tokens.size()) && tokens[other].kind != Kind::Ending; ++other) {
        if (tokens[other].kind == Kind::Word || tokens[other].kind == Kind::Fixed) return false;
    }
    return true;
}

bool MeowTokens::isQuestion(const List& tokens, int index) {
    const auto ending = std::find_if(tokens.begin() + index, tokens.end(), [](const Token& token) { return token.kind == Kind::Ending; });
    return ending != tokens.end() && MeowWords::has(ending->text, '?');
}

std::string MeowTokens::join(const List& tokens) {
    std::string text;
    for (const Token& token : tokens) text += token.text;
    const size_t start = text.find_first_not_of(' ');
    return start == std::string::npos ? std::string() : text.substr(start, text.find_last_not_of(' ') - start + 1);
}

std::vector<std::string> MeowTokens::collectWords(const List& tokens) {
    std::vector<std::string> words;
    for (int index = 0; index < static_cast<int>(tokens.size()); ++index) {
        if (tokens[index].kind == Kind::Word) words.push_back(MeowWords::normalize(wordAt(tokens, index)));
    }
    return words;
}

void MeowTokens::change(Token& token, std::string text) {
    rewrite(token, std::move(text));
    token.isDone = true;
}

void MeowTokens::rewrite(Token& token, std::string text) {
    token.text = std::move(text);
    token.plain.clear();
}

void MeowTokens::merge(List& tokens, int first, int last, std::string text) {
    change(tokens[first], std::move(text));
    tokens.erase(tokens.begin() + first + 1, tokens.begin() + last + 1);
}
