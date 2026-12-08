#include "common.h"

int reg_find_index(const Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->units[i].id, id) == 0) {
            return i;
        }
    }
    return reg->count;
}

const Unit *reg_find(const Registry *reg, const char *id) {
    int index = reg_find_index(reg, id);
    return index == reg->count ? NULL : &reg->units[index];
}

StatusCode reg_add(Registry *reg, const Unit *unit) {
    if (reg->count >= MAX_UNITS || reg_find(reg, unit->id) != NULL) {
        return ST_FULL;
    }
    reg->units[reg->count] = *unit;
    reg->count++;
    return ST_OK;
}

bool reg_remove(Registry *reg, const char *id, Unit *removed) {
    int index = reg_find_index(reg, id);
    if (index == reg->count) {
        return false;
    }
    *removed = reg->units[index];
    for (int i = index; i + 1 < reg->count; i++) {
        reg->units[i] = reg->units[i + 1];
    }
    reg->count--;
    return true;
}

StatusCode reg_update(Registry *reg, const char *id, int has_power, int64_t power,
                      int has_stamina, int64_t stamina, int has_cost, int64_t cost,
                      Unit *changed) {
    int index = reg_find_index(reg, id);
    if (index == reg->count) {
        return ST_NOT_FOUND;
    }
    dom_with_stats(&reg->units[index], has_power, power, has_stamina, stamina, has_cost, cost);
    *changed = reg->units[index];
    return ST_OK;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

int reg_active_count(const Registry *reg) {
    int total = 0;
    for (int i = 0; i < reg->count; i++) {
        if (reg->units[i].active == 1) {
            total++;
        }
    }
    return total;
}

int64_t reg_total_power(const Registry *reg) {
    int64_t total = 0;
    for (int i = 0; i < reg->count; i++) {
        total += reg->units[i].power;
    }
    return total;
}
