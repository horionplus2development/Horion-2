#include "EditionFaker.h"

EditionFaker::EditionFaker() : Module("EditionFaker", "Tells servers you play on another device, applies when you join", Category::Misc) {
    worksOnLatest = true;
    edition = add<ModeSetting>("Edition", editionNames());
}

std::vector<std::string> EditionFaker::editionNames() {
    std::vector<std::string> names;
    for (const Edition& edition : Editions) names.push_back(edition.name);
    return names;
}

void EditionFaker::onUpdate(LocalPlayer*) { setStatus(edition->current()); }

int EditionFaker::getDeviceOs() const { return Editions[edition->selected.load()].deviceOs; }
