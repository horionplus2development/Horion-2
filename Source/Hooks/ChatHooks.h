#pragma once

#include <Game/GameString.h>
#include <string>

class ChatHooks {
public:
    static bool install();

private:
    static bool sendMessageDetour(void* screenModel, const GameString* message);

    static inline bool (*originalSendMessage)(void*, const GameString*) = nullptr;
};
