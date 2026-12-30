#include "ChatOffset.h"

ChatOffset::ChatOffset() : Module("ChatOffset", "Moves the chat messages on your screen", Category::Render) {
    worksOnLatest = true;
    offsetX = add<SliderSetting>("Offset X", 0.0f, -600.0f, 600.0f, 1.0f);
    offsetY = add<SliderSetting>("Offset Y", 30.0f, -300.0f, 300.0f, 1.0f);
}

Vec2 ChatOffset::current() {
    const auto* self = ModuleManager::get<ChatOffset>();
    return self && self->isEnabled() ? Vec2{ self->offsetX->value, self->offsetY->value } : Vec2{};
}
