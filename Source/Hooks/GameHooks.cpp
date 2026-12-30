#include "GameHooks.h"
#include "CameraHooks.h"
#include "HookManager.h"
#include "NetworkHooks.h"
#include <Actor/LocalPlayer.h>
#include <Core/Client.h>
#include <Core/CombatPause.h>
#include <Core/FakePlayers.h>
#include <Core/GameThread.h>
#include <Core/MinedBlocks.h>
#include <Core/PlayerTick.h>
#include <Core/TotemPops.h>
#include <Exploit/Blink.h>
#include <Game/GameMode.h>
#include <Interface/ClickGuiScreen.h>
#include <Item/ServerHand.h>
#include <Memory/Scanner.h>
#include <Memory/Signatures.h>
#include <Modules/ModuleManager.h>
#include <Renderer/Camera.h>
#include <Renderer/InterfacePainter.h>
#include <Renderer/Mcr.h>

void GameHooks::updateDetour(ClientInstance* clientInstance, uint64_t firstFlag, uint64_t secondFlag) {
    GameThread::runPending();
    CameraHooks::restoreCamera(clientInstance);
    LocalPlayer* player = clientInstance ? clientInstance->getLocalPlayer() : nullptr;
    Client::setClientInstance(clientInstance);
    Client::setLocalPlayer(player);
    ClickGuiScreen::onGameUpdate(clientInstance, player);
    if (player) {
        NetworkHooks::hookSender(player);
        if (GameVersion::isLatest()) tickByTime(player);
        ModuleManager::dispatch(&Module::onUpdate, player);
        if (GameVersion::isLatest()) recordInterface();
    } else {
        PlayerTick::clear();
        FakePlayers::forgetAll();
        TotemPops::clear();
        MinedBlocks::clear();
        Blink::forgetAll();
        ServerHand::clear();
        NetworkHooks::forgetHandler();
        if (GameVersion::isLatest()) InterfacePainter::clearRecording();
    }
    originalUpdate(clientInstance, firstFlag, secondFlag);
}

void GameHooks::tickByTime(LocalPlayer* player) {
    const Clock::time_point now = Clock::now();
    if (now - lastTick < TickLength) return;
    lastTick = now - lastTick > TickLength * MostLateTicks ? now : lastTick + TickLength;
    tick(player);
}

void GameHooks::recordInterface() {
    InterfacePainter::beginRecording();
    ModuleManager::dispatch(&Module::onRenderInterface, nullptr);
    InterfacePainter::publishRecording();
}

void GameHooks::tick(LocalPlayer* player) {
    PlayerTick::runPending(player);
    FakePlayers::tick(player);
    GameMode* gameMode = player->getGameMode();
    MinedBlocks::tick(gameMode && gameMode->destroyProgress() > 0.0f);
    TotemPops::tick(player);
    ModuleManager::dispatch(&Module::onPriorityTick, player);
    ModuleManager::dispatch(&Module::onTick, player);
    CombatPause::advance();
    {
        HeldSlot held(player);
        if (!CombatPause::isActive(CombatPause::Attack)) ModuleManager::dispatch(&Module::onAttack, player, held);
        if (!CombatPause::isActive(CombatPause::Break)) ModuleManager::dispatch(&Module::onBreakCrystals, player, held);
        if (!CombatPause::isActive(CombatPause::Place)) ModuleManager::dispatch(&Module::onPlace, player, held);
    }
    ServerHand::tick(player);
}

void GameHooks::normalTickDetour(Actor* actor) {
    LocalPlayer* player = Client::getLocalPlayer();
    if (player && actor == player) tick(player);
    originalNormalTick(actor);
}

void GameHooks::lerpMotionDetour(Actor* actor, Vec3* motion) {
    const bool isKnockback = knockbackReturn && reinterpret_cast<uintptr_t>(_ReturnAddress()) == knockbackReturn;
    if (isKnockback && motion && LocalPlayer::isLocalPlayer(actor)) ModuleManager::dispatch(&Module::onKnockback, static_cast<LocalPlayer*>(actor), *motion);
    originalLerpMotion(actor, motion);
}

void GameHooks::motionPacketDetour(void* handler, const void* source, void* packet) {
    LocalPlayer* player = Client::getLocalPlayer();
    const bool isKnockback = packet && player && Memory::field<uint64_t>(packet, Offsets::SetActorMotionPacket::RuntimeId) == player->getRuntimeId();
    if (isKnockback) ModuleManager::dispatch(&Module::onKnockback, player, Memory::field<Vec3>(packet, Offsets::SetActorMotionPacket::Motion));
    originalMotionPacket(handler, source, packet);
}

uint64_t GameHooks::renderLevelDetour(LevelRenderer* levelRenderer, void* screenContext, void* frame) {
    LocalPlayer* player = Client::getLocalPlayer();
    if (player) ModuleManager::dispatch(&Module::onFrameStart, player);
    const uint64_t result = originalRenderLevel(levelRenderer, screenContext, frame);
    Camera::capture(Client::getClientInstance());
    if (player) {
        ModuleManager::dispatch(&Module::onFrameEnd, player);
        Mcr::begin(levelRenderer, screenContext);
        ModuleManager::dispatch(&Module::onRenderWorld);
        Mcr::flush();
    }
    return result;
}

bool GameHooks::install() {
    const bool updates = HookManager::create("ClientInstance::update", Scanner::find(Signatures::ClientInstanceUpdate), &updateDetour, &originalUpdate);
    if (GameVersion::isLatest()) {
        HookManager::create("LevelRenderer::renderLevel", Scanner::find(Signatures::LevelRendererRenderLevel), &renderLevelDetour, &originalRenderLevel);
        HookManager::create("Knockback", Scanner::find(Signatures::LatestMotionPacket), &motionPacketDetour, &originalMotionPacket);
        return updates;
    }
    if (const uintptr_t knockback = Scanner::find(Signatures::MotionPacketLerpMotion)) knockbackReturn = knockback + Offsets::SignatureMatch::KnockbackReturn;
    HookManager::create("LevelRenderer::renderLevel", Scanner::find(Signatures::LevelRendererRenderLevel), &renderLevelDetour, &originalRenderLevel);
    HookManager::create("Actor::normalTick", LocalPlayer::getVirtual(VtableIndices::Actor::NormalTick), &normalTickDetour, &originalNormalTick);
    HookManager::create("Actor::lerpMotion", LocalPlayer::getVirtual(VtableIndices::Actor::LerpMotion), &lerpMotionDetour, &originalLerpMotion);
    return updates;
}
