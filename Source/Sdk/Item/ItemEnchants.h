#pragma once

#include "ItemStack.h"
#include <Game/GameFunctions.h>
#include <algorithm>
#include <cstdint>
#include <iterator>
#include <vector>

class ItemEnchants {
public:
    static constexpr uint8_t ProtectionId = 0;
    static constexpr uint8_t BlastProtectionId = 3;
    static constexpr uint8_t SharpnessId = 9;
    static constexpr uint8_t MendingId = 26;

    struct Enchant {
        uint8_t id = 0;
        int32_t level = 0;
    };

    explicit ItemEnchants(const ItemStack* stack) {
        if (GameVersion::isLatest())
            readSaved(stack);
        else
            GameFunctions::readEnchants(stack, this);
    }

    ~ItemEnchants() {
        if (GameVersion::isLatest()) {
            delete[] groups[0].first;
            return;
        }
        for (Group& group : groups) GameFunctions::destroyEnchantGroup(&group);
    }

    ItemEnchants(const ItemEnchants&) = delete;
    ItemEnchants& operator=(const ItemEnchants&) = delete;

    static bool isAvailable() {
        if (GameVersion::isLatest()) return GameFunctions::canCreateTags() && GameFunctions::constructString;
        return GameFunctions::readEnchants && GameFunctions::writeEnchants && GameFunctions::destroyEnchantGroup;
    }

    static float sharpnessDamage(const ItemStack* stack) {
        if (GameVersion::isLatest()) return static_cast<float>(std::clamp(sharpnessLevel(stack), 0, MostSharpness)) * DamagePerLevel;
        if (!isAvailable() || stack->isEmpty() || !stack->hasUserData()) return 0.0f;
        float damage = 0.0f;
        for (const Enchant& enchant : ItemEnchants(stack).getAll()) {
            if (enchant.id == SharpnessId) damage += static_cast<float>(std::clamp(enchant.level, 0, MostSharpness)) * DamagePerLevel;
        }
        return damage;
    }

    static int sharpnessLevel(const ItemStack* stack) {
        if (GameVersion::isLatest()) return stack && !stack->isEmpty() ? stack->getEnchantLevel(SharpnessId) : 0;
        if (!isAvailable() || !stack || stack->isEmpty() || !stack->hasUserData()) return 0;
        int highest = 0;
        for (const Enchant& enchant : ItemEnchants(stack).getAll()) {
            if (enchant.id == SharpnessId) highest = std::max(highest, static_cast<int>(enchant.level));
        }
        return highest;
    }

    static bool hasMending(const ItemStack* stack) {
        if (GameVersion::isLatest()) return stack && !stack->isEmpty() && stack->getEnchantLevel(MendingId) > 0;
        if (!isAvailable() || !stack || stack->isEmpty() || !stack->hasUserData()) return false;
        const std::vector<Enchant> all = ItemEnchants(stack).getAll();
        return std::any_of(all.begin(), all.end(), [](const Enchant& enchant) { return enchant.id == MendingId; });
    }

    static int blastProtection(const ItemStack* stack) {
        if (GameVersion::isLatest() && stack && !stack->isEmpty())
            return std::clamp(stack->getEnchantLevel(ProtectionId), 0, MostProtection) + std::clamp(stack->getEnchantLevel(BlastProtectionId), 0, MostProtection) * 2;
        if (!isAvailable() || !stack || stack->isEmpty() || !stack->hasUserData()) return 0;
        int protection = 0;
        for (const Enchant& enchant : ItemEnchants(stack).getAll()) {
            const int level = std::clamp(enchant.level, 0, MostProtection);
            if (enchant.id == ProtectionId) protection += level;
            if (enchant.id == BlastProtectionId) protection += level * 2;
        }
        return protection;
    }

    std::vector<Enchant> getAll() const {
        std::vector<Enchant> all;
        for (const Group& group : groups) all.insert(all.end(), group.first, group.last);
        return all;
    }

    bool hasCopies() const {
        const std::vector<Enchant> all = getAll();
        return std::any_of(all.begin(), all.end(),
            [&all](const Enchant& wanted) { return std::count_if(all.begin(), all.end(), [&wanted](const Enchant& other) { return other.id == wanted.id; }) > 1; });
    }

    void saveWithFirst(ItemStack* stack, std::vector<Enchant> added) {
        const std::vector<Enchant> all = getAll();
        added.insert(added.end(), all.begin(), all.end());
        saveOnly(stack, std::move(added));
    }

    void saveOnly(ItemStack* stack, std::vector<Enchant> wanted) {
        if (GameVersion::isLatest()) {
            writeSaved(stack, wanted);
            return;
        }
        Group originals[GroupCount];
        std::copy(std::begin(groups), std::end(groups), originals);
        std::fill(std::begin(groups), std::end(groups), Group{});
        groups[0] = { wanted.data(), wanted.data() + wanted.size(), wanted.data() + wanted.size() };
        GameFunctions::writeEnchants(stack, this);
        std::copy(std::begin(originals), std::end(originals), groups);
    }

private:
    static constexpr int GroupCount = 3;
    static constexpr int MostSharpness = 5;
    static constexpr int MostProtection = 4;
    static constexpr float DamagePerLevel = 1.25f;

    struct Group {
        Enchant* first = nullptr;
        Enchant* last = nullptr;
        Enchant* limit = nullptr;
    };

    void readSaved(const ItemStack* stack);
    static void writeSaved(ItemStack* stack, const std::vector<Enchant>& wanted);

    int32_t slot = 0;
    Group groups[GroupCount];
};

static_assert(sizeof(ItemEnchants) == 0x50);
