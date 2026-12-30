#pragma once

#include <Game/GameFunctions.h>
#include <Game/GameString.h>
#include <Math/Angle.h>
#include <Math/BoundingBox.h>
#include <Math/Vector.h>
#include <Memory/Access.h>
#include <Memory/Components.h>
#include <Memory/Offsets.h>
#include <Memory/VtableIndices.h>
#include <cstdint>
#include <optional>
#include <string_view>

class BlockSource;
class ItemStack;
class Level;

enum class ActorFlag : int { Sneaking = 1, Sprinting = 3, UsingItem = 4, Invisible = 5, Gliding = 32, Blocking = 72 };

enum class DimensionId : int { Overworld = 0, Nether = 1, End = 2 };

class Actor {
public:
    static constexpr float EyeHeight = 1.62f;
    static constexpr int ArmorSlots = 4;
    static constexpr float StillDistance = 0.001f;

    Vec3 getPosition() const { return readComponent<Vec3>(Offsets::Actor::StateVector, Offsets::StateVector::Position); }
    Vec3 getPreviousPosition() const { return readComponent<Vec3>(Offsets::Actor::StateVector, Offsets::StateVector::PreviousPosition); }
    Vec3 getVelocity() const { return readComponent<Vec3>(Offsets::Actor::StateVector, Offsets::StateVector::Velocity); }
    float getPitch() const { return readComponent<float>(Offsets::Actor::Rotation, Offsets::Rotation::Pitch); }
    float getYaw() const { return readComponent<float>(Offsets::Actor::Rotation, Offsets::Rotation::Yaw); }
    Vec3 getLookDirection() const { return Angle::lookDirection(getPitch(), getYaw()); }
    Level* getLevel() const { return Memory::field<Level*>(this, Offsets::Actor::Level); }

    Vec3 getRenderPosition() const {
        const Vec3* position = query(GameFunctions::tryGetRenderPosition);
        return position ? *position : getPosition();
    }

    Actor* getVehicle() const { return GameFunctions::getVehicle ? static_cast<Actor*>(GameFunctions::getVehicle(this)) : nullptr; }

    float* getMovementSpeed() const { return getAttribute(0, Offsets::Attribute::LatestSpeedId); }

    float getHealth() const {
        const float* health = getAttribute(Offsets::Attribute::HealthIdBeforeSpeed, Offsets::Attribute::LatestHealthId);
        return health ? *health : 0.0f;
    }

    void setVelocity(const Vec3& velocity) {
        if (void* stateVector = Memory::field<void*>(this, Offsets::Actor::StateVector)) Memory::field<Vec3>(stateVector, Offsets::StateVector::Velocity) = velocity;
    }

    void moveBy(const Vec3& offset) {
        addToComponent(Offsets::Actor::StateVector, Offsets::StateVector::PreviousPosition, offset);
        slideBy(offset);
    }

    void slideBy(const Vec3& offset) {
        addToComponent(Offsets::Actor::StateVector, Offsets::StateVector::Position, offset);
        addToComponent(Offsets::Actor::BoundingBox, Offsets::BoundingBox::Lower, offset);
        addToComponent(Offsets::Actor::BoundingBox, Offsets::BoundingBox::Upper, offset);
    }

    std::optional<BoundingBox> getBoundingBox() const {
        const void* shape = Memory::field<const void*>(this, Offsets::Actor::BoundingBox);
        if (!shape) return std::nullopt;
        return BoundingBox{ Memory::field<Vec3>(shape, Offsets::BoundingBox::Lower), Memory::field<Vec3>(shape, Offsets::BoundingBox::Upper) };
    }

    void setBoundingBox(const BoundingBox& box) {
        void* shape = Memory::field<void*>(this, Offsets::Actor::BoundingBox);
        if (!shape) return;
        Memory::field<Vec3>(shape, Offsets::BoundingBox::Lower) = box.lower;
        Memory::field<Vec3>(shape, Offsets::BoundingBox::Upper) = box.upper;
    }

    bool ownsStateVector(const void* stateVector) const { return stateVector && Memory::field<const void*>(this, Offsets::Actor::StateVector) == stateVector; }

    BlockSource* getRegion() const {
        void* dimension = Memory::field<void*>(this, Offsets::Actor::Dimension);
        return dimension ? Memory::callVirtual<BlockSource*>(dimension, VtableIndices::Dimension::LatestGetRegion) : nullptr;
    }

    std::optional<DimensionId> getDimension() const {
        if (GameVersion::isLatest()) {
            const int* type = query(GameFunctions::tryGetDimensionType);
            return type ? std::optional(static_cast<DimensionId>(*type)) : std::nullopt;
        }
        const void* dimension = Memory::field<const void*>(this, Offsets::Actor::Dimension);
        const void* control = Memory::field<const void*>(this, Offsets::Actor::DimensionControl);
        if (!dimension || !control || Memory::field<int>(control, Offsets::SharedControl::Uses) <= 0) return std::nullopt;
        return Memory::field<DimensionId>(dimension, Offsets::Dimension::Id);
    }

    uint64_t getRuntimeId() const {
        const uint64_t* runtimeId = query(GameFunctions::tryGetRuntimeId);
        return runtimeId ? *runtimeId : 0;
    }

    int getType() const {
        const int* type = query(GameFunctions::tryGetActorType);
        return type ? *type : 0;
    }

    bool isPlayer() const { return getType() == Offsets::ActorType::Player; }
    bool isEnderCrystal() const { return getType() == Offsets::ActorType::EnderCrystal; }
    bool isDroppedItem() const { return isKind(Offsets::ActorType::DroppedItem); }
    bool isKind(int number) const { return (getType() & Offsets::ActorType::NumberMask) == number; }
    bool isBoat() const { return isKind(Offsets::ActorType::Boat) || isKind(Offsets::ActorType::ChestBoat); }
    bool isMob() const { return (getType() & Offsets::ActorType::MobFlag) != 0 && !isPlayer(); }
    bool isOnGround() const { return query(GameFunctions::isOnGround); }
    bool canGlide() const { return query(GameFunctions::canGlide); }
    bool isResting() const { return isOnGround() || getPosition().distanceTo(getPreviousPosition()) < StillDistance; }
    bool isInLiquid() const { return query(GameFunctions::isInWater) || query(GameFunctions::isInLava); }

    std::string_view getNameTag() const {
        const GameString* nameTag = GameFunctions::getNameTag ? GameFunctions::getNameTag(this) : nullptr;
        return nameTag ? nameTag->view() : std::string_view();
    }

    bool hasFlag(ActorFlag flag) {
        if (GameVersion::isLatest()) return Components::hasFlag(getRegistry(), getEntityId(), static_cast<int>(flag));
        return Memory::callVirtual<bool>(this, VtableIndices::Actor::GetStatusFlag, static_cast<int>(flag));
    }

    bool isSneaking() { return hasFlag(ActorFlag::Sneaking); }
    bool isSprinting() { return hasFlag(ActorFlag::Sprinting); }
    bool isGliding() { return hasFlag(ActorFlag::Gliding); }
    bool isBlocking() { return hasFlag(ActorFlag::Blocking); }
    bool isInvisible() { return hasFlag(ActorFlag::Invisible); }
    bool isAlive() { return Memory::callVirtual<bool>(this, VtableIndices::Actor::IsAlive); }
    bool isPickable() { return Memory::callVirtual<bool>(this, VtableIndices::Actor::IsPickable); }
    int getArmorValue() { return Memory::callVirtual<int>(this, VtableIndices::Actor::GetArmorValue); }

    int getItemUseDuration() {
        if (!GameVersion::isLatest()) return Memory::callVirtual<int>(this, VtableIndices::Actor::GetItemUseDuration);
        const void* itemInUse = query(GameFunctions::tryGetItemInUse);
        return itemInUse ? Memory::field<int>(itemInUse, Offsets::ItemInUse::TicksLeft) : 0;
    }

    bool isUsingItem() { return hasFlag(ActorFlag::UsingItem) || getItemUseDuration() > 0; }
    const ItemStack* getCarriedItem() { return Memory::callVirtual<const ItemStack*>(this, VtableIndices::Actor::GetCarriedItem); }
    const ItemStack* getOffhandItem() const { return GameFunctions::getOffhandItem ? GameFunctions::getOffhandItem(this) : nullptr; }

    void* getArmorContainer() const {
        const void* equipment = query(GameFunctions::tryGetEquipment);
        return equipment ? Memory::field<void*>(equipment, Offsets::Equipment::ArmorContainer) : nullptr;
    }

    const ItemStack* getArmor(int slot) const {
        void* container = getArmorContainer();
        if (!container || slot < 0 || slot >= ArmorSlots) return nullptr;
        return Memory::callVirtual<const ItemStack*>(container, VtableIndices::Container::GetItem, slot);
    }

    void setArmor(int slot, const ItemStack* stack) { setEquipment(Offsets::Equipment::ArmorContainer, slot, stack); }
    void setOffhandItem(const ItemStack* stack) { setEquipment(Offsets::Equipment::HandContainer, Offsets::Equipment::OffhandSlot, stack); }
    uint32_t getEntityId() const { return Memory::field<uint32_t>(this, Offsets::Actor::EntityId); }
    void* getRegistry() const { return Memory::field<void*>(this, Offsets::Actor::Registry); }

    template <typename Result> Result query(Result (*function)(void* registry, const uint32_t* entityId)) const {
        void* registry = getRegistry();
        const uint32_t entityId = getEntityId();
        return function && registry ? function(registry, &entityId) : Result{};
    }

private:
    template <typename Value> Value readComponent(int component, int offset) const {
        const void* address = Memory::field<const void*>(this, component);
        return address ? Memory::field<Value>(address, offset) : Value{};
    }

    float* getAttribute(int bytesBeforeSpeedId, uint32_t latestId) const {
        void* attributes = query(GameFunctions::tryGetAttributes);
        const bool isLatest = GameVersion::isLatest();
        if (!attributes || !GameFunctions::getAttribute || (!isLatest && !GameFunctions::speedAttributeId)) return nullptr;
        const uint32_t id = isLatest ? latestId : Memory::field<uint32_t>(GameFunctions::speedAttributeId, -bytesBeforeSpeedId);
        void* attribute = GameFunctions::getAttribute(attributes, id);
        return attribute ? &Memory::field<float>(attribute, Offsets::Attribute::Current) : nullptr;
    }

    void setEquipment(int containerOffset, int slot, const ItemStack* stack) {
        const void* equipment = query(GameFunctions::tryGetEquipment);
        void* container = equipment ? Memory::field<void*>(equipment, containerOffset) : nullptr;
        if (container && stack) Memory::callVirtual<void>(container, VtableIndices::Container::SetItem, slot, stack);
    }

    void addToComponent(int component, int offset, const Vec3& amount) {
        if (void* address = Memory::field<void*>(this, component)) Memory::field<Vec3>(address, offset) = Memory::field<Vec3>(address, offset) + amount;
    }
};
