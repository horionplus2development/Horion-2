#include "EntityView.h"
#include <Actor/ActorList.h>
#include <Actor/LocalPlayer.h>
#include <Core/Friends.h>
#include <Game/GameText.h>

bool EntityView::readEntity(Actor* actor, bool includesMobs, EntityReading& reading) {
    reading.isPlayer = actor->isPlayer();
    if (!reading.isPlayer && !(includesMobs && actor->isMob())) return false;
    const std::optional<BoundingBox> box = actor->getBoundingBox();
    if (!box || !actor->isAlive()) return false;
    reading.center = box->center() + actor->getRenderPosition() - actor->getPosition();
    reading.size = box->size();
    const std::string_view nameTag = reading.isPlayer ? actor->getNameTag() : std::string_view();
    reading.nameLength = std::min(nameTag.size(), LongestNameTag);
    std::memcpy(reading.nameTag, nameTag.data(), reading.nameLength);
    return reading.center.isFinite() && reading.size.isFinite() && reading.size.length() < LargestSize;
}

bool EntityView::readEntitySafely(Actor* actor, bool includesMobs, EntityReading& reading) {
    __try {
        return readEntity(actor, includesMobs, reading);
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

std::vector<EntityView> EntityView::collect(const LocalPlayer* player, bool includesMobs) {
    std::vector<EntityView> views;
    for (Actor* actor : ActorList::collect(player)) {
        EntityReading reading;
        if (actor == player || !readEntitySafely(actor, includesMobs, reading)) continue;
        std::string name = GameText::plainName(std::string_view(reading.nameTag, reading.nameLength));
        const bool isFriend = reading.isPlayer && Friends::contains(name);
        views.push_back({ reading.center, reading.size, std::move(name), reading.isPlayer, isFriend });
    }
    return views;
}
