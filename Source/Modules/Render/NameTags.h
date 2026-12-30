#pragma once

#include <Modules/Module.h>

class NameTags : public Module {
public:
    NameTags();

    bool drawsInterface() const override { return armor->value; }

    void onDisable() override;
    void onFrameEnd(LocalPlayer* player) override;
    void onRender() override;
    void onRenderInterface(void* interfaceContext) override;
    bool drawsItems() const override { return armor->value; }
    void onRenderItems(void* interfaceContext) override { onRenderInterface(interfaceContext); }

private:
    static constexpr size_t LongestText = 64;
    static constexpr size_t MostItems = 256;
    static constexpr float FarthestTag = 512.0f;
    static constexpr const char* OwnName = "You";
    static constexpr float LineHeight = 9.0f;
    static constexpr float HalfScale = 0.5f;
    static constexpr float StandingOffset = 0.7f;
    static constexpr float SneakingOffset = 0.5f;
    static constexpr float TagLift = 1.4f;
    static constexpr float CloseDistance = 8.0f;
    static constexpr float ClosestDepth = 1.0f;
    static constexpr float BaseScaling = 0.0018f;
    static constexpr float ScaleDivisor = 1000.0f;
    static constexpr float ItemStep = 16.0f;
    static constexpr float ItemPixels = 16.0f;
    static constexpr float ArmorRowOffset = -26.0f;
    static constexpr float PlainRowOffset = -27.0f;
    static constexpr float ArmorRowHeight = 32.0f;
    static constexpr float OutlineUnits = 0.6f;
    static constexpr float TicksPerSecond = 20.0f;
    static constexpr float KilometersPerHour = 3.6f;
    static constexpr float GreenHue = 1.0f / 3.0f;
    static constexpr ImU32 BoxFill = IM_COL32(0, 4, 0, 85);
    static constexpr ImU32 BoxOutline = IM_COL32(0, 0, 0, 51);
    static constexpr ImU32 White = IM_COL32(255, 255, 255, 255);
    static constexpr ImU32 Gray = IM_COL32(170, 170, 170, 255);
    static constexpr ImU32 PopColor = IM_COL32(255, 0, 0, 255);
    static constexpr ImU32 FriendColor = IM_COL32(102, 255, 255, 255);
    static constexpr ImU32 BurrowColor = IM_COL32(103, 0, 103, 255);
    static constexpr ImU32 InvisibleColor = IM_COL32(255, 37, 0, 255);
    static constexpr ImU32 SneakColor = IM_COL32(255, 153, 0, 255);

    struct TextReading {
        char text[LongestText];
        size_t length;

        std::string_view view() const { return { text, length }; }

        void copy(std::string_view source) {
            length = std::min(source.size(), LongestText);
            std::memcpy(text, source.data(), length);
        }
    };

    struct ItemReading {
        TextReading name;
        int maxDamage;
        int damage;
    };

    struct PlayerReading {
        Vec3 eyes;
        Vec3 velocity;
        uint64_t runtimeId;
        bool sneaking;
        bool invisible;
        bool burrowed;
        TextReading nameTag;
        ItemReading items[6];
    };

    static void readItem(const ItemStack* stack, ItemReading& reading);
    static bool isBurrowed(BlockSource* region, const Vec3& eyes);
    static bool readPlayer(Actor* actor, BlockSource* region, PlayerReading& reading);
    static bool readPlayerSafely(Actor* actor, BlockSource* region, PlayerReading& reading);

    static constexpr size_t SlotCount = 6;
    static constexpr size_t MainHand = 0;

    struct Segment {
        std::string text;
        ImU32 color;
    };

    struct Equipment {
        std::string name;
        bool hasDurability = false;
        int durabilityPercent = 100;
    };

    struct Tag {
        std::vector<Segment> name;
        std::array<Equipment, SlotCount> equipment;
        ImVec2 anchor;
        ImVec2 screenSize;
        float unit = 0.0f;
        float distance = 0.0f;

        ImVec2 toScreen(float x, float y) const { return ImVec2(anchor.x + x * unit, anchor.y + y * unit); }
        bool isVisible(ImVec2 lower, ImVec2 upper) const { return upper.x >= 0.0f && upper.y >= 0.0f && lower.x <= screenSize.x && lower.y <= screenSize.y; }
    };

    struct Column {
        size_t slot = 0;
        float x = 0.0f;
        float iconY = 0.0f;
        float durabilityY = 0.0f;
        float nameY = 0.0f;
    };

    bool showsArmor() const { return armor->value; }
    std::vector<Column> layoutColumns(const Tag& tag) const;
    void drawName(const Painter& painter, const Tag& tag) const;
    void drawEquipment(const Painter& painter, const Tag& tag) const;
    const ItemStack* findItem(const std::string& name);

    ToggleSetting* armor;
    ToggleSetting* durability;
    ToggleSetting* itemName;
    ToggleSetting* invisibles;
    ToggleSetting* pops;
    ToggleSetting* burrow;
    ToggleSetting* sneak;
    ToggleSetting* id;
    SliderSetting* scale;
    ToggleSetting* motion;
    ToggleSetting* speed;
    ToggleSetting* limitDistance;
    SliderSetting* distance;

    Shared<std::vector<Tag>> tags;
    std::map<std::string, std::unique_ptr<OwnedItemStack>> items;
};
