#include "ChatHooks.h"
#include "HookManager.h"
#include <Commands/CommandManager.h>
#include <Memory/Scanner.h>
#include <Memory/Signatures.h>
#include <Misc/Chat.h>
#include <Misc/Meow.h>
#include <Modules/ModuleManager.h>

bool ChatHooks::sendMessageDetour(void* screenModel, const GameString* message) {
    if (message && CommandManager::handleMessage(message->view())) return true;
    static const Chat* chat = ModuleManager::get<Chat>();
    static Meow* meow = ModuleManager::get<Meow>();
    if (!message || !Meow::canSpeak(message->view())) return originalSendMessage(screenModel, message);
    std::string text(message->view());
    const size_t decorationLength = chat->isEnabled() ? chat->decorate({}).size() : 0;
    if (meow->isEnabled()) text = meow->speak(text, decorationLength);
    if (chat->isEnabled()) text = chat->decorate(text);
    const GameString replacement(text);
    return originalSendMessage(screenModel, &replacement);
}

bool ChatHooks::install() {
    return HookManager::create("ClientInstanceScreenModel::sendChatMessage", Scanner::find(Signatures::SendChatMessage), &sendMessageDetour, &originalSendMessage);
}
