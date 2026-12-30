#pragma once

#include "Vector.h"
#include <algorithm>

class DamageMath {
public:
    static constexpr float CrystalReach = 12.0f;
    static constexpr float AnchorReach = 10.0f;

    static float fromCrystal(const Vec3& feet, const Vec3& explosion, float exposure) { return fromExplosion(feet, explosion, exposure, CrystalReach); }
    static float fromAnchor(const Vec3& feet, const Vec3& explosion, float exposure) { return fromExplosion(feet, explosion, exposure, AnchorReach); }

    static float fromExplosion(const Vec3& feet, const Vec3& explosion, float exposure, float reach) {
        const float distance = feet.distanceTo(explosion) / reach;
        if (distance > 1.0f) return 0.0f;
        const float impact = (1.0f - distance) * exposure;
        return (impact * impact + impact) * ImpactScale * reach + 1.0f;
    }

    static float afterProtection(float damage, int protection) {
        return damage * (1.0f - static_cast<float>(std::clamp(protection, 0, MostProtection)) * ArmorReduction);
    }
    static float afterArmor(float damage, int armor) { return damage * (1.0f - static_cast<float>(std::clamp(armor, 0, MostArmor)) * ArmorReduction); }

private:
    static constexpr float ImpactScale = 3.5f;
    static constexpr float ArmorReduction = 0.04f;
    static constexpr int MostArmor = 20;
    static constexpr int MostProtection = 20;
};
