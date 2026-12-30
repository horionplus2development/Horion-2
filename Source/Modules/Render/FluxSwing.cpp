#include "FluxSwing.h"

FluxSwing::FluxSwing() : Module("FluxSwing", "Keeps your hand in place while it swings", Category::Render) { worksOnLatest = true; }

bool FluxSwing::removeLatestTranslation() {
    static const uintptr_t item = Scanner::find(Signatures::LatestSwingTranslation);
    static const uintptr_t tool = Scanner::find(Signatures::LatestToolSwingTranslation);
    const bool removedItem = swingTranslation.skipStore(item);
    return tool && toolSwingTranslation.skipStore(tool + Offsets::SignatureMatch::LatestToolSwingStore) && removedItem;
}

bool FluxSwing::removeTranslation() {
    if (GameVersion::isLatest()) return removeLatestTranslation();
    static const uintptr_t code = Scanner::find(Signatures::FirstPersonItemTransform);
    return code && swingTranslation.skipCall(code + Offsets::SignatureMatch::SwingTranslationCall);
}

void FluxSwing::onEnable() {
    GameThread::post([this] {
        if (!removeTranslation()) Logger::error("The swing animation was not found, FluxSwing will not work");
    });
}

void FluxSwing::onDisable() {
    GameThread::post([this] {
        if (isEnabled()) return;
        swingTranslation.restore();
        toolSwingTranslation.restore();
    });
}
