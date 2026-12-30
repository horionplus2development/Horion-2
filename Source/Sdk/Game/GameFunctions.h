#pragma once

#include <cstdint>

class Block;
class GameMode;
class GameString;
class ItemStack;
struct Vec3;

class GameFunctions {
public:
    using GetOffhandItem = const ItemStack* (*)(const void* mob);
    using TryGetRuntimeId = const uint64_t* (*)(void* registry, const uint32_t* entityId);
    using CreatePacket = void* (*)(void* sharedPacket, int packetId);
    using GetDestroyRate = float (*)(GameMode* gameMode, const Block* block);
    using UseItem = bool (*)(GameMode* gameMode, ItemStack* stack);
    using CreateTransaction = void* (*)(void** transaction, int type, const void* data);
    using ConstructTransactionMap = void* (*)(void* map, const int* loadFactor, const void* allocator);
    using LatestDestroyRate = float (*)(void* player, const Block* block);
    using BeginLatestMesh = void (*)(void* tessellator, const void* reserved, uint8_t shape, int vertexCount, bool buildsFaces);
    using RenderLatestMesh = void (*)(void* screenContext, void* tessellator, const void* material, const void* texture);
    using GetSeenPercent = float (*)(void* blockSource, const Vec3* explosion, const void* box);
    using ConstructItemStack = void* (*)(void* stack);
    using ConstructString = void* (*)(void* storage, const char* text, size_t length);
    using ReadEnchants = void* (*)(const ItemStack* stack, void* enchants);
    using WriteEnchants = void (*)(ItemStack* stack, const void* enchants);
    using DestroyEnchantGroup = void (*)(void* group);
    using IsSameItem = bool (*)(const ItemStack* first, const ItemStack* second);
    using CopyItemStack = void* (*)(void* stack, const ItemStack* original);
    using ConstructMobEquipmentPacket = void* (*)(void* packet, uint64_t runtimeId, const ItemStack* item, int slot, int selectedSlot, uint8_t containerId);
    using ConstructTransactionPacket = void* (*)(void* packet, void** transaction, bool clientSide);
    using ConstructTransaction = void* (*)(void* transaction);
    using ConstructItemDescriptor = void* (*)(void* descriptor, const ItemStack* stack);
    using ConstructInventoryAction = void* (*)(void* action, const void* source, uint32_t slot, const ItemStack* from, const ItemStack* to);
    using DestroyInventoryAction = void (*)(void* action);
    using AddInventoryAction = void (*)(void* transaction, const void* action);

    using GetNameTag = const GameString* (*)(const void* actor);
    using TryGetActorType = const int* (*)(void* registry, const uint32_t* entityId);
    using TryGetRenderPosition = const Vec3* (*)(void* registry, const uint32_t* entityId);
    using TryGetHeadRotation = float* (*)(void* registry, const uint32_t* entityId);
    using TryGetComponent = void* (*)(void* registry, const uint32_t* entityId);
    using GetAttribute = void* (*)(void* attributes, uint32_t attributeId);
    using GetVehicle = void* (*)(const void* actor);
    using IsOnGround = bool (*)(void* registry, const uint32_t* entityId);
    using AssureStorage = const void* (*)(void* registry, uint32_t componentId);
    using GetDamageValue = int (*)(const void* item, const void* userData);
    using GetDestroySpeed = float (*)(const ItemStack* stack, const Block* block);
    using InitItemStack = void (*)(void* stack, const void* item, int count, int aux, const void* userData);
    using GetItemRegistry = void* (*)(void* registryReference);
    using LockItemRegistry = void* (*)(const void* registryReference, void* registry);
    using LookupItemByName = void* (*)(void* registry, void* foundItem, int* foundAux, const void* name);
    using ConstructItemRenderContext = void* (*)(void* context, void* screenContext, void* clientInstance, void* minecraftGame);
    using RenderGuiItem = void (*)(
        void* itemRenderer, void* context, const ItemStack* stack, int mode, float x, float y, bool enchanted, float alpha, float unused, float scale);
    using DrawItemIcon = void (*)(void*, void*, void*, float, float, float, int);

    using BeginMesh = void (*)(void* tessellator, uint8_t shape, int vertexCount, bool buildsFaces);
    using AddMeshVertex = void (*)(void* tessellator, float x, float y, float z);
    using SetMeshColor = void (*)(void* tessellator, float red, float green, float blue, float alpha);
    using RenderMesh = void (*)(void* screenContext, void* tessellator, const void* material);

    static inline GetOffhandItem getOffhandItem = nullptr;
    static inline TryGetRuntimeId tryGetRuntimeId = nullptr;
    static inline CreatePacket createPacket = nullptr;
    static inline GetDestroyRate getDestroyRate = nullptr;
    static inline UseItem useItem = nullptr;
    static inline ConstructItemStack constructItemStack = nullptr;
    static inline ConstructString constructString = nullptr;
    static inline CopyItemStack copyItemStack = nullptr;
    static inline ReadEnchants readEnchants = nullptr;
    static inline WriteEnchants writeEnchants = nullptr;
    static inline DestroyEnchantGroup destroyEnchantGroup = nullptr;
    static inline IsSameItem isSameItem = nullptr;
    static inline ConstructMobEquipmentPacket constructMobEquipmentPacket = nullptr;
    static inline ConstructTransactionPacket constructTransactionPacket = nullptr;
    static inline ConstructTransaction constructTransactionData = nullptr;
    static inline ConstructTransaction constructAttackTransaction = nullptr;
    static inline ConstructTransaction constructUseTransaction = nullptr;
    static inline GetSeenPercent getSeenPercent = nullptr;
    static inline ConstructItemDescriptor constructItemDescriptor = nullptr;
    static inline ConstructInventoryAction constructInventoryAction = nullptr;
    static inline DestroyInventoryAction destroyInventoryAction = nullptr;
    static inline AddInventoryAction addInventoryAction = nullptr;
    static inline uintptr_t transactionVtable = 0;

    static inline GetNameTag getNameTag = nullptr;
    static inline TryGetActorType tryGetActorType = nullptr;
    static inline TryGetRenderPosition tryGetRenderPosition = nullptr;
    static inline TryGetHeadRotation tryGetHeadRotation = nullptr;
    static inline TryGetComponent tryGetEquipment = nullptr;
    static inline TryGetComponent tryGetItemInUse = nullptr;
    static inline TryGetComponent tryGetHurtTime = nullptr;
    static inline TryGetActorType tryGetDimensionType = nullptr;
    static inline TryGetComponent tryGetMoveInput = nullptr;
    static inline TryGetComponent tryGetAbilities = nullptr;
    static inline TryGetComponent tryGetAttributes = nullptr;
    static inline GetAttribute getAttribute = nullptr;
    static inline const uint32_t* speedAttributeId = nullptr;
    static inline GetVehicle getVehicle = nullptr;
    static inline IsOnGround canGlide = nullptr;
    static inline IsOnGround isOnGround = nullptr;
    static inline IsOnGround isInWater = nullptr;
    static inline IsOnGround isInLava = nullptr;
    static inline AssureStorage assureActorOwners = nullptr;
    static inline uint32_t actorOwnerId = 0;
    static inline GetDamageValue getDamageValue = nullptr;
    static inline GetDestroySpeed getDestroySpeed = nullptr;
    static inline InitItemStack initItemStack = nullptr;
    static inline GetItemRegistry getItemRegistry = nullptr;
    static inline LockItemRegistry lockItemRegistry = nullptr;
    static inline LookupItemByName lookupItemByName = nullptr;
    static inline ConstructItemRenderContext constructItemRenderContext = nullptr;
    static inline RenderGuiItem renderGuiItem = nullptr;
    static inline DrawItemIcon drawItemIcon = nullptr;

    static inline BeginMesh beginMesh = nullptr;
    static inline AddMeshVertex addMeshVertex = nullptr;
    static inline SetMeshColor setMeshColor = nullptr;
    static inline RenderMesh renderMesh = nullptr;
    static inline BeginLatestMesh beginLatestMesh = nullptr;
    static inline RenderLatestMesh renderLatestMesh = nullptr;
    static inline CreateTransaction createTransaction = nullptr;
    static inline void* materialGroup = nullptr;

    static void* allocate(size_t size);
    static void* createCompoundTag();
    static bool canCreateTags() { return gameAllocator && tagVtable; }
    static void initialize();
    static void initializeLatest();

private:
    static inline ConstructTransactionMap constructTransactionMap = nullptr;
    static inline LatestDestroyRate latestDestroyRate = nullptr;
    static inline const ItemStack* emptyItem = nullptr;
    static inline void** gameAllocator = nullptr;
    static inline uintptr_t tagVtable = 0;

    static void initializeLatestItems();
    static void* constructEmptyItem(void* stack);
    static void* constructLatestString(void* storage, const char* text, size_t length);
    static void* constructLatestTransactionData(void* data);
    static float findDestroyRate(GameMode* gameMode, const Block* block);
    static void* findAttribute(void* attributes, uint32_t attributeId);
    static void* findVehicle(const void* actor);
    static const ItemStack* findOffhandItem(const void* actor);
    static const GameString* findNameTag(const void* actor);
    template <typename Function> static void assign(const char* name, Function& function, uintptr_t address);
};
