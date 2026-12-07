#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
    dom_monster_catalog(reg->monsters, &reg->monster_count);
}

bool reg_add_hunter(Registry *reg, const Hunter *hunter) {
    if (reg->hunter_count >= MAX_HUNTERS) {
        return false;
    }
    reg->hunters[reg->hunter_count] = *hunter;
    reg->hunter_count += 1;
    return true;
}

bool reg_has_hunter(const Registry *reg, const char *id) {
    return reg_find_hunter_const(reg, id) != NULL;
}

Hunter *reg_find_hunter(Registry *reg, const char *id) {
    for (int index = 0; index < reg->hunter_count; ++index) {
        if (strcmp(reg->hunters[index].id, id) == 0) {
            return &reg->hunters[index];
        }
    }
    return NULL;
}

const Hunter *reg_find_hunter_const(const Registry *reg, const char *id) {
    for (int index = 0; index < reg->hunter_count; ++index) {
        if (strcmp(reg->hunters[index].id, id) == 0) {
            return &reg->hunters[index];
        }
    }
    return NULL;
}

const Monster *reg_find_monster(const Registry *reg, const char *id) {
    for (int index = 0; index < reg->monster_count; ++index) {
        if (strcmp(reg->monsters[index].id, id) == 0) {
            return &reg->monsters[index];
        }
    }
    return NULL;
}

int reg_all_hunters(Registry *reg, Hunter **out, int cap) {
    int count = reg->hunter_count < cap ? reg->hunter_count : cap;
    for (int index = 0; index < count; ++index) {
        out[index] = &reg->hunters[index];
    }
    return count;
}

int reg_hunter_count(const Registry *reg) {
    return reg->hunter_count;
}

int64_t reg_total_score(const Registry *reg) {
    int64_t total = 0;
    for (int index = 0; index < reg->hunter_count; ++index) {
        total += reg->hunters[index].score;
    }
    return total;
}

int64_t reg_total_hunts(const Registry *reg) {
    int64_t total = 0;
    for (int index = 0; index < reg->hunter_count; ++index) {
        total += reg->hunters[index].hunts;
    }
    return total;
}
