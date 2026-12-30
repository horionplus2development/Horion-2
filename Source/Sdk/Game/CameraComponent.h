#pragma once

#include <Math/Vector.h>
#include <Memory/Access.h>
#include <Memory/Offsets.h>

class CameraComponent {
public:
    Quaternion& orientation() { return Memory::field<Quaternion>(this, Offsets::CameraComponent::Orientation); }
    Vec3& position() { return Memory::field<Vec3>(this, Offsets::CameraComponent::Position); }
    Matrix4& effectTransform() { return Memory::field<Matrix4>(this, Offsets::CameraComponent::EffectTransform); }
};
