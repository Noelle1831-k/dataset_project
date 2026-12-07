#include "app.h"

const TypeInfo TYPE_TABLE[5] = {
    {"house", 40, 20, 0, 2, 0, 1, 3, 30},
    {"shop", 60, 15, 10, 6, 0, 0, 0, 45},
    {"tavern", 50, 25, 5, 4, 0, 2, 0, 50},
    {"shrine", 30, 10, 30, 0, 5, 3, 0, 60},
    {"park", 20, 30, 0, 0, 0, 4, 0, 25}
};

int type_index(const char *name) {
    int index = 0;
    while (index < 5) {
        if (strcmp(TYPE_TABLE[index].name, name) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

const char *type_name(int index) {
    if (index < 0 || index >= 5) {
        return "";
    }
    return TYPE_TABLE[index].name;
}

const TypeInfo *type_by_index(int index) {
    if (index < 0 || index >= 5) {
        return NULL;
    }
    return &TYPE_TABLE[index];
}

const TypeInfo *type_by_name(const char *name) {
    int index = type_index(name);
    return type_by_index(index);
}

void town_reset(Town *town, int gold, int wood, int mana, int max_turn) {
    town->initialized = 1;
    town->gold = gold;
    town->wood = wood;
    town->mana = mana;
    town->turn = 0;
    town->max_turn = max_turn;
    town->population = BASE_POPULATION;
    town->happiness = 50;
    town->peak_pop = BASE_POPULATION;
    town->count = 0;
}

Town town_clone(const Town *town) {
    Town copy = *town;
    return copy;
}

Building *find_by_id(Town *town, int id) {
    int index = 0;
    while (index < town->count) {
        if (town->buildings[index].id == id) {
            return &town->buildings[index];
        }
        index += 1;
    }
    return NULL;
}

Building *find_by_slot(Town *town, int slot) {
    int index = 0;
    while (index < town->count) {
        if (town->buildings[index].slot == slot) {
            return &town->buildings[index];
        }
        index += 1;
    }
    return NULL;
}

int town_capacity(const Town *town) {
    int total = BASE_POPULATION;
    int index = 0;
    while (index < town->count) {
        const TypeInfo *info = type_by_index(town->buildings[index].type);
        total += info->housing * town->buildings[index].level;
        index += 1;
    }
    return total;
}

Cost total_spent(const Building *item) {
    const TypeInfo *info = type_by_index(item->type);
    int factor = item->level * (item->level + 1) / 2;
    Cost cost;
    cost.gold = info->gold * factor;
    cost.wood = info->wood * factor;
    cost.mana = info->mana * factor;
    return cost;
}

Cost scale_cost(const TypeInfo *info, int factor) {
    Cost cost;
    cost.gold = info->gold * factor;
    cost.wood = info->wood * factor;
    cost.mana = info->mana * factor;
    return cost;
}

int can_afford(const Town *town, Cost cost) {
    return town->gold >= cost.gold && town->wood >= cost.wood &&
           town->mana >= cost.mana;
}
