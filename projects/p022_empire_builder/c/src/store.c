#include "app.h"

const char *BUILDING_ORDER[BUILDING_COUNT] = {
    "FARM", "MINE", "LUMBER", "MARKET", "BARRACK"
};

const char *UNIT_ORDER[UNIT_COUNT] = {"SPEAR", "ARCHER", "CAVALRY"};

static const long long B_GOLD[BUILDING_COUNT] = {10, 15, 10, 20, 25};
static const long long B_WOOD[BUILDING_COUNT] = {20, 30, 15, 25, 40};
static const long long U_GOLD[UNIT_COUNT] = {5, 8, 12};
static const long long U_FOOD[UNIT_COUNT] = {4, 3, 6};

int building_index(const char *name) {
    for (int i = 0; i < BUILDING_COUNT; i++) {
        if (strcmp(name, BUILDING_ORDER[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int unit_index(const char *name) {
    for (int i = 0; i < UNIT_COUNT; i++) {
        if (strcmp(name, UNIT_ORDER[i]) == 0) {
            return i;
        }
    }
    return -1;
}

void empire_init(Empire *emp, long long gold, long long food, long long wood) {
    emp->gold = gold;
    emp->food = food;
    emp->wood = wood;
    for (int i = 0; i < BUILDING_COUNT; i++) {
        emp->buildings[i] = 0;
    }
    for (int i = 0; i < UNIT_COUNT; i++) {
        emp->units[i] = 0;
    }
    emp->turn = 0;
    emp->raids = 0;
    emp->wins = 0;
    emp->deserters = 0;
}

void empire_capture(const Empire *emp, Snapshot *snap) {
    snap->gold = emp->gold;
    snap->food = emp->food;
    snap->wood = emp->wood;
    for (int i = 0; i < BUILDING_COUNT; i++) {
        snap->bcounts[i] = emp->buildings[i];
    }
    for (int i = 0; i < UNIT_COUNT; i++) {
        snap->ucounts[i] = emp->units[i];
    }
    snap->turn = emp->turn;
    snap->raids = emp->raids;
    snap->wins = emp->wins;
    snap->deserters = emp->deserters;
}

void empire_restore(Empire *emp, const Snapshot *snap) {
    emp->gold = snap->gold;
    emp->food = snap->food;
    emp->wood = snap->wood;
    for (int i = 0; i < BUILDING_COUNT; i++) {
        emp->buildings[i] = snap->bcounts[i];
    }
    for (int i = 0; i < UNIT_COUNT; i++) {
        emp->units[i] = snap->ucounts[i];
    }
    emp->turn = snap->turn;
    emp->raids = snap->raids;
    emp->wins = snap->wins;
    emp->deserters = snap->deserters;
}

long long total_buildings(const Empire *emp) {
    long long total = 0;
    for (int i = 0; i < BUILDING_COUNT; i++) {
        total += emp->buildings[i];
    }
    return total;
}

long long total_units(const Empire *emp) {
    long long total = 0;
    for (int i = 0; i < UNIT_COUNT; i++) {
        total += emp->units[i];
    }
    return total;
}

long long building_cost_gold(int index) {
    return B_GOLD[index];
}

long long building_cost_wood(int index) {
    return B_WOOD[index];
}

long long unit_cost_gold(int index) {
    return U_GOLD[index];
}

long long unit_cost_food(int index) {
    return U_FOOD[index];
}
