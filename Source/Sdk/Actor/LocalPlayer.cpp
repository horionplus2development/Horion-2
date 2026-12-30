#include "LocalPlayer.h"
#include <Game/GameString.h>
#include <Game/Level.h>
#include <Memory/Scanner.h>
#include <Memory/Signatures.h>

bool LocalPlayer::initialize() {
    vtable = Scanner::findVtable(Signatures::LocalPlayerVtable, Offsets::SignatureMatch::LocalPlayerVtableLoad);
    return vtable != 0;
}

bool LocalPlayer::isLocalPlayer(const Actor* actor) { return actor && vtable && Memory::vtableOf(actor) == vtable; }

void LocalPlayer::displayMessage(const std::string& message) {
    const GameString text(message);
    alignas(void*) uint8_t noFilteredText[OptionalTextSize]{};
    if (GameVersion::isLatest())
        Memory::callVirtual<void>(this, VtableIndices::Player::DisplayMessage, &text, &noFilteredText[0]);
    else
        Memory::callVirtual<void>(this, VtableIndices::Player::DisplayMessage, &text);
}

PacketSender* LocalPlayer::getPacketSender() const {
    if (GameVersion::isLatest()) return Memory::field<PacketSender*>(this, Offsets::Player::LatestPacketSender);
    Level* level = getLevel();
    return level ? level->getPacketSender() : nullptr;
}

uintptr_t LocalPlayer::getVirtual(size_t index) { return vtable ? reinterpret_cast<const uintptr_t*>(vtable)[index] : 0; }
