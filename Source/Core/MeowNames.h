#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <vector>

class MeowNames {
public:
    struct Place {
        std::string previous;
        std::string next;
        bool hasAt = false;
        bool startsSentence = false;
        bool isAlone = false;
        bool isFollowedByComma = false;
    };

    struct Match {
        std::string nickname;
        bool isSelf = false;
    };

    void update(const std::vector<std::string>& playerNames, std::string_view ownName);
    std::optional<Match> find(std::string_view word, const Place& place) const;
    std::optional<Match> findJoined(const std::string& joined, bool hasRareWord) const;

private:
    struct Player {
        std::string full;
        std::string nickname;
        std::vector<std::string> parts;
        std::vector<size_t> wordEnds;
        bool hasSpaces = false;
        bool isSelf = false;
    };

    static constexpr int NeededScore = 50;
    static constexpr int FullScore = 100;
    static constexpr int NicknameScore = 60;
    static constexpr int ShortenedScore = 40;
    static constexpr int TinyScore = 35;
    static constexpr int WeakScore = 25;
    static constexpr int TypoScore = 50;
    static constexpr int SpacedPartScore = 50;
    static constexpr int AtScore = 100;
    static constexpr int CapitalScore = 20;
    static constexpr int BeforeScore = 25;
    static constexpr int GreetingScore = 40;
    static constexpr int AfterScore = 15;
    static constexpr int CommonPenalty = 80;
    static constexpr int CommonNicknamePenalty = 50;
    static constexpr int NameLikePenalty = 30;
    static constexpr int FullNameLikePenalty = 70;
    static constexpr int ArticlePenalty = 60;
    static constexpr size_t ShortestPart = 3;
    static constexpr size_t ShortestLaterPart = 4;
    static constexpr size_t ShortestTypo = 5;
    static constexpr std::string_view Middle = "the";
    static constexpr std::string_view Fillers =
        " the xx xxx itz its im iam mr mrs ms not yt ttv tv pvp mc btw official real of and is xd gaming gamer playz plays live hd pro ";
    static constexpr std::string_view Prefixes[] = { "itz", "its", "the", "xx", "mr" };
    static constexpr std::string_view Suffixes[] = { "official", "gaming", "gamer", "playz", "plays", "craft", "pvp", "ttv", "xx", "yt", "mc" };
    static constexpr std::string_view WholeStarts[] = { "theo", "thea", "ther", "matthew", "heather", "catherine", "katherine" };

    static std::string clean(std::string_view name);
    static std::string readNumbers(std::string name);
    static bool isTypo(const std::string& word, const std::string& name);
    static bool isPartOf(const std::string& word, const Player& player);
    static std::string compact(std::string_view name);
    static std::vector<std::string> splitParts(std::string_view name);
    static void addPart(std::vector<std::string>& parts, std::string part);
    static Player prepare(std::string_view name);
    static std::string shorten(std::string_view typed, const Player& player);
    static int scoreName(const std::string& word, const Player& player);
    static int scorePlace(std::string_view typed, const std::string& word, const Place& place, int nameScore);

    std::vector<Player> players;
};
