#include "common.hpp"
using namespace std;
using namespace engine;

Planet dom::make_planet(const string &pid, PlanetKind kind, int resource,
                        int danger, int civ) {
    int fleet = 6;
    if (kind == PlanetKind::Gas) fleet = 8;
    if (kind == PlanetKind::Ice) fleet = 4;
    return Planet{pid, kind, resource, danger, civ, fleet, 1};
}

i64 dom::score_of(const Planet &planet) {
    return 100 + 3LL * planet.resource + 2LL * planet.civ
        - 2LL * planet.danger + 4LL * planet.fleet + 6LL * planet.tech;
}

string dom::status_of(const Planet &planet) {
    if (planet.danger >= 70) return "HAZARD";
    if (planet.resource >= 60 && planet.civ >= 50) return "THRIVING";
    if (planet.resource < 20 || planet.civ < 20) return "FRAGILE";
    return "STABLE";
}

int dom::field_value(const Planet &planet, Field field) {
    if (field == Field::Score) return static_cast<int>(score_of(planet));
    if (field == Field::Resource) return planet.resource;
    if (field == Field::Danger) return planet.danger;
    if (field == Field::Civ) return planet.civ;
    if (field == Field::Fleet) return planet.fleet;
    return planet.tech;
}

pair<int, int> dom::field_bounds(Field field) {
    if (field == Field::Tech) return {0, 20};
    return {0, 100};
}

bool dom::assign_field(Planet &planet, Field field, int value) {
    if (field == Field::Score) return false;
    if (field == Field::Resource) planet.resource = value;
    else if (field == Field::Danger) planet.danger = value;
    else if (field == Field::Civ) planet.civ = value;
    else if (field == Field::Fleet) planet.fleet = value;
    else planet.tech = value;
    return true;
}

bool dom::upgrade_proposal(const Planet &planet, Field field, int amount,
                           int &proposed) {
    if (field == Field::Score) return false;
    auto bounds = field_bounds(field);
    proposed = field_value(planet, field) + amount;
    return proposed >= bounds.first && proposed <= bounds.second;
}
