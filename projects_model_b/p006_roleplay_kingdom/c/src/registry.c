#include "common.h"

int reg_index(const Registry *registry, const char *kid) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].kid, kid) == 0) return i;
    }
    return -1;
}

Kingdom *reg_get(Registry *registry, const char *kid) {
    int index = reg_index(registry, kid);
    return index < 0 ? NULL : &registry->items[index];
}

const Kingdom *reg_get_const(const Registry *registry, const char *kid) {
    int index = reg_index(registry, kid);
    return index < 0 ? NULL : &registry->items[index];
}

StatusCode reg_add(Registry *registry, const Kingdom *kingdom) {
    if (reg_index(registry, kingdom->kid) >= 0) return ST_DUPLICATE;
    if (registry->count >= REG_CAP) return ST_LIMIT;
    int index = registry->count;
    registry->items[index] = *kingdom;
    for (int i = 0; i < REG_CAP; ++i) {
        registry->relations[index][i] = 0;
        registry->relations[i][index] = 0;
    }
    registry->count += 1;
    return ST_OK;
}

void reg_relation_set(Registry *registry, const char *left, const char *right,
                      const char *stance) {
    int a = reg_index(registry, left);
    int b = reg_index(registry, right);
    if (a < 0 || b < 0 || a == b) return;
    int8_t value = 0;
    if (strcmp(stance, "ally") == 0) value = 1;
    if (strcmp(stance, "war") == 0) value = 2;
    registry->relations[a][b] = value;
    registry->relations[b][a] = value;
}

const char *reg_relation_get(const Registry *registry, const char *left, const char *right) {
    int a = reg_index(registry, left);
    int b = reg_index(registry, right);
    if (a < 0 || b < 0) return "neutral";
    if (registry->relations[a][b] == 1) return "ally";
    if (registry->relations[a][b] == 2) return "war";
    return "neutral";
}

void reg_relation_counts(const Registry *registry, const char *kid, int *allies, int *wars) {
    int index = reg_index(registry, kid);
    *allies = 0;
    *wars = 0;
    if (index < 0) return;
    for (int i = 0; i < registry->count; ++i) {
        if (registry->relations[index][i] == 1) *allies += 1;
        if (registry->relations[index][i] == 2) *wars += 1;
    }
}

void reg_pair_counts(const Registry *registry, int *allies, int *wars) {
    *allies = 0;
    *wars = 0;
    for (int i = 0; i < registry->count; ++i) {
        for (int j = i + 1; j < registry->count; ++j) {
            if (registry->relations[i][j] == 1) *allies += 1;
            if (registry->relations[i][j] == 2) *wars += 1;
        }
    }
}

void reg_snapshot(const Registry *registry, Snapshot *snapshot) {
    memcpy(&snapshot->state, registry, sizeof(Registry));
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    memcpy(registry, &snapshot->state, sizeof(Registry));
}
