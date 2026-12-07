#include "common.h"

static int compare_ids(const void *left, const void *right) {
    return strcmp((const char *)left, (const char *)right);
}

StatusCode reg_add(Registry *reg, const Match *match) {
    if (reg->count >= MAX_MATCHES || reg_has(reg, match->id)) {
        return ST_BAD_ARG;
    }
    reg->items[reg->count] = *match;
    reg->count++;
    reg->registrations++;
    reg->mutations++;
    return ST_OK;
}

Match *reg_get(Registry *reg, const char *id) {
    for (size_t i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].id, id) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

const Match *reg_get_const(const Registry *reg, const char *id) {
    for (size_t i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].id, id) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

bool reg_has(const Registry *reg, const char *id) {
    return reg_get_const(reg, id) != NULL;
}

bool reg_remove(Registry *reg, const char *id) {
    for (size_t i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].id, id) == 0) {
            reg->items[i] = reg->items[reg->count - 1];
            reg->count--;
            reg->mutations++;
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *reg) {
    return (int)reg->count;
}

int reg_recorded_count(const Registry *reg) {
    int total = 0;
    for (size_t i = 0; i < reg->count; i++) {
        if (reg->items[i].recorded) {
            total++;
        }
    }
    return total;
}

int reg_pending_count(const Registry *reg) {
    return reg_count(reg) - reg_recorded_count(reg);
}

int reg_ids(const Registry *reg, char out[][MAX_ID_LEN + 1]) {
    int total = 0;
    for (size_t i = 0; i < reg->count && total < MAX_MATCHES; i++) {
        snprintf(out[total], MAX_ID_LEN + 1, "%s", reg->items[i].id);
        total++;
    }
    qsort(out, (size_t)total, sizeof(out[0]), compare_ids);
    return total;
}

void reg_snapshot(const Registry *reg, const char *id, Snapshot *out) {
    memset(out, 0, sizeof(Snapshot));
    snprintf(out->id, sizeof(out->id), "%s", id);
    const Match *current = reg_get_const(reg, id);
    if (current != NULL) {
        out->present = true;
        out->record = *current;
    }
}

void reg_restore(Registry *reg, const Snapshot *snapshot) {
    if (snapshot->present) {
        Match *current = reg_get(reg, snapshot->id);
        if (current != NULL) {
            *current = snapshot->record;
        } else if (reg->count < MAX_MATCHES) {
            reg->items[reg->count] = snapshot->record;
            reg->count++;
        }
    } else {
        reg_remove(reg, snapshot->id);
    }
    reg->mutations++;
}
