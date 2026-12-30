#include "Meow.h"

Meow::Meow() : Module("Meow", "Makes your chat messages sound like Meowbahh, nya~", Category::Misc) {
    worksOnLatest = true;
    style = add<ModeSetting>("Style", std::vector<std::string>{ "Chat", "Video" }, Chat);
    cuteness = add<SliderSetting>("Cuteness", 70.0f, 0.0f, 100.0f, 5.0f);
    thirdPerson = add<ToggleSetting>("Third Person", true);
    chan = add<ToggleSetting>("Name-chan", true);
    babyWords = add<ToggleSetting>("Baby Words", true);
    cuteCurses = add<ToggleSetting>("Cute Curses", true);
    shouting = add<ToggleSetting>("Shouting", true);
    typos = add<ToggleSetting>("Typos", true);
    sounds = add<ToggleSetting>("Sounds", true);
    shouting->showWhen([this] { return style->selected == Video; });
    typos->showWhen([this] { return style->selected == Chat; });
}

bool Meow::canSpeak(std::string_view message) {
    if (message.empty() || message.front() == '/') return false;
    if (message.size() > 1 && MeowWords::has(CommandPrefixes, message.front()) && MeowWords::isLetter(message[1])) return false;
    return !MeowWords::contains(MeowWords::LoginWords, MeowWords::lowercase(message.substr(0, message.find(' '))));
}

std::string Meow::speak(std::string_view message, size_t reservedLength) {
    const LocalPlayer* player = Client::getLocalPlayer();
    Level* level = player ? player->getLevel() : nullptr;
    const PlayerList* players = level ? level->getPlayerList() : nullptr;
    names.update(players ? players->getNames() : std::vector<std::string>(), player ? player->getUsername() : std::string_view());
    const MeowSpeech::Options options{ .cuteness = cuteness->value / cuteness->maximum,
        .speaksLikeChat = style->selected == Chat,
        .makesTypos = typos->value,
        .usesThirdPerson = thirdPerson->value,
        .usesChan = chan->value,
        .usesBabyWords = babyWords->value,
        .cutensCurses = cuteCurses->value,
        .shouts = shouting->value,
        .makesSounds = sounds->value,
        .longestMessage = LongestMessage - reservedLength };
    return speech.speak(message, names, options);
}
