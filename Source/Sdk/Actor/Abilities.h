#pragma once

#include "Actor.h"

enum class Ability : int { Flying = 9, MayFly = 10, NoClip = 17 };

class Abilities {
public:
    static Abilities* of(const Actor* actor) { return static_cast<Abilities*>(actor->query(GameFunctions::tryGetAbilities)); }

    bool has(Ability ability);
    void set(Ability ability, bool value);
    bool grant(Ability ability);

private:
    enum class EntryType : uint8_t { Unset = 1, Toggle = 2 };

    static EntryType& typeOf(void* entry);
    static bool& valueOf(void* entry);

    void* entry(Ability ability, int layer);
    void* activeEntry(Ability ability);
};
