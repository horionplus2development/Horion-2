#include "HandHooks.h"
#include "HookManager.h"
#include "RenderHooks.h"
#include <Modules/ModuleManager.h>

HandHooks::LatestHand::LatestHand(void* context, ViewModel::Hand hand) : view(std::exchange(handView, std::nullopt)) {
    matrix = view ? RenderHooks::worldMatrix(context) : nullptr;
    if (!matrix) return;
    saved = *matrix;
    viewModel->moveInView(*matrix, *view, hand);
    viewModel->resize(*matrix, hand);
}

HandHooks::LatestHand::~LatestHand() {
    if (matrix) *matrix = saved;
    handView = view;
}

void HandHooks::latestHandsDetour(void* renderer, void* context, uint64_t third, uint64_t fourth) {
    const Matrix4* camera = viewModel->isEnabled() ? RenderHooks::worldMatrix(context) : nullptr;
    if (camera) handView = *camera;
    originalLatestHands(renderer, context, third, fourth);
    handView.reset();
}

uint64_t HandHooks::latestMainHandDetour(
    void* renderer, void* context, uint64_t third, uint64_t fourth, uint64_t fifth, uint64_t sixth, uint64_t seventh, uint64_t eighth) {
    const LatestHand hand(context, ViewModel::MainHand);
    return originalLatestMainHand(renderer, context, third, fourth, fifth, sixth, seventh, eighth);
}

uint64_t HandHooks::latestOffhandDetour(
    void* renderer, void* context, uint64_t third, uint64_t fourth, uint64_t fifth, uint64_t sixth, uint64_t seventh, uint64_t eighth) {
    const LatestHand hand(context, ViewModel::Offhand);
    return originalLatestOffhand(renderer, context, third, fourth, fifth, sixth, seventh, eighth);
}

uint64_t HandHooks::latestOffhandBlockDetour(void* renderer, void* context, uint64_t third, uint64_t fourth, uint64_t fifth) {
    const LatestHand hand(context, ViewModel::Offhand);
    return originalLatestOffhandBlock(renderer, context, third, fourth, fifth);
}

int HandHooks::bobDuration(const ItemStack& stack) {
    Item* item = eatBob->isEnabled() ? stack.getItem() : nullptr;
    return item && item->isEatenOrDrunk() ? item->getMaxUseDuration(&stack) : 0;
}

void HandHooks::latestItemUseDetour(void* context, Actor* player, bool isOffhand, HandMatrix* hand, float partialTick) {
    const int duration = isOffhand ? 0 : bobDuration(Memory::field<ItemStack>(player, Offsets::Player::LatestItemInUse));
    if (duration <= 0) {
        originalLatestItemUse(context, player, isOffhand, hand, partialTick);
        return;
    }
    Memory::field<bool>(hand->stack, Offsets::MatrixStack::Dirty) = true;
    eatBob->apply(*hand->matrix, player->getItemUseDuration() - partialTick + 1.0f, static_cast<float>(duration));
}

void HandHooks::mainHandDetour(void* renderer, void* context, void* player, HandMatrix* hand, float partialTick, bool centered) {
    const bool changed = viewModel->isEnabled();
    if (changed) viewModel->move(*hand->matrix, ViewModel::MainHand);
    originalMainHand(renderer, context, player, hand, partialTick, centered);
    if (changed) viewModel->resize(*hand->matrix, ViewModel::MainHand);
}

void HandHooks::itemUseDetour(void* renderer, void* context, Actor* player, HandMatrix* hand, float partialTick) {
    const int duration = bobDuration(Memory::field<ItemStack>(renderer, Offsets::ItemInHandRenderer::MainHandItem));
    if (duration <= 0) {
        originalItemUse(renderer, context, player, hand, partialTick);
        return;
    }
    Memory::field<bool>(hand->stack, Offsets::MatrixStack::Dirty) = true;
    eatBob->apply(*hand->matrix, player->getItemUseDuration() - partialTick + 1.0f, static_cast<float>(duration));
}

Vec3* HandHooks::offhandPositionDetour(void* renderer, Vec3* position, void* player, void* context) {
    Vec3* result = originalOffhandPosition(renderer, position, player, context);
    if (viewModel->isLeftHanded()) result->x = -result->x;
    return result;
}

void HandHooks::offhandItemDetour(void* renderer, HandMatrix* hand) {
    const bool changed = viewModel->isEnabled();
    if (changed) viewModel->move(*hand->matrix, ViewModel::Offhand);
    originalOffhandItem(renderer, hand);
    if (changed) viewModel->resize(*hand->matrix, ViewModel::Offhand);
}

void HandHooks::offhandBlockDetour(void* renderer, HandMatrix* hand, void* stack, float partialTick) {
    const bool changed = viewModel->isEnabled();
    if (changed) viewModel->move(*hand->matrix, ViewModel::Offhand);
    originalOffhandBlock(renderer, hand, stack, partialTick);
    if (changed) viewModel->resize(*hand->matrix, ViewModel::Offhand);
}

bool HandHooks::installLatest() {
    const bool hands = HookManager::create("Hands", Scanner::find(Signatures::LatestHandsRender), &latestHandsDetour, &originalLatestHands);
    const bool mainHand = HookManager::create("Main hand", Scanner::find(Signatures::LatestMainHandItem), &latestMainHandDetour, &originalLatestMainHand);
    const bool offhand = HookManager::create("Offhand item", Scanner::find(Signatures::LatestOffhandItem), &latestOffhandDetour, &originalLatestOffhand);
    const bool block = HookManager::create("Offhand block", Scanner::find(Signatures::LatestOffhandBlock), &latestOffhandBlockDetour, &originalLatestOffhandBlock);
    const bool itemUse = HookManager::create("Eating animation", Scanner::find(Signatures::ItemUseTransform), &latestItemUseDetour, &originalLatestItemUse);
    return hands && mainHand && offhand && block && itemUse;
}

bool HandHooks::install() {
    eatBob = ModuleManager::get<EatBob>();
    viewModel = ModuleManager::get<ViewModel>();
    if (GameVersion::isLatest()) return installLatest();
    const bool mainHand = HookManager::create("Main hand", Scanner::find(Signatures::FirstPersonItemTransform), &mainHandDetour, &originalMainHand);
    const bool itemUse = HookManager::create("Eating animation", Scanner::find(Signatures::ItemUseTransform), &itemUseDetour, &originalItemUse);
    const bool offhandItem = HookManager::create("Offhand item", Scanner::find(Signatures::OffhandItemTransform), &offhandItemDetour, &originalOffhandItem);
    const bool offhandBlock = HookManager::create("Offhand block", Scanner::find(Signatures::OffhandBlockTransform), &offhandBlockDetour, &originalOffhandBlock);
    const bool offhandPosition = HookManager::create("Offhand position", Scanner::find(Signatures::OffhandPosition), &offhandPositionDetour, &originalOffhandPosition);
    return mainHand && itemUse && offhandItem && offhandBlock && offhandPosition;
}
