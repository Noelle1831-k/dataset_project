#include "app.h"

const char *const TYPE_NAMES[5] = {"castle", "farm", "market", "mine", "barracks"};

const long long COST_TABLE[5][3] = {
    {40, 0, 30},
    {10, 0, 5},
    {20, 0, 10},
    {25, 5, 0},
    {15, 10, 5},
};

const long long YIELD_TABLE[5][6] = {
    {0, 0, 0, 6, 4, 0},
    {0, 8, 0, 0, 0, 0},
    {7, 0, 0, 0, 0, 0},
    {0, 0, 6, 0, 0, 0},
    {0, 0, 0, 0, 0, 3},
};

void init_kingdom(Kingdom *kingdom, long long gold, long long food, long long stone) {
    kingdom->gold = gold;
    kingdom->food = food;
    kingdom->stone = stone;
    kingdom->prestige = 0;
    kingdom->defense = 0;
    kingdom->army = 0;
    kingdom->tick = 0;
    kingdom->count = 0;
    kingdom->hist_count = 0;
    memset(kingdom->buildings, 0, sizeof(kingdom->buildings));
    memset(kingdom->history, 0, sizeof(kingdom->history));
}

const long long *cost_of(const char *kind) {
    int index = type_index(kind);
    if (index < 0) {
        return NULL;
    }
    return COST_TABLE[index];
}

const long long *yield_of(const char *kind) {
    int index = type_index(kind);
    if (index < 0) {
        return NULL;
    }
    return YIELD_TABLE[index];
}

int find_building(const Kingdom *kingdom, const char *name) {
    int i = 0;
    while (i < kingdom->count) {
        if (strcmp(kingdom->buildings[i].name, name) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

int add_building(Kingdom *kingdom, const Building *building) {
    if (kingdom->count >= MAX_BUILDINGS) {
        return 0;
    }
    kingdom->buildings[kingdom->count] = *building;
    kingdom->count += 1;
    return 1;
}

int remove_building_at(Kingdom *kingdom, int index, Building *out) {
    if (index < 0 || index >= kingdom->count) {
        return 0;
    }
    *out = kingdom->buildings[index];
    int i = index;
    while (i + 1 < kingdom->count) {
        kingdom->buildings[i] = kingdom->buildings[i + 1];
        i += 1;
    }
    kingdom->count -= 1;
    return 1;
}

long long level_total(const Kingdom *kingdom) {
    long long total = 0;
    int i = 0;
    while (i < kingdom->count) {
        total += kingdom->buildings[i].level;
        i += 1;
    }
    return total;
}

int count_kind(const Kingdom *kingdom, const char *kind) {
    int count = 0;
    int i = 0;
    while (i < kingdom->count) {
        if (strcmp(kingdom->buildings[i].kind, kind) == 0) {
            count += 1;
        }
        i += 1;
    }
    return count;
}

int kind_order(const char *kind) {
    int index = type_index(kind);
    if (index < 0) {
        return 5;
    }
    return index;
}
