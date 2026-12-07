#include "app.h"

static const long long B_YIELD_GOLD[BUILDING_COUNT] = {0, 4, 0, 2, 0};
static const long long B_YIELD_FOOD[BUILDING_COUNT] = {6, 0, 0, 2, 0};
static const long long B_YIELD_WOOD[BUILDING_COUNT] = {0, 0, 5, 0, 0};
static const long long B_DEFENSE[BUILDING_COUNT] = {0, 1, 0, 1, 2};
static const long long U_ATTACK[UNIT_COUNT] = {3, 5, 8};
static const long long U_UPKEEP[UNIT_COUNT] = {1, 1, 2};

long long attack_power(const Empire *emp) {
    long long power = 0;
    for (int i = 0; i < UNIT_COUNT; i++) {
        power += U_ATTACK[i] * emp->units[i];
    }
    return power;
}

long long defense_value(const Empire *emp) {
    long long defense = 0;
    for (int i = 0; i < BUILDING_COUNT; i++) {
        defense += B_DEFENSE[i] * emp->buildings[i];
    }
    return defense;
}

long long upkeep_value(const Empire *emp) {
    long long upkeep = 0;
    for (int i = 0; i < UNIT_COUNT; i++) {
        upkeep += U_UPKEEP[i] * emp->units[i];
    }
    return upkeep;
}

int remove_units(Empire *emp, long long losses) {
    int removed = 0;
    for (int i = 0; i < UNIT_COUNT; i++) {
        if (removed >= losses) {
            break;
        }
        long long take = losses - removed;
        if (emp->units[i] < take) {
            take = emp->units[i];
        }
        emp->units[i] -= (int)take;
        removed += (int)take;
    }
    return removed;
}

bool affordable_build(const Empire *emp, int index, long long count) {
    long long need_gold = building_cost_gold(index) * count;
    long long need_wood = building_cost_wood(index) * count;
    return emp->gold >= need_gold && emp->wood >= need_wood;
}

bool affordable_train(const Empire *emp, int index, long long count) {
    long long need_gold = unit_cost_gold(index) * count;
    long long need_food = unit_cost_food(index) * count;
    return emp->gold >= need_gold && emp->food >= need_food;
}

void apply_build(Empire *emp, int index, long long count, LineList *out) {
    char line[LINE_MAX];
    emp->gold -= building_cost_gold(index) * count;
    emp->wood -= building_cost_wood(index) * count;
    emp->buildings[index] += (int)count;
    snprintf(line, sizeof(line), "BUILD %s %lld total=%d gold=%lld wood=%lld",
             BUILDING_ORDER[index], count, emp->buildings[index],
             emp->gold, emp->wood);
    lines_add(out, line);
}

void apply_train(Empire *emp, int index, long long count, LineList *out) {
    char line[LINE_MAX];
    emp->gold -= unit_cost_gold(index) * count;
    emp->food -= unit_cost_food(index) * count;
    emp->units[index] += (int)count;
    snprintf(line, sizeof(line), "TRAIN %s %lld total=%d gold=%lld food=%lld",
             UNIT_ORDER[index], count, emp->units[index], emp->gold, emp->food);
    lines_add(out, line);
}

void apply_raid(Empire *emp, const char *target, long long garrison,
                LineList *out) {
    char line[LINE_MAX];
    const char *result = "LOSS";
    long long loot_gold = 0;
    long long loot_wood = 0;
    long long losses = 0;
    long long power = attack_power(emp);
    emp->raids += 1;
    if (power > garrison) {
        result = "WIN";
        loot_gold = garrison * 4;
        loot_wood = garrison * 2;
        losses = garrison / 4;
        emp->wins += 1;
    } else if (power == garrison) {
        result = "DRAW";
        losses = 1;
    } else {
        losses = garrison / 2 + 1;
    }
    int lost = remove_units(emp, losses);
    emp->gold += loot_gold;
    emp->wood += loot_wood;
    snprintf(line, sizeof(line),
             "RAID %s %s loot=%lld loot=%lld lost=%d",
             target, result, loot_gold, loot_wood, lost);
    lines_add(out, line);
}

void apply_tick(Empire *emp, long long ticks, LineList *out) {
    char line[LINE_MAX];
    long long deserters = 0;
    for (long long t = 0; t < ticks; t++) {
        emp->turn += 1;
        for (int i = 0; i < BUILDING_COUNT; i++) {
            long long owned = emp->buildings[i];
            emp->gold += B_YIELD_GOLD[i] * owned;
            emp->food += B_YIELD_FOOD[i] * owned;
            emp->wood += B_YIELD_WOOD[i] * owned;
        }
        emp->food -= upkeep_value(emp);
        if (emp->food < 0) {
            emp->food = 0;
            int gone = remove_units(emp, 1);
            if (gone > 0) {
                deserters += 1;
                emp->deserters += 1;
            }
        }
    }
    snprintf(line, sizeof(line),
             "TICK %lld turn=%lld gold=%lld food=%lld wood=%lld deserters=%lld",
             ticks, emp->turn, emp->gold, emp->food, emp->wood, deserters);
    lines_add(out, line);
}
