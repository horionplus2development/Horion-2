#include "NoRender.h"

NoRender::NoRender() : Module("NoRender", "Hides things that get in the way", Category::Render) {
    worksOnLatest = true;
    fire = add<ToggleSetting>("Fire", true);
    particles = add<ToggleSetting>("Particles", true);
    mobShadows = add<ToggleSetting>("Mob Shadows", true);
    armor = add<ToggleSetting>("Armor", true);
}
