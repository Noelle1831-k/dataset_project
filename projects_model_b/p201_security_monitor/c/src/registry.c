#include "common.h"

static int reg_reserve(Registry *reg, int need) {
    if (need <= reg->capacity) {
        return 1;
    }
    int next = reg->capacity > 0 ? reg->capacity * 2 : 16;
    while (next < need) {
        next *= 2;
    }
    Flow *grown = (Flow *)realloc(reg->items, (size_t)next * sizeof(Flow));
    if (grown == NULL) {
        return 0;
    }
    reg->items = grown;
    reg->capacity = next;
    return 1;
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

static int reg_index(const Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

Flow *reg_find(Registry *reg, const char *id) {
    int index = reg_index(reg, id);
    return index < 0 ? NULL : &reg->items[index];
}

StatusCode reg_add(Registry *reg, const Flow *flow) {
    if (!reg_reserve(reg, reg->count + 1)) {
        return ST_BAD_ARG;
    }
    reg->items[reg->count] = *flow;
    reg->count++;
    return ST_OK;
}

StatusCode reg_replace(Registry *reg, const Flow *flow) {
    int index = reg_index(reg, flow->id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    reg->items[index] = *flow;
    return ST_OK;
}

bool reg_remove(Registry *reg, const char *id) {
    int index = reg_index(reg, id);
    if (index < 0) {
        return false;
    }
    if (index + 1 < reg->count) {
        memmove(&reg->items[index], &reg->items[index + 1],
                (size_t)(reg->count - index - 1) * sizeof(Flow));
    }
    reg->count--;
    return true;
}

int reg_count(const Registry *reg) { return reg->count; }

int reg_alerts(const Registry *reg) {
    int total = 0;
    for (int index = 0; index < reg->count; index++) {
        total += reg->items[index].alert;
    }
    return total;
}

int64_t reg_bytes_seen(const Registry *reg) {
    int64_t total = 0;
    for (int index = 0; index < reg->count; index++) {
        total += reg->items[index].bytes;
    }
    return total;
}

Snapshot reg_snapshot(const Registry *reg) {
    Snapshot snap;
    memset(&snap, 0, sizeof snap);
    snap.count = reg->count;
    if (reg->count > 0) {
        snap.flows = (Flow *)malloc((size_t)reg->count * sizeof(Flow));
        if (snap.flows == NULL) {
            snap.count = 0;
            return snap;
        }
        memcpy(snap.flows, reg->items, (size_t)reg->count * sizeof(Flow));
    }
    return snap;
}

void snap_free(Snapshot *snap) {
    free(snap->flows);
    snap->flows = NULL;
    snap->count = 0;
}

void reg_restore(Registry *reg, const Snapshot *snap) {
    if (!reg_reserve(reg, snap->count)) {
        return;
    }
    if (snap->count > 0) {
        memcpy(reg->items, snap->flows, (size_t)snap->count * sizeof(Flow));
    }
    reg->count = snap->count;
}
