#include "common.hpp"
#include <cctype>

using namespace std;
using namespace engine;

const map<string, i64>& engine::terrains() {
    static const map<string, i64> table = {
        {"PLAINS", 100}, {"HILLS", 120}, {"FOREST", 110},
        {"DESERT", 90}, {"MOUNTAIN", 140},
    };
    return table;
}

const vector<string>& engine::owners() {
    static const vector<string> list = {"PLAYER", "ENEMY", "NEUTRAL"};
    return list;
}

i64 Territory::power() const {
    return troops * 2 + fort * 3 + resource * 5;
}

bool Territory::valid() const {
    return terrains().count(terrain) > 0
        && find(owners().begin(), owners().end(), owner) != owners().end()
        && troops >= 0 && fort >= 0 && fort <= 10
        && resource >= 1 && resource <= 9;
}

i64 engine::terrainDef(const string& terrain) {
    auto found = terrains().find(terrain);
    return found == terrains().end() ? 100 : found->second;
}

i64 engine::capacity(const Territory& territory) {
    return territory.resource * 5 + 10;
}

string engine::capitalId() {
    return "T1";
}

vector<Territory> engine::buildWorld() {
    return {
        {"T1", "Alderan", "PLAINS", "PLAYER", 12, 2, 5},
        {"T2", "Bastion", "HILLS", "PLAYER", 8, 1, 4},
        {"T3", "Cinder", "FOREST", "PLAYER", 6, 0, 3},
        {"T4", "Dune", "DESERT", "ENEMY", 5, 1, 2},
        {"T5", "Everpeak", "MOUNTAIN", "ENEMY", 9, 3, 6},
        {"T6", "Frostmoor", "FOREST", "ENEMY", 4, 0, 3},
        {"T7", "Granite", "HILLS", "ENEMY", 7, 2, 4},
        {"T8", "Haven", "PLAINS", "ENEMY", 6, 1, 5},
        {"T9", "Ironhold", "MOUNTAIN", "ENEMY", 10, 4, 7},
        {"T10", "Juniper", "FOREST", "NEUTRAL", 3, 0, 3},
        {"T11", "Karst", "DESERT", "NEUTRAL", 2, 0, 2},
        {"T12", "Lowmoor", "PLAINS", "NEUTRAL", 4, 1, 4},
    };
}
