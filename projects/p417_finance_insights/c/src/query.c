#include "app.h"

bool query_matches(const Tx *item, char type_filter, const char *category,
                   int start_date, int end_date) {
    if (type_filter != 'A' && item->type != type_filter) {
        return false;
    }
    if (category[0] != '\0' && strcmp(item->category, category) != 0) {
        return false;
    }
    if (item->date < start_date || item->date > end_date) {
        return false;
    }
    return true;
}

int query_collect(const LedgerStore *store, char type_filter, const char *category,
                  int start_date, int end_date, Tx *out, int capacity) {
    int index;
    int count = 0;
    for (index = 0; index < store->count; index += 1) {
        if (query_matches(&store->items[index], type_filter, category, start_date, end_date)) {
            if (count < capacity) {
                out[count] = store->items[index];
                count += 1;
            }
        }
    }
    return count;
}

static int compare_items(const void *left, const void *right) {
    const Tx *a = (const Tx *)left;
    const Tx *b = (const Tx *)right;
    if (a->date < b->date) {
        return -1;
    }
    if (a->date > b->date) {
        return 1;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

void query_sort(Tx *items, int count) {
    qsort(items, (size_t)count, sizeof(Tx), compare_items);
}

int query_count(const LedgerStore *store, char type_filter, const char *category,
                int start_date, int end_date) {
    int index;
    int count = 0;
    for (index = 0; index < store->count; index += 1) {
        if (query_matches(&store->items[index], type_filter, category, start_date, end_date)) {
            count += 1;
        }
    }
    return count;
}
