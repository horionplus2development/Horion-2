#pragma once

#include "InventoryAction.h"
#include <Actor/LocalPlayer.h>
#include <Block/Block.h>
#include <Game/GameFunctions.h>
#include <Item/ItemStack.h>
#include <cstdint>
#include <iterator>
#include <string>
#include <vector>

class Packet;

class PlayerPackets {
public:
    static bool send(LocalPlayer* player, Packet* packet);
    static bool sendSelectedSlot(LocalPlayer* player, int slot);
    static bool isSendingSlot() { return sendingSlot; }
    static bool sendCommand(LocalPlayer* player, const std::string& command);
    static bool sendOpenInventory(LocalPlayer* player);
    static bool sendCloseContainer(LocalPlayer* player, int8_t containerId);
    static bool sendAttack(LocalPlayer* player, uint64_t targetRuntimeId, int slot);
    static bool sendPlace(LocalPlayer* player, const BlockPos& base, const Block* block, uint8_t face, int slot);
    static bool swapSlots(LocalPlayer* player, int firstSlot, int secondSlot);
    static bool takeFromContainer(LocalPlayer* player, OpenContainer* container, int containerSlot, int inventorySlot);
    static bool sendBeaconItem(LocalPlayer* player, int emptySlot, const ItemStack* stack);
    static bool sendSplitToOffhand(LocalPlayer* player, const ItemStack* stack, int count, int fromSlot, int toSlot);
    static bool sendMapUpgrade(LocalPlayer* player, int mapSlot, int materialSlot, int materialCount, const ItemStack* upgraded);
    static bool sendSmithing(LocalPlayer* player, int equipmentSlot, int ingotSlot, const ItemStack* stacked);
    static bool sendMoveToOffhand(LocalPlayer* player, int inventorySlot, const ItemStack* replaced);

private:
    static constexpr int8_t InventoryContainer = 0;
    static constexpr int8_t OffhandContainer = 119;
    static constexpr uint32_t OffhandSlot = 0;
    static constexpr int8_t ScreenContainer = 124;
    static constexpr uint32_t AnvilInputSlot = 1;
    static constexpr uint32_t AnvilMaterialSlot = 2;
    static constexpr uint32_t SmithingEquipmentSlot = 51;
    static constexpr uint32_t SmithingIngotSlot = 52;
    static constexpr uint32_t SlotBeforeSmithing = UINT32_MAX;
    static constexpr uint32_t UncheckedStep = 4;
    static constexpr int32_t NormalTransaction = 0;
    static constexpr int32_t MismatchTransaction = 1;
    static constexpr int32_t UseItemTransaction = 2;
    static constexpr int32_t UseOnActorTransaction = 3;
    static constexpr uint8_t TriggeredByPlayer = 1;
    static constexpr uint8_t PredictsSuccess = 1;
    static constexpr int32_t AttackAction = 1;
    static constexpr int32_t PlaceAction = 0;
    static constexpr Vec3 AttackClickPosition{ 0.5f, 0.5f, 0.5f };
    static constexpr Vec3 FaceCenters[] = { { 0.5f, 0.0f, 0.5f }, { 0.5f, 1.0f, 0.5f }, { 0.5f, 0.5f, 0.0f }, { 0.5f, 0.5f, 1.0f }, { 0.0f, 0.5f, 0.5f },
        { 1.0f, 0.5f, 0.5f } };

    template <size_t Size> struct alignas(16) Storage {
        uint8_t bytes[Size]{};
    };

    struct InventorySource {
        int32_t type = 0;
        int8_t containerId = 0;
        uint32_t flags = 0;
    };

    class InventoryTransaction {
    public:
        explicit InventoryTransaction(int32_t type = NormalTransaction) {
            Memory::field<uintptr_t>(storage.bytes, 0) = GameFunctions::transactionVtable;
            Memory::field<int32_t>(storage.bytes, Offsets::InventoryTransaction::Type) = type;
            GameFunctions::constructTransactionData(data());
        }

        ~InventoryTransaction() { destroy(storage.bytes); }
        InventoryTransaction(const InventoryTransaction&) = delete;
        InventoryTransaction& operator=(const InventoryTransaction&) = delete;

        void add(int8_t containerId, uint32_t slot, const ItemStack* from, const ItemStack* to) { add(InventorySource{ .containerId = containerId }, slot, from, to); }

        void addScreenStep(int8_t step, uint32_t slot, const ItemStack* from, const ItemStack* to) {
            add(InventorySource{ .type = InventoryAction::ScreenSource, .containerId = step }, slot, from, to);
        }

        bool send(LocalPlayer* player) { return sendTransaction(player, storage.bytes); }
        void* data() { return storage.bytes + Offsets::InventoryTransaction::Data; }

    private:
        void add(const InventorySource& source, uint32_t slot, const ItemStack* from, const ItemStack* to) {
            Storage<Offsets::InventoryAction::LargestSize> action;
            GameFunctions::constructInventoryAction(action.bytes, &source, slot, from, to);
            GameFunctions::addInventoryAction(data(), action.bytes);
            GameFunctions::destroyInventoryAction(action.bytes);
        }

        Storage<Offsets::InventoryTransaction::Size> storage;
    };

    class ItemTransaction {
    public:
        ItemTransaction(int32_t type, GameFunctions::ConstructTransaction construct) {
            if (!GameVersion::isLatest()) {
                transaction = construct ? construct(storage.bytes) : nullptr;
                return;
            }
            InventoryTransaction source(type);
            GameFunctions::createTransaction(&transaction, type, source.data());
        }

        ~ItemTransaction() {
            if (transaction) Memory::callVirtual<void*>(transaction, VtableIndices::Destructor, GameVersion::isLatest() ? 1 : 0);
        }

        ItemTransaction(const ItemTransaction&) = delete;
        ItemTransaction& operator=(const ItemTransaction&) = delete;

        explicit operator bool() const { return transaction != nullptr; }
        template <typename Value> Value& field(int offset) { return Memory::field<Value>(transaction, offset); }
        void setItem(int offset, LocalPlayer* player, int slot) { PlayerPackets::setItem(&field<uint8_t>(offset), player, slot); }
        bool send(LocalPlayer* player) { return sendTransaction(player, transaction); }

    private:
        void* transaction = nullptr;
        Storage<Offsets::ItemUseTransaction::Size> storage;
    };

    static void destroy(void* object);
    static bool sendLatestSelectedSlot(LocalPlayer* player, int slot, const ItemStack* stack);
    static bool canMoveItems();
    static bool canUseItems();
    static bool sendOneToScreen(LocalPlayer* player, int inventorySlot, uint32_t screenSlot);
    static void setItem(void* transactionItem, LocalPlayer* player, int slot);
    static bool sendTransaction(LocalPlayer* player, void* transaction);

    static inline bool sendingSlot = false;
};
