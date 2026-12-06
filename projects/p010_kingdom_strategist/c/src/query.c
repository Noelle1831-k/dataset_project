#include "app.h"

int total_buildings(const Kingdom *kingdom) {
    int total = 0;
    for (int index = 0; index < BUILDING_COUNT; index += 1) {
        total += kingdom->buildings[index];
    }
    return total;
}

int unit_capacity(const Kingdom *kingdom) {
    return 50 + kingdom->buildings[1] * 20;
}

bool can_afford(const Kingdom *kingdom, const int costs[4], int count) {
    if (kingdom->gold < costs[0] * count) {
        return false;
    }
    if (kingdom->food < costs[1] * count) {
        return false;
    }
    if (kingdom->wood < costs[2] * count) {
        return false;
    }
    if (kingdom->stone < costs[3] * count) {
        return false;
    }
    return true;
}

void pay(Kingdom *kingdom, const int costs[4], int count) {
    kingdom->gold -= costs[0] * count;
    kingdom->food -= costs[1] * count;
    kingdom->wood -= costs[2] * count;
    kingdom->stone -= costs[3] * count;
}

Kingdom *find_target(App *app, const char *kid) {
    if (strcmp(kid, "p") == 0 || kid[0] != 'k') {
        return NULL;
    }
    Kingdom *target = kingdom_by_id(app, kid);
    if (target == NULL || target->vassal) {
        return NULL;
    }
    return target;
}

int unit_headcount(const Kingdom *kingdom, int unit) {
    if (unit < 0 || unit >= UNIT_COUNT) {
        return 0;
    }
    return kingdom->army[unit];
}
