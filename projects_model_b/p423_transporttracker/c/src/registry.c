#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

int reg_find(const Registry *reg, const char *vid) {
    int i;
    for (i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].vid, vid) == 0) {
            return i;
        }
    }
    return -1;
}

StatusCode reg_add(Registry *reg, const Vehicle *vehicle) {
    int mode;
    if (reg->count >= MAX_VEHICLES) {
        return ST_RANGE;
    }
    if (reg_find(reg, vehicle->vid) >= 0) {
        return ST_EXISTS;
    }
    reg->items[reg->count] = *vehicle;
    reg->count++;
    mode = dom_mode_index(vehicle->mode);
    if (mode >= 0) {
        reg->mode_counts[mode] += 1;
    }
    return ST_OK;
}

StatusCode reg_replace(Registry *reg, const Vehicle *vehicle) {
    int idx = reg_find(reg, vehicle->vid);
    int mode;
    if (idx < 0) {
        return reg_add(reg, vehicle);
    }
    mode = dom_mode_index(vehicle->mode);
    if (strcmp(reg->items[idx].mode, vehicle->mode) != 0) {
        int old_mode = dom_mode_index(reg->items[idx].mode);
        if (old_mode >= 0) {
            reg->mode_counts[old_mode] -= 1;
        }
        if (mode >= 0) {
            reg->mode_counts[mode] += 1;
        }
    }
    reg->items[idx] = *vehicle;
    return ST_OK;
}

StatusCode reg_drop(Registry *reg, const char *vid) {
    int idx = reg_find(reg, vid);
    int mode;
    int i;
    if (idx < 0) {
        return ST_NOT_FOUND;
    }
    mode = dom_mode_index(reg->items[idx].mode);
    if (mode >= 0) {
        reg->mode_counts[mode] -= 1;
    }
    for (i = idx; i + 1 < reg->count; i++) {
        reg->items[i] = reg->items[i + 1];
    }
    reg->count--;
    return ST_OK;
}

int64_t reg_mode_count(const Registry *reg, int mode_idx) {
    if (mode_idx < 0 || mode_idx > 2) {
        return 0;
    }
    return reg->mode_counts[mode_idx];
}

int64_t reg_total_passengers(const Registry *reg) {
    int64_t total = 0;
    int i;
    for (i = 0; i < reg->count; i++) {
        total += reg->items[i].passengers;
    }
    return total;
}

static int reg_id_cmp(const void *left, const void *right) {
    const Vehicle *const *a = (const Vehicle *const *)left;
    const Vehicle *const *b = (const Vehicle *const *)right;
    return strcmp(a[0]->vid, b[0]->vid);
}

int reg_sorted(const Registry *reg, const Vehicle **out, int max) {
    int n = 0;
    int i;
    for (i = 0; i < reg->count && n < max; i++) {
        out[n] = &reg->items[i];
        n++;
    }
    qsort(out, (size_t)n, sizeof(out[0]), reg_id_cmp);
    return n;
}
