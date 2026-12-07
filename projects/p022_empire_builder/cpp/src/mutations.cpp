#include "app.hpp"

static const long long B_YIELD_GOLD[BUILDING_COUNT] = {0, 4, 0, 2, 0};
static const long long B_YIELD_FOOD[BUILDING_COUNT] = {6, 0, 0, 2, 0};
static const long long B_YIELD_WOOD[BUILDING_COUNT] = {0, 0, 5, 0, 0};
static const long long B_DEFENSE[BUILDING_COUNT] = {0, 1, 0, 1, 2};
static const long long U_ATTACK[UNIT_COUNT] = {3, 5, 8};
static const long long U_UPKEEP[UNIT_COUNT] = {1, 1, 2};

long long attack_power(const Empire &emp) {
    long long power = 0;
    for (int i = 0; i < UNIT_COUNT; ++i) {
        power += U_ATTACK[i] * emp.units[i];
    }
    return power;
}

long long defense_value(const Empire &emp) {
    long long defense = 0;
    for (int i = 0; i < BUILDING_COUNT; ++i) {
        defense += B_DEFENSE[i] * emp.buildings[i];
    }
    return defense;
}

long long upkeep_value(const Empire &emp) {
    long long upkeep = 0;
    for (int i = 0; i < UNIT_COUNT; ++i) {
        upkeep += U_UPKEEP[i] * emp.units[i];
    }
    return upkeep;
}

int remove_units(Empire &emp, long long losses) {
    int removed = 0;
    for (int i = 0; i < UNIT_COUNT; ++i) {
        if (removed >= losses) {
            break;
        }
        long long take = losses - removed;
        if (emp.units[i] < take) {
            take = emp.units[i];
        }
        emp.units[i] -= static_cast<int>(take);
        removed += static_cast<int>(take);
    }
    return removed;
}

bool affordable_build(const Empire &emp, int index, long long count) {
    long long need_gold = building_cost_gold(index) * count;
    long long need_wood = building_cost_wood(index) * count;
    return emp.gold >= need_gold && emp.wood >= need_wood;
}

bool affordable_train(const Empire &emp, int index, long long count) {
    long long need_gold = unit_cost_gold(index) * count;
    long long need_food = unit_cost_food(index) * count;
    return emp.gold >= need_gold && emp.food >= need_food;
}

std::string apply_build(Empire &emp, int index, long long count) {
    emp.gold -= building_cost_gold(index) * count;
    emp.wood -= building_cost_wood(index) * count;
    emp.buildings[index] += static_cast<int>(count);
    std::string line = "BUILD ";
    line += BUILDING_ORDER[index];
    line += " " + std::to_string(count);
    line += " total=" + std::to_string(emp.buildings[index]);
    line += " gold=" + std::to_string(emp.gold);
    line += " wood=" + std::to_string(emp.wood);
    return line;
}

std::string apply_train(Empire &emp, int index, long long count) {
    emp.gold -= unit_cost_gold(index) * count;
    emp.food -= unit_cost_food(index) * count;
    emp.units[index] += static_cast<int>(count);
    std::string line = "TRAIN ";
    line += UNIT_ORDER[index];
    line += " " + std::to_string(count);
    line += " total=" + std::to_string(emp.units[index]);
    line += " gold=" + std::to_string(emp.gold);
    line += " food=" + std::to_string(emp.food);
    return line;
}

std::string apply_raid(Empire &emp, const std::string &target, long long garrison) {
    long long power = attack_power(emp);
    emp.raids += 1;
    long long loot_gold = 0;
    long long loot_wood = 0;
    long long losses = 0;
    std::string result = "LOSS";
    if (power > garrison) {
        result = "WIN";
        loot_gold = garrison * 4;
        loot_wood = garrison * 2;
        losses = garrison / 4;
        emp.wins += 1;
    } else if (power == garrison) {
        result = "DRAW";
        losses = 1;
    } else {
        losses = garrison / 2 + 1;
    }
    int lost = remove_units(emp, losses);
    emp.gold += loot_gold;
    emp.wood += loot_wood;
    std::string line = "RAID " + target + " " + result;
    line += " loot=" + std::to_string(loot_gold);
    line += " loot=" + std::to_string(loot_wood);
    line += " lost=" + std::to_string(lost);
    return line;
}

std::string apply_tick(Empire &emp, long long ticks) {
    long long deserters = 0;
    for (long long t = 0; t < ticks; ++t) {
        emp.turn += 1;
        for (int i = 0; i < BUILDING_COUNT; ++i) {
            long long owned = emp.buildings[i];
            emp.gold += B_YIELD_GOLD[i] * owned;
            emp.food += B_YIELD_FOOD[i] * owned;
            emp.wood += B_YIELD_WOOD[i] * owned;
        }
        emp.food -= upkeep_value(emp);
        if (emp.food < 0) {
            emp.food = 0;
            int gone = remove_units(emp, 1);
            if (gone > 0) {
                deserters += 1;
                emp.deserters += 1;
            }
        }
    }
    std::string line = "TICK " + std::to_string(ticks);
    line += " turn=" + std::to_string(emp.turn);
    line += " gold=" + std::to_string(emp.gold);
    line += " food=" + std::to_string(emp.food);
    line += " wood=" + std::to_string(emp.wood);
    line += " deserters=" + std::to_string(deserters);
    return line;
}
