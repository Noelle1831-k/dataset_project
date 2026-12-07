#include "app.h"

void history_clear(History *h) {
    int i = 0;
    while (i < h->depth) {
        city_free(&h->frames[i]);
        memset(&h->frames[i], 0, sizeof(City));
        i = i + 1;
    }
    h->depth = 0;
}

void history_record(History *h, const City *c) {
    int i = 0;
    if (h->depth >= MAX_HISTORY) {
        city_free(&h->frames[0]);
        while (i + 1 < MAX_HISTORY) {
            h->frames[i] = h->frames[i + 1];
            i = i + 1;
        }
        h->depth = MAX_HISTORY - 1;
        memset(&h->frames[h->depth], 0, sizeof(City));
    }
    city_copy(&h->frames[h->depth], c);
    h->depth = h->depth + 1;
}

int history_rollback(History *h, City *c) {
    if (h->depth <= 0) {
        return 0;
    }
    h->depth = h->depth - 1;
    city_free(c);
    city_copy(c, &h->frames[h->depth]);
    city_free(&h->frames[h->depth]);
    memset(&h->frames[h->depth], 0, sizeof(City));
    return 1;
}
