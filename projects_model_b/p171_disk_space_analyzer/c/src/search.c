#include "common.h"

static int cmp_path(const void *left, const void *right) {
    const Entry *a = (const Entry *)left;
    const Entry *b = (const Entry *)right;
    return strcmp(a->path, b->path);
}

static int cmp_top(const void *left, const void *right) {
    const Entry *a = (const Entry *)left;
    const Entry *b = (const Entry *)right;
    if (a->size < b->size) {
        return 1;
    }
    if (a->size > b->size) {
        return -1;
    }
    return strcmp(a->path, b->path);
}

int srch_filter(const Registry *registry, const char *kind, int64_t minimum,
                Entry *selected, int cap) {
    int count = 0;
    for (int i = 0; i < registry->count && count < cap; i += 1) {
        const Entry *entry = &registry->items[i];
        if (strcmp(entry->kind, kind) == 0 && entry->size >= minimum) {
            selected[count] = *entry;
            count += 1;
        }
    }
    qsort(selected, (size_t)count, sizeof(Entry), cmp_path);
    return count;
}

int srch_top(const Registry *registry, int64_t limit, Entry *ranked, int cap) {
    int count = 0;
    for (int i = 0; i < registry->count && count < cap; i += 1) {
        ranked[count] = registry->items[i];
        count += 1;
    }
    qsort(ranked, (size_t)count, sizeof(Entry), cmp_top);
    if (limit < (int64_t)count) {
        count = (int)limit;
    }
    return count;
}
