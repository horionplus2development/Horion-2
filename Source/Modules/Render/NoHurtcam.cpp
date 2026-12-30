#include "NoHurtcam.h"

NoHurtcam::NoHurtcam() : Module("NoHurtcam", "Stops the camera from shaking when you take damage", Category::Render) { worksOnLatest = true; }
void NoHurtcam::onTick(LocalPlayer* player) { player->clearHurtTime(); }
void NoHurtcam::onFrameStart(LocalPlayer* player) { player->clearHurtTime(); }
