#include "common.h"

void reg_init(Registry *reg) {
    reg->size = 0;
    reg->next_id = 1;
}

Roll *reg_insert(Registry *reg, const int64_t *values, int n) {
    Roll *slot = NULL;
    if (reg->size >= MAX_ROLLS) {
        return NULL;
    }
    slot = &reg->rolls[reg->size];
    dom_build_roll(reg->next_id, values, n, slot);
    reg->order[reg->size] = slot->id;
    reg->size += 1;
    reg->next_id += 1;
    return slot;
}

Roll *reg_get(Registry *reg, int64_t id) {
    for (int i = 0; i < reg->size; i++) {
        if (reg->rolls[i].id == id) {
            return &reg->rolls[i];
        }
    }
    return NULL;
}

bool reg_remove(Registry *reg, int64_t id) {
    for (int i = 0; i < reg->size; i++) {
        if (reg->rolls[i].id == id) {
            for (int j = i; j + 1 < reg->size; j++) {
                reg->rolls[j] = reg->rolls[j + 1];
                reg->order[j] = reg->order[j + 1];
            }
            reg->size -= 1;
            return true;
        }
    }
    return false;
}

int reg_size(const Registry *reg) {
    return reg->size;
}

Roll *reg_last(Registry *reg) {
    if (reg->size == 0) {
        return NULL;
    }
    return &reg->rolls[reg->size - 1];
}

int reg_all(const Registry *reg, Roll *out, int cap) {
    int count = reg->size < cap ? reg->size : cap;
    for (int i = 0; i < count; i++) {
        out[i] = reg->rolls[i];
    }
    return count;
}

int reg_sums(const Registry *reg, int64_t *out, int cap) {
    int count = reg->size < cap ? reg->size : cap;
    for (int i = 0; i < count; i++) {
        out[i] = reg->rolls[i].sum;
    }
    return count;
}

void reg_totals(const Registry *reg, int64_t *count, int64_t *score_total) {
    *count = 0;
    *score_total = 0;
    for (int i = 0; i < reg->size; i++) {
        *count += 1;
        *score_total += reg->rolls[i].score;
    }
}
