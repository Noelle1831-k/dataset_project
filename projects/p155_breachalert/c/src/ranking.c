#include "app.h"

static int rank_order(const void *left, const void *right) {
    const Item *a = (const Item *)left;
    const Item *b = (const Item *)right;
    if (a->risk != b->risk) {
        return a->risk < b->risk ? 1 : -1;
    }
    if (a->sev != b->sev) {
        return a->sev < b->sev ? 1 : -1;
    }
    if (a->iid != b->iid) {
        return a->iid < b->iid ? -1 : 1;
    }
    return 0;
}

void cmd_top(const Store *store, int k) {
    Item rows[STORE_CAPACITY];
    int total = store->count;
    for (int i = 0; i < total; i += 1) {
        rows[i] = store->items[i];
    }
    qsort(rows, (size_t)total, sizeof(Item), rank_order);
    int limit = k < total ? k : total;
    printf("OK %d\n", limit);
    for (int pos = 0; pos < limit; pos += 1) {
        printf("RANK %d %d %d %d\n", pos + 1, rows[pos].iid, rows[pos].sev,
               rows[pos].risk);
    }
}
