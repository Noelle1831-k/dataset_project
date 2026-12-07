#include "app.h"

bool in_window(const Entry *entry, int low, int high) {
    return entry->day >= low && entry->day <= high;
}

bool matches_kind(const Entry *entry, const char *kind) {
    return kind[0] == '\0' || strcmp(entry->kind, kind) == 0;
}

Entry **scan(const Store *store, int low, int high, const char *kind, int *count) {
    Entry **rows = (Entry **)malloc(sizeof(Entry *) * (size_t)store->count);
    int found = 0;
    int index = 0;
    while (index < store->count) {
        Entry *entry = &store->rows[index];
        index += 1;
        if (!in_window(entry, low, high)) {
            continue;
        }
        if (!matches_kind(entry, kind)) {
            continue;
        }
        rows[found] = entry;
        found += 1;
    }
    *count = found;
    return rows;
}

static int compare_list(const void *left_ptr, const void *right_ptr) {
    const Entry *left = *(const Entry * const *)left_ptr;
    const Entry *right = *(const Entry * const *)right_ptr;
    if (left->day != right->day) {
        return left->day < right->day ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

Entry **list_schedule(const Store *store, int low, int high, const char *kind, int *count) {
    Entry **rows = scan(store, low, high, kind, count);
    if (*count > 1) {
        qsort(rows, (size_t)*count, sizeof(Entry *), compare_list);
    }
    return rows;
}
