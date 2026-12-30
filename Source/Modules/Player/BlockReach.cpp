#include "BlockReach.h"

BlockReach::BlockReach() : Module("BlockReach", "Lets you place and break blocks from further away", Category::Player) {
    worksOnLatest = true;
    distance = add<SliderSetting>("Distance", 7.0f, 3.0f, 12.0f, 0.5f);
}

void BlockReach::onUpdate(LocalPlayer*) { setStatus(distance->valueText()); }
float BlockReach::extend(float reach) const { return isEnabled() ? std::max(reach, distance->value.load()) : reach; }
