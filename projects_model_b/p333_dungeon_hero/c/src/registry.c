#include "common.h"

static int hero_id_cmp(const void *left, const void *right) {
    const Hero *a = (const Hero *)left;
    const Hero *b = (const Hero *)right;
    return strcmp(a->id, b->id);
}

StatusCode reg_add(Registry *reg, const Hero *hero) {
    if (reg->len >= MAX_HEROES) {
        return ST_EMPTY;
    }
    for (size_t i = 0; i < reg->len; i += 1) {
        if (strcmp(reg->items[i].id, hero->id) == 0) {
            return ST_BAD_ARG;
        }
    }
    reg->items[reg->len] = *hero;
    reg->len += 1;
    reg->registrations += 1;
    return ST_OK;
}

StatusCode reg_find(Registry *reg, const char *id, Hero **out) {
    for (size_t i = 0; i < reg->len; i += 1) {
        if (strcmp(reg->items[i].id, id) == 0) {
            *out = &reg->items[i];
            return ST_OK;
        }
    }
    *out = NULL;
    return ST_NOT_FOUND;
}

StatusCode reg_replace(Registry *reg, const Hero *hero) {
    Hero *slot = NULL;
    if (reg_find(reg, hero->id, &slot) != ST_OK) {
        return ST_NOT_FOUND;
    }
    *slot = *hero;
    return ST_OK;
}

size_t reg_count(const Registry *reg) {
    return reg->len;
}

void reg_ordered(const Registry *reg, Hero *out, size_t *count) {
    memcpy(out, reg->items, reg->len * sizeof(Hero));
    qsort(out, reg->len, sizeof(Hero), hero_id_cmp);
    *count = reg->len;
}

void reg_note_action(Registry *reg) {
    reg->actions += 1;
}

void reg_note_rollback(Registry *reg) {
    reg->rollbacks += 1;
}
