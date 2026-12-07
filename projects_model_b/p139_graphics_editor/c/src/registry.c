#include "common.h"

static int compare_ids(const void *left, const void *right) {
    const Image *a = (const Image *)left;
    const Image *b = (const Image *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *registry) {
    registry->count = 0;
}

int reg_find(const Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) return index;
    }
    return -1;
}

const Image *reg_get_const(const Registry *registry, const char *id) {
    int index = reg_find(registry, id);
    return index < 0 ? NULL : &registry->items[index];
}

Image *reg_get(Registry *registry, const char *id) {
    int index = reg_find(registry, id);
    return index < 0 ? NULL : &registry->items[index];
}

bool reg_create(Registry *registry, const Image *image) {
    if (registry->count >= REG_MAX || reg_find(registry, image->id) >= 0) {
        return false;
    }
    registry->items[registry->count] = *image;
    registry->count += 1;
    return true;
}

bool reg_replace(Registry *registry, const Image *image) {
    int index = reg_find(registry, image->id);
    if (index < 0) return false;
    registry->items[index] = *image;
    return true;
}

int reg_collect_all(const Registry *registry, Image *output, int cap) {
    int amount = registry->count < cap ? registry->count : cap;
    for (int index = 0; index < amount; index++) {
        output[index] = registry->items[index];
    }
    qsort(output, (size_t)amount, sizeof(Image), compare_ids);
    return amount;
}

int reg_collect_active(const Registry *registry, Image *output, int cap) {
    int amount = 0;
    for (int index = 0; index < registry->count && amount < cap; index++) {
        if (registry->items[index].active) {
            output[amount++] = registry->items[index];
        }
    }
    qsort(output, (size_t)amount, sizeof(Image), compare_ids);
    return amount;
}

int reg_active_count(const Registry *registry) {
    int count = 0;
    for (int index = 0; index < registry->count; index++) {
        if (registry->items[index].active) count++;
    }
    return count;
}

int reg_filter_distinct(const Registry *registry) {
    int distinct = 0;
    for (int index = 0; index < registry->count; index++) {
        bool seen = false;
        for (int previous = 0; previous < index; previous++) {
            if (strcmp(registry->items[index].filter_name,
                       registry->items[previous].filter_name) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) distinct++;
    }
    return distinct;
}
