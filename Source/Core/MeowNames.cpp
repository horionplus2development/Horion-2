#include "MeowNames.h"
#include "MeowWords.h"
#include <algorithm>
#include <utility>

void MeowNames::update(const std::vector<std::string>& playerNames, std::string_view ownName) {
    players.clear();
    for (const std::string& name : playerNames) players.push_back(prepare(name));
    const std::string own = compact(clean(ownName));
    if (std::none_of(players.begin(), players.end(), [&own](const Player& player) { return player.full == own; })) players.push_back(prepare(ownName));
    for (Player& player : players) player.isSelf = player.full == own;
    std::erase_if(players, [](const Player& player) { return player.full.size() < ShortestPart; });
}

std::optional<MeowNames::Match> MeowNames::find(std::string_view typed, const Place& place) const {
    const std::string word = compact(typed);
    if (word.size() < ShortestPart || std::all_of(word.begin(), word.end(), MeowWords::isDigit)) return std::nullopt;
    const Player* best = nullptr;
    int bestScore = NeededScore - 1;
    for (const Player& player : players) {
        const int nameScore = scoreName(word, player);
        if (nameScore == 0) continue;
        const int score = nameScore + scorePlace(typed, word, place, nameScore);
        if (score <= bestScore) continue;
        best = &player;
        bestScore = score;
    }
    return best ? std::optional(Match{ shorten(typed, *best), best->isSelf }) : std::nullopt;
}

std::optional<MeowNames::Match> MeowNames::findJoined(const std::string& joined, bool hasRareWord) const {
    const std::string word = compact(joined);
    const auto isMatch = [&word, hasRareWord](const Player& player) {
        if (player.full == word) return player.hasSpaces || hasRareWord;
        const bool isStart = word.size() > player.nickname.size() && word.starts_with(player.nickname) && player.full.starts_with(word);
        const bool endsWord = std::find(player.wordEnds.begin(), player.wordEnds.end(), word.size()) != player.wordEnds.end();
        return player.hasSpaces && isStart && (hasRareWord || !endsWord);
    };
    const auto found = std::find_if(players.begin(), players.end(), isMatch);
    return found != players.end() ? std::optional(Match{ shorten(joined, *found), found->isSelf }) : std::nullopt;
}

std::string MeowNames::clean(std::string_view name) {
    std::string cleaned;
    int depth = 0;
    for (size_t index = 0; index < name.size(); ++index) {
        if (name.substr(index).starts_with("\xC2\xA7")) {
            index += 2;
            continue;
        }
        const char letter = name[index];
        if (letter == '[' || letter == '(' || letter == '<') ++depth;
        if (depth == 0) cleaned += letter;
        if (depth > 0 && (letter == ']' || letter == ')' || letter == '>')) --depth;
    }
    return compact(cleaned).empty() ? std::string(name) : cleaned;
}

std::string MeowNames::readNumbers(std::string name) {
    for (size_t index = 1; index + 1 < name.size(); ++index) {
        if (MeowWords::isDigit(name[index]) && MeowWords::isLetter(name[index - 1]) && MeowWords::isLetter(name[index + 1]))
            name[index] = MeowWords::undisguise(name[index]);
    }
    return name;
}

bool MeowNames::isTypo(const std::string& word, const std::string& name) {
    if (word.size() < ShortestTypo || name.size() < ShortestTypo || word == name + 's' || word.front() != name.front() || MeowWords::isKnown(word)) return false;
    const auto [wordDifference, nameDifference] = std::mismatch(word.begin(), word.end(), name.begin(), name.end());
    const std::string_view wordRest(wordDifference, word.end());
    const std::string_view nameRest(nameDifference, name.end());
    if (wordRest.empty() || nameRest.empty()) return wordRest.size() + nameRest.size() == 1;
    if (wordRest.substr(1) == nameRest.substr(1) || wordRest.substr(1) == nameRest || wordRest == nameRest.substr(1)) return true;
    const bool isSwapped = wordRest.size() > 1 && nameRest.size() > 1 && wordRest[0] == nameRest[1] && wordRest[1] == nameRest[0];
    return isSwapped && wordRest.substr(2) == nameRest.substr(2);
}

bool MeowNames::isPartOf(const std::string& word, const Player& player) {
    return player.nickname.starts_with(word) || player.full.starts_with(word) || std::find(player.parts.begin(), player.parts.end(), word) != player.parts.end();
}

std::string MeowNames::compact(std::string_view name) {
    std::string joined = MeowWords::lowercase(name);
    std::erase_if(joined, [](char letter) { return static_cast<unsigned char>(letter) < 0x80 && !MeowWords::isLetter(letter) && !MeowWords::isDigit(letter); });
    return joined;
}

std::vector<std::string> MeowNames::splitParts(std::string_view name) {
    std::vector<std::string> parts;
    std::string part;
    for (size_t index = 0; index < name.size(); ++index) {
        const char letter = name[index];
        if (static_cast<unsigned char>(letter) < 0x80 && !MeowWords::isLetter(letter)) {
            addPart(parts, std::exchange(part, {}));
            continue;
        }
        const char previous = part.empty() ? '\0' : name[index - 1];
        const bool isNextLower = index + 1 < name.size() && MeowWords::isLetter(name[index + 1]) && !MeowWords::isUpper(name[index + 1]);
        if (previous != '\0' && MeowWords::isUpper(letter) && (!MeowWords::isUpper(previous) || (isNextLower && part.size() > 1)))
            addPart(parts, std::exchange(part, {}));
        part += letter;
    }
    addPart(parts, std::move(part));
    return parts;
}

void MeowNames::addPart(std::vector<std::string>& parts, std::string part) {
    part = MeowWords::lowercase(part);
    if (part.empty() || MeowWords::contains(Fillers, part)) return;
    const auto startsPart = [&part](std::string_view start) { return part.starts_with(start); };
    const bool isWhole = std::any_of(std::begin(WholeStarts), std::end(WholeStarts), startsPart);
    for (const std::string_view prefix : Prefixes) {
        if (!isWhole && part.starts_with(prefix) && part.size() > prefix.size() + ShortestPart) part.erase(0, prefix.size());
    }
    for (const std::string_view suffix : Suffixes) {
        if (part.ends_with(suffix) && part.size() >= suffix.size() + ShortestPart) part.erase(part.size() - suffix.size());
    }
    const size_t middle = part.find(Middle, ShortestPart);
    if (isWhole || middle == std::string::npos || part.size() < middle + Middle.size() + ShortestPart) {
        parts.push_back(std::move(part));
        return;
    }
    parts.push_back(part.substr(0, middle));
    parts.push_back(part.substr(middle + Middle.size()));
}

MeowNames::Player MeowNames::prepare(std::string_view name) {
    const std::string cleaned = clean(name);
    Player player{ compact(cleaned), {}, splitParts(readNumbers(cleaned)) };
    const size_t start = std::min(cleaned.find_first_not_of(' '), cleaned.size());
    player.hasSpaces = cleaned.find(' ', start) < cleaned.find_last_not_of(' ');
    for (size_t space = cleaned.find(' '); space != std::string::npos; space = cleaned.find(' ', space + 1))
        player.wordEnds.push_back(compact(cleaned.substr(0, space)).size());
    if (player.hasSpaces && !player.parts.empty() && player.parts.front().size() >= ShortestPart && !MeowWords::contains(MeowWords::NotNicknames, player.parts.front())) {
        player.nickname = player.parts.front();
        return player;
    }
    const auto isGoodNickname = [](const std::string& part) {
        return part.size() >= ShortestPart && !MeowWords::isCommon(part) && !MeowWords::contains(MeowWords::NotNicknames, part);
    };
    const auto nickname = std::find_if(player.parts.begin(), player.parts.end(), isGoodNickname);
    if (nickname != player.parts.end()) {
        player.nickname = *nickname;
        return player;
    }
    for (const std::string& part : player.parts) player.nickname += part.size() >= ShortestPart ? part : std::string();
    if (player.nickname.empty()) player.nickname = player.full;
    return player;
}

std::string MeowNames::shorten(std::string_view typed, const Player& player) {
    const size_t start = MeowWords::lowercase(typed).find(player.nickname);
    if (start != std::string::npos) return std::string(typed.substr(start, player.nickname.size()));
    const std::string word = compact(typed);
    const bool isOtherPart = player.hasSpaces && !player.nickname.starts_with(word);
    return word == player.full || isOtherPart || !isPartOf(word, player) ? player.nickname : std::string(typed);
}

int MeowNames::scoreName(const std::string& word, const Player& player) {
    if (word == player.full) return FullScore;
    if (word == player.nickname) return NicknameScore;
    if (MeowWords::contains(MeowWords::NotNicknames, word)) return 0;
    const bool isShortened = player.nickname.starts_with(word) || player.full.starts_with(word);
    if (isShortened && word.size() * 2 >= player.nickname.size()) return word.size() > ShortestPart ? ShortenedScore : TinyScore;
    const bool isLaterPart = word.size() >= ShortestLaterPart && std::find(player.parts.begin(), player.parts.end(), word) != player.parts.end();
    if (!isLaterPart) return isTypo(word, player.nickname) ? TypoScore : 0;
    return player.hasSpaces ? SpacedPartScore : WeakScore;
}

int MeowNames::scorePlace(std::string_view typed, const std::string& word, const Place& place, int nameScore) {
    const bool isFull = nameScore == FullScore;
    const bool isPlainNickname = nameScore == NicknameScore && !MeowWords::contains(MeowWords::NotNicknames, word);
    int score = place.hasAt ? AtScore : 0;
    if (MeowWords::isCommon(word)) score -= isPlainNickname ? CommonNicknamePenalty : CommonPenalty;
    if (MeowWords::contains(MeowWords::NameLike, word)) score -= isFull ? FullNameLikePenalty : NameLikePenalty;
    if (!isFull && MeowWords::contains(MeowWords::Articles, place.previous)) score -= ArticlePenalty;
    const bool isShouted = MeowWords::uppercase(typed) == typed;
    if (!place.startsSentence && !isShouted && MeowWords::isUpper(typed.front())) score += CapitalScore;
    if (MeowWords::contains(MeowWords::Greetings, place.previous))
        score += GreetingScore;
    else if (MeowWords::contains(MeowWords::BeforeNames, place.previous))
        score += BeforeScore;
    if (place.isAlone || place.isFollowedByComma || MeowWords::contains(MeowWords::AfterNames, place.next)) score += AfterScore;
    return score;
}
