#include "app.h"

static void build_cost(int kind, long long *credits, long long *alloys) {
    if (kind == KIND_HAB) {
        *credits = 30;
        *alloys = 10;
    } else if (kind == KIND_LAB) {
        *credits = 40;
        *alloys = 15;
    } else if (kind == KIND_MINE) {
        *credits = 35;
        *alloys = 20;
    } else if (kind == KIND_REACTOR) {
        *credits = 45;
        *alloys = 25;
    } else {
        *credits = 25;
        *alloys = 10;
    }
}

static void upgrade_cost(int kind, long long *credits, long long *alloys) {
    if (kind == KIND_HAB) {
        *credits = 20;
        *alloys = 8;
    } else if (kind == KIND_LAB) {
        *credits = 25;
        *alloys = 10;
    } else if (kind == KIND_MINE) {
        *credits = 20;
        *alloys = 12;
    } else if (kind == KIND_REACTOR) {
        *credits = 30;
        *alloys = 15;
    } else {
        *credits = 15;
        *alloys = 8;
    }
}

int build_structure(Colony *colony, int kind, History *history, char *out, size_t cap) {
    long long credit_cost = 0;
    long long alloy_cost = 0;
    if (colony->nstructs >= MAX_STRUCTURES) {
        snprintf(out, cap, "ERR CAPACITY");
        return 0;
    }
    build_cost(kind, &credit_cost, &alloy_cost);
    if (colony->credits < credit_cost || colony->alloys < alloy_cost) {
        snprintf(out, cap, "ERR FUNDS");
        return 0;
    }
    push_snapshot(history, colony);
    colony->credits -= credit_cost;
    colony->alloys -= alloy_cost;
    Structure *item = &colony->structures[colony->nstructs];
    item->id = colony->next_id;
    item->kind = kind;
    item->level = 1;
    colony->next_id += 1;
    colony->nstructs += 1;
    snprintf(out, cap, "BUILT %d %s lvl=1 credits=%lld alloys=%lld",
        item->id, type_name(kind), colony->credits, colony->alloys);
    return 1;
}

int upgrade_structure(Colony *colony, int id, History *history, char *out, size_t cap) {
    Structure *item = lookup_structure(colony, id);
    long long credit_cost = 0;
    long long alloy_cost = 0;
    if (item == NULL) {
        snprintf(out, cap, "ERR ID");
        return 0;
    }
    if (item->level >= MAX_LEVEL) {
        snprintf(out, cap, "ERR LEVEL");
        return 0;
    }
    upgrade_cost(item->kind, &credit_cost, &alloy_cost);
    credit_cost *= item->level;
    alloy_cost *= item->level;
    if (colony->credits < credit_cost || colony->alloys < alloy_cost) {
        snprintf(out, cap, "ERR FUNDS");
        return 0;
    }
    push_snapshot(history, colony);
    colony->credits -= credit_cost;
    colony->alloys -= alloy_cost;
    item->level += 1;
    snprintf(out, cap, "UPGRADED %d %s lvl=%d credits=%lld alloys=%lld",
        id, type_name(item->kind), item->level, colony->credits, colony->alloys);
    return 1;
}

int demolish_structure(Colony *colony, int id, History *history, char *out, size_t cap) {
    Structure *item = lookup_structure(colony, id);
    if (item == NULL) {
        snprintf(out, cap, "ERR ID");
        return 0;
    }
    int kind = item->kind;
    int index = (int)(item - colony->structures);
    long long credit_cost = 0;
    long long alloy_cost = 0;
    build_cost(kind, &credit_cost, &alloy_cost);
    push_snapshot(history, colony);
    long long credit_salvage = credit_cost / 2;
    long long alloy_salvage = alloy_cost / 3;
    colony->credits += credit_salvage;
    colony->alloys += alloy_salvage;
    for (int move = index; move < colony->nstructs - 1; move += 1) {
        colony->structures[move] = colony->structures[move + 1];
    }
    colony->nstructs -= 1;
    int capacity = colony_capacity(colony);
    if (colony->pop > capacity) {
        colony->pop = capacity;
    }
    snprintf(out, cap, "REMOVED %d %s salvage=%lldc/%llda credits=%lld alloys=%lld capacity=%d",
        id, type_name(kind), credit_salvage, alloy_salvage,
        colony->credits, colony->alloys, capacity);
    return 1;
}

static int simulate_tick(Colony *colony) {
    int upkeep = colony_total_levels(colony);
    long long gain_alloys = 0;
    long long gain_energy = 0;
    long long gain_science = 0;
    long long gain_food = 0;
    for (int index = 0; index < colony->nstructs; index += 1) {
        Structure *item = &colony->structures[index];
        long long output = structure_output(colony, item);
        if (item->kind == KIND_MINE) {
            gain_alloys += output;
        } else if (item->kind == KIND_REACTOR) {
            gain_energy += output;
        } else if (item->kind == KIND_LAB) {
            gain_science += output;
        } else if (item->kind == KIND_FARM) {
            gain_food += output;
        }
    }
    int shortage = colony->energy + gain_energy < upkeep;
    long long divisor = shortage ? 2 : 1;
    colony->alloys += gain_alloys / divisor;
    colony->science += gain_science / divisor;
    colony->food += gain_food / divisor;
    colony->credits += colony->pop / 2 + 1;
    colony->turn += 1;
    if (shortage) {
        colony->energy = 0;
    } else {
        colony->energy += gain_energy - upkeep;
    }
    if (colony->food >= colony->pop) {
        colony->food -= colony->pop;
        if (colony->turn % 2 == 0 && colony->pop < colony_capacity(colony)) {
            colony->pop += 1;
        }
    } else {
        colony->food = 0;
        if (colony->pop > 1) {
            colony->pop -= 1;
        }
    }
    return shortage;
}

int advance_colony(Colony *colony, int ticks, History *history, char *out, size_t cap) {
    push_snapshot(history, colony);
    int shortages = 0;
    for (int step = 0; step < ticks; step += 1) {
        if (simulate_tick(colony) != 0) {
            shortages += 1;
        }
    }
    snprintf(out, cap, "STEP turn=%lld credits=%lld alloys=%lld energy=%lld science=%lld food=%lld pop=%d/%d shortages=%d",
        colony->turn, colony->credits, colony->alloys, colony->energy,
        colony->science, colony->food, colony->pop, colony_capacity(colony), shortages);
    return 1;
}
