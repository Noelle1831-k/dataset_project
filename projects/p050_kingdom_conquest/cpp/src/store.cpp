#include "app.hpp"

const char *BUILD_NAMES[4] = {"farm", "mine", "barracks", "wall"};
const int BUILD_GOLD[4] = {30, 20, 50, 25};
const int BUILD_WOOD[4] = {20, 30, 50, 40};
const char *UNIT_NAMES[3] = {"infantry", "archer", "cavalry"};
const int UNIT_GOLD[3] = {10, 15, 25};
const int UNIT_FOOD[3] = {5, 8, 12};
const int UNIT_POWER[3] = {3, 4, 7};

struct TargetSeed {
    const char *name;
    int defense;
    int loot;
    int food;
};

static const TargetSeed TARGET_SEEDS[8] = {
    {"Rivermoor", 18, 120, 60},
    {"Stonehold", 34, 260, 110},
    {"Emberfield", 52, 410, 170},
    {"Northwatch", 70, 540, 230},
    {"GildedPass", 96, 720, 300},
    {"Ironvale", 128, 940, 380},
    {"Crownspire", 184, 1400, 520},
    {"SunkenReach", 58, 470, 190},
};

const int TARGET_COUNT = 8;

void kingdom_init(Kingdom &k) {
    k.gold = 0;
    k.food = 0;
    k.wood = 0;
    k.tick = 0;
    k.initialized = false;
    kingdom_clear(k);
}

void kingdom_clear(Kingdom &k) {
    k.farm = 0;
    k.mine = 0;
    k.barracks = 0;
    k.wall = 0;
    k.infantry = 0;
    k.archer = 0;
    k.cavalry = 0;
    k.targets.clear();
    for (int index = 0; index < TARGET_COUNT; index += 1) {
        Target target;
        target.id = index + 1;
        target.name = TARGET_SEEDS[index].name;
        target.defense = TARGET_SEEDS[index].defense;
        target.loot = TARGET_SEEDS[index].loot;
        target.food = TARGET_SEEDS[index].food;
        target.conquered = false;
        k.targets.push_back(target);
    }
}

void kingdom_reset(Kingdom &k, int gold, int food, int wood) {
    k.gold = gold;
    k.food = food;
    k.wood = wood;
    k.tick = 0;
    kingdom_clear(k);
    k.initialized = true;
}

int build_index(const std::string &kind) {
    for (int index = 0; index < 4; index += 1) {
        if (kind == BUILD_NAMES[index]) {
            return index;
        }
    }
    return -1;
}

int unit_index(const std::string &unit) {
    for (int index = 0; index < 3; index += 1) {
        if (unit == UNIT_NAMES[index]) {
            return index;
        }
    }
    return -1;
}

int army_total(const Kingdom &k) {
    return k.infantry + k.archer + k.cavalry;
}

int army_cap(const Kingdom &k) {
    return 20 + 12 * k.barracks;
}

int combat_power(const Kingdom &k) {
    int power = 0;
    for (int index = 0; index < 3; index += 1) {
        int count = 0;
        if (index == 0) {
            count = k.infantry;
        } else if (index == 1) {
            count = k.archer;
        } else {
            count = k.cavalry;
        }
        power += UNIT_POWER[index] * count;
    }
    return power;
}

int wall_defense(const Kingdom &k) {
    return 2 * k.wall;
}

int building_total(const Kingdom &k) {
    return k.farm + k.mine + k.barracks + k.wall;
}

int conquered_total(const Kingdom &k) {
    int total = 0;
    for (std::size_t index = 0; index < k.targets.size(); index += 1) {
        if (k.targets[index].conquered) {
            total += 1;
        }
    }
    return total;
}

Target *find_target(Kingdom &k, int target_id) {
    for (std::size_t index = 0; index < k.targets.size(); index += 1) {
        if (k.targets[index].id == target_id) {
            return &k.targets[index];
        }
    }
    return nullptr;
}
