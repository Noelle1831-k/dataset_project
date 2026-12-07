#include "common.h"

void reg_init(Registry *reg, int64_t depth) {
    reg->n = 0;
    reg->next_id = 1;
    reg->depth = depth;
    memset(reg->heroes, 0, sizeof(reg->heroes));
}

Hero *reg_add(Registry *reg, const char *name, const char *klass) {
    if (reg_is_full(reg)) {
        return NULL;
    }
    Hero hero = dom_build_hero(reg->next_id, name, klass);
    reg->heroes[reg->n] = hero;
    reg->n += 1;
    reg->next_id += 1;
    return &reg->heroes[reg->n - 1];
}

Hero *reg_get(Registry *reg, int64_t hid) {
    for (int i = 0; i < reg->n; ++i) {
        if (reg->heroes[i].hid == hid) {
            return &reg->heroes[i];
        }
    }
    return NULL;
}

bool reg_remove(Registry *reg, int64_t hid) {
    for (int i = 0; i < reg->n; ++i) {
        if (reg->heroes[i].hid == hid) {
            for (int j = i; j + 1 < reg->n; ++j) {
                reg->heroes[j] = reg->heroes[j + 1];
            }
            reg->n -= 1;
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *reg) {
    return reg->n;
}

int64_t reg_total_gold(const Registry *reg) {
    int64_t total = 0;
    for (int i = 0; i < reg->n; ++i) {
        total += reg->heroes[i].gold;
    }
    return total;
}

bool reg_is_full(const Registry *reg) {
    return reg->n >= DOM_MAX_HEROES;
}

void reg_export(const Registry *reg, Frame *frame) {
    frame->n = reg->n;
    frame->next_id = reg->next_id;
    frame->depth = reg->depth;
    for (int i = 0; i < reg->n; ++i) {
        frame->rows[i] = reg->heroes[i];
    }
}

void reg_load(Registry *reg, const Frame *frame) {
    reg->n = frame->n;
    reg->next_id = frame->next_id;
    reg->depth = frame->depth;
    for (int i = 0; i < frame->n; ++i) {
        reg->heroes[i] = frame->rows[i];
    }
}
