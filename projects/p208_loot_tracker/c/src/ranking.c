#include "app.h"

static const char *g_sort_key = "id";

int rank_compare(const Item *a, const Item *b, const char *key) {
    char left[25];
    char right[25];
    long long ltotal = 0;
    long long rtotal = 0;
    if (strcmp(key, "name") == 0) {
        snprintf(left, sizeof(left), "%s", a->name);
        snprintf(right, sizeof(right), "%s", b->name);
        p_lower(left);
        p_lower(right);
        if (strcmp(left, right) != 0) {
            return strcmp(left, right) < 0;
        }
        return a->id < b->id;
    }
    if (strcmp(key, "value") == 0) {
        ltotal = item_total(a);
        rtotal = item_total(b);
        if (ltotal != rtotal) {
            return ltotal > rtotal;
        }
        return a->id < b->id;
    }
    if (strcmp(key, "qty") == 0) {
        if (a->qty != b->qty) {
            return a->qty > b->qty;
        }
        return a->id < b->id;
    }
    if (strcmp(key, "expires") == 0) {
        if (a->expires != b->expires) {
            return a->expires < b->expires;
        }
        return a->id < b->id;
    }
    return a->id < b->id;
}

static int rank_qsort_cmp(const void *lhs, const void *rhs) {
    const Item *a = (const Item *)lhs;
    const Item *b = (const Item *)rhs;
    if (rank_compare(a, b, g_sort_key)) {
        return -1;
    }
    if (rank_compare(b, a, g_sort_key)) {
        return 1;
    }
    return 0;
}

void rank_sort(Item *items, int count, const char *key) {
    g_sort_key = key;
    if (count > 1) {
        qsort(items, (size_t)count, sizeof(Item), rank_qsort_cmp);
    }
}

int rank_best(const Item *items, int count) {
    int best = 0;
    int i = 0;
    long long btotal = 0;
    long long itotal = 0;
    if (count <= 0) {
        return -1;
    }
    btotal = item_total(&items[0]);
    for (i = 1; i < count; i += 1) {
        itotal = item_total(&items[i]);
        if (itotal > btotal) {
            best = i;
            btotal = itotal;
            continue;
        }
        if (itotal == btotal && items[i].id < items[best].id) {
            best = i;
        }
    }
    return best;
}
