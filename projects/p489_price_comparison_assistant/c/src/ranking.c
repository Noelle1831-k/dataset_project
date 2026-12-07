#include "app.h"

bool compare_offer_rows(const Offer *a, const Offer *b) {
    long long ta = offer_total(a);
    long long tb = offer_total(b);
    if (ta != tb) {
        return ta < tb;
    }
    if (a->rating != b->rating) {
        return a->rating > b->rating;
    }
    return strcmp(a->oid, b->oid) < 0;
}

static int compare_wrapper(const void *left, const void *right) {
    const Offer *a = (const Offer *)left;
    const Offer *b = (const Offer *)right;
    if (compare_offer_rows(a, b)) {
        return -1;
    }
    if (compare_offer_rows(b, a)) {
        return 1;
    }
    return 0;
}

void sort_offers(Offer *rows, int n) {
    if (n < 2) {
        return;
    }
    qsort(rows, (size_t)n, sizeof(Offer), compare_wrapper);
}

int top_k(Offer *rows, int n, long long k) {
    sort_offers(rows, n);
    if (k >= (long long)n) {
        return n;
    }
    return (int)k;
}

void format_ranked(int pos, const Offer *offer, char *buf, size_t len) {
    snprintf(buf, len, "RANK %d %s %s %s %lld %lld",
             pos, offer->oid, offer->product, offer->retailer,
             offer_total(offer), offer->rating);
}
