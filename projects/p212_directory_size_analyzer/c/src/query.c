#include "app.h"

bool record_matches(const Dir *record, long long low, long long high, const char *owner) {
    if (record->size < low || record->size > high) {
        return false;
    }
    if (strcmp(owner, "*") != 0 && strcmp(record->owner, owner) != 0) {
        return false;
    }
    return true;
}

static int compare_id(const void *left, const void *right) {
    const Dir *first = (const Dir *)left;
    const Dir *second = (const Dir *)right;
    if (first->id < second->id) {
        return -1;
    }
    if (first->id > second->id) {
        return 1;
    }
    return 0;
}

int query_range(const Store *store, long long low, long long high, const char *owner, Dir *out) {
    Dir snapshot[MAX_DIRS];
    int total = store_snapshot(store, snapshot);
    int hits = 0;
    int index = 0;
    while (index < total) {
        if (!record_matches(&snapshot[index], low, high, owner)) {
            index += 1;
            continue;
        }
        out[hits] = snapshot[index];
        hits += 1;
        index += 1;
    }
    qsort(out, (size_t)hits, sizeof(Dir), compare_id);
    return hits;
}

void print_rows(const Dir *records, int count) {
    int index = 0;
    while (index < count) {
        const Dir *record = &records[index];
        printf("DIR %lld %s %lld %s %d\n", record->id, record->name, record->size, record->owner, record->depth);
        index += 1;
    }
}
