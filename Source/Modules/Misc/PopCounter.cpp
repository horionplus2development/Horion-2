#include "PopCounter.h"

PopCounter::PopCounter() : Module("PopCounter", "Tells you in chat when you or another player pops a totem", Category::Misc) {
    worksOnLatest = true;
    friends = add<ToggleSetting>("Friends", true);
}

void PopCounter::onTotemPop(Actor* actor) {
    const bool isSelf = actor == Client::getLocalPlayer();
    const std::string name = isSelf ? "You" : GameText::plainName(actor->getNameTag());
    const bool isFriend = isSelf || Friends::contains(name);
    if (isFriend && !isSelf && !friends->value) return;
    const int pops = TotemPops::of(actor->getRuntimeId());
    CommandManager::print(std::format("{0}{1}{2} {0}fpopped {0}a{3}{0}f totem{4}", "\xC2\xA7", isFriend ? 'b' : 'c', name, pops, pops > 1 ? "s" : ""));
}
