#include "app.h"

static const char *BUILD_NAMES[4] = {"farm", "mine", "barracks", "wall"};
static const int BUILD_GOLD[4] = {30, 20, 50, 25};
static const int BUILD_WOOD[4] = {20, 30, 50, 40};
static const char *UNIT_NAMES[3] = {"infantry", "archer", "cavalry"};
static const int UNIT_GOLD[3] = {10, 15, 25};
static const int UNIT_FOOD[3] = {5, 8, 12};
static const int UNIT_POWER[3] = {3, 4, 7};

typedef struct {
    const char *name;
    int defense;
    int loot;
    int food;
} TargetSeed;

static const TargetSeed SEEDS[TARGET_COUNT] = {
    {"Rivermoor", 18, 120, 60},
    {"Stonehold", 34, 260, 110},
    {"Emberfield", 52, 410, 170},
    {"Northwatch", 70, 540, 230},
    {"GildedPass", 96, 720, 300},
    {"Ironvale", 128, 940, 380},
    {"Crownspire", 184, 1400, 520},
    {"SunkenReach", 58, 470, 190}
};

void kingdom_clear(Kingdom *k) {
    int index;
    k->farm = 0;
    k->mine = 0;
    k->barracks = 0;
    k->wall = 0;
    k->infantry = 0;
    k->archer = 0;
    k->cavalry = 0;
    for (index = 0; index < TARGET_COUNT; index += 1) {
        Target *target = &k->targets[index];
        target->id = index + 1;
        strcpy(target->name, SEEDS[index].name);
        target->defense = SEEDS[index].defense;
        target->loot = SEEDS[index].loot;
        target->food = SEEDS[index].food;
        target->conquered = 0;
    }
}

void kingdom_init(Kingdom *k) {
    k->gold = 0;
    k->food = 0;
    k->wood = 0;
    k->tick = 0;
    k->initialized = 0;
    kingdom_clear(k);
}

void kingdom_reset(Kingdom *k, int gold, int food, int wood) {
    k->gold = gold;
    k->food = food;
    k->wood = wood;
    k->tick = 0;
    kingdom_clear(k);
    k->initialized = 1;
}

int army_total(const Kingdom *k) {
    return k->infantry + k->archer + k->cavalry;
}

int army_cap(const Kingdom *k) {
    return 20 + 12 * k->barracks;
}

int combat_power(const Kingdom *k) {
    int counts[3];
    int power = 0;
    int index;
    counts[0] = k->infantry;
    counts[1] = k->archer;
    counts[2] = k->cavalry;
    for (index = 0; index < 3; index += 1) {
        power += UNIT_POWER[index] * counts[index];
    }
    return power;
}

int wall_defense(const Kingdom *k) {
    return 2 * k->wall;
}

int building_total(const Kingdom *k) {
    return k->farm + k->mine + k->barracks + k->wall;
}

int conquered_total(const Kingdom *k) {
    int total = 0;
    int index;
    for (index = 0; index < TARGET_COUNT; index += 1) {
        if (k->targets[index].conquered) {
            total += 1;
        }
    }
    return total;
}

Target *find_target(Kingdom *k, int target_id) {
    int index;
    for (index = 0; index < TARGET_COUNT; index += 1) {
        if (k->targets[index].id == target_id) {
            return &k->targets[index];
        }
    }
    return NULL;
}

int build_index(const char *token) {
    int index;
    for (index = 0; index < 4; index += 1) {
        if (strcmp(token, BUILD_NAMES[index]) == 0) {
            return index;
        }
    }
    return -1;
}

int unit_index(const char *token) {
    int index;
    for (index = 0; index < 3; index += 1) {
        if (strcmp(token, UNIT_NAMES[index]) == 0) {
            return index;
        }
    }
    return -1;
}

const char *build_name(int index) {
    return BUILD_NAMES[index];
}

const char *unit_name(int index) {
    return UNIT_NAMES[index];
}

void build_cost(int index, int *gold, int *wood) {
    *gold = BUILD_GOLD[index];
    *wood = BUILD_WOOD[index];
}

void unit_cost(int index, int *gold, int *food) {
    *gold = UNIT_GOLD[index];
    *food = UNIT_FOOD[index];
}

void kingdom_snapshot(const Kingdom *k, Snapshot *out) {
    int index;
    out->gold = k->gold;
    out->food = k->food;
    out->wood = k->wood;
    out->tick = k->tick;
    out->farm = k->farm;
    out->mine = k->mine;
    out->barracks = k->barracks;
    out->wall = k->wall;
    out->infantry = k->infantry;
    out->archer = k->archer;
    out->cavalry = k->cavalry;
    for (index = 0; index < TARGET_COUNT; index += 1) {
        out->conquered[index] = k->targets[index].conquered;
    }
}

void kingdom_restore(Kingdom *k, const Snapshot *snap) {
    int index;
    k->gold = snap->gold;
    k->food = snap->food;
    k->wood = snap->wood;
    k->tick = snap->tick;
    k->farm = snap->farm;
    k->mine = snap->mine;
    k->barracks = snap->barracks;
    k->wall = snap->wall;
    k->infantry = snap->infantry;
    k->archer = snap->archer;
    k->cavalry = snap->cavalry;
    for (index = 0; index < TARGET_COUNT; index += 1) {
        k->targets[index].conquered = snap->conquered[index];
    }
}
