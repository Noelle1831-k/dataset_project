#include "common.h"

const Province WORLD[WORLD_COUNT] = {
    {1, "Greenfields", 40, 25, 120},
    {2, "Riverwatch", 70, 40, 200},
    {3, "Iron_Hills", 110, 60, 320},
    {4, "Sun_Coast", 150, 85, 450},
    {5, "Frost_Pass", 200, 110, 600},
    {6, "Ember_Plain", 260, 140, 800},
    {7, "Crownlands", 340, 190, 1100},
    {8, "Ashen_Throne", 430, 250, 1500}
};

const Province *dom_province(int64_t id)
{
    for (int i = 0; i < WORLD_COUNT; ++i) {
        if (WORLD[i].id == id) {
            return &WORLD[i];
        }
    }
    return NULL;
}

bool dom_build_cost(const char *kind, Cost *out)
{
    if (strcmp(kind, "farm") == 0) {
        out->gold = 20;
        out->wood = 40;
    } else if (strcmp(kind, "market") == 0) {
        out->gold = 30;
        out->wood = 60;
    } else if (strcmp(kind, "lumber") == 0) {
        out->gold = 50;
        out->wood = 20;
    } else if (strcmp(kind, "barracks") == 0) {
        out->gold = 50;
        out->wood = 70;
    } else {
        return false;
    }
    out->food = 0;
    return true;
}

bool dom_unit_cost(const char *kind, Cost *out)
{
    if (strcmp(kind, "infantry") == 0) {
        out->gold = 15;
        out->food = 10;
    } else if (strcmp(kind, "archer") == 0) {
        out->gold = 25;
        out->food = 15;
    } else if (strcmp(kind, "cavalry") == 0) {
        out->gold = 40;
        out->food = 25;
    } else {
        return false;
    }
    out->wood = 0;
    return true;
}

bool dom_unit_power(const char *kind, int64_t *out)
{
    if (strcmp(kind, "infantry") == 0) {
        *out = 3;
    } else if (strcmp(kind, "archer") == 0) {
        *out = 5;
    } else if (strcmp(kind, "cavalry") == 0) {
        *out = 8;
    } else {
        return false;
    }
    return true;
}

bool dom_is_develop_kind(const char *kind)
{
    static const char *const kinds[] = {
        "farm", "market", "lumber", "barracks", "infantry", "archer", "cavalry"
    };
    for (int i = 0; i < 7; ++i) {
        if (strcmp(kind, kinds[i]) == 0) {
            return true;
        }
    }
    return false;
}

bool dom_is_sort_key(const char *kind)
{
    return strcmp(kind, "def") == 0 || strcmp(kind, "income") == 0
        || strcmp(kind, "loot") == 0 || strcmp(kind, "id") == 0;
}

void dom_new_state(State *state, int64_t gold, int64_t food, int64_t wood,
                   int64_t pop, int64_t land)
{
    memset(state, 0, sizeof(*state));
    state->inited = true;
    state->turn = 1;
    state->gold = gold;
    state->food = food;
    state->wood = wood;
    state->pop = pop;
    state->land = land;
}

int64_t dom_troops(const State *state)
{
    return state->inf + state->arc + state->cav;
}

int64_t dom_capacity(const State *state)
{
    return 50 + state->land * 10 + state->barracks * 20;
}

int64_t dom_score(const State *state)
{
    return state->gold + state->food + state->wood + 2 * state->pop
        + 25 * state->land + 4 * dom_troops(state)
        + 250 * (int64_t)state->owned_count
        + 20 * state->farm + 25 * state->market + 15 * state->lumber
        + 40 * state->barracks;
}
