#include "app.hpp"

static const char *ENEMY_NAMES[5] = {"NORTH", "SOUTH", "EAST", "WEST", "CAPITAL"};
static const long long ENEMY_DEFENSE[5] = {24, 36, 52, 68, 96};

State empty_state()
{
    State state;
    state.inited = false;
    state.gold = 0;
    state.cap = 0;
    return state;
}

State new_state(long long gold, long long cap)
{
    State state;
    state.inited = true;
    state.gold = gold;
    state.cap = cap;
    Terr home;
    home.name = "HOME";
    home.defense = 0;
    home.base = 0;
    home.owned = true;
    state.terrs.push_back(home);
    for (int i = 0; i < 5; i += 1) {
        Terr terr;
        terr.name = ENEMY_NAMES[i];
        terr.defense = ENEMY_DEFENSE[i];
        terr.base = ENEMY_DEFENSE[i];
        terr.owned = false;
        state.terrs.push_back(terr);
    }
    return state;
}

int find_unit(const State &state, const std::string &id)
{
    int index = 0;
    while (index < static_cast<int>(state.units.size())) {
        if (state.units[index].id == id) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Terr *find_terr(State &state, const std::string &name)
{
    for (size_t i = 0; i < state.terrs.size(); i += 1) {
        if (state.terrs[i].name == name) {
            return &state.terrs[i];
        }
    }
    return NULL;
}

const Terr *find_terr(const State &state, const std::string &name)
{
    for (size_t i = 0; i < state.terrs.size(); i += 1) {
        if (state.terrs[i].name == name) {
            return &state.terrs[i];
        }
    }
    return NULL;
}

long long unit_supply(const std::string &type)
{
    if (type == "CAV") {
        return 2;
    }
    return 1;
}

long long unit_cost(const std::string &type)
{
    if (type == "INF") {
        return 10;
    }
    if (type == "ARC") {
        return 15;
    }
    return 25;
}

long long unit_attack(const std::string &type)
{
    if (type == "INF") {
        return 3;
    }
    if (type == "ARC") {
        return 4;
    }
    return 6;
}

long long supply_used(const State &state)
{
    long long total = 0;
    for (size_t i = 0; i < state.units.size(); i += 1) {
        total += state.units[i].count * unit_supply(state.units[i].type);
    }
    return total;
}

long long owned_count(const State &state)
{
    long long total = 0;
    for (size_t i = 0; i < state.terrs.size(); i += 1) {
        if (state.terrs[i].owned) {
            total += 1;
        }
    }
    return total;
}

void remove_unit(State &state, int index)
{
    if (index < 0 || index >= static_cast<int>(state.units.size())) {
        return;
    }
    state.units.erase(state.units.begin() + index);
}
