#include "app.h"

long long trend_of(const Item *item) {
    long long score = item->score * 4;
    long long mood = item->sent * 25;
    long long reach = item->views * 7;
    return score + mood + reach;
}

int compare_trend(const Item *left, const Item *right) {
    long long lt = trend_of(left);
    long long rt = trend_of(right);
    if (lt > rt) {
        return -1;
    }
    if (lt < rt) {
        return 1;
    }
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

static int trend_cmp(const void *pa, const void *pb) {
    const Item *left = *(Item *const *)pa;
    const Item *right = *(Item *const *)pb;
    return compare_trend(left, right);
}

size_t rank_rows(Store *store, Item ***out) {
    size_t count = all_items(store, out);
    if (count > 1) {
        qsort(*out, count, sizeof(Item *), trend_cmp);
    }
    return count;
}

size_t top_rows(Store *store, long long k, Item ***out) {
    size_t total = rank_rows(store, out);
    size_t cut = (size_t)k;
    if (cut > total) {
        cut = total;
    }
    return cut;
}

enum IntStatus parse_topk(const char *tok, long long *out) {
    return classify_int(tok, 1, TOP_K_MAX, out);
}
