#pragma once

#include <Modules/Module.h>

class Meow : public Module {
public:
    Meow();

    static bool canSpeak(std::string_view message);
    std::string speak(std::string_view message, size_t reservedLength);

private:
    static constexpr std::string_view CommandPrefixes = "!#.";
    static constexpr size_t LongestMessage = 512;

    enum Style { Chat, Video };

    ModeSetting* style;
    SliderSetting* cuteness;
    ToggleSetting* thirdPerson;
    ToggleSetting* chan;
    ToggleSetting* babyWords;
    ToggleSetting* cuteCurses;
    ToggleSetting* shouting;
    ToggleSetting* typos;
    ToggleSetting* sounds;

    MeowNames names;
    MeowSpeech speech;
};
