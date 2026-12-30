#include "ActorList.h"

void ActorList::findActors(void* registry, FoundActors& found) {
    const void* storage = GameFunctions::assureActorOwners(registry, GameFunctions::actorOwnerId);
    if (!storage) return;
    const auto* entities = Memory::field<const uint32_t*>(storage, Offsets::EntityStorage::EntitiesBegin);
    const auto* entitiesEnd = Memory::field<const uint32_t*>(storage, Offsets::EntityStorage::EntitiesEnd);
    const auto* pages = Memory::field<Actor* const* const*>(storage, Offsets::EntityStorage::PagesBegin);
    const auto* pagesEnd = Memory::field<Actor* const* const*>(storage, Offsets::EntityStorage::PagesEnd);
    if (!entities || !pages || entitiesEnd < entities || pagesEnd < pages) return;
    const size_t pageCount = static_cast<size_t>(pagesEnd - pages);
    const size_t count = std::min({ static_cast<size_t>(entitiesEnd - entities), pageCount * Offsets::EntityStorage::PageSize, MostActors });
    for (size_t index = 0; index < count; ++index) {
        const uint32_t entity = entities[index];
        if ((entity & Offsets::EntityStorage::EntityIndexMask) == Offsets::EntityStorage::EntityIndexMask) continue;
        Actor* const* page = pages[index / Offsets::EntityStorage::PageSize];
        Actor* actor = page ? page[index % Offsets::EntityStorage::PageSize] : nullptr;
        if (actor && GameFunctions::tryGetActorType(registry, &entity)) found.actors[found.count++] = actor;
    }
}

void ActorList::findActorsSafely(void* registry, FoundActors& found) {
    found.count = 0;
    __try {
        findActors(registry, found);
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

std::vector<Actor*> ActorList::collect(const Actor* actorInWorld) {
    void* registry = actorInWorld ? actorInWorld->getRegistry() : nullptr;
    if (!registry || !GameFunctions::assureActorOwners || !GameFunctions::tryGetActorType) return {};
    const auto found = std::make_unique_for_overwrite<FoundActors>();
    findActorsSafely(registry, *found);
    return std::vector<Actor*>(found->actors, found->actors + found->count);
}
