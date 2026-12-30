#include "GameText.h"

std::string GameText::plainName(std::string_view nameTag) {
    std::string name;
    for (size_t index = 0; index < nameTag.size() && nameTag[index] != '\n'; ++index) {
        if (nameTag.substr(index).starts_with(FormattingSign))
            index += FormattingSign.size();
        else
            name += nameTag[index];
    }
    return name;
}

std::string GameText::itemTitle(std::string_view itemName) {
    std::string title;
    bool startsWord = true;
    for (const char letter : itemName) {
        const bool isSpace = letter == '_';
        title += isSpace ? ' ' : startsWord ? static_cast<char>(std::toupper(static_cast<unsigned char>(letter))) : letter;
        startsWord = isSpace;
    }
    return title;
}
