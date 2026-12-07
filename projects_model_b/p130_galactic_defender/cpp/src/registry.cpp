#include "common.hpp"

using namespace std;

namespace engine {

void reg_reset(Registry &registry, const string &galaxy) {
    registry.initialized = true;
    registry.galaxy = galaxy;
    registry.pilots.clear();
    registry.sectors.clear();
}

void reg_add_pilot(Registry &registry, const Pilot &pilot) {
    registry.pilots[pilot.ident] = pilot;
}

void reg_add_sector(Registry &registry, const Sector &sector) {
    registry.sectors[sector.ident] = sector;
}

const Pilot *reg_find_pilot(const Registry &registry, const string &ident) {
    auto found = registry.pilots.find(ident);
    return found == registry.pilots.end() ? nullptr : &found->second;
}

Pilot *reg_find_pilot(Registry &registry, const string &ident) {
    auto found = registry.pilots.find(ident);
    return found == registry.pilots.end() ? nullptr : &found->second;
}

const Sector *reg_find_sector(const Registry &registry, const string &ident) {
    auto found = registry.sectors.find(ident);
    return found == registry.sectors.end() ? nullptr : &found->second;
}

Sector *reg_find_sector(Registry &registry, const string &ident) {
    auto found = registry.sectors.find(ident);
    return found == registry.sectors.end() ? nullptr : &found->second;
}

Snapshot reg_snapshot(const Registry &registry) {
    Snapshot snapshot;
    snapshot.initialized = registry.initialized;
    snapshot.galaxy = registry.galaxy;
    snapshot.pilots = registry.pilots;
    snapshot.sectors = registry.sectors;
    return snapshot;
}

void reg_restore(Registry &registry, const Snapshot &snapshot) {
    registry.initialized = snapshot.initialized;
    registry.galaxy = snapshot.galaxy;
    registry.pilots = snapshot.pilots;
    registry.sectors = snapshot.sectors;
}

}  // namespace engine
