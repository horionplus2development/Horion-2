#pragma once

#include <Game/GameString.h>
#include <Math/Vector.h>
#include <windows.h>
#include <string>
#include <string_view>

class InterfaceHooks {
public:
    static bool install();

private:
    static constexpr std::string_view HudName = "hud";
    static constexpr std::string_view ChatPanelName = "chat_panel";

    static void* findVisualTree(void* screenView);
    static bool installLatest();
    static bool installPositions();
    static bool wantsInterface();
    static void drawInterface(void* context);
    static void renderScreenDetour(void* screenView, void* context);
    static void moveChat(void* hudTree, const Vec2& offset);
    static void updatePositionDetour(void* control);
    static bool isEdited(const void* caret);
    static GameString ownedText(const std::string& text);
    static void setText(GameString& destination, const std::string& text);
    static void renderNameTagDetour(void* renderer, void* interfaceContext, void* clientInstance, void* control, int pass, void* area);
    static void renderHungerDetour(void* renderer, void* interfaceContext, void* clientInstance, void* control, int pass, void* area);
    static float textWidthDetour(void* context, void* font, const GameString* text, float scale, bool showsColorCodes);
    static void drawTextDetour(
        void* context, void* font, const void* area, const GameString* text, const void* color, float alpha, int alignment, const void* measure, const void* caret);
    static void latestDrawTextDetour(
        void* context, void* font, const void* area, GameString* text, const void* color, float alpha, int alignment, const void* measure, const void* caret);
    static void drawTextViewDetour(
        void* context, void* font, const void* area, const std::string_view* text, const void* color, float alpha, int alignment, const void* measure, const void* caret);
    static void drawPlainTextDetour(
        void* context, const void* area, GameString* text, const void* color, float alpha, int alignment, const void* measure, const void* caret);
    static void drawImageDetour(void* context, const void* texture, const void* position, const void* size, void* fifth, void* sixth, void* seventh, void* eighth);

    static inline void (*originalRenderScreen)(void*, void*) = nullptr;
    static inline void (*originalRenderNameTag)(void*, void*, void*, void*, int, void*) = nullptr;
    static inline void (*originalRenderHunger)(void*, void*, void*, void*, int, void*) = nullptr;
    static inline void (*originalUpdatePosition)(void*) = nullptr;
    static inline void (*invalidatePosition)(void*) = nullptr;
    static inline Vec2 chatOffset;
    static inline std::string lastFakeName;
    static inline float (*originalTextWidth)(void*, void*, const GameString*, float, bool) = nullptr;
    static inline void (*originalDrawText)(void*, void*, const void*, const GameString*, const void*, float, int, const void*, const void*) = nullptr;
    static inline void (*originalDrawImage)(void*, const void*, const void*, const void*, void*, void*, void*, void*) = nullptr;
    static inline void (*originalLatestDrawText)(void*, void*, const void*, GameString*, const void*, float, int, const void*, const void*) = nullptr;
    static inline void (*originalDrawTextView)(void*, void*, const void*, const std::string_view*, const void*, float, int, const void*, const void*) = nullptr;
    static inline void (*originalDrawPlainText)(void*, const void*, GameString*, const void*, float, int, const void*, const void*) = nullptr;
    static inline bool awaitsInterface = false;
    static inline bool drewInterface = false;
};
