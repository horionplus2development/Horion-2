#pragma once

#include <Modules/Module.h>

class CrystalAura : public Module {
public:
    CrystalAura();

    void onDisable() override;
    void onBreakCrystals(LocalPlayer* player, HeldSlot& held) override;
    void onPlace(LocalPlayer* player, HeldSlot& held) override;
    void onReceivePacket(Packet& packet, bool& cancel) override;
    void onTotemPop(Actor* actor) override;
    void onFrameEnd(LocalPlayer* player) override;
    void onRenderWorld() override;
    void onRender() override;

    static BlockPos findOverlapping(BlockSource* region, const BlockPos& base);
    bool hasBroken(const Actor* actor) const;
    void rush(LocalPlayer* player);

private:
    enum Page { TargetsPage, PlacePage, BreakPage, DamagePage, RenderPage };
    enum TargetMode { AllTargets, ClosestTarget, WeakestTarget };
    enum Switch { NoSwitch, NormalSwitch, SilentSwitch };
    static constexpr const char* CrystalName = "end_crystal";
    static constexpr const char* TotemName = "totem_of_undying";
    static constexpr float CrystalSize = 2.0f;
    static constexpr float ClearHeight = 0.9f;
    static constexpr float CrystalSpread = 0.5f;
    static constexpr float CrystalRise = 1.1f;
    static constexpr float NoLimit = 20.0f;
    static constexpr float FastestMove = 4.0f;
    static constexpr float FeetTolerance = 0.2f;
    static constexpr int PendingTicks = 10;
    static constexpr int OwnTicks = 200;
    static constexpr uint8_t TopFace = 1;
    static constexpr BlockPos Sides[] = { { 1, 0, 0 }, { -1, 0, 0 }, { 0, 0, 1 }, { 0, 0, -1 } };
    static constexpr int ArmorSlotDurability[Actor::ArmorSlots] = { 11, 16, 15, 13 };
    static constexpr std::pair<std::string_view, int> ArmorMaterials[] = { { "netherite", 37 }, { "diamond", 33 }, { "iron", 15 }, { "chainmail", 15 }, { "golden", 7 },
        { "leather", 5 } };

    struct Body {
        BoundingBox box;
        Vec3 feet;
        float damageTaken;
    };

    struct Enemy {
        Body body;
        float distance;
        float placeDamage;
        float breakDamage;
    };

    struct Crystal {
        Actor* actor;
        uint64_t runtimeId;
        Vec3 position;
        bool isBroken;
    };

    struct Candidate {
        BlockPos base;
        float damage;
        float score;
    };

    struct Offset {
        BlockPos position;
        float nearest;
    };

    struct TimedBase {
        BlockPos base;
        int expiryTick;
    };

    struct TimedId {
        uint64_t runtimeId;
        int expiryTick;
    };

    template <typename Type, typename... Arguments> Type* addTo(Page page, Arguments&&... arguments) {
        Type* setting = add<Type>(std::forward<Arguments>(arguments)...);
        showOn(setting, page);
        return setting;
    }

    void showOn(Setting* setting, Page page, const ToggleSetting* parent = nullptr);

    static BlockSource* getRegion();
    static BoundingBox crystalBox(const Vec3& position);
    static Vec3 crystalPosition(const BlockPos& base);
    static BlockPos baseOf(const Vec3& position);
    static float mostDamage(const Body& body, const Vec3& explosion);
    static float damageTo(BlockSource* region, const Body& body, const Vec3& explosion);
    static bool isInReach(BlockSource* region, const Vec3& eyes, const Vec3& position, float distance, float range, float wallRange);
    static bool hasRoom(BlockSource* region, const BlockPos& base);
    static bool isCrystalBase(BlockSource* region, const BlockPos& base);
    static bool isInHole(BlockSource* region, const Vec3& feet);
    static Vec3 predictMove(BlockSource* region, const Actor* actor, const Vec3& feet, float ticks);

    void forgetExpired();
    void forgetSurroundings();
    void readSurroundings(LocalPlayer* player, BlockSource* region);
    void chooseTargets();
    void updateOffsets();
    Body readBody(Actor* actor, const BoundingBox& box) const;
    Enemy readEnemy(BlockSource* region, Actor* actor, const BoundingBox& box, float distance) const;
    bool hasWeakArmor(const Actor* actor) const;
    bool hasRecentPop(uint64_t runtimeId) const;
    bool wasHit(uint64_t runtimeId) const;
    bool isOwn(const BlockPos& base) const;

    bool isSafe(BlockSource* region, const Vec3& explosion) const;
    float enemyDamage(BlockSource* region, const Vec3& explosion, float Enemy::* least) const;
    float breakingDamage(BlockSource* region, const Vec3& eyes, const Crystal& crystal) const;
    void breakCrystals(LocalPlayer* player, HeldSlot& held, BlockSource* region);
    void onCrystalAdded(LocalPlayer* player, BlockSource* region, uint64_t runtimeId, const Vec3& position);
    void onCrystalRemoved(LocalPlayer* player, BlockSource* region, uint64_t runtimeId);

    static bool isRushing();
    int findCrystalSlot(const PlayerInventory& inventory, const HeldSlot& held) const;
    bool fits(const BlockPos& base) const;
    bool canBuildBase(BlockSource* region, const BlockPos& base) const;
    std::vector<Candidate> findCandidates(LocalPlayer* player, BlockSource* region, const std::vector<Enemy>& targets, int wanted, bool buildsBase) const;
    bool placeCrystal(LocalPlayer* player, const Candidate& candidate, const Block* block, int slot);
    void placeAround(LocalPlayer* player, HeldSlot& held, BlockSource* region, const std::vector<Enemy>& targets, int slot, std::vector<BlockPos>& placed);
    void placeCrystals(LocalPlayer* player, HeldSlot& held, BlockSource* region);
    bool placeBase(LocalPlayer* player, HeldSlot& held, BlockSource* region, int crystalSlot);

    ModeSetting* page;

    ModeSetting* targetMode;
    SliderSetting* targetRange;
    SliderSetting* mostTargets;
    SliderSetting* predict;
    ToggleSetting* pausesForEating;
    ToggleSetting* needsTotem;

    ToggleSetting* places;
    SliderSetting* placeRange;
    SliderSetting* placeWallRange;
    SliderSetting* radius;
    SliderSetting* placeDelay;
    SliderSetting* multiplace;
    ToggleSetting* multiTarget;
    ModeSetting* switchMode;
    ToggleSetting* secondCrystal;
    ToggleSetting* instantReplace;
    ToggleSetting* autoBase;
    SliderSetting* baseMinDamage;
    SliderSetting* baseDelay;

    ToggleSetting* breaks;
    SliderSetting* breakRange;
    SliderSetting* breakWallRange;
    SliderSetting* breakDelay;
    SliderSetting* crystalsPerTick;
    SliderSetting* gameModeAttempts;
    SliderSetting* packetAttempts;
    SliderSetting* idPredict;
    ToggleSetting* spawnBreak;
    ToggleSetting* ownOnly;
    SliderSetting* hitCooldown;

    SliderSetting* placeMinDamage;
    SliderSetting* breakMinDamage;
    SliderSetting* maxSelfDamage;
    SliderSetting* selfDamageWeight;
    SliderSetting* maxFriendDamage;
    SliderSetting* holeMinDamage;
    SliderSetting* weakArmor;
    SliderSetting* popFollowUp;
    SliderSetting* finishDamage;
    ToggleSetting* countsEnchants;

    ToggleSetting* renders;
    ColorSetting* color;
    SliderSetting* fill;
    ToggleSetting* showsDamage;
    SliderSetting* fadeTime;

    int currentTick = 0;
    int ticksUntilPlace = 0;
    int ticksUntilBreak = 0;
    int ticksUntilBase = 0;
    bool canPlace = false;
    bool canPlaceBase = false;
    float offsetsRadius = 0.0f;
    std::vector<Offset> offsets;
    std::optional<Body> self;
    std::vector<Enemy> enemies;
    std::vector<Body> friends;
    std::vector<BoundingBox> obstacles;
    std::vector<Crystal> crystals;
    std::vector<TimedBase> pendingBases;
    std::vector<TimedBase> ownBases;
    std::vector<TimedId> recentHits;
    std::vector<TimedId> recentPops;
    DamageBoxes damageBoxes;
};
