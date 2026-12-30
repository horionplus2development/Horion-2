#include "Burrow.h"

Burrow::Burrow() : Module("Burrow", "Puts obsidian inside you so crystals hurt less", Category::Combat) {
    worksOnLatest = true;
    height = add<SliderSetting>("Height", 3.5f, 1.0f, 10.0f, 0.5f);
}

void Burrow::onSendPacket(Packet& packet, bool&) {
    auto* input = packet.as<PlayerAuthInputPacket>();
    LocalPlayer* player = input ? Client::getLocalPlayer() : nullptr;
    ClientInstance* clientInstance = Client::getClientInstance();
    BlockSource* region = clientInstance ? clientInstance->getRegion() : nullptr;
    PlayerInventory* inventory = player ? player->getInventory() : nullptr;
    const std::optional<BoundingBox> box = player ? player->getBoundingBox() : std::nullopt;
    if (!region || !inventory || !box || !player->isAlive() || !player->isOnGround() || player->getVehicle()) return;
    setEnabled(false);
    const BlockPos feet = HoleBuilder::findFootprint(region, *box).front();
    const int slot = inventory->chooseHotbarSlot(HoleBuilder::BlockName, inventory->getSelectedSlot(), true);
    if (slot < 0 || !BlockPlacer::isOpen(region, feet) || !BlockPlacer::hasSupport(region, feet)) return;
    sendUp(player, *input);
    placeAtFeet(player, region, feet, slot);
}

void Burrow::sendUp(LocalPlayer* player, PlayerAuthInputPacket& input) const {
    PacketSender* sender = player->getPacketSender();
    if (!sender) return;
    const Vec3 position = input.position();
    const uint64_t flags = input.flags();
    for (const InputFlag flag : ActionFlags) input.setFlag(flag, false);
    input.position() = position + Vec3{ 0.0f, height->value, 0.0f };
    sender->sendDirectly(&input);
    input.position() = position;
    input.flags() = flags;
}

void Burrow::placeAtFeet(LocalPlayer* player, BlockSource* region, const BlockPos& feet, int slot) {
    const std::optional<BlockPlacer::Support> support = BlockPlacer::findSupport(region, feet);
    if (support) PlayerPackets::sendPlace(player, support->position, region->getBlock(support->position), support->face, slot);
    ServerHand::rest(player);
}
