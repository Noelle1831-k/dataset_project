#include "app.h"

static const char *ENEMY_NAMES[5] = {"NORTH", "SOUTH", "EAST", "WEST", "CAPITAL"};
static const long long ENEMY_DEFENSE[5] = {24, 36, 52, 68, 96};

void state_init_empty(State *state)
{
    memset(state, 0, sizeof(State));
}

void state_init_new(State *state, long long gold, long long cap)
{
    state_init_empty(state);
    state->inited = 1;
    state->gold = gold;
    state->cap = cap;
    strcpy(state->terrs[0].name, "HOME");
    state->terrs[0].defense = 0;
    state->terrs[0].base = 0;
    state->terrs[0].owned = 1;
    state->terr_count = 1;
    for (int i = 0; i < 5; i += 1) {
        int index = state->terr_count;
        strcpy(state->terrs[index].name, ENEMY_NAMES[i]);
        state->terrs[index].defense = ENEMY_DEFENSE[i];
        state->terrs[index].base = ENEMY_DEFENSE[i];
        state->terrs[index].owned = 0;
        state->terr_count += 1;
    }
}

int find_unit(const State *state, const char *id)
{
    int index = 0;
    while (index < state->unit_count) {
        if (strcmp(state->units[index].id, id) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Terr *find_terr(State *state, const char *name)
{
    for (int i = 0; i < state->terr_count; i += 1) {
        if (strcmp(state->terrs[i].name, name) == 0) {
            return &state->terrs[i];
        }
    }
    return NULL;
}

int terr_exists(const State *state, const char *name)
{
    for (int i = 0; i < state->terr_count; i += 1) {
        if (strcmp(state->terrs[i].name, name) == 0) {
            return 1;
        }
    }
    return 0;
}

long long unit_cost(const char *type)
{
    if (strcmp(type, "INF") == 0) {
        return 10;
    }
    if (strcmp(type, "ARC") == 0) {
        return 15;
    }
    return 25;
}

long long unit_supply(const char *type)
{
    if (strcmp(type, "CAV") == 0) {
        return 2;
    }
    return 1;
}

long long unit_attack(const char *type)
{
    if (strcmp(type, "INF") == 0) {
        return 3;
    }
    if (strcmp(type, "ARC") == 0) {
        return 4;
    }
    return 6;
}

long long unit_power(const Unit *unit)
{
    return unit->count * unit_attack(unit->type);
}

long long supply_used(const State *state)
{
    long long total = 0;
    for (int i = 0; i < state->unit_count; i += 1) {
        total += state->units[i].count * unit_supply(state->units[i].type);
    }
    return total;
}

long long owned_count(const State *state)
{
    long long total = 0;
    for (int i = 0; i < state->terr_count; i += 1) {
        if (state->terrs[i].owned) {
            total += 1;
        }
    }
    return total;
}

void remove_unit(State *state, int index)
{
    if (index < 0 || index >= state->unit_count) {
        return;
    }
    for (int i = index; i < state->unit_count - 1; i += 1) {
        state->units[i] = state->units[i + 1];
    }
    state->unit_count -= 1;
}
