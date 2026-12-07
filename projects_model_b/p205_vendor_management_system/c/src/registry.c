#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(Registry));
}

void reg_free(Registry *reg) {
    int index;
    for (index = 0; index < reg->count; index += 1) {
        dom_free(&reg->items[index]);
    }
    free(reg->items);
    reg->items = NULL;
    reg->count = 0;
    reg->cap = 0;
}

int64_t reg_next_seq(Registry *reg) {
    reg->seq += 1;
    return reg->seq;
}

Vendor *reg_get(Registry *reg, const char *vid) {
    int index;
    for (index = 0; index < reg->count; index += 1) {
        if (strcmp(reg->items[index].vid, vid) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

bool reg_has(const Registry *reg, const char *vid) {
    int index;
    for (index = 0; index < reg->count; index += 1) {
        if (strcmp(reg->items[index].vid, vid) == 0) {
            return true;
        }
    }
    return false;
}

void reg_insert(Registry *reg, const Vendor *vendor) {
    if (reg->count >= reg->cap) {
        int next_cap = reg->cap == 0 ? 8 : reg->cap * 2;
        Vendor *next = (Vendor *)realloc(reg->items, sizeof(Vendor) * (size_t)next_cap);
        if (next == NULL) {
            return;
        }
        reg->items = next;
        reg->cap = next_cap;
    }
    reg->items[reg->count] = *vendor;
    reg->count += 1;
    reg->total_spend += vendor->spend;
    reg->status_counts[dom_status_index(vendor->status)] += 1;
    reg->added += 1;
}

bool reg_drop(Registry *reg, const char *vid) {
    int index;
    for (index = 0; index < reg->count; index += 1) {
        if (strcmp(reg->items[index].vid, vid) == 0) {
            break;
        }
    }
    if (index >= reg->count) {
        return false;
    }
    reg->total_spend -= reg->items[index].spend;
    reg->status_counts[dom_status_index(reg->items[index].status)] -= 1;
    dom_free(&reg->items[index]);
    if (index + 1 < reg->count) {
        memmove(&reg->items[index], &reg->items[index + 1],
                sizeof(Vendor) * (size_t)(reg->count - index - 1));
    }
    reg->count -= 1;
    reg->removed += 1;
    return true;
}

void reg_restatus(Registry *reg, Vendor *vendor, const char *status) {
    if (strcmp(vendor->status, status) == 0) {
        return;
    }
    reg->status_counts[dom_status_index(vendor->status)] -= 1;
    reg->status_counts[dom_status_index(status)] += 1;
    (void)snprintf(vendor->status, VSTAT_LEN, "%s", status);
}

void reg_respend(Registry *reg, Vendor *vendor, int64_t spend) {
    reg->total_spend += spend - vendor->spend;
    vendor->spend = spend;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

static int reg_cmp_vid(const void *a, const void *b) {
    const Vendor *left = *(Vendor **)a;
    const Vendor *right = *(Vendor **)b;
    return strcmp(left->vid, right->vid);
}

int reg_ordered(const Registry *reg, Vendor **out, int max_rows) {
    int index;
    int count = reg->count;
    if (count > max_rows) {
        count = max_rows;
    }
    for (index = 0; index < count; index += 1) {
        out[index] = &((Registry *)reg)->items[index];
    }
    qsort(out, (size_t)count, sizeof(Vendor *), reg_cmp_vid);
    return count;
}

void reg_snapshot(const Registry *reg, Snapshot *snap) {
    Vendor **rows;
    int count = reg->count;
    int index;
    snap->items = NULL;
    snap->count = 0;
    if (count == 0) {
        return;
    }
    rows = (Vendor **)malloc(sizeof(Vendor *) * (size_t)count);
    snap->items = (Vendor *)malloc(sizeof(Vendor) * (size_t)count);
    if (rows == NULL || snap->items == NULL) {
        free(rows);
        free(snap->items);
        snap->items = NULL;
        return;
    }
    for (index = 0; index < count; index += 1) {
        rows[index] = &((Registry *)reg)->items[index];
    }
    qsort(rows, (size_t)count, sizeof(Vendor *), reg_cmp_vid);
    for (index = 0; index < count; index += 1) {
        dom_clone(rows[index], &snap->items[index]);
    }
    snap->count = count;
    free(rows);
}

void snapshot_free(Snapshot *snap) {
    int index;
    for (index = 0; index < snap->count; index += 1) {
        dom_free(&snap->items[index]);
    }
    free(snap->items);
    snap->items = NULL;
    snap->count = 0;
}

void reg_restore(Registry *reg, Snapshot *snap) {
    int index;
    reg_free(reg);
    reg->items = snap->items;
    reg->count = snap->count;
    reg->cap = snap->count;
    snap->items = NULL;
    snap->count = 0;
    reg->total_spend = 0;
    reg->status_counts[0] = 0;
    reg->status_counts[1] = 0;
    reg->status_counts[2] = 0;
    for (index = 0; index < reg->count; index += 1) {
        reg->total_spend += reg->items[index].spend;
        reg->status_counts[dom_status_index(reg->items[index].status)] += 1;
    }
}

int64_t reg_spend_total(const Registry *reg) {
    return reg->total_spend;
}

int64_t reg_status_count(const Registry *reg, const char *status) {
    return reg->status_counts[dom_status_index(status)];
}
