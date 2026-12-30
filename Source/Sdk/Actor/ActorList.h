#pragma once

#include "Actor.h"
#include <windows.h>
#include <algorithm>
#include <memory>
#include <vector>

class ActorList {
public:
    static std::vector<Actor*> collect(const Actor* actorInWorld);

private:
    static constexpr size_t MostActors = 8192;

    struct FoundActors {
        Actor* actors[MostActors];
        size_t count;
    };

    static void findActors(void* registry, FoundActors& found);
    static void findActorsSafely(void* registry, FoundActors& found);
};
