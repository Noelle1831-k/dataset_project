#include "common.hpp"

#include <algorithm>
#include <cctype>

using namespace std;
using namespace engine;

namespace {
const Profile PROFILES[3] = {
    {100, 50, 7, 3, 25, 0},
    {160, 80, 11, 5, 0, 14},
    {220, 110, 16, 7, 0, 18},
};
}  // namespace

Kind engine::parseKind(const string &text) {
    string lowered = text;
    transform(lowered.begin(), lowered.end(), lowered.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    if (lowered == "res") return Kind::Res;
    if (lowered == "com") return Kind::Com;
    if (lowered == "ind") return Kind::Ind;
    throw LexError("KIND");
}

string engine::kindName(Kind kind) {
    if (kind == Kind::Res) return "res";
    if (kind == Kind::Com) return "com";
    return "ind";
}

const Profile &engine::profileFor(Kind kind) {
    return PROFILES[static_cast<int>(kind)];
}

CityState engine::newState(i64 budget) {
    CityState state;
    state.active = true;
    state.tick = 0;
    state.treasury = budget;
    state.population = 0;
    state.happiness = 50;
    return state;
}

Building engine::makeBuilding(const string &ident, const string &kind,
                              const string &district) {
    Building building;
    building.ident = ident;
    building.kind = parseKind(kind);
    building.district = district;
    transform(building.district.begin(), building.district.end(),
              building.district.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    building.level = 1;
    return building;
}

i64 engine::buildingTax(const Building &building) {
    return profileFor(building.kind).tax * building.level;
}

i64 engine::buildingUpkeep(const Building &building) {
    return profileFor(building.kind).upkeep * building.level;
}

i64 engine::buildingCapacity(const Building &building) {
    return profileFor(building.kind).housing * building.level;
}

i64 engine::buildingJobs(const Building &building) {
    return profileFor(building.kind).jobs * building.level;
}

i64 engine::clampValue(i64 value, i64 low, i64 high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

i64 engine::targetPopulation(i64 capacity, i64 jobs) {
    if (capacity <= 0) return 0;
    return min(capacity, jobs + 5);
}

i64 engine::movePopulation(i64 current, i64 target) {
    if (current == target) return current;
    i64 gap = target - current;
    i64 magnitude = gap < 0 ? -gap : gap;
    i64 amount = (magnitude + 7) / 8;
    if (gap > 0) return min(target, current + amount);
    return max(target, current - amount);
}

i64 engine::happinessTarget(i64 population, i64 capacity, i64 jobs) {
    i64 housing = 0;
    if (capacity > 0) housing = min<i64>(100, population * 100 / capacity);
    i64 employment = 100;
    if (population > 0 && jobs <= 0) employment = 0;
    else if (population > 0) employment = min<i64>(100, jobs * 100 / population);
    return clampValue(25 + housing * 35 / 100 + employment * 40 / 100, 0, 100);
}

i64 engine::moveHappiness(i64 current, i64 target) {
    if (current < target) return min(target, current + 4);
    if (current > target) return max(target, current - 4);
    return current;
}
