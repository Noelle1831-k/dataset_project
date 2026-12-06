#include "app.h"

int compare_score_rows(const Item *left, const Item *right) {
    if (left->score > right->score) {
        return -1;
    }
    if (left->score < right->score) {
        return 1;
    }
    if (strcmp(left->id, right->id) < 0) {
        return -1;
    }
    if (strcmp(left->id, right->id) > 0) {
        return 1;
    }
    return 0;
}

static int score_cmp(const void *pa, const void *pb) {
    const Item *left = *(Item *const *)pa;
    const Item *right = *(Item *const *)pb;
    return compare_score_rows(left, right);
}

size_t score_order(Store *store, Item ***out) {
    size_t count = all_items(store, out);
    if (count > 1) {
        qsort(*out, count, sizeof(Item *), score_cmp);
    }
    return count;
}

size_t range_scan(Store *store, long long lo, long long hi, Item ***out) {
    Item **items = NULL;
    size_t total = all_items(store, &items);
    Item **rows = NULL;
    size_t count = 0;
    if (total > 0) {
        rows = (Item **)malloc(total * sizeof(Item *));
    }
    size_t idx = 0;
    while (idx < total) {
        Item *item = items[idx];
        if (item->score < lo) {
            idx += 1;
            continue;
        }
        if (item->score > hi) {
            idx += 1;
            continue;
        }
        rows[count] = item;
        count += 1;
        idx += 1;
    }
    free(items);
    if (count > 1) {
        qsort(rows, count, sizeof(Item *), score_cmp);
    }
    if (count == 0) {
        free(rows);
        rows = NULL;
    }
    *out = rows;
    return count;
}

size_t by_category(Store *store, const char *cat, Item ***out) {
    Item **items = NULL;
    size_t total = all_items(store, &items);
    Item **rows = NULL;
    size_t count = 0;
    if (total > 0) {
        rows = (Item **)malloc(total * sizeof(Item *));
    }
    size_t idx = 0;
    while (idx < total) {
        if (strcmp(items[idx]->cat, cat) == 0) {
            rows[count] = items[idx];
            count += 1;
        }
        idx += 1;
    }
    free(items);
    if (count > 1) {
        qsort(rows, count, sizeof(Item *), score_cmp);
    }
    if (count == 0) {
        free(rows);
        rows = NULL;
    }
    *out = rows;
    return count;
}

long long *dense_rank(Item **rows, size_t count, long long (*key_fn)(const Item *)) {
    if (count == 0) {
        return NULL;
    }
    long long *ranks = (long long *)malloc(count * sizeof(long long));
    if (ranks == NULL) {
        return NULL;
    }
    size_t pos = 0;
    while (pos < count) {
        if (pos == 0) {
            ranks[pos] = 1;
        } else {
            long long prev = key_fn(rows[pos - 1]);
            long long cur = key_fn(rows[pos]);
            if (cur == prev) {
                ranks[pos] = ranks[pos - 1];
            } else {
                ranks[pos] = (long long)pos + 1;
            }
        }
        pos += 1;
    }
    return ranks;
}
