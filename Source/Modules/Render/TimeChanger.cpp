#include "TimeChanger.h"

TimeChanger::TimeChanger() : Module("TimeChanger", "Changes the time of day on your screen", Category::Render) {
    worksOnLatest = true;
    time = add<SliderSetting>("Time", 6000.0f, 0.0f, 24000.0f, 100.0f);
}

void TimeChanger::onUpdate(LocalPlayer*) { setStatus(time->valueText()); }
int TimeChanger::getTime() const { return static_cast<int>(time->value); }
