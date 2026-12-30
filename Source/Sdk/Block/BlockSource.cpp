#include "BlockSource.h"
#include "Exposure.h"

float BlockSource::getSeenPercent(const Vec3& explosion, const BoundingBox& box) {
    if (GameVersion::isLatest()) return Exposure::seenPercent(this, explosion, box);
    return GameFunctions::getSeenPercent ? GameFunctions::getSeenPercent(this, &explosion, &box) : 1.0f;
}
