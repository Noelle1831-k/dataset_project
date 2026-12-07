#include "common.h"

static int srch_compare(const void *left, const void *right) {
    // Price ascending, then rating descending, then listing id ascending.
    const SearchRow *a = (const SearchRow *)left;
    const SearchRow *b = (const SearchRow *)right;
    if (a->listing.price != b->listing.price) {
        return a->listing.price < b->listing.price ? -1 : 1;
    }
    if (a->rating != b->rating) {
        return a->rating > b->rating ? -1 : 1;
    }
    return strcmp(a->listing.id, b->listing.id);
}

int srch_query(Registry *reg, const char *cat, int64_t max_price, int64_t limit,
               SearchRow *out, int64_t *total) {
    SearchRow pool[P161_MAX_LISTINGS];
    int matched = 0;
    if (reg == NULL || out == NULL || total == NULL) {
        if (total != NULL) {
            *total = 0;
        }
        return 0;
    }
    for (int i = 0; i < reg->listing_count; i++) {
        const Listing *listing = &reg->listings[i];
        if (!dom_category_matches(cat, listing->cat)) {
            continue;
        }
        if (listing->price > max_price) {
            continue;
        }
        pool[matched].listing = *listing;
        pool[matched].rating = reg_mean_bps(reg, listing->seller);
        matched += 1;
    }
    qsort(pool, (size_t)matched, sizeof(SearchRow), srch_compare);
    *total = matched;
    int emitted = 0;
    for (int i = 0; i < matched; i++) {
        if ((int64_t)i >= limit) {
            break;
        }
        out[emitted] = pool[i];
        emitted += 1;
    }
    return emitted;
}
