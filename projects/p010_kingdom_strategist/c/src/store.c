#include "app.h"

const int UNIT_ATK[UNIT_COUNT] = {3, 4, 6, 9};
const int UNIT_COST[UNIT_COUNT][4] = {
    {2, 1, 0, 0},
    {3, 1, 1, 0},
    {5, 3, 0, 0},
    {8, 0, 4, 2},
};
const int BUILD_COST[BUILDING_COUNT][4] = {
    {0, 0, 10, 5},
    {0, 0, 15, 10},
    {10, 0, 20, 0},
    {0, 0, 12, 8},
    {0, 0, 5, 20},
};
const int BUILD_SCORE[BUILDING_COUNT] = {4, 6, 5, 4, 8};

void reset_world(App *app, int gold, int food, int wood, int stone) {
    for (int index = 0; index < KINGDOM_COUNT; index += 1) {
        Kingdom *kingdom = &app->kingdoms[index];
        memset(kingdom, 0, sizeof(Kingdom));
        if (index == 0) {
            strcpy(kingdom->kid, "p");
            kingdom->gold = gold;
            kingdom->food = food;
            kingdom->wood = wood;
            kingdom->stone = stone;
            kingdom->lands = 1;
            kingdom->terrain = 0;
            kingdom->vassal = false;
        } else {
            snprintf(kingdom->kid, sizeof(kingdom->kid), "k%d", index);
            kingdom->gold = (gold * index) / 10 + 50;
            kingdom->food = (food * index) / 10 + 40;
            kingdom->wood = (wood * index) / 10 + 30;
            kingdom->stone = (stone * index) / 10 + 20;
            kingdom->army[0] = 20 + 10 * index;
            kingdom->army[1] = 10 + 5 * index;
            kingdom->army[2] = 5 + 2 * index;
            kingdom->army[3] = index;
            for (int slot = 0; slot < BUILDING_COUNT; slot += 1) {
                kingdom->buildings[slot] = index;
            }
            kingdom->lands = 1;
            kingdom->terrain = index % 3;
            kingdom->vassal = false;
        }
    }
    app->count = KINGDOM_COUNT;
    app->tick = 0;
    app->initialized = true;
}

Kingdom *kingdom_by_id(App *app, const char *kid) {
    for (int index = 0; index < app->count; index += 1) {
        if (strcmp(app->kingdoms[index].kid, kid) == 0) {
            return &app->kingdoms[index];
        }
    }
    return NULL;
}

int army_total(const Kingdom *kingdom) {
    int total = 0;
    for (int index = 0; index < UNIT_COUNT; index += 1) {
        total += kingdom->army[index];
    }
    return total;
}

int building_total(const Kingdom *kingdom) {
    int total = 0;
    for (int index = 0; index < BUILDING_COUNT; index += 1) {
        total += kingdom->buildings[index];
    }
    return total;
}

int resource_total(const Kingdom *kingdom) {
    return kingdom->gold + kingdom->food + kingdom->wood + kingdom->stone;
}

int army_points(const Kingdom *kingdom) {
    int total = 0;
    for (int index = 0; index < UNIT_COUNT; index += 1) {
        total += kingdom->army[index] * UNIT_ATK[index];
    }
    return total;
}
