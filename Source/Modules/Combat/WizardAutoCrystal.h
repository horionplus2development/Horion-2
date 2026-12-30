#pragma once

#include <Modules/Module.h>

class WizardAutoCrystal : public Module {
public:
    WizardAutoCrystal();

    void onDisable() override;
    void onPlace(LocalPlayer* player, HeldSlot& held) override;
    void onFrameEnd(LocalPlayer* player) override;
    void onRenderWorld() override;

private:
    using Clock = std::chrono::steady_clock;
    enum Page { PlacePage, BreakPage, IdPredictPage, SwitchPage, RenderPage, FacePlacePage, TargetPage, DamagePage, MiscPage };
    enum Switch { NoSwitch, NormalSwitch, SpoofSwitch };
    enum Draw { Outline, Filled, Both };
    enum Priority { DistancePriority, MinHealthPriority };
    static constexpr const char* CrystalName = "end_crystal";
    static constexpr std::string_view FormattingSign = "\xC2\xA7";
    static constexpr std::string_view IllegalLetters = "?;:-[]+=._{}@!#$^%)*&(<>,";
    static constexpr std::string_view ThrownItems[] = { "ender_pearl", "ender_eye", "snowball", "egg", "splash_potion", "lingering_potion", "experience_bottle" };
    static constexpr float EyeHeight = 1.6f;
    static constexpr float PlaceRange = 8.0f;
    static constexpr float BreakRange = 6.0f;
    static constexpr float BreakMinDamage = 1.5f;
    static constexpr float BodyMargin = 0.1f;
    static constexpr float ArmorReduction = 0.035f;
    static constexpr float ProtectionPerPiece = 5.0f;
    static constexpr float ProtectionShare = 0.75f;
    static constexpr int SearchRadius = 8;
    static constexpr int SearchHeight = 3;
    static constexpr int LastFace = 5;
    static constexpr float MiningPause = 0.3f;
    static constexpr float PausePerTick = 0.1f;
    static constexpr float FillOpacity = 0.5f;
    static constexpr float LeastOpacity = 0.005f;
    static constexpr float FadeSpeed = 5.0f;
    static constexpr int RainbowMilliseconds = 3000;

    struct Victim {
        Vec3 feet;
        BoundingBox box;
        float damageTaken;
    };

    struct Placement {
        BlockPos base;
        float damage;
    };

    struct FadingBox {
        BlockPos base;
        float opacity;
    };

    template <typename Type, typename... Arguments> Type* addTo(Page wantedPage, Arguments&&... arguments) {
        Type* setting = add<Type>(std::forward<Arguments>(arguments)...);
        setting->showWhen([this, wantedPage] { return page->selected == wantedPage; });
        return setting;
    }

    static Vec3 feetOf(const Actor* actor);
    static std::optional<Victim> readVictim(Actor* actor);
    static float damageTo(BlockSource* region, const Victim& victim, const Vec3& explosion);
    static int shownHealth(const Actor* actor);
    static bool hasLegalName(const Actor* actor);
    static bool isUsingHeldItem(const PlayerInventory* inventory);
    static bool isCrystalBase(BlockSource* region, const BlockPos& base);
    static Color rainbow(float opacity);

    bool isMining(GameMode* gameMode);
    Actor* chooseTarget(LocalPlayer* player, const std::vector<Actor*>& actors) const;
    void findPlacements(BlockSource* region, const std::vector<Actor*>& actors, const Victim& self, const Victim& target);
    Actor* findCrystal(BlockSource* region, const std::vector<Actor*>& actors, const Victim& self, const Victim& target);
    bool canFacePlace(const Actor* target) const;
    void placeCrystals(GameMode* gameMode, const PlayerInventory* inventory, const Actor* target);
    void breakCrystal(GameMode* gameMode, Actor* crystal);
    void breakPredicted(LocalPlayer* player);
    void drawBox(const BlockPos& base, float opacity) const;

    ModeSetting* page;
    ToggleSetting* autoPlace;
    SliderSetting* multiPlace;
    SliderSetting* placeDelay;
    ToggleSetting* autoBreak;
    SliderSetting* breakDelay;
    ToggleSetting* idPredict;
    SliderSetting* packets;
    SliderSetting* sendDelay;
    ModeSetting* switchMode;
    ModeSetting* drawMode;
    SliderSetting* height;
    ToggleSetting* facePlace;
    SliderSetting* facePlaceMinHealth;
    SliderSetting* facePlaceMaxHealth;
    SliderSetting* range;
    ToggleSetting* multiTarget;
    ModeSetting* priority;
    SliderSetting* minDamage;
    SliderSetting* maxDamage;
    SliderSetting* stopHealth;
    ToggleSetting* stopWhenMining;
    ToggleSetting* stopWhenEating;
    ToggleSetting* stopWhenShield;

    int placeTicks = 0;
    int breakTicks = 0;
    int sendTicks = 0;
    float miningPause = 0.0f;
    uint64_t highestId = 0;
    std::vector<Placement> placements;
    std::optional<BlockPos> shownBase;
    std::vector<FadingBox> fadingBoxes;
    Clock::time_point lastFrame = Clock::now();
    std::mt19937 random{ std::random_device{}() };
};
