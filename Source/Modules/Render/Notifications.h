#pragma once

#include <Modules/Module.h>

class Notifications : public Module {
public:
    Notifications();

    static void announce(const Module& module);

    bool drawsInterface() const override { return true; }
    void onDisable() override;
    void onRenderInterface(void* interfaceContext) override;

private:
    using Clock = std::chrono::steady_clock;
    static constexpr size_t MostNotifications = 12;
    static constexpr float ShownSeconds = 1.5f;
    static constexpr float SlideSeconds = 0.4f;
    static constexpr float TextScale = 1.2f;
    static constexpr float SideGap = 8.0f;
    static constexpr float BottomGap = 30.0f;
    static constexpr float StartBelow = 10.0f;
    static constexpr float RowHeight = 16.0f;

    struct Notification {
        std::string message;
        Clock::time_point started;

        float age() const { return std::chrono::duration<float>(Clock::now() - started).count(); }
    };

    static float shownAmount(float age);
    static void drawText(const std::string& text, Vec2 corner, float progress, float alpha);

    std::mutex mutex;
    std::vector<Notification> notifications;
};
