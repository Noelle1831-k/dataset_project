#include "common.h"

static int find_index(const Registry *reg, const char *wid) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].wid, wid) == 0) {
            return index;
        }
    }
    return -1;
}

static int compare_workspaces(const void *left, const void *right) {
    const Workspace *a = (const Workspace *)left;
    const Workspace *b = (const Workspace *)right;
    return strcmp(a->wid, b->wid);
}

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

int reg_count(const Registry *reg) {
    return reg->count;
}

bool reg_contains(const Registry *reg, const char *wid) {
    return find_index(reg, wid) >= 0;
}

StatusCode reg_get(const Registry *reg, const char *wid, Workspace *out) {
    int index = find_index(reg, wid);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    *out = reg->items[index];
    return ST_OK;
}

StatusCode reg_add(Registry *reg, const Workspace *workspace) {
    if (find_index(reg, workspace->wid) >= 0) {
        return ST_DUPLICATE;
    }
    if (reg->count >= MAX_WORKSPACES) {
        return ST_CAPACITY;
    }
    reg->items[reg->count] = *workspace;
    reg->count++;
    return ST_OK;
}

StatusCode reg_replace(Registry *reg, const Workspace *workspace) {
    int index = find_index(reg, workspace->wid);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    reg->items[index] = *workspace;
    return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *wid, Workspace *out) {
    int index = find_index(reg, wid);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    *out = reg->items[index];
    for (int cursor = index; cursor + 1 < reg->count; cursor++) {
        reg->items[cursor] = reg->items[cursor + 1];
    }
    reg->count--;
    return ST_OK;
}

int reg_ordered(const Registry *reg, Workspace *out, int capacity) {
    int limit = reg->count < capacity ? reg->count : capacity;
    for (int index = 0; index < limit; index++) {
        out[index] = reg->items[index];
    }
    qsort(out, (size_t)limit, sizeof(Workspace), compare_workspaces);
    return limit;
}

Totals reg_totals(const Registry *reg) {
    Totals totals;
    totals.count = reg->count;
    totals.seats = 0;
    totals.occupied = 0;
    for (int index = 0; index < reg->count; index++) {
        totals.seats += reg->items[index].seats;
        totals.occupied += reg->items[index].occupied;
    }
    return totals;
}
