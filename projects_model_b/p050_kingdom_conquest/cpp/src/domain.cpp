#include "common.hpp"

using namespace std;

namespace engine {

const i64 RESOURCE_MAX = 1000000;

const vector<Province> WORLD = {
    {1, "Greenfields", 40, 25, 120},
    {2, "Riverwatch", 70, 40, 200},
    {3, "Iron_Hills", 110, 60, 320},
    {4, "Sun_Coast", 150, 85, 450},
    {5, "Frost_Pass", 200, 110, 600},
    {6, "Ember_Plain", 260, 140, 800},
    {7, "Crownlands", 340, 190, 1100},
    {8, "Ashen_Throne", 430, 250, 1500},
};

const map<string, BuildCost> BUILDING_COSTS = {
    {"farm", {20, 40}},
    {"market", {30, 60}},
    {"lumber", {50, 20}},
    {"barracks", {50, 70}},
};

const map<string, UnitCost> UNIT_COSTS = {
    {"infantry", {15, 10}},
    {"archer", {25, 15}},
    {"cavalry", {40, 25}},
};

const map<string, i64> UNIT_POWER = {
    {"infantry", 3},
    {"archer", 5},
    {"cavalry", 8},
};

const vector<string> DEVELOP_KINDS = {
    "farm", "market", "lumber", "barracks", "infantry", "archer", "cavalry",
};

const vector<string> SORT_KEYS = {"def", "income", "loot", "id"};

State newState(i64 gold, i64 food, i64 wood, i64 pop, i64 land) {
    State state;
    state.inited = true;
    state.turn = 1;
    state.gold = gold;
    state.food = food;
    state.wood = wood;
    state.pop = pop;
    state.land = land;
    return state;
}

State cloneState(const State &state) {
    return State(state);
}

i64 troopTotal(const State &state) {
    return state.inf + state.arc + state.cav;
}

i64 armyCapacity(const State &state) {
    return 50 + state.land * 10 + state.barracks * 20;
}

const Province *provinceOf(i64 id) {
    for (const Province &row : WORLD) {
        if (row.id == id) {
            return &row;
        }
    }
    return nullptr;
}

bool isOwned(const State &state, i64 id) {
    return find(state.owned.begin(), state.owned.end(), id) != state.owned.end();
}

i64 scoreOf(const State &state) {
    return state.gold + state.food + state.wood + 2 * state.pop + 25 * state.land
        + 4 * troopTotal(state) + 250 * static_cast<i64>(state.owned.size())
        + 20 * state.farm + 25 * state.market + 15 * state.lumber
        + 40 * state.barracks;
}

bool isDevelopKind(const string &kind) {
    return find(DEVELOP_KINDS.begin(), DEVELOP_KINDS.end(), kind) != DEVELOP_KINDS.end();
}

bool isSortKey(const string &key) {
    return find(SORT_KEYS.begin(), SORT_KEYS.end(), key) != SORT_KEYS.end();
}

}  // namespace engine
