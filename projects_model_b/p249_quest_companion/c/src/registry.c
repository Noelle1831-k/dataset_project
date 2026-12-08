#include "common.h"

static StatusCode reg_reserve(Registry *reg, size_t needed, ErrCode *err) {
    Quest *items;
    size_t capacity;
    if (needed <= reg->capacity) {
        return ST_OK;
    }
    capacity = reg->capacity == 0 ? 8 : reg->capacity * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    items = (Quest *)realloc(reg->items, capacity * sizeof(Quest));
    if (items == NULL) {
        return fail_with(err, "CMD");
    }
    reg->items = items;
    reg->capacity = capacity;
    return ST_OK;
}

StatusCode reg_insert(Registry *reg, const Quest *quest, ErrCode *err) {
    StatusCode status;
    if (reg_has(reg, quest->id)) {
        return fail_with(err, "EXISTS");
    }
    status = reg_reserve(reg, reg->count + 1, err);
    if (status != ST_OK) {
        return status;
    }
    reg->items[reg->count] = *quest;
    reg->count += 1;
    return ST_OK;
}

bool reg_has(const Registry *reg, const char *quest_id) {
    return reg_get_const(reg, quest_id) != NULL;
}

Quest *reg_get(Registry *reg, const char *quest_id) {
    size_t index;
    for (index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].id, quest_id) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

const Quest *reg_get_const(const Registry *reg, const char *quest_id) {
    size_t index;
    for (index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].id, quest_id) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

StatusCode reg_replace(Registry *reg, const Quest *quest, ErrCode *err) {
    Quest *current = reg_get(reg, quest->id);
    if (current == NULL) {
        return fail_with(err, "NOT_FOUND");
    }
    *current = *quest;
    return ST_OK;
}

size_t reg_count(const Registry *reg) {
    return reg->count;
}

void reg_counts(const Registry *reg, size_t *active, size_t *paused, size_t *complete) {
    size_t index;
    *active = 0;
    *paused = 0;
    *complete = 0;
    for (index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].status, "ACTIVE") == 0) {
            *active += 1;
        } else if (strcmp(reg->items[index].status, "PAUSED") == 0) {
            *paused += 1;
        } else if (strcmp(reg->items[index].status, "COMPLETE") == 0) {
            *complete += 1;
        }
    }
}

void reg_free(Registry *reg) {
    free(reg->items);
    reg->items = NULL;
    reg->count = 0;
    reg->capacity = 0;
}
