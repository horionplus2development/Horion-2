#pragma once

#include "Versioned.h"
#include <string_view>

class Signatures {
public:
    static constexpr Signature ClientInstanceUpdate{
        "48 89 5C 24 10 48 89 74 24 18 55 57 41 54 41 56 41 57 48 8D AC 24 F0 FA FF FF",
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC 08 05 00 00 48 8D AC 24 80 00 00 00 0F 29 B5 70 04 00 00 48 C7 85 68 04 00 00 FE FF FF FF 45 89 C6 89 D3 48 89 CE"
    };
    static constexpr std::string_view KeyMap = "48 83 EC 48 0F B6 C1 4C 8D 05 ? ? ? ? 89 54 24 20";
    static constexpr std::string_view KeyMouse = "48 8B C4 48 89 58 08 48 89 68 10 48 89 70 18 57 41 54 41 55 41 56 41 57 48 83 EC 60";
    static constexpr Signature SendChatMessage{
        "48 89 5C 24 18 55 56 57 41 54 41 55 41 56 41 57 48 8D AC 24 10 FE FF FF 48 81 EC F0 02 00 00 48 8B 05 ? ? ? ? 48 33 C4 48 89 85 E0 01 00 00 48 89 54 24 38",
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC 28 03 00 00 48 8D AC 24 80 00 00 00 48 C7 85 A0 02 00 00 FE FF FF FF 48 89 95 88 02 00 00 48 89 CE"
    };
    static constexpr std::string_view LatestGrabMouse =
        "55 56 57 53 48 83 EC 48 48 8D 6C 24 40 48 C7 45 00 FE FF FF FF 80 B9 00 02 00 00 00 0F 85 ? ? ? ? 48 89 CE 48 83 C1 30 48 8B 46 30";
    static constexpr Signature LocalPlayerVtable{ "48 8B D9 48 8D 05 ? ? ? ? 48 89 01 B8 37 00 00 00 8D 50 FA", "48 8D 05 ? ? ? ? 48 89 01 4C 8D B1 68 0F 00 00" };

    static constexpr std::string_view LatestBlockReach = "56 57 48 83 EC 28 8B 02 83 F8 01 74 14 83 F8 03 74 05";
    static constexpr std::string_view LatestViewDirection =
        "41 56 56 57 53 48 81 EC 98 00 00 00 44 0F 29 A4 24 80 00 00 00 44 0F 29 5C 24 70 44 0F 29 54 24 60 44 0F 29 4C 24 50 44 0F 29 44 24 40 0F 29 7C 24 30 0F 29 74 24 20 0F 28 F2";
    static constexpr std::string_view LatestSwingTranslation = "41 0F 11 47 30 C6 46 78 01 41";
    static constexpr std::string_view LatestToolSwingTranslation = "0F 58 E8 0F 58 EC 41 0F 10 47 30 0F 58 C5 41 0F 11 47 30 48 89 D9 E8";
    static constexpr std::string_view LatestHandsRender =
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC 68 02 00 00 48 8D AC 24 80 00 00 00 44 0F 29 A5 D0 01 00 00 44 0F 29 9D C0 01 00 00 44 0F 29 95 B0 01 00 00 44 0F 29 8D A0 01 00 00 44 0F 29 85 90 01 00 00 0F 29 BD 80 01 00 00 0F 29 B5 70 01 00 00 48 C7 85 68 01 00 00 FE FF FF FF 44 88 8D FF 00 00 00";
    static constexpr std::string_view LatestOffhandItem =
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC E8 01 00 00 48 8D AC 24 80 00 00 00 44 0F 29 8D 50 01 00 00 44 0F 29 85 40 01 00 00 0F 29 BD 30 01 00 00 0F 29 B5 20 01 00 00 48 C7 85 18 01 00 00 FE FF FF FF 4D 89 C5";
    static constexpr std::string_view LatestOffhandBlock =
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC 88 02 00 00 48 8D AC 24 80 00 00 00 48 C7 85 00 02 00 00 FE FF FF FF 4D 89 CE";
    static constexpr std::string_view LatestMainHandItem =
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC 18 02 00 00 48 8D AC 24 80 00 00 00 44 0F 29 95 80 01 00 00 44 0F 29 8D 70 01 00 00 44 0F 29 85 60 01 00 00 0F 29 BD 50 01 00 00 0F 29 B5 40 01 00 00 48 C7 85 38 01 00 00 FE FF FF FF 4C 89 CE";
    static constexpr std::string_view LatestCreateTransaction = "55 41 56 56 57 53 48 83 EC 50 48 8D 6C 24 50 0F 29 75 F0 48 C7 45 E8 FE FF FF FF 48 89 CE 83 FA 04";
    static constexpr std::string_view LatestAddInventoryAction =
        "55 41 57 41 56 41 54 56 57 53 48 81 EC 60 02 00 00 48 8D AC 24 80 00 00 00 48 C7 85 D8 01 00 00 FE FF FF FF 48 89 D7 48 89 CE 8B 02";
    static constexpr std::string_view LatestIsSameItem = "41 57 41 56 41 54 56 57 55 53 48 83 EC 20 48 89 D6 48 89 CF 4C 8D 35 ? ? ? ?";
    static constexpr std::string_view LatestAttack =
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC 78 06 00 00 48 8D AC 24 80 00 00 00 48 C7 85 F0 05 00 00 FE FF FF FF 44 89 CB";
    static constexpr std::string_view LatestCopyTags =
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC D8 00 00 00 48 8D AC 24 80 00 00 00 0F 29 75 40 48 C7 45 38 FE FF FF FF 48 89 D6 48 8B 41 08";
    static constexpr std::string_view LatestEmptyItem = "48 83 EC 28 E8 ? ? ? ? 0F B6 50 22";
    static constexpr std::string_view LatestDestroyRate = "56 48 83 EC 50 48 89 CE 48 8D 41 08";
    static constexpr std::string_view LatestItemSlowdown = "F3 0F 10 02 F3 0F 59 C0 F2 41 0F 10 48 24 0F 14 C0 0F 59 C1";
    static constexpr std::string_view LatestBlockSlowdown = "F2 0F 10 01 0F 57 D2 0F 2E C2 F3 0F 10 49 08 75 18 7A 16 0F 28 D8";
    static constexpr std::string_view LatestGroundFriction = "56 49 8B 01 41 8B 49 08 49 8B 30 45 8B 40 08 45 89 C1 41 81 E1 FF FF 03 00";
    static constexpr std::string_view LatestMoveVector = "48 83 EC 18 0F 29 34 24 48 89 C8 F2 0F 10 4A 04 0F 57 C0 0F 2E C8";
    static constexpr std::string_view LatestStopGliding =
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC D8 02 00 00 48 8D AC 24 80 00 00 00 44 0F 29 85 40 02 00 00 0F 29 BD 30 02 00 00 0F 29 B5 20 02 00 00 48 C7 85 18 02 00 00 FE FF FF FF 48 89 CE";
    static constexpr std::string_view LatestMotionPacket =
        "55 41 57 41 56 41 55 41 54 56 57 53 48 83 EC 58 48 8D 6C 24 50 48 C7 45 00 FE FF FF FF 48 8B 81 D8 02 00 00 48 85 C0 0F 84 ? ? ? ? 80 38 01 0F 85 ? ? ? ? 4C 89 C6 48 8B 91 E8 02 00 00 48 8B 02 48 8B 80 00 0B 00 00 48 89 CF 48 89 D1 FF 15 ? ? ? ? 84 C0 0F 85 ? ? ? ? 48 89 F9 48 8B 87 D8 02 00 00 48 85 C0 75 14 48 8B 05 ? ? ? ? C7 00 DE C0 AD DE 48 8B 81 D8 02 00 00 80 38 00 75 0D 48 8B 05 ? ? ? ? C7 00 DE C0 AD DE 48 8B 89 E8 02 00 00 48 8B 56 30 48 8B 01 48 8B 80 00 02 00 00 45 31 C0 FF 15 ? ? ? ? 48 85 C0 0F 84 ? ? ? ? 48 8B 50 10";

    static constexpr std::string_view MotionPacketLerpMotion = "48 8D 57 38 48 8B CE 48";
    static constexpr Signature LevelRendererRenderLevel{ "48 89 5C 24 10 55 56 57 48 81 EC F0 02 00 00",
        "55 41 57 41 56 41 54 56 57 53 48 81 EC E0 01 00 00 48 8D AC 24 80 00 00 00 44 0F 29 9D 50 01 00 00" };
    static constexpr std::string_view ApplyGroundFriction = "48 89 5C 24 08 55 56 57 41 56 41 57 48 83 EC 30 48 8B 84 24 90 00 00 00";
    static constexpr Signature GameModeVtable{ "48 8D 05 ? ? ? ? 48 89 01 48 89 51 08 48 C7 41 ? ? ? ? ? C7 41 ? ? ? ? ?",
        "48 8D 05 ? ? ? ? 48 89 01 48 89 51 08 48 C7 41 10 FF FF FF FF C7 41 18 FF FF FF FF" };
    static constexpr std::string_view GameModeBaseUseItem =
        "48 89 5C 24 ? 48 89 74 24 ? 55 57 41 56 48 8D 6C 24 ? 48 81 EC 70 01 00 00 48 8B 05 ? ? ? ? 48 33 C4 48 89 45 60 48 8B F2 48 8B F9 45 33 F6 4C 89 75 08 48 8D 4D 08 E8 ? ? ? ? 90 48 8B 5F 08 48 85 DB 74";
    static constexpr std::string_view GameModeGetDestroyRate = "48 89 5C 24 ? 57 48 83 EC 30 48 8B F9 0F 29 74 24 ? 48 8B 49 08 E8";
    static constexpr Signature ClientNetworkHandlerVtable{ "48 8D 05 ? ? ? ? 48 89 07 48 8D 05 ? ? ? ? 48 89 87 30 01 00 00",
        "48 8D 05 ? ? ? ? 48 89 01 48 8D 05 ? ? ? ? 48 89 81 C0 02 00 00" };

    static constexpr std::string_view MobGetOffhandItem = "48 83 EC 38 8B 41 18 48 8D 54 24 20 48 8B 49 10 89 44 24 20 E8 ? ? ? ? 48 85 C0 74 1A";
    static constexpr std::string_view TryGetRuntimeIdCall = "89 54 24 24 48 8D 54 24 24 48 8B 4F 10 E8 ? ? ? ?";
    static constexpr Signature CreatePacket{ "40 53 48 83 EC 30 45 33 C0 48 8B D9 81 FA 37 01 00 00", "56 48 83 EC 20 48 89 CE 81 FA 70 01 00 00 77 12 89 D0" };

    static constexpr Signature ItemStackCopyConstructor{
        "48 89 5C 24 08 57 48 83 EC 20 48 8B DA 48 8B F9 E8 ? ? ? ? 48 8D 8F 88 00 00 00 48 8D 05 ? ? ? ? 48 89 07 48 8D 93 88 00 00 00 C7 01 00 00 00 00 C6 41 10 00 E8 ? ? ? ? 48 8B 5C 24 30",
        "56 57 48 83 EC 28 48 89 D6 48 89 CF E8 ? ? ? ? 48 8D 05 ? ? ? ? 48 89 07 48 8D 87 80 00 00 00"
    };
    static constexpr std::string_view ItemStackReadEnchants = "48 89 5C 24 18 55 56 57 48 81 EC F0 00 00 00 48 8B F2 48 8B E9 48 89 54 24 40 33 FF 89 7C 24 30 E8";
    static constexpr std::string_view ItemStackWriteEnchants = "48 89 5C 24 18 57 48 83 EC 70 48 8B FA 4C 8B C1 48 8B 41 08 48 85 C0 74 29 48 83 38 00 74 23";
    static constexpr std::string_view ItemStackConstructor = "48 89 4C 24 08 53 48 83 EC 50 48 8B D9 48 8D 05 ? ? ? ? 48 89 01 33 C0";
    static constexpr std::string_view MobEquipmentPacketConstructor =
        "48 89 5C 24 08 48 89 74 24 10 57 48 81 EC 90 00 00 00 41 8B F9 48 8B DA 48 8B F1 49 8B D0 48 8D 4C 24 30 E8 ? ? ? ? 90 0F B6 94 24 C8 00 00";
    static constexpr std::string_view InventoryTransactionPacketConstructor = "40 53 48 83 EC 20 45 33 C9 C7 41 08 02 00 00 00 4C 89 49 18 48 8D 05 ? ? ? ? 48 89 01";
    static constexpr std::string_view ItemUseOnActorTransactionConstructor = "48 89 5C 24 10 57 48 83 EC 20 48 8D 59 10 C7 41 08 03 00 00 00 48 8D 05";
    static constexpr std::string_view ItemUseTransactionConstructor = "48 89 5C 24 10 57 48 83 EC 20 48 8D 59 10 C7 41 08 02 00 00 00 48 8D 05";
    static constexpr std::string_view BlockSourceGetSeenPercent =
        "40 55 57 41 54 41 55 41 56 41 57 48 81 EC A8 01 00 00 48 8B 05 ? ? ? ? 48 33 C4 48 89 84 24 F0 00 00 00 F3 0F 10 02 49 8D 68 0C";
    static constexpr Signature NetworkItemStackDescriptorConstructor{
        "48 89 5C 24 18 55 56 57 41 56 41 57 48 83 EC 60 48 8B 05 ? ? ? ? 48 33 C4 48 89 44 24 50 48 8B FA 48 8B F1 48 89 4C 24 28",
        "55 56 57 53 48 83 EC 68 48 8D 6C 24 60 48 C7 45 00 FE FF FF FF 48 89 D6 48 89 CB 0F B6 7A 22"
    };
    static constexpr Signature InventoryActionConstructor{ "48 89 5C 24 10 48 89 6C 24 18 48 89 4C 24 08 56 57 41 57 48 83 EC 20 49 8B F1 48 8B E9",
        "55 41 56 56 57 53 48 83 EC 50 48 8D 6C 24 50 48 C7 45 F8 FE FF FF FF 4C 89 CB 48 89 CE" };
    static constexpr Signature InventoryActionDestructor{ "48 89 5C 24 08 57 48 83 EC 20 48 8B D9 48 81 C1 F8 01 00 00 48 0F BE 41 10 48 83 C0 01",
        "56 57 53 48 83 EC 30 48 89 CE 48 8D B9 68 01 00 00" };
    static constexpr std::string_view InventoryTransactionAddAction =
        "48 89 5C 24 18 48 89 74 24 20 55 57 41 54 41 56 41 57 48 8D AC 24 A0 FE FF FF 48 81 EC 60 02 00 00 4C 8B F2";

    static constexpr std::string_view ActorGetNameTag = "48 83 EC ? 48 8B 81 ? ? ? ? 48 85 C0 74 3B 48 8B 08 BA ? ? ? ? 48 8B 40 ? 48 2B C1 48 C1 F8 ? 66 3B D0 73 17";
    static constexpr std::string_view TryGetActorTypeComponent = "4C 8B 41 48 4C 8B C9 48 8B 41 50 4C 8B 51 68 49 2B C0 48 C1 F8 03 48 FF C8 25 14 AD F3 51";
    static constexpr std::string_view TryGetRenderPositionCall = "49 8B 4E 10 E8 ? ? ? ? F3 0F 10 05 ? ? ? ? F3 0F 11 00";
    static constexpr std::string_view TryGetEquipmentCall = "E8 ? ? ? ? 48 85 C0 74 32 48 8B 08 48 8B 01";
    static constexpr std::string_view TryGetMoveInputCall = "E8 ? ? ? ? 48 8B C8 48 85 C0 74 0B E8 ? ? ? ? 33 C0 48 89 41 34 48 83 C4 28";
    static constexpr std::string_view TryGetAbilities = "4C 8B 41 48 4C 8B C9 48 8B 41 50 4C 8B 51 68 49 2B C0 48 C1 F8 03 48 FF C8 25 FD 61 00 0D";
    static constexpr std::string_view IsInWaterCall = "89 44 24 30 E8 ? ? ? ? 84 C0 75 0C 48 8B CB";
    static constexpr std::string_view IsInLavaCall = "89 44 24 30 E8 ? ? ? ? BA 02 00 00 00 48 8B CB";
    static constexpr Signature StartGlidingIntent{
        "80 BA 80 00 00 00 00 74 ? 41 80 78 11 00 75 ? 48 8B 44 24 28 80 78 23 00 75 ? 80 78 22 00 75 ? 49 81 09 00 80 00 00 C6 40 23 01 C3",
        "F6 42 60 10 74 1E 48 8B 44 24 28 41 0F B6 48 15 0A 48 23 75 0F"
    };
    static constexpr std::string_view StopGlidingIntent = "48 89 5C 24 08 57 48 83 EC 30 48 8B 9C 24 B0 00 00 00 49 8B F9 4C 8B DA 80 7B 23 00 0F 84 ? ? ? ? 49 8B C8 E8";
    static constexpr Signature StopGlidingActionClient{
        "48 83 EC 38 8B 02 4C 8B D1 48 0F BA E0 10 73 ? 49 8B 00 48 0F BA E0 20 73 ? 48 B9 FF FF FF FF FE FF FF FF 48 23 C1 49 89 00 49 83 09 01",
        "48 83 EC 28 F6 42 02 01 0F 84 ? ? ? ? 48 8B 54 24 50 49 8B 00"
    };
    static constexpr std::string_view IsOnGroundCall = "E8 ? ? ? ? 88 44 24 34 8B 47 18 89 44 24 30";
    static constexpr std::string_view HeadRotationGetter = "48 83 EC 28 8B 41 18 48 8D 54 24 30 48 8B 49 10 0F 28 D1 89 44 24 30 E8 ? ? ? ? 48 85 C0 74 17";
    static constexpr std::string_view AssureActorOwnerCall = "39 82 60 01 00 00 0F 85 ? ? ? ? 48 8D 4A 30 BA ? ? ? ? E8 ? ? ? ?";
    static constexpr std::string_view ActorGetVehicle = "40 53 48 83 EC 30 8B 41 18 48 8D 54 24 20 48 8B D9 89 44 24 20 48 8B 49 10 E8 ? ? ? ? 4C 8B C8";
    static constexpr std::string_view UpdateMoveVector =
        "48 89 5C 24 08 55 56 57 41 54 41 55 41 56 41 57 48 83 EC 50 48 8B 84 24 B8 00 00 00 49 8B F1 48 8B BC 24 B0 00 00 00 4D 8B F8 4C 8B A4 24 C0 00 00 00";
    static constexpr Signature IsMovementInputAllowed{ "48 8B 49 08 48 8B 01 48 8B 80 70 05 00 00 48 FF 25",
        "48 8B 49 08 48 8B 01 48 8B 80 28 04 00 00 48 8B 15 ? ? ? ?" };
    static constexpr std::string_view LatestRotationFromCamera =
        "41 57 41 56 41 55 41 54 56 57 55 53 48 81 EC D8 00 00 00 44 0F 29 94 24 C0 00 00 00 44 0F 29 8C 24 B0 00 00 00 44 0F 29 84 24 A0 00 00 00 0F 29 BC 24 90 00 00 00 0F 29 B4 24 80 00 00 00 4C 89 C6";
    static constexpr std::string_view ActorRotationFromCamera = "4C 8B DC 49 89 73 10 49 89 7B 20 55 49 8D 6B A1 48 81 EC ? ? ? ? 48 8B";
    static constexpr std::string_view PlayerRotationUpdate = "40 57 48 83 EC 20 F3 0F 10 49 50";

    static constexpr Signature SetupCamera{ "40 55 56 57 41 57 48 8D 6C 24 B8 48", "41 57 41 56 41 54 56 57 53 48 81 EC E8 00 00 00 44 0F 29 9C 24 D0 00 00 00" };
    static constexpr Signature GetRenderCamera{ "48 89 5C 24 10 48 89 74 24 18 57 48 83 EC 70 48 8B 05 ? ? ? ? 48 33 C4 48 89 44 24 68 0F",
        "55 56 57 53 48 83 EC 58 48 8D 6C 24 50 48 C7 45 00 FE FF FF FF 48 8B 01 48 8B 80 68 04 00 00" };
    static constexpr Signature CameraDirectLookInput{ "40 53 48 83 EC 20 F3 41 0F 10 49 04", "56 48 83 EC 30 0F 29 74 24 20 4C 89 C6 F3 0F 10 05 ? ? ? ?" };
    static constexpr Signature CameraOrbitLookInput{ "48 89 5C 24 08 57 48 83 EC 30 49 8B 38 49", "56 48 83 EC 30 0F 29 74 24 20 4C 89 C6 F3 41 0F 10 09" };
    static constexpr std::string_view UpdatePlayerFromCamera = "48 89 5C 24 08 57 48 83 EC 20 48 8B F9 49 8B D9";
    static constexpr Signature ShouldRenderPlayerModel{
        "48 89 5C 24 10 48 89 74 24 18 48 89 7C 24 20 55 41 56 41 57 48 8D 6C 24 C0 48 81 EC 40 01 00 00 48 8B 05 ? ? ? ? 48 33 C4 48 89 45 30 0F",
        "55 56 57 48 83 EC 40 48 8D 6C 24 40 48 C7 45 F8 FE FF FF FF 48 89 CE 48 8B 01 48 8B 80 80 00 00 00"
    };
    static constexpr Signature ShouldRenderHand{ "48 89 5C 24 10 48 89 74 24 18 57 48 83 EC 70 48 8B 05 ? ? ? ? 48 33 C4 48 89 44 24 60 48 8B D9 48 8B 01",
        "56 57 48 83 EC 48 48 89 CE 48 8B 81 88 01 00 00" };
    static constexpr std::string_view ApplyTurnDelta = "48 89 5C 24 18 48 89 74 24 20 57 48 83 EC 40 8B 42";
    static constexpr Signature GameRendererPick{ "48 8B C4 48 89 58 18 55 56 57 41 54 41 55 41 56 41 57 48 8D A8 18 F8",
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC 28 06 00 00 48 8D AC 24 80 00 00 00 44 0F 29 8D 90 05 00 00" };
    static constexpr Signature GameRendererPickRange{ "40 53 48 83 EC 40 0F 29 74 24 30 48 8B D1 48 8B 81",
        "56 57 48 83 EC 38 48 89 CE 48 8B 05 ? ? ? ? 48 31 E0 48 89 44 24 30 48 8B 89 B0 0D 00 00" };
    static constexpr Signature InterpolatedEyePosition{ "48 89 5C 24 20 57 48 83 EC 70 48 8B DA 44", "41 56 56 57 53 48 83 EC 48 0F 29 74 24 30 0F 28 F2" };
    static constexpr Signature EntityHitResultConstructor{ "48 89 5C 24 08 48 89 74 24 10 57 48 83 EC 40 F2 0F 10 02",
        "41 57 41 56 56 57 53 48 83 EC 20 4C 89 CF 48 89 CE" };

    static constexpr Signature DimensionGetTimeOfDay{
        "44 8B C2 B8 F1 19 76 05 F7 EA C1 FA 09 8B C2 C1 E8 1F 03 D0 69 C2 C0 5D 00 00 44 2B C0 66 41 0F 6E C8 0F 5B C9 F3 0F 58 CA F3 0F 59 0D",
        "48 63 C2 48 69 C8 F1 19 76 05 48 89 CA 48 C1 EA 3F 48 C1 F9 29 01 D1 69 C9 C0 5D 00 00 29 C8 F3 0F 2A C0 F3 0F 58 C2"
    };
    static constexpr std::string_view CameraGetBobState =
        "40 53 56 57 48 81 EC 80 00 00 00 0F 29 74 24 70 0F 29 7C 24 60 48 8B 05 ? ? ? ? 48 33 C4 48 89 44 24 50 0F 28 FB 49 8B F0";
    static constexpr Signature BrightnessTextureUpdate{ "48 89 5C 24 10 48 89 74 24 18 57 48 83 EC 60 48 8B F2 48 8B D9 48 8B 79 18",
        "55 56 57 53 48 83 EC 48 48 8D 6C 24 40 48 C7 45 00 FE FF FF FF 48 89 D7 48 89 CE 48 8B 41 18" };
    static constexpr Signature BrightnessTextureRebuild{ "4D 85 C9 0F 84 4E 01 00 00 48 89 5C 24 10 55 56 57 48 83 EC 70",
        "55 41 56 56 57 53 48 81 EC 90 00 00 00 48 8D AC 24 80 00 00 00 0F 29 7D 00 0F 29 75 F0 48 C7 45 E8 FE FF FF FF 4D 85 C0" };
    static constexpr Signature ParticleSystemAddEffect{ "48 89 5C 24 18 57 48 81 EC 80 00 00 00 48 8B 05 ? ? ? ? 48 33 C4 48 89 44 24 70 49 8B F9",
        "55 56 57 48 81 EC B0 00 00 00 48 8D AC 24 80 00 00 00 48 C7 45 28 FE FF FF FF 48 89 D6 48 8B 45 70" };
    static constexpr std::string_view LatestAddParticle = "41 56 56 57 55 53 48 83 EC 40 0F 29 7C 24 30 0F 29 74 24 20 4C 8B B1 10 05 00 00";
    static constexpr std::string_view LatestSpawnEffect = "48 8B 81 10 05 00 00 48 8B 48 08";
    static constexpr std::string_view ParticleEngineAddParticle =
        "40 53 55 56 57 41 54 41 55 41 56 41 57 48 83 EC 68 48 8B 05 ? ? ? ? 48 33 C4 48 89 44 24 50 4D 8B F9 4D 8B F0 4C 63 EA";
    static constexpr std::string_view ScreenEffectsRender =
        "48 8B C4 55 53 56 57 41 54 41 55 41 56 41 57 48 8D A8 78 FD FF FF 48 81 EC 48 03 00 00 0F 29 70 A8 0F 29 78 98 44 0F 29 40 88";
    static constexpr Signature ScreenQuadDraw{ "40 55 53 56 57 41 54 41 56 41 57 48 8D AC 24 00 FC FF FF",
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC D8 02 00 00 48 8D AC 24 80 00 00 00 48 C7 85 50 02 00 00 FE FF FF FF 4D 89 CE" };
    static constexpr Signature InWallOverlayRender{
        "40 55 53 56 57 41 56 41 57 48 8D AC 24 F8 FE FF FF 48 81 EC 08 02 00 00 49 8B D9",
        "55 41 57 41 56 41 54 56 57 53 48 81 EC 60 03 00 00 48 8D AC 24 80 00 00 00 0F 29 BD D0 02 00 00 0F 29 B5 C0 02 00 00 48 C7 85 B8 02 00 00 FE FF FF FF 4C 89 C3"
    };
    static constexpr Signature LevelRendererExtractShadows{
        "48 8B C4 48 89 58 20 55 56 57 41 54 41 55 41 56 41 57 48 8D 68 A1 48 81 EC E0 00 00 00 0F 29 70 B8 0F 29 78 A8 44 0F 29 40 98 44 0F 29 48 88 44 0F 29 90 78 FF FF FF 48 8B 05 ? ? ? ? 48 33 C4 48 89 45 C7",
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC 68 0B 00 00 48 8D AC 24 80 00 00 00 44 0F 29 BD D0 0A 00 00"
    };
    static constexpr Signature DataDrivenRendererRender{
        "48 8B C4 48 89 58 20 55 56 57 41 54 41 55 41 56 41 57 48 8D 6C 24 A0 48 81 EC 60 01 00 00 0F 29 70 B8 0F 29 78 A8 44 0F 29 40 98 44 0F 29 48 88",
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC 48 01 00 00 48 8D AC 24 80 00 00 00 44 0F 29 85 B0 00 00 00 0F 29 BD A0 00 00 00 0F 29 B5 90 00 00 00 48 C7 85 88 00 00 00 FE FF FF FF 4C 89 C6"
    };
    static constexpr Signature DroppedItemRender{
        "48 8B C4 48 89 58 20 55 56 57 41 54 41 55 41 56 41 57 48 81 EC C0 00 00 00 0F 29 70 B8 0F 29 78 A8 44 0F 29 40 98 44 0F 29 48 88 49 8B D8 48 8B",
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC E8 01 00 00 48 8D AC 24 80 00 00 00 44 0F 29 95 50 01 00 00"
    };
    static constexpr Signature DroppedItemRenderModel{
        "45 85 C9 0F 8E A9 03 00 00 48 8B C4 48 89 58 08 55 56 57 41 54 41 55 41 56 41 57 48 81 EC B0 00 00 00 0F 29 70 B8 0F 29 78 A8 44 0F 29 40 98 44 0F 29 48 88 45 8B E1 4D 8B F8",
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC B8 00 00 00 48 8D AC 24 80 00 00 00 0F 29 7D 20 0F 29 75 10 48 C7 45 08 FE FF FF FF 4C 89 C3 48 89 D6"
    };
    static constexpr std::string_view FirstPersonItemTransform =
        "? ? ? ? ? 81 EC B0 00 00 00 48 89 68 F0 49 8B D9 48 89 70 E8 49 8B F0 48 89 78 E0 48 8B F9 4C 89 70 D8 49 8B C8";
    static constexpr Signature ItemUseTransform{
        "40 53 41 54 41 55 41 56 41 57 48 81 EC B0 00 00 00 48 8B 05 ? ? ? ? 48 33 C4 48 89 44 24 40 4D 8B E0 49 8B D9 4C 8B 41 40 4C 8B EA 4C 8B F1",
        "41 57 41 56 41 55 41 54 56 57 55 53 48 81 EC B8 00 00 00 44 0F 29 84 24 A0 00 00 00 0F 29 BC 24 90 00 00 00 0F 29 B4 24 80 00 00 00 48 8B 05 ? ? ? ?"
    };
    static constexpr Signature SwingDuration{
        "48 89 5C 24 10 57 48 83 EC 20 48 8B 15 ? ? ? ? 48 8B F9 33 DB E8 ? ? ? ? 84 C0 74 ? 48 8B 15 ? ? ? ? 48 8B CF E8 ? ? ? ? 8B 58 14 FF C3",
        "56 57 53 48 83 EC 20 89 D3 48 89 CE BA 03 00 00 00 E8 ? ? ? ?"
    };
    static constexpr std::string_view OffhandPosition = "40 55 56 57 48 83 EC 70 41 8B 40 18 48 8B FA 48 8B F1 89 44 24 30 49 8B 48 10 48 8D 54 24 30 49 8B E9";
    static constexpr std::string_view OffhandItemTransform =
        "40 53 48 83 EC 50 48 8B 02 0F 57 DB F3 0F 10 0D ? ? ? ? 48 8B DA 0F 29 74 24 40 F3 0F 10 35 ? ? ? ? 0F 29 7C 24 30";
    static constexpr std::string_view OffhandBlockTransform =
        "48 89 5C 24 08 48 89 74 24 20 57 48 83 EC 60 41 80 78 23 00 49 8B D8 0F 29 74 24 50 48 8B FA 0F 29 7C 24 40 48 8B F1";

    static constexpr Signature TessellatorBegin{ "48 89 5C 24 ? 56 48 83 EC ? 80 B9 ? ? ? ? ? 45 0F B6",
        "56 57 55 53 48 83 EC 38 48 8B 05 ? ? ? ? 48 31 E0 48 89 44 24 30 80 B9 A0 02 00 00 00" };
    static constexpr Signature TessellatorVertex{ "40 57 48 81 EC ? ? ? ? 0F 29 7C ? ? 48 8B 05 ? ? ? ? 48 33 C4 48 89 44 24 ? 8B 81",
        "41 57 41 56 41 55 41 54 56 57 55 53 48 83 EC 78 44 0F 29 4C 24 60 44 0F 29 44 24 50 0F 29 7C 24 40 0F 29 74 24 30 8B 81 98 02 00 00" };
    static constexpr std::string_view TessellatorColor = "80 B9 ? ? ? ? ? 4C 8B C1 75";
    static constexpr Signature RenderMeshImmediately{ "48 89 5C 24 ? 48 89 74 24 ? 57 48 81 EC ? ? ? ? 49 8B F8 48 8B DA 48 8B F1 80 BA ? ? ? ? ? 0F",
        "55 41 57 41 56 41 54 56 57 53 48 81 EC 40 04 00 00 48 8D AC 24 80 00 00 00 48 C7 85 B8 03 00 00 FE FF FF FF 80 BA 55 02 00 00 00" };
    static constexpr Signature MaterialGroupLoad{
        "48 89 4D 80 0F 57 C0 F3 0F 7F 85 80 00 00 00 48 8B 05 ? ? ? ? 48 8D 55 ? 48 8D 0D ? ? ? ? 48 8B 40 ? FF 15 ? ? ? ? 48 8B F8",
        "55 56 48 81 EC A8 00 00 00 48 8D AC 24 80 00 00 00 48 C7 45 20 FE FF FF FF 0F 57 C0"
    };

    static constexpr Signature ScreenViewSetupAndRender{
        "48 8B C4 48 89 58 18 55 56 57 41 54 41 55 41 56 41 57 48 8D A8 B8 FD FF FF 48 81 EC 10 03 00 00 0F 29 70 B8 0F 29 78 A8 48 8B 05 ? ? ? ? 48 33 C4 48 89 85 E0 01 00 00 4C 8B FA",
        "55 41 57 41 56 41 55 41 54 56 57 53 B8 48 12 00 00 E8 ? ? ? ? 48 29 C4 48 8D AC 24 80 00 00 00 44 0F 29 8D B0 11 00 00"
    };
    static constexpr std::string_view MinecraftUIRenderContextVtable = "48 8D 05 ? ? ? ? 48 89 01 48 89 51 08 4C 89 41 10 48 8B 02";
    static constexpr Signature InterfaceControlUpdatePosition{
        "48 89 5C 24 10 48 89 74 24 18 57 48 83 EC 60 0F 29 74 24 50 0F 29 7C 24 40 48 8B 05 ? ? ? ? 48 33 C4 48 89 44 24 30 48 8B F1 0F 57 F6 0F 57 FF",
        "55 56 57 48 83 EC 50 48 8D 6C 24 50 0F 29 75 F0 48 C7 45 E8 FE FF FF FF 48 89 CE 0F 57 F6"
    };
    static constexpr Signature InterfaceControlInvalidatePosition{ "48 89 5C 24 08 57 48 83 EC 20 80 49 75 10 48 8B B9 A8 00 00 00 48 8B 99 A0 00 00 00 48 3B DF 74 17",
        "56 57 48 83 EC 28 80 49 18 01" };
    static constexpr Signature HungerRendererRender{
        "48 89 5C 24 18 55 56 57 41 54 41 55 41 56 41 57 48 81 EC 80 00 00 00 0F 29 74 24 70 49 8B F1 4C 8B EA 48 8B D9 4C 8B B4 24 E8 00 00 00 80 79 15 00",
        "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC 88 00 00 00 48 8D AC 24 80 00 00 00 48 C7 45 00 FE FF FF FF 80 79 15 01"
    };
    static constexpr std::string_view LatestNameTagRender = "55 41 57 41 56 41 55 41 54 56 57 53 48 81 EC 28 02 00 00 48 8D AC 24 80 00 00 00 44 0F 29 A5 90 01 00 00";
    static constexpr std::string_view LatestDrawItemIcon = "55 41 57 41 56 41 54 56 57 53 48 81 EC 60 01 00 00 48 8D AC 24 80 00 00 00 44 0F 29 85 D0 00 00 00";
    static constexpr std::string_view NameTagRendererConstructor =
        "48 8D 05 ? ? ? ? 48 89 01 48 83 C1 10 0F 57 C0 0F 11 01 48 C7 41 10 00 00 00 00 48 C7 41 18 00 00 00 00 41 B8 0B 00 00 00 48 8D 15 ? ? ? ? E8";
    static constexpr std::string_view BaseActorRenderContextConstructor =
        "48 89 5C 24 10 48 89 6C 24 18 48 89 74 24 20 48 89 4C 24 08 57 48 83 EC 20 49 8B F8 48 8B DA 48 8B F1 48 8D 05 ? ? ? ? 48 89 01 33 ED";
    static constexpr std::string_view ItemRendererRenderGuiItem =
        "48 8B C4 53 55 56 57 41 54 41 55 41 56 41 57 48 81 EC F8 00 00 00 0F 29 70 A8 0F 29 78 98 48 8B 05 ? ? ? ?";
    static constexpr std::string_view ItemStackInit = "48 89 5C 24 18 55 56 57 41 54 41 56 48 83 EC 70";
    static constexpr std::string_view GetItemRegistry = "48 89 5C 24 10 57 48 83 EC 40 65 48 8B 04 25 58 00 00 00 48 8B D9 48 8B 38";
    static constexpr std::string_view ItemRegistryRefLock =
        "40 53 48 83 EC 40 48 8B DA 4C 8B C1 48 89 54 24 38 33 C0 89 44 24 30 0F 57 C9 0F 11 0A 48 89 02 48 89 42 08 48 8B 51 08";
    static constexpr std::string_view ItemRegistryLookupByName =
        "40 55 53 56 57 41 54 41 55 41 56 41 57 48 8D 6C 24 E1 48 81 EC F8 00 00 00 48 8B 05 ? ? ? ? 48 33 C4 48 89 45 07 4D 8B E8";
    static constexpr std::string_view ItemStackGetDestroySpeed =
        "48 8B C4 48 89 58 18 48 89 70 20 55 57 41 54 41 56 41 57 48 8D 68 A1 48 81 EC F0 00 00 00 0F 29 70 C8 4C 8B FA 4C 8B F1 33 FF 89 7C 24 20 48 8B 41 08 4C 8D 25";
    static constexpr std::string_view ItemGetDamageValue =
        "48 89 5C 24 08 57 48 83 EC 30 48 8B DA 48 85 D2 0F 84 ? ? ? ? 48 83 3D ? ? ? ? 10 48 8D 3D ? ? ? ? 48 8B C7 48 8D 54 24 20 48 0F 43";

    static constexpr Signature BuildConnectionRequest{
        "40 55 53 56 57 41 54 41 55 41 56 41 57 48 8D AC 24 E8 FE FF FF 48 81 EC 18 02 00 00 0F 29 B4 24 00 02 00 00 48 8B 05 ? ? ? ? 48 33 C4 48 89 85 F0 00 00 00 49 8B D9 48 89 55 68 48 89 4D 20 48 89 4D 18",
        "55 41 56 56 57 53 48 81 EC C0 01 00 00 48 8D AC 24 80 00 00 00 48 C7 85 38 01 00 00 FE FF FF FF 4C 89 CB"
    };
    static constexpr std::string_view AppPlatformCall = "E8 ? ? ? ? 90 48 8B B5 C0 00 00 00 48 85 F6 74 2A 48 83 3E 00 74 24 48 8B 06 48 8B 90 20 02 00 00";
};

class SystemNames {
public:
    static constexpr std::string_view ItemUseSlowdown = "ItemUseSlowdownApplySystem";
    static constexpr std::string_view BlockSlowdown = "BlockMovementSlowdownMultiplierSystem::applySlowdownOnMove";
};
