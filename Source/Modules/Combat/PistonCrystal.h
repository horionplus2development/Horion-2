#pragma once

#include <Modules/Module.h>

class PistonCrystal : public Module {
public:
    PistonCrystal();

    void onDisable() override;
    void onTick(LocalPlayer* player) override;
    void onBreakCrystals(LocalPlayer* player, HeldSlot& held) override;
    void onPlace(LocalPlayer* player, HeldSlot& held) override;
    void onSendPacket(Packet& packet, bool& cancel) override;
    void onInputSent(LocalPlayer* player) override;
    void onReceivePacket(Packet& packet, bool& cancel) override;
    void onFrameEnd(LocalPlayer* player) override;
    void onRenderWorld() override;
    void onRender() override;

    std::vector<BoundingBox> getReservedCells() const;
    bool isHolding(const Vec3& crystal) const;
    bool ownsPiston(const BlockPos& position) const;
    bool ownsCrystal(const Vec3& position) const;
    bool isReserved(const BlockPos& cell) const;

private:
    enum Height { HeadOrAbove, HeadOnly, AboveOnly };
    enum Order { RedstoneFirst, CrystalFirst };
    enum class Stage { Idle, Pushing, Clearing };
    enum class Action { None, Place, Clear, Break };
    static constexpr const char* CrystalName = "end_crystal";
    static constexpr const char* RedstoneName = "redstone_block";
    static constexpr const char* PistonNames[] = { "piston", "sticky_piston" };
    static constexpr std::string_view RubbleNames[] = { "piston", "sticky_piston", "piston_arm_collision", "sticky_piston_arm_collision", "redstone_block",
        "moving_block" };
    static constexpr BlockPos Pushes[] = { { 1, 0, 0 }, { -1, 0, 0 }, { 0, 0, 1 }, { 0, 0, -1 } };
    static constexpr BlockPos FaceDirections[] = { { 0, -1, 0 }, { 0, 1, 0 }, { 0, 0, -1 }, { 0, 0, 1 }, { -1, 0, 0 }, { 1, 0, 0 } };
    static constexpr uint8_t TopFace = 1;
    static constexpr float CrystalSize = 2.0f;
    static constexpr float ClearHeight = 0.9f;
    static constexpr float AttackReach = 4.9f;
    static constexpr float AttackBehind = 0.8f;
    static constexpr float PlaceBehind = 5.9f;
    static constexpr float HighestEyes = 2.0f;
    static constexpr float NearCrystal = 1.6f;
    static constexpr float ClearReach = 4.0f;
    static constexpr float FeetTolerance = 0.2f;
    static constexpr float KeepShare = 0.6f;
    static constexpr float HeadWidth = 0.65f;
    static constexpr float LowestPush = 0.4f;
    static constexpr float HighestPush = 2.3f;
    static constexpr float SelfWeight = 0.25f;
    static constexpr float StraightBonus = 3.0f;
    static constexpr float FacingBonus = 1.5f;
    static constexpr float SmallBonus = 1.0f;
    static constexpr float MissPenalty = 3.0f;
    static constexpr float DistancePenalty = 0.1f;
    static constexpr float FadeSeconds = 0.5f;
    static constexpr int ClearSearch = 2;
    static constexpr int MostClears = 3;
    static constexpr int MostMisses = 2;
    static constexpr int BlockedTicks = 10;
    static constexpr int SearchTicks = 3;
    static constexpr int SpawnTicks = 12;
    static constexpr int LogTicks = 100;
    static constexpr int BreakTicks = 40;
    static constexpr int OwnTicks = 200;

    struct Slots {
        int piston;
        int crystal;
        int redstone;
        int obsidian;
    };

    struct Victim {
        uint64_t runtimeId;
        BoundingBox box;
        Vec3 feet;
        float damageTaken;
    };

    struct Crystal {
        uint64_t runtimeId;
        Vec3 position;
    };

    struct Plan {
        uint64_t targetId;
        BlockPos push;
        BlockPos base;
        BlockPos crystal;
        BlockPos head;
        BlockPos piston;
        BlockPos power;
        std::optional<BlockPos> prop;
        int lift;
        Vec3 pushed;
        float damage;
        float score;
    };

    struct OwnPiston {
        BlockPos position;
        int expiryTick;
    };

    static BlockSource* getRegion();
    static BlockPos move(const BlockPos& from, const BlockPos& direction, int distance = 1);
    static BlockPos sideOf(const BlockPos& push) { return { push.z, 0, push.x }; }
    static Vec3 crystalPosition(const BlockPos& base) { return base.toVec3() + Vec3{ 0.5f, 1.0f, 0.5f }; }
    static BoundingBox crystalBox(const Vec3& position);
    static BoundingBox cellBox(const BlockPos& cell) { return { cell.toVec3(), cell.offset(1, 1, 1).toVec3() }; }
    static bool isNamed(BlockSource* region, const BlockPos& position, std::string_view name);
    static bool isAir(BlockSource* region, const BlockPos& position);
    static bool isBase(BlockSource* region, const BlockPos& position) { return isNamed(region, position, "obsidian") || isNamed(region, position, "bedrock"); }
    static bool isRubble(BlockSource* region, const BlockPos& position);
    static bool isNear(const Vec3& first, const Vec3& second);
    static float damageTo(BlockSource* region, const Victim& victim, const Vec3& explosion);
    static std::vector<BlockPos> powerSpots(const BlockPos& piston, const BlockPos& push, bool allowsAbove);
    static std::optional<BlockPlacer::Support> findSupport(BlockSource* region, const BlockPos& cell, const std::vector<BlockPos>& planned);
    static std::vector<BlockPos> cellsOf(const Plan& plan);

    void reset();
    void forgetPlan();
    void rememberIds(const LocalPlayer* player, const std::vector<Actor*>& actors);
    std::optional<Victim> readVictim(Actor* actor) const;
    void readSurroundings(LocalPlayer* player, const std::vector<Actor*>& actors);
    void chooseTarget(LocalPlayer* player, const std::vector<Actor*>& actors);
    void snapToFloor(BlockSource* region);
    void logMissingSpot(BlockSource* region);
    Slots findSlots(const PlayerInventory& inventory) const;
    const char* findMissing() const;

    float bodyDistance(const Vec3& position) const { return position.distanceTo(self->feet); }
    bool isInFront(const Vec3& look, const Vec3& position, float behind) const;
    bool facesCrystal(const Plan& checked) const;
    bool pushesSideways(const BlockPos& piston) const;
    bool isOccupied(const BlockPos& cell) const;
    bool hasCrystalRoom(BlockSource* region, const BlockPos& base) const;
    bool canPlaceBlock(BlockSource* region, const BlockPos& cell, const Vec3& look, const std::vector<BlockPos>& planned) const;
    bool canPlaceAll(BlockSource* region, const Plan& checked) const;
    float scorePlan(BlockSource* region, const Plan& checked) const;
    void findPistons(BlockSource* region, Plan candidate, std::optional<Plan>& best) const;
    std::optional<Plan> findPlanAt(BlockSource* region, int level) const;
    std::optional<Plan> findPlan(BlockSource* region) const;
    const char* describeStage() const;
    bool isOverHead(const Vec3& position) const;
    bool isUseful(BlockSource* region) const;
    std::optional<std::vector<BlockPos>> findRubble(BlockSource* region) const;
    std::optional<BlockPos> findClearBase(BlockSource* region) const;

    bool isFinished();
    bool isBreakDue() const;
    void chooseAction(BlockSource* region);
    std::vector<Crystal> findOwnCrystals() const;
    bool placeBlock(LocalPlayer* player, BlockSource* region, HeldSlot& held, const BlockPos& cell, int slot, std::vector<BlockPos>& planned) const;
    void placeCrystal(LocalPlayer* player, BlockSource* region, HeldSlot& held, const BlockPos& base) const;
    void placeAll(LocalPlayer* player, BlockSource* region);
    void placeClear(LocalPlayer* player, BlockSource* region);
    void startStage(Stage wanted);
    void breakOwnCrystals(LocalPlayer* player);
    void breakPredicted(LocalPlayer* player);

    SliderSetting* targetRange;
    SliderSetting* placeRange;
    ModeSetting* height;
    ModeSetting* order;
    SliderSetting* delay;
    SliderSetting* breakDelay;
    SliderSetting* idPredict;
    ToggleSetting* secondCrystal;
    ToggleSetting* autoBase;
    ToggleSetting* clearsRubble;
    SliderSetting* minDamage;
    SliderSetting* maxSelfDamage;
    ToggleSetting* renders;
    ColorSetting* color;
    SliderSetting* fill;
    ToggleSetting* showsDamage;

    int currentTick = 0;
    int stageTick = 0;
    int ticksUntilPlace = 0;
    int ticksUntilSearch = 0;
    int blockedTicks = 0;
    int nextLogTick = 0;
    int clears = 0;
    Stage stage = Stage::Idle;
    Action action = Action::None;
    Action armed = Action::None;
    bool sawCrystal = false;
    bool predictsBreak = false;
    uint64_t selfId = 0;
    uint64_t newestId = 0;
    uint64_t predictedId = 0;
    Slots slots{ -1, -1, -1, -1 };
    std::optional<Victim> self;
    std::optional<Victim> target;
    std::optional<Plan> plan;
    std::optional<BlockPos> clearBase;
    std::vector<BoundingBox> bodies;
    std::vector<BoundingBox> items;
    std::vector<Crystal> crystals;
    std::vector<OwnPiston> ownPistons;
    int misses[2]{};
    DamageBoxes crystalBoxes;
    DamageBoxes blockBoxes;
};
