#include "common.h"

bool reg_add_rep(Registry *reg, const Representative *rep) {
    if (reg_find_rep(reg, rep->rep_id) != NULL || reg->rep_count >= MAX_REPS) {
        return false;
    }
    for (size_t index = 0; index < MAX_REPS; index++) {
        if (!reg->reps[index].used) {
            reg->reps[index] = *rep;
            reg->rep_count++;
            return true;
        }
    }
    return false;
}

Representative *reg_find_rep(Registry *reg, const char *rep_id) {
    for (size_t index = 0; index < MAX_REPS; index++) {
        if (reg->reps[index].used && strcmp(reg->reps[index].rep_id, rep_id) == 0) {
            return &reg->reps[index];
        }
    }
    return NULL;
}

bool reg_put_territory(Registry *reg, const Territory *territory) {
    Territory *existing = reg_find_territory(reg, territory->territory_id);
    if (existing != NULL) {
        *existing = *territory;
        existing->used = true;
        return true;
    }
    if (reg->territory_count >= MAX_TERRITORIES) {
        return false;
    }
    for (size_t index = 0; index < MAX_TERRITORIES; index++) {
        if (!reg->territories[index].used) {
            reg->territories[index] = *territory;
            reg->territories[index].used = true;
            reg->territory_count++;
            return true;
        }
    }
    return false;
}

Territory *reg_find_territory(Registry *reg, const char *territory_id) {
    for (size_t index = 0; index < MAX_TERRITORIES; index++) {
        if (reg->territories[index].used &&
            strcmp(reg->territories[index].territory_id, territory_id) == 0) {
            return &reg->territories[index];
        }
    }
    return NULL;
}

void reg_remove_territory(Registry *reg, const char *territory_id) {
    Territory *found = reg_find_territory(reg, territory_id);
    if (found != NULL) {
        found->used = false;
        if (reg->territory_count > 0) {
            reg->territory_count--;
        }
    }
}

int reg_copy_all(Registry *reg, Territory *out, int cap) {
    int copied = 0;
    for (size_t index = 0; index < MAX_TERRITORIES && copied < cap; index++) {
        if (reg->territories[index].used) {
            out[copied++] = reg->territories[index];
        }
    }
    return copied;
}
