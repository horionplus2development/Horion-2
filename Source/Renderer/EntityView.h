#pragma once

#include <Actor/Actor.h>
#include <Math/Vector.h>
#include <windows.h>
#include <algorithm>
#include <cstring>
#include <string>
#include <vector>

class LocalPlayer;

struct EntityView {
    Vec3 center;
    Vec3 size;
    std::string name;
    bool isPlayer = false;
    bool isFriend = false;

    static std::vector<EntityView> collect(const LocalPlayer* player, bool includesMobs);

private:
    static constexpr size_t LongestNameTag = 128;
    static constexpr float LargestSize = 64.0f;

    struct EntityReading {
        Vec3 center;
        Vec3 size;
        char nameTag[LongestNameTag];
        size_t nameLength;
        bool isPlayer;
    };

    static bool readEntity(Actor* actor, bool includesMobs, EntityReading& reading);
    static bool readEntitySafely(Actor* actor, bool includesMobs, EntityReading& reading);
};
