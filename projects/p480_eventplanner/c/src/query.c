#include "app.h"

static int query_cmp(const void *pa, const void *pb) {
    const Vendor *a = *(const Vendor *const *)pa;
    const Vendor *b = *(const Vendor *const *)pb;
    if (a->rating != b->rating) {
        return (a->rating > b->rating) ? -1 : 1;
    }
    if (a->price != b->price) {
        return (a->price < b->price) ? -1 : 1;
    }
    if (a->vid != b->vid) {
        return (a->vid < b->vid) ? -1 : 1;
    }
    return 0;
}

void cmd_query(Store *store, char *toks[], int count) {
    const Vendor *picked[MAX_VENDORS];
    int n = 0;
    int i = 0;
    int min_rating = 0;
    char category[16];
    if (count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_category(toks[1], category) || !parse_int(toks[2], 0, 10000, &min_rating)) {
        printf("ERR ARG\n");
        return;
    }
    for (i = 0; i < store->vendor_count; i += 1) {
        const Vendor *vendor = &store->vendors[i];
        if (vendor->category[0] == '\0' || strcmp(vendor->category, category) != 0) {
            continue;
        }
        if (vendor->rating < min_rating) {
            continue;
        }
        picked[n] = vendor;
        n += 1;
    }
    qsort(picked, (size_t)n, sizeof(picked[0]), query_cmp);
    for (i = 0; i < n; i += 1) {
        printf("Q %d %s %d %d %d\n", picked[i]->vid, picked[i]->name,
               picked[i]->price, picked[i]->capacity, picked[i]->rating);
    }
    printf("END %d\n", n);
}
