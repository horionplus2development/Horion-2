#include "Notifications.h"

Notifications::Notifications() : Module("Notifications", "Shows a message when a module is enabled or disabled", Category::Render) { worksOnLatest = true; }

void Notifications::onDisable() {
    std::lock_guard lock(mutex);
    notifications.clear();
}

void Notifications::announce(const Module& module) {
    if (!Client::getLocalPlayer() || module.getCategory() == Category::Client) return;
    auto* shown = ModuleManager::get<Notifications>();
    if (!shown || !shown->isEnabled()) return;
    std::lock_guard lock(shown->mutex);
    if (shown->notifications.size() >= MostNotifications) shown->notifications.erase(shown->notifications.begin());
    shown->notifications.push_back({ module.getName() + (module.isEnabled() ? " was enabled" : " was disabled"), Clock::now() });
}

float Notifications::shownAmount(float age) {
    if (age <= ShownSeconds) return age < SlideSeconds ? 1.0f - std::pow(2.0f, -8.0f * age / SlideSeconds) : 1.0f;
    const float left = std::max(0.0f, 1.0f - (age - ShownSeconds) / SlideSeconds);
    return (std::pow(2.0f, 8.0f * left) - 1.0f) / 255.0f;
}

void Notifications::drawText(const std::string& text, Vec2 corner, float progress, float alpha) {
    const auto* palette = ModuleManager::get<Interface>();
    for (size_t index = 0; index < text.size(); ++index) {
        const std::string letter(1, text[index]);
        const bool isColored = static_cast<float>(index) / static_cast<float>(text.size()) < progress;
        Color color = isColored ? palette->colorAt(static_cast<int>(index)) : Color{};
        color.alpha = alpha;
        InterfacePainter::text(corner, letter, color, TextScale);
        corner.x += InterfacePainter::textWidth(letter, TextScale);
    }
}

void Notifications::onRenderInterface(void*) {
    if (!InterfacePainter::isReady() || Interface::hidesOtherHud()) return;
    std::lock_guard lock(mutex);
    std::erase_if(notifications, [](const Notification& notification) { return notification.age() >= ShownSeconds + SlideSeconds; });
    const Vec2 screen = InterfacePainter::screenSize();
    float y = screen.y - BottomGap;
    for (const Notification& notification : notifications) {
        const float age = notification.age();
        const float amount = shownAmount(age);
        const float hiddenX = screen.x + SideGap;
        const float hiddenY = screen.y + StartBelow;
        const float shownX = screen.x - InterfacePainter::textWidth(notification.message, TextScale) - SideGap;
        drawText(notification.message, { hiddenX + (shownX - hiddenX) * amount, hiddenY + (y - hiddenY) * amount }, age / ShownSeconds, amount);
        y -= RowHeight * TextScale * amount;
    }
}
