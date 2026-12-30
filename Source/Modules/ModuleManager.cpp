#include "ModuleManager.h"
#include <Client/ClickGui.h>
#include <Client/ClientTheme.h>
#include <Combat/AnchorAura.h>
#include <Combat/AntiAntiCity.h>
#include <Combat/AntiCity.h>
#include <Combat/AntiPistonCrystal.h>
#include <Combat/AntiTotem.h>
#include <Combat/Auto32k.h>
#include <Combat/AutoCity.h>
#include <Combat/AutoHoleFiller.h>
#include <Combat/Burrow.h>
#include <Combat/CrystalAura.h>
#include <Combat/KillAura.h>
#include <Combat/PistonCrystal.h>
#include <Combat/Surround.h>
#include <Combat/Switcher.h>
#include <Combat/WizardAutoCrystal.h>
#include <Core/Logger.h>
#include <Exploit/Bannering.h>
#include <Exploit/Blink.h>
#include <Exploit/KitSpoof.h>
#include <Exploit/ThirtyTwoK.h>
#include <Exploit/UwUKek.h>
#include <Misc/AntiLag.h>
#include <Misc/AutoKit.h>
#include <Misc/Chat.h>
#include <Misc/DeviceIdSpoofer.h>
#include <Misc/EditionFaker.h>
#include <Misc/Freecam.h>
#include <Misc/Meow.h>
#include <Misc/NameSpoofer.h>
#include <Misc/NoPacket.h>
#include <Misc/Offlog.h>
#include <Misc/PopCounter.h>
#include <Movement/AirJump.h>
#include <Movement/AutoSneak.h>
#include <Movement/AutoSprint.h>
#include <Movement/ElytraFly.h>
#include <Movement/EntityControl.h>
#include <Movement/EntityFly.h>
#include <Movement/EntitySpeed.h>
#include <Movement/FastStop.h>
#include <Movement/Fly.h>
#include <Movement/Glide.h>
#include <Movement/HighJump.h>
#include <Movement/InventoryMove.h>
#include <Movement/Jetpack.h>
#include <Movement/LongJump.h>
#include <Movement/NoClip.h>
#include <Movement/NoSlowDown.h>
#include <Movement/Phase.h>
#include <Movement/Speed.h>
#include <Movement/Strafe.h>
#include <Movement/ToggleSneak.h>
#include <Movement/Velocity.h>
#include <Player/AntiCrystal.h>
#include <Player/AntiImmobile.h>
#include <Player/AutoTotem.h>
#include <Player/AutoXp.h>
#include <Player/BlockReach.h>
#include <Player/ClickTp.h>
#include <Player/Clip.h>
#include <Player/FastEat.h>
#include <Player/MidClick.h>
#include <Player/NoSwing.h>
#include <Player/Replenish.h>
#include <Render/ArrayList.h>
#include <Render/BreakIndicators.h>
#include <Render/ChatOffset.h>
#include <Render/ChunkBorders.h>
#include <Render/EatBob.h>
#include <Render/Esp.h>
#include <Render/FluxSwing.h>
#include <Render/Fullbright.h>
#include <Render/HoleEsp.h>
#include <Render/Hud.h>
#include <Render/Interface.h>
#include <Render/ItemPhysics.h>
#include <Render/NameTags.h>
#include <Render/NoHurtcam.h>
#include <Render/NoRender.h>
#include <Render/Notifications.h>
#include <Render/Search.h>
#include <Render/Swing.h>
#include <Render/TimeChanger.h>
#include <Render/Tracers.h>
#include <Render/ViewModel.h>
#include <Render/Watermark.h>
#include <Render/Welcome.h>
#include <World/PacketMine.h>
#include <World/Scaffold.h>
#include <algorithm>

void ModuleManager::initialize() {
    modules.push_back(std::make_unique<Velocity>());
    modules.push_back(std::make_unique<NoSlowDown>());
    modules.push_back(std::make_unique<AntiCrystal>());
    modules.push_back(std::make_unique<AutoTotem>());
    modules.push_back(std::make_unique<AutoXp>());
    modules.push_back(std::make_unique<PacketMine>());
    modules.push_back(std::make_unique<AnchorAura>());
    modules.push_back(std::make_unique<AntiAntiCity>());
    modules.push_back(std::make_unique<AntiCity>());
    modules.push_back(std::make_unique<AntiPistonCrystal>());
    modules.push_back(std::make_unique<Auto32k>());
    modules.push_back(std::make_unique<AutoCity>());
    modules.push_back(std::make_unique<AutoHoleFiller>());
    modules.push_back(std::make_unique<Burrow>());
    modules.push_back(std::make_unique<CrystalAura>());
    modules.push_back(std::make_unique<KillAura>());
    modules.push_back(std::make_unique<AntiTotem>());
    modules.push_back(std::make_unique<PistonCrystal>());
    modules.push_back(std::make_unique<Surround>());
    modules.push_back(std::make_unique<Switcher>());
    modules.push_back(std::make_unique<WizardAutoCrystal>());
    modules.push_back(std::make_unique<AirJump>());
    modules.push_back(std::make_unique<AutoSneak>());
    modules.push_back(std::make_unique<AutoSprint>());
    modules.push_back(std::make_unique<ElytraFly>());
    modules.push_back(std::make_unique<EntityControl>());
    modules.push_back(std::make_unique<EntityFly>());
    modules.push_back(std::make_unique<EntitySpeed>());
    modules.push_back(std::make_unique<FastStop>());
    modules.push_back(std::make_unique<Fly>());
    modules.push_back(std::make_unique<Glide>());
    modules.push_back(std::make_unique<HighJump>());
    modules.push_back(std::make_unique<InventoryMove>());
    modules.push_back(std::make_unique<Jetpack>());
    modules.push_back(std::make_unique<LongJump>());
    modules.push_back(std::make_unique<NoClip>());
    modules.push_back(std::make_unique<Phase>());
    modules.push_back(std::make_unique<Speed>());
    modules.push_back(std::make_unique<Strafe>());
    modules.push_back(std::make_unique<ToggleSneak>());
    modules.push_back(std::make_unique<AntiImmobile>());
    modules.push_back(std::make_unique<BlockReach>());
    modules.push_back(std::make_unique<ClickTp>());
    modules.push_back(std::make_unique<Clip>());
    modules.push_back(std::make_unique<FastEat>());
    modules.push_back(std::make_unique<MidClick>());
    modules.push_back(std::make_unique<NoSwing>());
    modules.push_back(std::make_unique<Replenish>());
    modules.push_back(std::make_unique<AntiLag>());
    modules.push_back(std::make_unique<AutoKit>());
    modules.push_back(std::make_unique<Chat>());
    modules.push_back(std::make_unique<DeviceIdSpoofer>());
    modules.push_back(std::make_unique<EditionFaker>());
    modules.push_back(std::make_unique<Freecam>());
    modules.push_back(std::make_unique<Meow>());
    modules.push_back(std::make_unique<NameSpoofer>());
    modules.push_back(std::make_unique<NoPacket>());
    modules.push_back(std::make_unique<Offlog>());
    modules.push_back(std::make_unique<PopCounter>());
    modules.push_back(std::make_unique<ThirtyTwoK>());
    modules.push_back(std::make_unique<UwUKek>());
    modules.push_back(std::make_unique<Scaffold>());
    modules.push_back(std::make_unique<ArrayList>());
    modules.push_back(std::make_unique<BreakIndicators>());
    modules.push_back(std::make_unique<ChatOffset>());
    modules.push_back(std::make_unique<ChunkBorders>());
    modules.push_back(std::make_unique<HoleEsp>());
    modules.push_back(std::make_unique<EatBob>());
    modules.push_back(std::make_unique<Esp>());
    modules.push_back(std::make_unique<FluxSwing>());
    modules.push_back(std::make_unique<Swing>());
    modules.push_back(std::make_unique<Fullbright>());
    modules.push_back(std::make_unique<Interface>());
    modules.push_back(std::make_unique<ItemPhysics>());
    modules.push_back(std::make_unique<NameTags>());
    modules.push_back(std::make_unique<NoHurtcam>());
    modules.push_back(std::make_unique<NoRender>());
    modules.push_back(std::make_unique<Notifications>());
    modules.push_back(std::make_unique<Search>());
    modules.push_back(std::make_unique<TimeChanger>());
    modules.push_back(std::make_unique<Tracers>());
    modules.push_back(std::make_unique<ViewModel>());
    modules.push_back(std::make_unique<Watermark>());
    modules.push_back(std::make_unique<Welcome>());
    modules.push_back(std::make_unique<Hud>());
    modules.push_back(std::make_unique<Bannering>());
    modules.push_back(std::make_unique<Blink>());
    modules.push_back(std::make_unique<KitSpoof>());
    modules.push_back(std::make_unique<ClickGui>());
    modules.push_back(std::make_unique<ClientTheme>());
    std::sort(modules.begin(), modules.end(), [](const auto& first, const auto& second) { return first->getName() < second->getName(); });
    get<Hud>()->setEnabled(true);
}

void ModuleManager::disableAll() {
    for (const auto& module : modules) module->setEnabled(false);
}

std::string ModuleManager::simplify(const std::string& text) {
    std::string simple;
    for (const unsigned char letter : text) {
        if (std::isalnum(letter)) simple += static_cast<char>(std::tolower(letter));
    }
    return simple;
}

Module* ModuleManager::find(const std::string& name) {
    const std::string wanted = simplify(name);
    for (const auto& module : modules) {
        if (module->isSupported() && simplify(module->getName()) == wanted) return module.get();
    }
    return nullptr;
}

void ModuleManager::handleKeybind(int key) {
    for (const auto& module : modules) {
        if (module->getKeybind() == key && module->isSupported()) module->onKeybind();
    }
}

void ModuleManager::disableFaulty(Module& module) {
    Logger::error("{} failed and was turned off", module.getName());
    module.setEnabled(false);
}
