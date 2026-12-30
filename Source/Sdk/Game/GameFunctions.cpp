#include "GameFunctions.h"
#include "GameString.h"
#include <Actor/LocalPlayer.h>
#include <Core/Logger.h>
#include <Memory/Components.h>
#include <Memory/Offsets.h>
#include <Memory/Scanner.h>
#include <Memory/Signatures.h>
#include <algorithm>
#include <cstring>

template <typename Function> void GameFunctions::assign(const char* name, Function& function, uintptr_t address) {
    function = reinterpret_cast<Function>(address);
    if (!address) Logger::error("{} was not found", name);
}

void* GameFunctions::findAttribute(void* attributes, uint32_t attributeId) {
    const auto* ids = Memory::field<const uint32_t*>(attributes, Offsets::AttributeMap::IdsBegin);
    const auto* idsEnd = Memory::field<const uint32_t*>(attributes, Offsets::AttributeMap::IdsEnd);
    auto* values = Memory::field<uint8_t*>(attributes, Offsets::AttributeMap::Attributes);
    if (!ids || !values) return nullptr;
    const uint32_t* found = std::find(ids, idsEnd, attributeId);
    return found == idsEnd ? nullptr : values + static_cast<size_t>(found - ids) * Offsets::AttributeMap::AttributeSize;
}

void* GameFunctions::findVehicle(const void* actor) {
    const auto* passenger = static_cast<const Actor*>(actor);
    const auto* vehicleId = passenger->query(&Components::find<Components::hash("PassengerComponent"), const uint32_t, Offsets::Passenger::Size>);
    void* const* vehicle = vehicleId ? Components::find<Components::hash("ActorOwnerComponent"), void* const>(passenger->getRegistry(), vehicleId) : nullptr;
    return vehicle ? *vehicle : nullptr;
}

const ItemStack* GameFunctions::findOffhandItem(const void* actor) {
    const void* equipment = static_cast<const Actor*>(actor)->query(tryGetEquipment);
    void* container = equipment ? Memory::field<void*>(equipment, Offsets::Equipment::HandContainer) : nullptr;
    return container ? Memory::callVirtual<const ItemStack*>(container, VtableIndices::Container::GetItem, Offsets::Equipment::OffhandSlot) : nullptr;
}

const GameString* GameFunctions::findNameTag(const void* actor) {
    return static_cast<const Actor*>(actor)->isPlayer() ? &Memory::field<GameString>(actor, Offsets::Player::Name) : nullptr;
}

void* GameFunctions::constructEmptyItem(void* stack) { return copyItemStack(stack, emptyItem); }

void* GameFunctions::allocate(size_t size) {
    return gameAllocator && *gameAllocator ? Memory::callVirtual<void*>(*gameAllocator, VtableIndices::Allocator::Allocate, size) : nullptr;
}

void* GameFunctions::createCompoundTag() {
    using Tag = Offsets::SavedTag;
    if (!canCreateTags()) return nullptr;
    void* tag = allocate(Tag::Size);
    void* end = tag ? allocate(Tag::NodeSize) : nullptr;
    if (!end) return nullptr;
    std::memset(end, 0, Tag::NodeSize);
    for (const int link : { Tag::NodeLeft, Tag::NodeParent, Tag::NodeRight }) Memory::field<void*>(end, link) = end;
    Memory::field<uint16_t>(end, Tag::NodeColors) = Tag::EmptyMapColors;
    Memory::field<uintptr_t>(tag, 0) = tagVtable;
    Memory::field<void*>(tag, Tag::MapHead) = end;
    Memory::field<size_t>(tag, Tag::MapSize) = 0;
    return tag;
}

void* GameFunctions::constructLatestString(void* storage, const char* text, size_t length) {
    constexpr size_t Alignment = 0x20;
    constexpr size_t LargeSize = 0x1000;
    constexpr size_t LargeExtra = 0x27;
    std::memset(storage, 0, sizeof(GameString));
    const size_t capacity = length <= GameString::LongestInline ? GameString::LongestInline : length | GameString::LongestInline;
    char* destination = static_cast<char*>(storage);
    if (capacity > GameString::LongestInline) {
        const bool isLarge = capacity + 1 >= LargeSize;
        auto* memory = static_cast<char*>(allocate(capacity + 1 + (isLarge ? LargeExtra : 0)));
        if (!memory) {
            Memory::field<size_t>(storage, Offsets::GameString::Capacity) = GameString::LongestInline;
            return storage;
        }
        destination = memory;
        if (isLarge) {
            destination = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(memory) + LargeExtra) & ~(Alignment - 1));
            reinterpret_cast<char**>(destination)[-1] = memory;
        }
        Memory::field<char*>(storage, 0) = destination;
    }
    std::memcpy(destination, text, length);
    destination[length] = '\0';
    Memory::field<size_t>(storage, Offsets::GameString::Length) = length;
    Memory::field<size_t>(storage, Offsets::GameString::Capacity) = capacity;
    return storage;
}

void* GameFunctions::constructLatestTransactionData(void* data) {
    const int loadFactor = 0;
    return constructTransactionMap(data, &loadFactor, nullptr);
}

float GameFunctions::findDestroyRate(GameMode* gameMode, const Block* block) {
    return latestDestroyRate(Memory::field<void*>(gameMode, Offsets::GameMode::LatestPlayer), block);
}

void GameFunctions::initializeLatestItems() {
    using Match = Offsets::SignatureMatch;
    assign("ItemStack copy constructor", copyItemStack, Scanner::find(Signatures::ItemStackCopyConstructor));
    const uintptr_t emptyLoad = Scanner::find(Signatures::LatestEmptyItem);
    assign("Empty item", emptyItem, emptyLoad ? Scanner::resolveRelative(emptyLoad + Match::LatestEmptyItemLoad, Match::LoadDisplacement, Match::LoadLength) : 0);
    if (copyItemStack && emptyItem) constructItemStack = &constructEmptyItem;
    assign("NetworkItemStackDescriptor constructor", constructItemDescriptor, Scanner::find(Signatures::NetworkItemStackDescriptorConstructor));
    assign("InventoryAction constructor", constructInventoryAction, Scanner::find(Signatures::InventoryActionConstructor));
    assign("InventoryAction destructor", destroyInventoryAction, Scanner::find(Signatures::InventoryActionDestructor));
    assign("InventoryTransaction::addAction", addInventoryAction, Scanner::find(Signatures::LatestAddInventoryAction));
    assign("ItemStack::isSameItem", isSameItem, Scanner::find(Signatures::LatestIsSameItem));
    assign("Transaction maker", createTransaction, Scanner::find(Signatures::LatestCreateTransaction));
    assign("InventoryTransaction constructor", constructTransactionMap, Scanner::findCallTarget(Signatures::LatestAttack, Match::LatestTransactionDataCall));
    if (constructTransactionMap) constructTransactionData = &constructLatestTransactionData;
    transactionVtable = Scanner::findVtable(Signatures::LatestAttack, Match::LatestTransactionVtableLoad);
    if (const uintptr_t attack = Scanner::find(Signatures::LatestAttack))
        gameAllocator = reinterpret_cast<void**>(Scanner::resolveRelative(attack + Match::LatestAllocatorLoad, Match::LoadDisplacement, Match::LoadLength));
    if (gameAllocator) constructString = &constructLatestString;
    tagVtable = Scanner::findVtable(Signatures::LatestCopyTags, Match::LatestTagVtableLoad);
    assign("Destroy rate", latestDestroyRate, Scanner::find(Signatures::LatestDestroyRate));
    if (latestDestroyRate) getDestroyRate = &findDestroyRate;
}

void GameFunctions::initializeLatest() {
    tryGetRuntimeId = &Components::find<Components::hash("RuntimeIDComponent"), const uint64_t>;
    tryGetActorType = &Components::find<Components::hash("ActorTypeComponent"), const int>;
    tryGetRenderPosition = &Components::find<Components::hash("RenderPositionComponent"), const Vec3>;
    isOnGround = &Components::has<Components::hash("OnGroundFlagComponent")>;
    isInWater = &Components::has<Components::hash("WasInWaterFlagComponent")>;
    isInLava = &Components::has<Components::hash("WasInLavaFlagComponent")>;
    canGlide = &Components::has<Components::hash("ArmorFlyEnabledFlagComponent")>;
    tryGetHeadRotation = &Components::find<Components::hash("ActorHeadRotationComponent"), float, Offsets::HeadRotation::Size>;
    tryGetMoveInput = &Components::find<Components::hash("MoveInputComponent"), void, Offsets::MoveInput::LatestSize>;
    tryGetAbilities = &Components::find<Components::hash("AbilitiesComponent"), void, Offsets::Abilities::LatestSize>;
    tryGetAttributes = &Components::find<Components::hash("AttributesComponent"), void, Offsets::AttributeMap::Size>;
    tryGetEquipment = &Components::find<Components::hash("ActorEquipmentComponent"), void, Offsets::Equipment::LatestSize>;
    tryGetItemInUse = &Components::find<Components::hash("ItemInUseComponent"), void, Offsets::ItemInUse::LatestSize>;
    tryGetHurtTime = &Components::find<Components::hash("MobHurtTimeComponent"), void, sizeof(int)>;
    tryGetDimensionType = &Components::find<Components::hash("DimensionTypeComponent"), const int>;
    getOffhandItem = &findOffhandItem;
    getNameTag = &findNameTag;
    assign("createPacket", createPacket, Scanner::find(Signatures::CreatePacket));
    initializeLatestItems();
    assign("Item icons", drawItemIcon, Scanner::find(Signatures::LatestDrawItemIcon));
    assign("Tessellator::begin", beginLatestMesh, Scanner::find(Signatures::TessellatorBegin));
    assign("Tessellator::vertex", addMeshVertex, Scanner::find(Signatures::TessellatorVertex));
    assign("renderMeshImmediately", renderLatestMesh, Scanner::find(Signatures::RenderMeshImmediately));
    const uintptr_t materialLoad = Scanner::find(Signatures::MaterialGroupLoad);
    assign("Material group", materialGroup,
        materialLoad ? Scanner::resolveRelative(
                           materialLoad + Offsets::SignatureMatch::MaterialGroupLoad, Offsets::SignatureMatch::LoadDisplacement, Offsets::SignatureMatch::LoadLength)
                     : 0);
    getAttribute = &findAttribute;
    getVehicle = &findVehicle;
    actorOwnerId = Components::hash("ActorOwnerComponent");
    assureActorOwners = &Components::findStorage;
}

void GameFunctions::initialize() {
    if (GameVersion::isLatest()) {
        initializeLatest();
        return;
    }
    assign("Mob::getOffhandItem", getOffhandItem, Scanner::find(Signatures::MobGetOffhandItem));
    assign("tryGetRuntimeId", tryGetRuntimeId, Scanner::findCallTarget(Signatures::TryGetRuntimeIdCall, Offsets::SignatureMatch::RuntimeIdCall));
    assign("createPacket", createPacket, Scanner::find(Signatures::CreatePacket));
    assign("GameMode::baseUseItem", useItem, Scanner::find(Signatures::GameModeBaseUseItem));
    assign("GameMode::getDestroyRate", getDestroyRate, Scanner::find(Signatures::GameModeGetDestroyRate));
    assign("ItemStack constructor", constructItemStack, Scanner::find(Signatures::ItemStackConstructor));
    assign("String constructor", constructString, Scanner::findCallTarget(Signatures::NameTagRendererConstructor, Offsets::SignatureMatch::StringConstructorCall));
    assign("ItemStack copy constructor", copyItemStack, Scanner::find(Signatures::ItemStackCopyConstructor));
    const uintptr_t enchantReader = Scanner::find(Signatures::ItemStackReadEnchants);
    assign("ItemStack::readEnchants", readEnchants, enchantReader);
    assign("ItemStack::writeEnchants", writeEnchants, Scanner::find(Signatures::ItemStackWriteEnchants));
    assign("Enchant group destructor", destroyEnchantGroup,
        enchantReader ? Scanner::resolveRelative(enchantReader + Offsets::SignatureMatch::EnchantGroupDestructor, Offsets::SignatureMatch::LoadDisplacement,
                            Offsets::SignatureMatch::LoadLength)
                      : 0);
    assign("ItemStack::isSameItem", isSameItem, Scanner::findCallTarget(Signatures::InventoryTransactionAddAction, Offsets::SignatureMatch::SameItemCall));
    assign("MobEquipmentPacket constructor", constructMobEquipmentPacket, Scanner::find(Signatures::MobEquipmentPacketConstructor));
    assign("InventoryTransactionPacket constructor", constructTransactionPacket, Scanner::find(Signatures::InventoryTransactionPacketConstructor));
    assign("Attack transaction constructor", constructAttackTransaction, Scanner::find(Signatures::ItemUseOnActorTransactionConstructor));
    assign("Use transaction constructor", constructUseTransaction, Scanner::find(Signatures::ItemUseTransactionConstructor));
    assign("BlockSource::getSeenPercent", getSeenPercent, Scanner::find(Signatures::BlockSourceGetSeenPercent));
    assign("NetworkItemStackDescriptor constructor", constructItemDescriptor, Scanner::find(Signatures::NetworkItemStackDescriptorConstructor));
    assign("InventoryAction constructor", constructInventoryAction, Scanner::find(Signatures::InventoryActionConstructor));
    assign("InventoryAction destructor", destroyInventoryAction, Scanner::find(Signatures::InventoryActionDestructor));
    assign("InventoryTransaction::addAction", addInventoryAction, Scanner::find(Signatures::InventoryTransactionAddAction));
    assign("InventoryTransaction constructor", constructTransactionData,
        Scanner::findCallTarget(Signatures::ItemUseOnActorTransactionConstructor, Offsets::SignatureMatch::TransactionConstructorCall));
    assign("Actor::getNameTag", getNameTag, Scanner::find(Signatures::ActorGetNameTag));
    assign("tryGetActorType", tryGetActorType, Scanner::find(Signatures::TryGetActorTypeComponent));
    assign("tryGetRenderPosition", tryGetRenderPosition, Scanner::findCallTarget(Signatures::TryGetRenderPositionCall, Offsets::SignatureMatch::RenderPositionCall));
    assign("tryGetHeadRotation", tryGetHeadRotation, Scanner::findCallTarget(Signatures::HeadRotationGetter, Offsets::SignatureMatch::HeadRotationCall));
    assign("tryGetEquipment", tryGetEquipment, Scanner::findCallTarget(Signatures::TryGetEquipmentCall));
    assign("tryGetMoveInput", tryGetMoveInput, Scanner::findCallTarget(Signatures::TryGetMoveInputCall));
    assign("tryGetAbilities", tryGetAbilities, Scanner::find(Signatures::TryGetAbilities));
    assign("isOnGround", isOnGround, Scanner::findCallTarget(Signatures::IsOnGroundCall));
    assign("isInWater", isInWater, Scanner::findCallTarget(Signatures::IsInWaterCall, Offsets::SignatureMatch::LiquidCall));
    assign("isInLava", isInLava, Scanner::findCallTarget(Signatures::IsInLavaCall, Offsets::SignatureMatch::LiquidCall));
    assign("Actor::getVehicle", getVehicle, Scanner::find(Signatures::ActorGetVehicle));
    if (const uintptr_t speedGetter = LocalPlayer::getVirtual(VtableIndices::Actor::GetSpeed)) {
        using Match = Offsets::SignatureMatch;
        assign("tryGetAttributes", tryGetAttributes, Scanner::resolveRelative(speedGetter + Match::AttributesCall, Match::CallDisplacement, Match::CallLength));
        assign("getAttribute", getAttribute, Scanner::resolveRelative(speedGetter + Match::AttributeCall, Match::CallDisplacement, Match::CallLength));
        assign("Speed attribute", speedAttributeId,
            Scanner::resolveRelative(speedGetter + Match::SpeedAttributeIdLoad, Match::ShortLoadDisplacement, Match::ShortLoadLength));
    }
    assign("Item::getDamageValue", getDamageValue, Scanner::find(Signatures::ItemGetDamageValue));
    assign("ItemStack::getDestroySpeed", getDestroySpeed, Scanner::find(Signatures::ItemStackGetDestroySpeed));
    assign("ItemStack::init", initItemStack, Scanner::find(Signatures::ItemStackInit));
    assign("getItemRegistry", getItemRegistry, Scanner::find(Signatures::GetItemRegistry));
    assign("ItemRegistryRef::lock", lockItemRegistry, Scanner::find(Signatures::ItemRegistryRefLock));
    assign("ItemRegistry::lookupByName", lookupItemByName, Scanner::find(Signatures::ItemRegistryLookupByName));
    assign("BaseActorRenderContext constructor", constructItemRenderContext, Scanner::find(Signatures::BaseActorRenderContextConstructor));
    assign("ItemRenderer::renderGuiItem", renderGuiItem, Scanner::find(Signatures::ItemRendererRenderGuiItem));
    assign("Tessellator::begin", beginMesh, Scanner::find(Signatures::TessellatorBegin));
    assign("Tessellator::vertex", addMeshVertex, Scanner::find(Signatures::TessellatorVertex));
    assign("Tessellator::color", setMeshColor, Scanner::find(Signatures::TessellatorColor));
    assign("renderMeshImmediately", renderMesh, Scanner::find(Signatures::RenderMeshImmediately));
    const uintptr_t materialLoad = Scanner::find(Signatures::MaterialGroupLoad);
    assign("Material group", materialGroup,
        materialLoad ? Scanner::resolveRelative(
                           materialLoad + Offsets::SignatureMatch::MaterialGroupLoad, Offsets::SignatureMatch::LoadDisplacement, Offsets::SignatureMatch::LoadLength)
                     : 0);
    if (const uintptr_t owners = Scanner::find(Signatures::AssureActorOwnerCall))
        actorOwnerId = *reinterpret_cast<const uint32_t*>(owners + Offsets::SignatureMatch::ActorOwnerId);
    assign("assureActorOwners", assureActorOwners, Scanner::findCallTarget(Signatures::AssureActorOwnerCall, Offsets::SignatureMatch::ActorOwnerCall));
    transactionVtable = Scanner::findVtable(Signatures::ItemUseOnActorTransactionConstructor, Offsets::SignatureMatch::TransactionVtableLoad);
}
