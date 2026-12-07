#include "common.h"

void reg_init(Registry *reg) {
    reg->items = NULL;
    reg->count = 0;
    reg->cap = 0;
}

void reg_free(Registry *reg) {
    free(reg->items);
    reg_init(reg);
}

static bool reg_reserve(Registry *reg, size_t need) {
    if (need <= reg->cap) {
        return true;
    }
    size_t next = reg->cap == 0 ? 8 : reg->cap;
    while (next < need) {
        next *= 2;
    }
    Province *grown = (Province *)realloc(reg->items, next * sizeof(Province));
    if (grown == NULL) {
        return false;
    }
    reg->items = grown;
    reg->cap = next;
    return true;
}

bool reg_contains(const Registry *reg, int64_t pid) {
    size_t low = 0;
    size_t high = reg->count;
    while (low < high) {
        size_t middle = low + (high - low) / 2;
        if (reg->items[middle].pid == pid) {
            return true;
        }
        if (reg->items[middle].pid < pid) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return false;
}

bool reg_add(Registry *reg, const Province *province) {
    if (reg_contains(reg, province->pid)) {
        return false;
    }
    if (!reg_reserve(reg, reg->count + 1)) {
        return false;
    }
    size_t position = reg->count;
    while (position > 0 && reg->items[position - 1].pid > province->pid) {
        reg->items[position] = reg->items[position - 1];
        position--;
    }
    reg->items[position] = *province;
    reg->count++;
    return true;
}

Province *reg_require(Registry *reg, int64_t pid, StatusCode *status) {
    size_t low = 0;
    size_t high = reg->count;
    while (low < high) {
        size_t middle = low + (high - low) / 2;
        if (reg->items[middle].pid == pid) {
            *status = ST_OK;
            return &reg->items[middle];
        }
        if (reg->items[middle].pid < pid) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    *status = ST_NOT_FOUND;
    return NULL;
}

bool reg_capture(Registry *reg, Snapshot *snapshot) {
    snapshot->count = reg->count;
    snapshot->items = NULL;
    if (reg->count == 0) {
        return true;
    }
    snapshot->items = (Province *)malloc(reg->count * sizeof(Province));
    if (snapshot->items == NULL) {
        snapshot->count = 0;
        return false;
    }
    memcpy(snapshot->items, reg->items, reg->count * sizeof(Province));
    return true;
}

void snapshot_free(Snapshot *snapshot) {
    free(snapshot->items);
    snapshot->items = NULL;
    snapshot->count = 0;
}

bool reg_restore(Registry *reg, const Snapshot *snapshot) {
    if (!reg_reserve(reg, snapshot->count)) {
        return false;
    }
    if (snapshot->count > 0) {
        memcpy(reg->items, snapshot->items,
               snapshot->count * sizeof(Province));
    }
    reg->count = snapshot->count;
    return true;
}

void reg_owner_rollup(const Registry *reg, int64_t rows[3][2]) {
    memset(rows, 0, 6 * sizeof(int64_t));
    for (size_t index = 0; index < reg->count; index++) {
        int64_t owner = reg->items[index].owner;
        rows[owner][0] += 1;
        rows[owner][1] += reg->items[index].garrison;
    }
}

Totals reg_totals(const Registry *reg) {
    Totals total = {0, 0, 0};
    for (size_t index = 0; index < reg->count; index++) {
        total.garrison += reg->items[index].garrison;
        total.resource += reg->items[index].resource;
        total.tech += reg->items[index].tech;
    }
    return total;
}
