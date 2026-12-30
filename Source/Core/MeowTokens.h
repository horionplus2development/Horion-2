#pragma once

#include <string>
#include <string_view>
#include <vector>

class MeowTokens {
public:
    enum class Kind { Word, Gap, Mark, Ending, Fixed };

    struct Token {
        Kind kind;
        std::string text;
        std::string plain;
        bool isDone = false;
    };

    using List = std::vector<Token>;

    static constexpr int None = -1;

    static List split(std::string_view message);
    static void markQuestions(List& tokens);
    static int neighborWord(const List& tokens, int index, int step);
    static std::string wordAt(const List& tokens, int index);
    static std::string lastWordAt(const List& tokens, int index);
    static std::string markAt(const List& tokens, int index);
    static bool startsSentence(const List& tokens, int index);
    static bool endsSentence(const List& tokens, int index);
    static bool isQuestion(const List& tokens, int index);
    static std::string join(const List& tokens);
    static std::vector<std::string> collectWords(const List& tokens);
    static void change(Token& token, std::string text);
    static void rewrite(Token& token, std::string text);
    static void merge(List& tokens, int first, int last, std::string text);

private:
    static constexpr char Quote = '"';

    static bool isEndingMark(char letter);
    static bool isWordLetter(std::string_view text, size_t index);
    static bool isLink(std::string_view chunk);
    static bool looksLikeQuestion(const std::vector<std::string>& words);
    static void splitChunk(std::string_view chunk, List& tokens);
    static void fixQuotes(List& tokens);
};
