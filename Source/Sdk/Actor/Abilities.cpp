#include "Abilities.h"

Abilities::EntryType& Abilities::typeOf(void* entry) { return Memory::field<EntryType>(entry, Offsets::Abilities::EntryType); }
bool& Abilities::valueOf(void* entry) { return Memory::field<bool>(entry, Offsets::Abilities::EntryValue); }

void* Abilities::entry(Ability ability, int layer) {
    const int offset = Offsets::Abilities::Layers + Offsets::Abilities::LayerSize * layer + Offsets::Abilities::EntrySize * static_cast<int>(ability);
    return &Memory::field<uint8_t>(this, offset);
}

void* Abilities::activeEntry(Ability ability) {
    for (int layer = Offsets::Abilities::LayerCount - 1; layer >= 0; --layer) {
        void* candidate = entry(ability, layer);
        if (typeOf(candidate) != EntryType::Unset) return candidate;
    }
    return nullptr;
}

bool Abilities::has(Ability ability) {
    void* active = activeEntry(ability);
    return active && valueOf(active);
}

void Abilities::set(Ability ability, bool value) {
    void* active = activeEntry(ability);
    if (!active) {
        active = entry(ability, Offsets::Abilities::BaseLayer);
        typeOf(active) = EntryType::Toggle;
    }
    valueOf(active) = value;
}

bool Abilities::grant(Ability ability) {
    if (has(ability)) return false;
    set(ability, true);
    return true;
}
