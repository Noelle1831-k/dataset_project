#include "app.hpp"

using namespace std;

const int UNIT_ATK[4] = {3, 4, 6, 9};
const int UNIT_COST[4][4] = {
    {2, 1, 0, 0},
    {3, 1, 1, 0},
    {5, 3, 0, 0},
    {8, 0, 4, 2},
};
const int BUILD_COST[5][4] = {
    {0, 0, 10, 5},
    {0, 0, 15, 10},
    {10, 0, 20, 0},
    {0, 0, 12, 8},
    {0, 0, 5, 20},
};
const int BUILD_SCORE[5] = {4, 6, 5, 4, 8};

void reset_world(App &app, int gold, int food, int wood, int stone) {
    for (int index = 0; index < 6; index += 1) {
        Kingdom &kingdom = app.kingdoms[index];
        kingdom = Kingdom{};
        kingdom.army.fill(0);
        kingdom.buildings.fill(0);
        if (index == 0) {
            kingdom.kid = "p";
            kingdom.gold = gold;
            kingdom.food = food;
            kingdom.wood = wood;
            kingdom.stone = stone;
            kingdom.lands = 1;
            kingdom.terrain = 0;
            kingdom.vassal = false;
        } else {
            kingdom.kid = "k" + to_string(index);
            kingdom.gold = (gold * index) / 10 + 50;
            kingdom.food = (food * index) / 10 + 40;
            kingdom.wood = (wood * index) / 10 + 30;
            kingdom.stone = (stone * index) / 10 + 20;
            kingdom.army = {20 + 10 * index, 10 + 5 * index, 5 + 2 * index, index};
            kingdom.buildings = {index, index, index, index, index};
            kingdom.lands = 1;
            kingdom.terrain = index % 3;
            kingdom.vassal = false;
        }
    }
    app.count = 6;
    app.tick = 0;
    app.initialized = true;
}

Kingdom *kingdom_by_id(App &app, const string &kid) {
    for (int index = 0; index < app.count; index += 1) {
        if (app.kingdoms[index].kid == kid) {
            return &app.kingdoms[index];
        }
    }
    return nullptr;
}

int army_total(const Kingdom &kingdom) {
    int total = 0;
    for (int count : kingdom.army) {
        total += count;
    }
    return total;
}

int building_total(const Kingdom &kingdom) {
    int total = 0;
    for (int count : kingdom.buildings) {
        total += count;
    }
    return total;
}

int resource_total(const Kingdom &kingdom) {
    return kingdom.gold + kingdom.food + kingdom.wood + kingdom.stone;
}

int army_points(const Kingdom &kingdom) {
    int total = 0;
    for (int index = 0; index < 4; index += 1) {
        total += kingdom.army[index] * UNIT_ATK[index];
    }
    return total;
}
