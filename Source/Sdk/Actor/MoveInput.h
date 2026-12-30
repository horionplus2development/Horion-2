#pragma once

#include "Actor.h"

enum class MoveKey : int { Sneak = 0, Jump = 6, Sprint = 7, Forward = 10, Backward = 11, Left = 12, Right = 13 };

class MoveInput {
public:
    static MoveInput* of(const Actor* actor) { return static_cast<MoveInput*>(actor->query(GameFunctions::tryGetMoveInput)); }

    void hold(MoveKey key, bool held) {
        if (!GameVersion::isLatest()) {
            Memory::field<bool>(this, Offsets::MoveInput::HeldKeys + static_cast<int>(key)) = held;
            return;
        }
        uint32_t& bits = Memory::field<uint32_t>(this, Offsets::MoveInput::LatestHeldBits);
        bits = held ? bits | latestBit(key) : bits & ~latestBit(key);
    }

private:
    static constexpr uint32_t latestBit(MoveKey key) {
        switch (key) {
        case MoveKey::Sneak: return 1u << 0;
        case MoveKey::Jump: return 1u << 7;
        case MoveKey::Sprint: return 1u << 8;
        case MoveKey::Forward: return 1u << 13;
        case MoveKey::Backward: return 1u << 14;
        case MoveKey::Left: return 1u << 15;
        case MoveKey::Right: return 1u << 16;
        }
        return 0;
    }
};
