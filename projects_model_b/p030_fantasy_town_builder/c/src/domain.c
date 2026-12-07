#include "common.h"

static const char *TYPE_NAMES[] = {"shop", "tavern", "tower", "park", "shrine"};
static const Cost BASE_COSTS[] = {
    {180, 80, 60}, {150, 50, 100}, {220, 180, 140}, {100, 40, 120}, {260, 200, 80},
};
static const i64 TYPE_VALUES[] = {40, 35, 55, 30, 50};

const char *dom_type_name(int index) {
    if (index < 0 || index >= 5) {
        return "shop";
    }
    return TYPE_NAMES[index];
}

int dom_type_index(const char *type) {
    for (int index = 0; index < 5; index++) {
        if (strcmp(type, TYPE_NAMES[index]) == 0) {
            return index;
        }
    }
    return -1;
}

Cost dom_build_cost(const char *type, i64 tier) {
    int index = dom_type_index(type);
    Cost base = BASE_COSTS[index < 0 ? 0 : index];
    Cost result = {base.gold * tier, base.mana * tier, base.wood * tier};
    return result;
}

Cost dom_upgrade_cost(const char *type, i64 tier) {
    int index = dom_type_index(type);
    Cost base = BASE_COSTS[index < 0 ? 0 : index];
    Cost result = {base.gold * tier / 2, base.mana * tier / 2, base.wood * tier / 2};
    return result;
}

Building dom_make_building(const char *id, const char *type, i64 tier, i64 x, i64 y,
                           i64 tick, Cost cost) {
    Building item;
    memset(&item, 0, sizeof(item));
    snprintf(item.id, sizeof(item.id), "%s", id);
    snprintf(item.type, sizeof(item.type), "%s", type);
    item.tier = tier;
    item.x = x;
    item.y = y;
    item.built_tick = tick;
    item.invested_gold = cost.gold;
    item.invested_mana = cost.mana;
    item.invested_wood = cost.wood;
    return item;
}

i64 dom_value(const Building *item) {
    int index = dom_type_index(item->type);
    i64 type_value = TYPE_VALUES[index < 0 ? 0 : index];
    return item->tier * 100 + type_value + (item->x + item->y) / 2;
}

void dom_upkeep(const Building *item, i64 *gold, i64 *mana) {
    *gold = item->tier * 3 + 2;
    *mana = item->tier * 2 + 1;
}

Rates dom_rates(const Building *item) {
    i64 gold = 0, mana = 0, wood = 0, joy = 0;
    if (strcmp(item->type, "shop") == 0) {
        gold = 12;
        mana = 2;
    } else if (strcmp(item->type, "tavern") == 0) {
        gold = 8;
        wood = 2;
        joy = 15;
    } else if (strcmp(item->type, "tower") == 0) {
        mana = 6;
    } else if (strcmp(item->type, "park") == 0) {
        gold = 3;
        wood = 5;
        joy = 25;
    } else if (strcmp(item->type, "shrine") == 0) {
        gold = 2;
        mana = 10;
        joy = 10;
    }
    Rates rates = {gold * item->tier, mana * item->tier, wood * item->tier,
                   joy * item->tier};
    return rates;
}

i64 dom_capacity(const Registry *registry) {
    i64 capacity = 24;
    for (int index = 0; index < registry->count; index++) {
        const Building *item = &registry->items[index];
        if (strcmp(item->type, "shop") == 0 || strcmp(item->type, "tavern") == 0 ||
            strcmp(item->type, "park") == 0) {
            capacity += item->tier * 4;
        }
    }
    return capacity;
}

i64 dom_prosperity(const TownState *state, const Registry *registry) {
    i64 stock = (state->gold + state->mana + state->wood) / 2;
    i64 values = 0;
    for (int index = 0; index < registry->count; index++) {
        values += dom_value(&registry->items[index]) * 3;
    }
    return stock + state->population * 20 + state->happiness / 10 + values;
}
