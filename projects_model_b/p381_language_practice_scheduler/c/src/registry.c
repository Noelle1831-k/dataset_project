#include "common.h"

static bool reg_grow(Registry *reg, int extra) {
    if (reg->count + extra <= reg->capacity) {
        return true;
    }
    int next = reg->capacity > 0 ? reg->capacity * 2 : 8;
    while (next < reg->count + extra) {
        next *= 2;
    }
    Session *items = (Session *)realloc(reg->items, sizeof(Session) * (size_t)next);
    if (items == NULL) {
        return false;
    }
    reg->items = items;
    reg->capacity = next;
    return true;
}

void reg_init(Registry *reg) {
    reg->items = NULL;
    reg->count = 0;
    reg->capacity = 0;
}

void reg_free(Registry *reg) {
    free(reg->items);
    reg->items = NULL;
    reg->count = 0;
    reg->capacity = 0;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

Session *reg_find(Registry *reg, int64_t sid) {
    for (int index = 0; index < reg->count; index++) {
        if (reg->items[index].sid == sid) {
            return &reg->items[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *reg, const Session *session, Err *err) {
    if (reg_find(reg, session->sid) != NULL) {
        err_set(err, "DUP_ID");
        return ST_BAD_ARG;
    }
    if (!reg_grow(reg, 1)) {
        err_set(err, "RANGE");
        return ST_BAD_ARG;
    }
    reg->items[reg->count] = *session;
    reg->count++;
    return ST_OK;
}

StatusCode reg_replace(Registry *reg, const Session *session, Err *err) {
    for (int index = 0; index < reg->count; index++) {
        if (reg->items[index].sid == session->sid) {
            reg->items[index] = *session;
            return ST_OK;
        }
    }
    err_set(err, "NO_ENTITY");
    return ST_NOT_FOUND;
}

StatusCode reg_restore(Registry *reg, const Session *session, Err *err) {
    for (int index = 0; index < reg->count; index++) {
        if (reg->items[index].sid == session->sid) {
            reg->items[index] = *session;
            return ST_OK;
        }
    }
    return reg_add(reg, session, err);
}

StatusCode reg_require(Registry *reg, int64_t sid, Session **out, Err *err) {
    Session *session = reg_find(reg, sid);
    if (session == NULL) {
        err_set(err, "NO_ENTITY");
        return ST_NOT_FOUND;
    }
    *out = session;
    return ST_OK;
}

StatusCode reg_remove(Registry *reg, int64_t sid, Err *err) {
    for (int index = 0; index < reg->count; index++) {
        if (reg->items[index].sid == sid) {
            for (int move = index; move + 1 < reg->count; move++) {
                reg->items[move] = reg->items[move + 1];
            }
            reg->count--;
            return ST_OK;
        }
    }
    err_set(err, "NO_ENTITY");
    return ST_NOT_FOUND;
}
