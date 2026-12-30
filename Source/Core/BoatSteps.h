#pragma once

#include <Math/Vector.h>
#include <atomic>

class Actor;
class LocalPlayer;
class PacketSender;
class PlayerAuthInputPacket;

class BoatSteps {
public:
    static Actor* getBoat(const LocalPlayer* player);
    static void restart() { starting = true; }
    static void send(PlayerAuthInputPacket& input, int catchUpSteps);

private:
    static constexpr float LongestStep = 1.0f;
    static constexpr float LongestMove = 15.0f;

    static void sendAt(PacketSender* sender, PlayerAuthInputPacket& input, const Vec3& position);

    static inline std::atomic<bool> starting = true;
    static inline Vec3 lastPosition;
};
