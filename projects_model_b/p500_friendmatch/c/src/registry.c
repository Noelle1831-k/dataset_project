#include "common.h"
void reg_init(Registry *reg) { reg->count = 0; }
int reg_add(Registry *reg, const Profile *profile) {
    if (reg_find(reg, profile->pid) != NULL) return 0;
    if (reg->count >= FM_MAX_PROFILES) return 0;
    reg->items[reg->count] = *profile;
    reg->count++;
    return 1;
}
Profile *reg_find(Registry *reg, const char *pid) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].pid, pid) == 0) return &reg->items[index];
    }
    return NULL;
}
const Profile *reg_find_const(const Registry *reg, const char *pid) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].pid, pid) == 0) return &reg->items[index];
    }
    return NULL;
}
int reg_replace(Registry *reg, const Profile *profile) {
    Profile *slot = reg_find(reg, profile->pid);
    if (slot != NULL) {
        *slot = *profile;
        return 1;
    }
    if (reg->count >= FM_MAX_PROFILES) return 0;
    reg->items[reg->count++] = *profile;
    return 1;
}
int reg_remove(Registry *reg, const char *pid) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].pid, pid) == 0) {
            for (int move = index + 1; move < reg->count; move++) {
                reg->items[move - 1] = reg->items[move];
            }
            reg->count--;
            return 1;
        }
    }
    return 0;
}
int reg_active(const Registry *reg, Profile *out, int capacity) {
    int count = 0;
    for (int index = 0; index < reg->count && count < capacity; index++) {
        if (strcmp(reg->items[index].status, "ACTIVE") == 0) out[count++] = reg->items[index];
    }
    return count;
}
int reg_count(const Registry *reg) { return reg->count; }
int reg_active_count(const Registry *reg) {
    int count = 0;
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].status, "ACTIVE") == 0) count++;
    }
    return count;
}
int reg_distinct_cities(const Registry *reg) {
    char cities[FM_MAX_PROFILES][FM_MAX_WORD];
    int count = 0;
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].status, "ACTIVE") != 0) continue;
        int seen = 0;
        for (int prior = 0; prior < count; prior++) {
            if (strcmp(cities[prior], reg->items[index].city) == 0) { seen = 1; break; }
        }
        if (!seen) dom_set_text(cities[count++], FM_MAX_WORD, reg->items[index].city);
    }
    return count;
}
