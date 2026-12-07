#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
    reg->capacity = 100;
    reg->mode = MODE_BALANCED;
    reg->tick = 0;
}

int reg_configure(Registry *reg, int64_t capacity, Mode mode) {
    if (capacity < 1 || capacity > 1000) {
        err_set("ARG");
        return 0;
    }
    memset(reg->active, 0, sizeof(reg->active));
    reg->capacity = capacity;
    reg->mode = mode;
    reg->tick = 0;
    return 1;
}

Asset *reg_find(Registry *reg, const char *ident) {
    int i;
    for (i = 0; i < MAX_ASSETS; ++i) {
        if (reg->active[i] && strcmp(reg->items[i].ident, ident) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

void reg_insert(Registry *reg, const Asset *asset) {
    int i;
    for (i = 0; i < MAX_ASSETS; ++i) {
        if (!reg->active[i]) {
            reg->items[i] = *asset;
            reg->active[i] = true;
            return;
        }
    }
}

int reg_remove(Registry *reg, const char *ident, Asset *prior) {
    Asset *found = reg_find(reg, ident);
    int i;
    if (found == NULL) return 0;
    if (prior != NULL) *prior = *found;
    for (i = 0; i < MAX_ASSETS; ++i) {
        if (&reg->items[i] == found) {
            reg->active[i] = false;
            break;
        }
    }
    return 1;
}

int64_t reg_count(const Registry *reg) {
    int i;
    int64_t total = 0;
    for (i = 0; i < MAX_ASSETS; ++i) {
        if (reg->active[i]) total += 1;
    }
    return total;
}

static int cmp_asset_ptr(const void *left, const void *right) {
    const Asset *a = *(const Asset *const *)left;
    const Asset *b = *(const Asset *const *)right;
    return strcmp(a->ident, b->ident);
}

int reg_sorted(Registry *reg, Asset *result[], int maximum) {
    int i;
    int count = 0;
    for (i = 0; i < MAX_ASSETS && count < maximum; ++i) {
        if (reg->active[i]) result[count++] = &reg->items[i];
    }
    qsort(result, (size_t)count, sizeof(Asset *), cmp_asset_ptr);
    return count;
}

void reg_totals(const Registry *reg, int64_t *flow, int64_t *capacity) {
    int i;
    *flow = 0;
    *capacity = 0;
    for (i = 0; i < MAX_ASSETS; ++i) {
        if (reg->active[i]) {
            *flow += reg->items[i].flow;
            *capacity += reg->items[i].capacity;
        }
    }
}

void reg_bump(Registry *reg) { reg->tick += 1; }

void reg_rewind(Registry *reg, int64_t amount) {
    reg->tick = reg->tick - amount < 0 ? 0 : reg->tick - amount;
}
