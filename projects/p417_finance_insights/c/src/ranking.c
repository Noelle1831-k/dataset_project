#include "app.h"

int ranking_build(const LedgerStore *store, CatStat *out, int capacity) {
    int count = 0;
    int index;
    for (index = 0; index < store->count; index += 1) {
        const Tx *item = &store->items[index];
        int found = -1;
        int scan;
        for (scan = 0; scan < count; scan += 1) {
            if (strcmp(out[scan].category, item->category) == 0) {
                found = scan;
                break;
            }
        }
        if (found < 0) {
            if (count >= capacity) {
                continue;
            }
            found = count;
            strcpy(out[found].category, item->category);
            out[found].income = 0;
            out[found].expense = 0;
            out[found].net = 0;
            out[found].count = 0;
            count += 1;
        }
        if (item->type == 'I') {
            out[found].income += item->amount;
        } else {
            out[found].expense += item->amount;
        }
        out[found].count += 1;
    }
    for (index = 0; index < count; index += 1) {
        out[index].net = out[index].income - out[index].expense;
    }
    return count;
}

static int compare_categories(const void *left, const void *right) {
    const CatStat *a = (const CatStat *)left;
    const CatStat *b = (const CatStat *)right;
    if (a->net > b->net) {
        return -1;
    }
    if (a->net < b->net) {
        return 1;
    }
    return strcmp(a->category, b->category);
}

void ranking_sort(CatStat *rows, int count) {
    qsort(rows, (size_t)count, sizeof(CatStat), compare_categories);
}

int ranking_top(const LedgerStore *store, long long limit, CatStat *out, int capacity) {
    int count = ranking_build(store, out, capacity);
    ranking_sort(out, count);
    if (limit < (long long)count) {
        return (int)limit;
    }
    return count;
}
