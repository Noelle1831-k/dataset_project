#include "common.hpp"

using namespace std;
using namespace engine;

static const map<string, i64> SPECIES_BASE = {
    {"LION", 12}, {"ELEPHANT", 10}, {"RHINO", 15}, {"CHEETAH", 9},
    {"GIRAFFE", 7}, {"ZEBRA", 5}, {"HIPPO", 6},
};

static const vector<string> ZONES = {"NORTH", "SOUTH", "EAST", "WEST"};

i64 engine::species_base(const string &species) {
    auto found = SPECIES_BASE.find(species);
    if (found == SPECIES_BASE.end()) throw CommandError("BAD_VALUE");
    return found->second;
}

string engine::zone_code(const string &zone) {
    if (find(ZONES.begin(), ZONES.end(), zone) == ZONES.end()) {
        throw CommandError("BAD_VALUE");
    }
    return zone;
}

i64 Sighting::value() const {
    i64 bonus = 30 - distance;
    if (bonus < 0) bonus = 0;
    return species_base(species) * count + 2 * bonus;
}

i64 Sighting::max_shots() const {
    return count * 2;
}

Sighting engine::create_sighting(i64 id, const string &species, const string &zone,
                                 i64 count, i64 distance) {
    species_base(species);
    zone_code(zone);
    if (id < 1 || id > 9999 || count < 1 || count > 50 || distance < 0 || distance > 99) {
        throw CommandError("BAD_VALUE");
    }
    Sighting item;
    item.id = id;
    item.species = species;
    item.zone = zone;
    item.count = count;
    item.distance = distance;
    return item;
}
