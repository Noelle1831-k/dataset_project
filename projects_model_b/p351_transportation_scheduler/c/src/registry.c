#include "common.h"

bool vec_init(TripVec *vec) {
    vec->items = NULL;
    vec->len = 0;
    vec->cap = 0;
    return true;
}

static bool vec_reserve(TripVec *vec, int needed) {
    Trip *next;
    int cap;
    if (needed <= vec->cap) {
        return true;
    }
    cap = vec->cap == 0 ? 8 : vec->cap;
    while (cap < needed) {
        cap *= 2;
    }
    next = (Trip *)realloc(vec->items, sizeof(Trip) * (size_t)cap);
    if (next == NULL) {
        return false;
    }
    vec->items = next;
    vec->cap = cap;
    return true;
}

bool vec_push(TripVec *vec, const Trip *trip) {
    if (!vec_reserve(vec, vec->len + 1)) {
        return false;
    }
    vec->items[vec->len] = *trip;
    vec->len += 1;
    return true;
}

void vec_free(TripVec *vec) {
    free(vec->items);
    vec->items = NULL;
    vec->len = 0;
    vec->cap = 0;
}

bool reg_init(Registry *reg) {
    reg->items = NULL;
    reg->len = 0;
    reg->cap = 0;
    return true;
}

void reg_free(Registry *reg) {
    free(reg->items);
    reg->items = NULL;
    reg->len = 0;
    reg->cap = 0;
}

static bool reg_reserve(Registry *reg, int needed) {
    Trip *next;
    int cap;
    if (needed <= reg->cap) {
        return true;
    }
    cap = reg->cap == 0 ? 8 : reg->cap;
    while (cap < needed) {
        cap *= 2;
    }
    next = (Trip *)realloc(reg->items, sizeof(Trip) * (size_t)cap);
    if (next == NULL) {
        return false;
    }
    reg->items = next;
    reg->cap = cap;
    return true;
}

bool reg_contains(const Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->len; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) {
            return true;
        }
    }
    return false;
}

bool reg_add(Registry *reg, const Trip *trip, Err *err) {
    if (reg_contains(reg, trip->id)) {
        err_set(err, "ERR DUP_ID");
        return false;
    }
    if (!reg_reserve(reg, reg->len + 1)) {
        err_set(err, "ERR BAD_ARG");
        return false;
    }
    reg->items[reg->len] = *trip;
    reg->len += 1;
    return true;
}

const Trip *reg_get(const Registry *reg, const char *id, Err *err) {
    int i;
    for (i = 0; i < reg->len; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) {
            return &reg->items[i];
        }
    }
    err_set(err, "ERR NOT_FOUND");
    return NULL;
}

bool reg_replace(Registry *reg, const Trip *trip, Err *err) {
    int i;
    for (i = 0; i < reg->len; ++i) {
        if (strcmp(reg->items[i].id, trip->id) == 0) {
            reg->items[i] = *trip;
            return true;
        }
    }
    err_set(err, "ERR NOT_FOUND");
    return false;
}

bool reg_remove(Registry *reg, const char *id, Err *err) {
    int i;
    for (i = 0; i < reg->len; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) {
            memmove(&reg->items[i], &reg->items[i + 1],
                    sizeof(Trip) * (size_t)(reg->len - i - 1));
            reg->len -= 1;
            return true;
        }
    }
    err_set(err, "ERR NOT_FOUND");
    return false;
}

bool reg_snapshot(const Registry *reg, TripVec *out) {
    int i;
    vec_init(out);
    for (i = 0; i < reg->len; ++i) {
        if (!vec_push(out, &reg->items[i])) {
            vec_free(out);
            return false;
        }
    }
    return true;
}

bool reg_restore(Registry *reg, const TripVec *state) {
    int i;
    reg_free(reg);
    reg_init(reg);
    for (i = 0; i < state->len; ++i) {
        if (!reg_add(reg, &state->items[i], NULL)) {
            return false;
        }
    }
    return true;
}

int reg_len(const Registry *reg) {
    return reg->len;
}

void reg_mode_counts(const Registry *reg, int64_t counts[4]) {
    int i;
    for (i = 0; i < 4; ++i) {
        counts[i] = 0;
    }
    for (i = 0; i < reg->len; ++i) {
        int index = dom_mode_index(reg->items[i].mode);
        if (index >= 0) {
            counts[index] += 1;
        }
    }
}
