#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

void reg_free(Registry *registry) {
    free(registry->items);
    memset(registry, 0, sizeof(*registry));
}

void reg_clear(Registry *registry) {
    registry->len = 0;
}

Squad *reg_find(Registry *registry, const char *id) {
    size_t idx;
    for (idx = 0; idx < registry->len; idx++) {
        if (strcmp(registry->items[idx].id, id) == 0) return &registry->items[idx];
    }
    return NULL;
}

bool reg_add(Registry *registry, const Squad *squad) {
    Squad *existing = reg_find(registry, squad->id);
    if (existing != NULL) {
        *existing = *squad;
        return false;
    }
    if (registry->len == registry->cap) {
        size_t next = registry->cap == 0 ? 8 : registry->cap * 2;
        Squad *grown = (Squad *)realloc(registry->items, next * sizeof(Squad));
        if (grown == NULL) return false;
        registry->items = grown;
        registry->cap = next;
    }
    registry->items[registry->len] = *squad;
    registry->len++;
    return true;
}

size_t reg_total(const Registry *registry) {
    return registry->len;
}

SquadList reg_clone(const Registry *registry) {
    SquadList list;
    list.items = NULL;
    list.len = registry->len;
    if (registry->len > 0) {
        list.items = (Squad *)malloc(registry->len * sizeof(Squad));
        if (list.items == NULL) {
            list.len = 0;
        } else {
            memcpy(list.items, registry->items, registry->len * sizeof(Squad));
        }
    }
    return list;
}

static int compare_ids(const void *left, const void *right) {
    const Squad *a = (const Squad *)left;
    const Squad *b = (const Squad *)right;
    return strcmp(a->id, b->id);
}

SquadList reg_collect_sector(const Registry *registry, int sector) {
    SquadList list;
    size_t idx;
    size_t count = 0;
    list.items = NULL;
    list.len = 0;
    for (idx = 0; idx < registry->len; idx++) {
        if (registry->items[idx].sector == sector) count++;
    }
    if (count == 0) return list;
    list.items = (Squad *)malloc(count * sizeof(Squad));
    if (list.items == NULL) return list;
    for (idx = 0; idx < registry->len; idx++) {
        if (registry->items[idx].sector == sector) {
            list.items[list.len] = registry->items[idx];
            list.len++;
        }
    }
    qsort(list.items, list.len, sizeof(Squad), compare_ids);
    return list;
}

int reg_sector_count(const Registry *registry) {
    bool seen[BF_NAME_MAX];
    int count = 0;
    size_t idx;
    memset(seen, 0, sizeof(seen));
    for (idx = 0; idx < registry->len; idx++) {
        int sector = registry->items[idx].sector;
        if (sector >= 0 && sector < BF_NAME_MAX && !seen[sector]) {
            seen[sector] = true;
            count++;
        }
    }
    return count;
}

void reg_restore(Registry *registry, const SquadList *snapshot) {
    if (snapshot->len > registry->cap) {
        Squad *grown = (Squad *)realloc(registry->items, snapshot->len * sizeof(Squad));
        if (grown == NULL) return;
        registry->items = grown;
        registry->cap = snapshot->len;
    }
    if (snapshot->len > 0) memcpy(registry->items, snapshot->items, snapshot->len * sizeof(Squad));
    registry->len = snapshot->len;
}

void squad_list_free(SquadList *list) {
    free(list->items);
    list->items = NULL;
    list->len = 0;
}
