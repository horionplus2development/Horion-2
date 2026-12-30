#pragma once

#include <Actor/Abilities.h>
#include <Actor/ActorList.h>
#include <Actor/LocalPlayer.h>
#include <Actor/MoveInput.h>
#include <Block/BlockPlacer.h>
#include <Block/BlockRay.h>
#include <Block/BlockSource.h>
#include <Commands/CommandManager.h>
#include <Core/ActorRemover.h>
#include <Core/BoatSteps.h>
#include <Core/Client.h>
#include <Core/CombatPause.h>
#include <Core/FakePlayers.h>
#include <Core/Friends.h>
#include <Core/GameThread.h>
#include <Core/HoleBuilder.h>
#include <Core/Logger.h>
#include <Core/MeowNames.h>
#include <Core/MeowSpeech.h>
#include <Core/MeowWords.h>
#include <Core/MinedBlocks.h>
#include <Core/PlayerTick.h>
#include <Core/Shared.h>
#include <Core/TotemPops.h>
#include <Fonts/FontLibrary.h>
#include <Game/CameraComponent.h>
#include <Game/ClientInstance.h>
#include <Game/GameMode.h>
#include <Game/GameText.h>
#include <Game/Level.h>
#include <Hooks/BlockHooks.h>
#include <Hooks/InputHooks.h>
#include <Input/InputState.h>
#include <Input/KeyNames.h>
#include <Input/MovementKeys.h>
#include <Interface/ClickGuiScreen.h>
#include <Interface/Theme.h>
#include <Item/CopiedItemStack.h>
#include <Item/HeldSlot.h>
#include <Item/ItemEnchants.h>
#include <Item/ItemPainter.h>
#include <Item/ItemTags.h>
#include <Item/OwnedItemStack.h>
#include <Item/ServerHand.h>
#include <Math/Angle.h>
#include <Math/DamageMath.h>
#include <Math/Vector.h>
#include <Memory/CodePatch.h>
#include <Memory/GameVersion.h>
#include <Memory/Offsets.h>
#include <Memory/Scanner.h>
#include <Memory/Signatures.h>
#include <Network/InventoryAction.h>
#include <Network/OwnedPacket.h>
#include <Network/Packet.h>
#include <Network/PacketSender.h>
#include <Network/PlayerPackets.h>
#include <Renderer/Camera.h>
#include <Renderer/DamageBoxes.h>
#include <Renderer/EntityView.h>
#include <Renderer/InterfacePainter.h>
#include <Renderer/Painter.h>
#include <Renderer/ScreenScale.h>
#include <Renderer/WorldBox.h>
#include <Settings/ColorSetting.h>
#include <Settings/Setting.h>
#include <ImGui/Imgui.h>
#include <windows.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <format>
#include <limits>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <random>
#include <set>
#include <string>
#include <string_view>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

enum class Category { Combat, Movement, Render, World, Exploit, Player, Misc, Client };

inline constexpr std::pair<Category, const char*> Categories[] = {
    { Category::Combat, "Combat" },
    { Category::Movement, "Movement" },
    { Category::Render, "Render" },
    { Category::World, "World" },
    { Category::Exploit, "Exploit" },
    { Category::Player, "Player" },
    { Category::Misc, "Misc" },
    { Category::Client, "Client" },
};

class Module {
public:
    Module(std::string name, std::string description, Category category, int keybind = 0);
    virtual ~Module() = default;
    Module(const Module&) = delete;
    Module& operator=(const Module&) = delete;

    virtual void onEnable() {}
    virtual void onDisable() {}
    virtual void onUpdate(LocalPlayer*) {}
    virtual void onPriorityTick(LocalPlayer*) {}
    virtual void onTick(LocalPlayer*) {}
    virtual void onAttack(LocalPlayer*, HeldSlot&) {}
    virtual void onBreakCrystals(LocalPlayer*, HeldSlot&) {}
    virtual void onPlace(LocalPlayer*, HeldSlot&) {}
    virtual void onRender() {}
    virtual void onFrameStart(LocalPlayer*) {}
    virtual void onFrameEnd(LocalPlayer*) {}
    virtual void onRenderWorld() {}
    virtual bool drawsInterface() const { return false; }
    virtual void onRenderInterface(void*) {}
    virtual bool drawsItems() const { return false; }
    virtual void onRenderItems(void*) {}
    virtual void onMousePress(MouseButton, bool&) {}
    virtual void onKnockback(LocalPlayer*, Vec3&) {}
    virtual void onSendPacket(Packet&, bool&) {}
    virtual void onInputSent(LocalPlayer*) {}
    virtual void onReceivePacket(Packet&, bool&) {}
    virtual void onTotemPop(Actor*) {}
    virtual void onStartMining(GameMode&, const BlockPos&, uint8_t, bool&) {}
    virtual void onBreakSent(LocalPlayer*, const BlockPos&) {}
    virtual void onStopMining(const BlockPos&, bool&) {}
    virtual void onInteract(CombatPause::Phase) {}
    virtual void onKeybind() { setEnabled(!enabled); }

    void setEnabled(bool state);
    bool isEnabled() const { return enabled; }
    bool isSupported() const { return worksOnLatest || !GameVersion::isLatest(); }
    int getKeybind() const { return keybind; }
    void setKeybind(int key) { keybind = key; }
    const std::string& getName() const { return name; }
    const std::string& getDescription() const { return description; }
    Category getCategory() const { return category; }
    const std::vector<std::unique_ptr<Setting>>& getSettings() const { return settings; }
    bool isHidden() const { return hidden->value; }
    std::string getStatus() const;

protected:
    template <typename Type, typename... Arguments> Type* add(Arguments&&... arguments) {
        auto setting = std::make_unique<Type>(std::forward<Arguments>(arguments)...);
        Type* pointer = setting.get();
        settings.push_back(std::move(setting));
        return pointer;
    }

    static bool isDue(int& ticksLeft);
    void resetSliders();
    void setStatus(std::string text);

    bool worksOnLatest = false;

private:
    const std::string name;
    const std::string description;
    const Category category;
    std::atomic<int> keybind;
    std::atomic<bool> enabled = false;
    std::vector<std::unique_ptr<Setting>> settings;
    ToggleSetting* hidden;
    mutable std::mutex statusMutex;
    std::string status;
};

#include <Combat/AntiTotem.h>
#include <Combat/AutoCity.h>
#include <Combat/CrystalAura.h>
#include <Combat/KillAura.h>
#include <Combat/PistonCrystal.h>
#include <Combat/Switcher.h>
#include <Exploit/UwUKek.h>
#include <Misc/Freecam.h>
#include <Modules/ModuleManager.h>
#include <Movement/EntityFly.h>
#include <Movement/Fly.h>
#include <Movement/Jetpack.h>
#include <Movement/LongJump.h>
#include <Movement/NoClip.h>
#include <Player/AutoXp.h>
#include <Render/ArrayList.h>
#include <Render/Interface.h>
#include <Render/Notifications.h>
#include <Render/Watermark.h>
#include <World/PacketMine.h>
