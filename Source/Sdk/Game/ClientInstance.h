#pragma once

#include <Actor/LocalPlayer.h>
#include <Block/BlockSource.h>
#include <Math/Vector.h>
#include <Memory/Access.h>
#include <Memory/Offsets.h>
#include <Memory/VtableIndices.h>
#include "LevelRenderer.h"

class ClientInstance {
public:
    LocalPlayer* getLocalPlayer() {
        auto* actor = Memory::callVirtual<Actor*>(this, VtableIndices::ClientInstance::GetLocalPlayer);
        return GameVersion::isLatest() || LocalPlayer::isLocalPlayer(actor) ? static_cast<LocalPlayer*>(actor) : nullptr;
    }

    BlockSource* getRegion() {
        if (!GameVersion::isLatest()) return Memory::callVirtual<BlockSource*>(this, VtableIndices::ClientInstance::GetRegion);
        const LocalPlayer* player = getLocalPlayer();
        return player ? player->getRegion() : nullptr;
    }

    void grabMouse() { Memory::callVirtual<void>(this, VtableIndices::ClientInstance::GrabMouse); }
    void releaseMouse() { Memory::callVirtual<void>(this, VtableIndices::ClientInstance::ReleaseMouse); }
    void* getMinecraftGame() { return Memory::callVirtual<void*>(this, VtableIndices::ClientInstance::GetMinecraftGame); }

    bool isPlaying() {
        const void* game = getMinecraftGame();
        return game && Memory::field<bool>(game, Offsets::MinecraftGame::MouseGrabbed);
    }

    LevelRenderer* getLevelRenderer() const { return Memory::field<LevelRenderer*>(this, Offsets::ClientInstance::LevelRenderer); }
    const Matrix4& getViewMatrix() const { return Memory::field<Matrix4>(this, Offsets::ClientInstance::ViewMatrix); }

    Vec2 getScreenSize() const {
        const void* guiData = getGuiData();
        return guiData ? Memory::field<Vec2>(guiData, Offsets::GuiData::ScreenSize) : Vec2{};
    }

    float getGuiScale() const {
        const void* guiData = getGuiData();
        return guiData ? Memory::field<float>(guiData, Offsets::GuiData::GuiScale) : 0.0f;
    }

    Vec2 getFieldOfView() const {
        if (GameVersion::isLatest()) {
            const LevelRenderer* levelRenderer = getLevelRenderer();
            return levelRenderer ? levelRenderer->getFieldOfView() : Vec2{};
        }
        return { Memory::field<float>(this, Offsets::ClientInstance::FieldOfViewX), Memory::field<float>(this, Offsets::ClientInstance::FieldOfViewY) };
    }

private:
    const void* getGuiData() const { return Memory::field<const void*>(this, Offsets::ClientInstance::GuiData); }
};
