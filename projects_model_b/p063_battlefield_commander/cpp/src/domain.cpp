#include "common.hpp"

using namespace std;
using namespace engine;

const map<string, i64> engine::TERRAIN_FACTOR = {
    {"plains", 10000}, {"forest", 9000}, {"hills", 11000}, {"desert", 8000}};
const map<string, i64> engine::STANCE_FACTOR = {
    {"assault", 12000}, {"defend", 10000}, {"flank", 11500}};
const vector<string> engine::UNIT_TYPES = {"infantry", "cavalry", "artillery"};
const vector<string> engine::STANCES = {"assault", "defend", "flank"};

i64 engine::clamp(i64 value, i64 low, i64 high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

i64 Squad::score() const {
    i64 raw = strength * 10 + wins * 25 - losses * 15;
    return raw > 0 ? raw : 0;
}

void GameState::reset(const string &newTerrain, i64 newSupplies, i64 newMorale) {
    terrain = newTerrain;
    supplies = newSupplies;
    morale = newMorale;
    initialized = true;
    battles = 0;
    wins = 0;
    losses = 0;
}

string engine::number(i64 value) {
    return to_string(value);
}
