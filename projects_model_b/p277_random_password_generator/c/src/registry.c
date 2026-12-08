#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

int reg_find(const Registry *registry, const char *rid) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].rid, rid) == 0) {
            return i;
        }
    }
    return -1;
}

Recipe *reg_get(Registry *registry, const char *rid) {
    int index = reg_find(registry, rid);
    if (index < 0) {
        return NULL;
    }
    return &registry->items[index];
}

const Recipe *reg_get_const(const Registry *registry, const char *rid) {
    int index = reg_find(registry, rid);
    if (index < 0) {
        return NULL;
    }
    return &registry->items[index];
}

StatusCode reg_add(Registry *registry, const Recipe *recipe) {
    if (reg_find(registry, recipe->rid) >= 0) {
        return ST_DUPLICATE;
    }
    if (registry->count >= MAX_RECIPES) {
        return ST_STATE;
    }
    registry->items[registry->count] = *recipe;
    registry->count += 1;
    return ST_OK;
}

void reg_put(Registry *registry, const Recipe *recipe) {
    int index = reg_find(registry, recipe->rid);
    if (index >= 0) {
        registry->items[index] = *recipe;
    } else if (registry->count < MAX_RECIPES) {
        registry->items[registry->count] = *recipe;
        registry->count += 1;
    }
}

bool reg_remove(Registry *registry, const char *rid) {
    int index = reg_find(registry, rid);
    if (index < 0) {
        return false;
    }
    for (int i = index; i + 1 < registry->count; ++i) {
        registry->items[i] = registry->items[i + 1];
    }
    registry->count -= 1;
    return true;
}

void reg_remove_any(Registry *registry, const char *rid) {
    (void)reg_remove(registry, rid);
}

int reg_size(const Registry *registry) {
    return registry->count;
}

int reg_generated_count(const Registry *registry) {
    int total = 0;
    for (int i = 0; i < registry->count; ++i) {
        if (registry->items[i].generated) {
            total += 1;
        }
    }
    return total;
}

int reg_total_version(const Registry *registry) {
    int total = 0;
    for (int i = 0; i < registry->count; ++i) {
        total += registry->items[i].version;
    }
    return total;
}

static int compare_id(const void *left, const void *right) {
    const Recipe *a = (const Recipe *)left;
    const Recipe *b = (const Recipe *)right;
    return strcmp(a->rid, b->rid);
}

void reg_all(const Registry *registry, RecipeList *out) {
    out->count = registry->count;
    for (int i = 0; i < registry->count; ++i) {
        out->items[i] = registry->items[i];
    }
    qsort(out->items, (size_t)out->count, sizeof(Recipe), compare_id);
}
