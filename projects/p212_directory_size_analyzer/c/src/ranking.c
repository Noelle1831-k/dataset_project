#include "app.h"

bool rank_before(const Dir *left, const Dir *right) {
    if (left->size != right->size) {
        return left->size > right->size;
    }
    int order = strcmp(left->name, right->name);
    if (order != 0) {
        return order < 0;
    }
    return left->id < right->id;
}

static int compare_rank(const void *left, const void *right) {
    const Dir *first = (const Dir *)left;
    const Dir *second = (const Dir *)right;
    if (rank_before(first, second)) {
        return -1;
    }
    if (rank_before(second, first)) {
        return 1;
    }
    return 0;
}

int top_k(const Store *store, long long k, Dir *out) {
    Dir rows[MAX_DIRS];
    int total = store_snapshot(store, rows);
    qsort(rows, (size_t)total, sizeof(Dir), compare_rank);
    long long limit = k;
    if (limit > (long long)total) {
        limit = (long long)total;
    }
    int selected = 0;
    long long index = 0;
    while (index < limit) {
        out[selected] = rows[index];
        selected += 1;
        index += 1;
    }
    return selected;
}

void print_ranked(const Dir *records, int count) {
    int index = 0;
    long long position = 1;
    while (index < count) {
        const Dir *record = &records[index];
        printf("RANK %lld %lld %s %lld\n", position, record->id, record->name, record->size);
        position += 1;
        index += 1;
    }
}
