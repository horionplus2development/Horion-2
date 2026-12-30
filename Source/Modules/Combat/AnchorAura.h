#pragma once

#include <Modules/Module.h>

class AnchorAura : public Module {
public:
    AnchorAura();

    void onDisable() override;
    void onPlace(LocalPlayer* player, HeldSlot& held) override;
    void onFrameEnd(LocalPlayer* player) override;
    void onRenderWorld() override;
    void onRender() override;

private:
    enum Switch { SilentSwitch, NormalSwitch };
    static constexpr const char* AnchorName = "respawn_anchor";
    static constexpr const char* GlowstoneName = "glowstone";
    static constexpr const char* CrystalName = "end_crystal";
    static constexpr float CrystalSize = 2.0f;
    static constexpr float LeastDamage = 4.0f;
    static constexpr float FadeSeconds = 0.5f;
    static constexpr float FeetTolerance = 0.2f;
    static constexpr int BlocksToHead = 2;
    static constexpr int MostHelpers = 3;
    static constexpr uint8_t TopFace = 1;

    struct Victim {
        BoundingBox box;
        Vec3 feet;
        int armor;
    };

    struct HelperSide {
        BlockPos offset;
        uint8_t face;
    };

    static constexpr HelperSide HelperSides[] = { { { 1, 0, 0 }, 4 }, { { -1, 0, 0 }, 5 }, { { 0, 0, 1 }, 2 }, { { 0, 0, -1 }, 3 } };

    static constexpr Vec3 AnchorSides[] = { { 0.55f, 0.0f, 0.0f }, { -0.55f, 0.0f, 0.0f }, { 0.0f, 0.55f, 0.0f }, { 0.0f, -0.55f, 0.0f }, { 0.0f, 0.0f, 0.55f },
        { 0.0f, 0.0f, -0.55f } };

    struct Placement {
        BlockPos position;
        BlockPlacer::Support support;
        bool isPlaced;
        float damage;
        std::vector<BlockPos> helpers;
    };

    static std::optional<Victim> readVictim(Actor* actor);
    static float mostDamage(const Victim& victim, const Vec3& explosion);
    static float seenPercent(BlockSource* region, const Victim& victim, const Vec3& explosion, bool isAnchor);
    static float damageTo(BlockSource* region, const Victim& victim, const Vec3& explosion, bool isAnchor);
    static std::vector<BoundingBox> findObstacles(const std::vector<Actor*>& actors);
    static bool isBlocked(const std::vector<BoundingBox>& obstacles, const BlockPos& position);
    static int findDetonator(const PlayerInventory& inventory, const HeldSlot& held, int anchorSlot);

    std::vector<Victim> findEnemies(LocalPlayer* player, const std::vector<Actor*>& actors) const;
    std::optional<Placement> findPlacement(LocalPlayer* player, BlockSource* region, bool buildsHelpers) const;
    std::vector<BlockPos> findHelpers(
        BlockSource* region, const Vec3& eyes, const std::vector<BoundingBox>& obstacles, const BlockPos& spot, const HelperSide& side) const;
    std::optional<Placement> supportHeadSpot(BlockSource* region, const Vec3& eyes, const std::vector<BoundingBox>& obstacles, const BlockPos& spot) const;

    SliderSetting* placeRange;
    SliderSetting* radius;
    SliderSetting* delay;
    SliderSetting* selfDamageWeight;
    ModeSetting* switchMode;
    ToggleSetting* renders;
    ColorSetting* color;
    SliderSetting* fill;
    ToggleSetting* showsDamage;

    int ticksUntilPlace = 0;
    DamageBoxes damageBoxes;
};
