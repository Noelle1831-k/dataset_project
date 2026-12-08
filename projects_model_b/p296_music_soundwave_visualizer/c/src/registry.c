#include "common.h"

static int compare_tracks(const void *left, const void *right) {
    const Track *a = (const Track *)left;
    const Track *b = (const Track *)right;
    return strcmp(a->id, b->id);
}

static bool reserve_items(Registry *reg, size_t needed) {
    if (needed <= reg->cap) return true;
    size_t capacity = reg->cap == 0 ? 8 : reg->cap * 2;
    while (capacity < needed) capacity *= 2;
    Track *items = (Track *)realloc(reg->items, capacity * sizeof(Track));
    if (items == NULL) return false;
    reg->items = items;
    reg->cap = capacity;
    return true;
}

void reg_init(Registry *reg) {
    reg->items = NULL;
    reg->len = 0;
    reg->cap = 0;
}

void reg_free(Registry *reg) {
    free(reg->items);
    reg->items = NULL;
    reg->len = 0;
    reg->cap = 0;
}

const Track *reg_find(const Registry *reg, const char *track_id) {
    for (size_t index = 0; index < reg->len; ++index) {
        if (strcmp(reg->items[index].id, track_id) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *reg, const Track *track) {
    if (reg_find(reg, track->id) != NULL) return false;
    if (!reserve_items(reg, reg->len + 1)) return false;
    reg->items[reg->len] = *track;
    ++reg->len;
    return true;
}

bool reg_put(Registry *reg, const Track *track) {
    for (size_t index = 0; index < reg->len; ++index) {
        if (strcmp(reg->items[index].id, track->id) == 0) {
            reg->items[index] = *track;
            return true;
        }
    }
    return reg_add(reg, track);
}

bool reg_remove(Registry *reg, const char *track_id) {
    for (size_t index = 0; index < reg->len; ++index) {
        if (strcmp(reg->items[index].id, track_id) == 0) {
            if (index + 1 < reg->len) {
                memmove(&reg->items[index], &reg->items[index + 1],
                        (reg->len - index - 1) * sizeof(Track));
            }
            --reg->len;
            return true;
        }
    }
    return false;
}

size_t reg_count(const Registry *reg) {
    return reg->len;
}

Track *reg_sorted_alloc(const Registry *reg, size_t *count) {
    *count = reg->len;
    if (reg->len == 0) return NULL;
    Track *items = (Track *)malloc(reg->len * sizeof(Track));
    if (items == NULL) return NULL;
    memcpy(items, reg->items, reg->len * sizeof(Track));
    qsort(items, reg->len, sizeof(Track), compare_tracks);
    return items;
}

bool reg_snapshot(const Registry *reg, Registry *snapshot) {
    reg_init(snapshot);
    if (reg->len == 0) return true;
    snapshot->items = (Track *)malloc(reg->len * sizeof(Track));
    if (snapshot->items == NULL) return false;
    memcpy(snapshot->items, reg->items, reg->len * sizeof(Track));
    snapshot->len = reg->len;
    snapshot->cap = reg->len;
    return true;
}

void reg_restore(Registry *reg, const Registry *snapshot) {
    free(reg->items);
    reg_init(reg);
    if (snapshot->len == 0) return;
    reg->items = (Track *)malloc(snapshot->len * sizeof(Track));
    if (reg->items == NULL) return;
    memcpy(reg->items, snapshot->items, snapshot->len * sizeof(Track));
    reg->len = snapshot->len;
    reg->cap = snapshot->len;
}
