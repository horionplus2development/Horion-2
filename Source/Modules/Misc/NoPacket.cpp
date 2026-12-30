#include "NoPacket.h"

NoPacket::NoPacket() : Module("NoPacket", "Stops everything you send to the server, staying on too long disconnects you", Category::Misc) { worksOnLatest = true; }
void NoPacket::onSendPacket(Packet&, bool& cancel) { cancel = true; }
