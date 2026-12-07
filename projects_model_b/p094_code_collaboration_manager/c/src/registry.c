#include "common.h"

static int reg_index(const Registry *registry, const char *id)
{
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

static int reg_compare(const void *left, const void *right)
{
    const Workspace *a = (const Workspace *)left;
    const Workspace *b = (const Workspace *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *registry)
{
    registry->count = 0;
}

bool reg_has(const Registry *registry, const char *id)
{
    return reg_index(registry, id) >= 0;
}

Workspace *reg_find(Registry *registry, const char *id)
{
    int index = reg_index(registry, id);
    if (index < 0) {
        return NULL;
    }
    return &registry->items[index];
}

StatusCode reg_add(Registry *registry, const Workspace *workspace)
{
    if (reg_has(registry, workspace->id)) {
        return ST_DUP;
    }
    if (registry->count >= REG_MAX_ITEMS) {
        return ST_RANGE;
    }
    registry->items[registry->count] = *workspace;
    registry->count++;
    return ST_OK;
}

void reg_put(Registry *registry, const Workspace *workspace)
{
    Workspace *slot = reg_find(registry, workspace->id);
    if (slot == NULL) {
        if (registry->count < REG_MAX_ITEMS) {
            registry->items[registry->count] = *workspace;
            registry->count++;
        }
        return;
    }
    *slot = *workspace;
}

void reg_remove(Registry *registry, const char *id)
{
    int index = reg_index(registry, id);
    if (index < 0) {
        return;
    }
    for (int pos = index; pos + 1 < registry->count; pos++) {
        registry->items[pos] = registry->items[pos + 1];
    }
    registry->count--;
}

void reg_sorted(const Registry *registry, Workspace *out, int *out_count)
{
    for (int index = 0; index < registry->count; index++) {
        out[index] = registry->items[index];
    }
    qsort(out, (size_t)registry->count, sizeof(Workspace), reg_compare);
    *out_count = registry->count;
}

int64_t reg_total_lines(const Registry *registry)
{
    int64_t total = 0;
    for (int index = 0; index < registry->count; index++) {
        total += registry->items[index].lines;
    }
    return total;
}

void reg_status_counts(const Registry *registry, int *open_count, int *review_count,
                       int *merged_count)
{
    *open_count = 0;
    *review_count = 0;
    *merged_count = 0;
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].status, "OPEN") == 0) {
            (*open_count)++;
        } else if (strcmp(registry->items[index].status, "REVIEW") == 0) {
            (*review_count)++;
        } else if (strcmp(registry->items[index].status, "MERGED") == 0) {
            (*merged_count)++;
        }
    }
}
