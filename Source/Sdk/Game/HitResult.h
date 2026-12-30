#pragma once

#include <Math/Vector.h>
#include <Memory/Access.h>
#include <Memory/Offsets.h>

enum class HitType : int { Block = 0, Entity = 1, EntityOutOfRange = 2, Nothing = 3 };

class HitResult {
public:
    bool isBlock() const { return Memory::field<HitType>(this, Offsets::HitResult::Type) == HitType::Block; }
    bool holdsEntity() const { return Memory::field<const void*>(this, Offsets::HitResult::Entity) != nullptr; }
    Vec3 getPosition() const { return Memory::field<Vec3>(this, Offsets::HitResult::Position); }
    void discard() { Memory::field<HitType>(this, Offsets::HitResult::Type) = HitType::Nothing; }
};
