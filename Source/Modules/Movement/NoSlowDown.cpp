#include "NoSlowDown.h"

NoSlowDown::NoSlowDown() : Module("NoSlowDown", "Stops food, webs, soul sand and sneaking from slowing you down", Category::Movement) {
    worksOnLatest = true;
    items = add<ToggleSetting>("Items", true);
    blocks = add<ToggleSetting>("Blocks", true);
    sneaking = add<ToggleSetting>("Sneaking", true);
}
