#include "app.hpp"

using namespace std;

int total_buildings(const Kingdom &kingdom) {
    int total = 0;
    for (int count : kingdom.buildings) {
        total += count;
    }
    return total;
}

int unit_capacity(const Kingdom &kingdom) {
    return 50 + kingdom.buildings[1] * 20;
}

bool can_afford(const Kingdom &kingdom, const int costs[4], int count) {
    if (kingdom.gold < costs[0] * count) {
        return false;
    }
    if (kingdom.food < costs[1] * count) {
        return false;
    }
    if (kingdom.wood < costs[2] * count) {
        return false;
    }
    if (kingdom.stone < costs[3] * count) {
        return false;
    }
    return true;
}

void pay(Kingdom &kingdom, const int costs[4], int count) {
    kingdom.gold -= costs[0] * count;
    kingdom.food -= costs[1] * count;
    kingdom.wood -= costs[2] * count;
    kingdom.stone -= costs[3] * count;
}

Kingdom *find_target(App &app, const string &kid) {
    if (kid == "p" || kid.empty() || kid[0] != 'k') {
        return nullptr;
    }
    Kingdom *target = kingdom_by_id(app, kid);
    if (target == nullptr || target->vassal) {
        return nullptr;
    }
    return target;
}

int unit_headcount(const Kingdom &kingdom, int unit) {
    if (unit < 0 || unit >= 4) {
        return 0;
    }
    return kingdom.army[unit];
}
