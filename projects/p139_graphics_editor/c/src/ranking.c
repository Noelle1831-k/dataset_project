#include "app.h"

long long score_of(const Layer *layer) {
    long long weight = 100 - (layer->bright < 0 ? -layer->bright : layer->bright);
    if (weight < 0) {
        weight = 0;
    }
    return layer->pixels * weight + layer->contrast * 7;
}

int rank_compare(const void *a, const void *b) {
    const Layer *left = (const Layer *)a;
    const Layer *right = (const Layer *)b;
    long long sa = score_of(left);
    long long sb = score_of(right);
    if (sa != sb) {
        return sa > sb ? -1 : 1;
    }
    if (left->pixels != right->pixels) {
        return left->pixels > right->pixels ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

Layer *rank_top(const Store *store, long long k, int *out_count) {
    *out_count = 0;
    if (k <= 0 || store->count == 0) {
        return NULL;
    }
    int total = 0;
    Layer *ranked = store_sorted(store, &total);
    if (ranked == NULL) {
        return NULL;
    }
    qsort(ranked, (size_t)total, sizeof(Layer), rank_compare);
    long long keep = k;
    if (keep > total) {
        keep = total;
    }
    Layer *out = (Layer *)malloc((size_t)keep * sizeof(Layer));
    if (out == NULL) {
        free(ranked);
        return NULL;
    }
    for (long long i = 0; i < keep; ++i) {
        out[i] = ranked[i];
    }
    *out_count = (int)keep;
    free(ranked);
    return out;
}

void rank_row(const Layer *layer, char *buf, size_t cap) {
    snprintf(buf, cap, "%s %lld %lld", layer->id, score_of(layer), layer->pixels);
}

void rank_print(const Store *store, long long k) {
    int count = 0;
    Layer *rows = rank_top(store, k, &count);
    printf("RANK %d\n", count);
    for (int i = 0; i < count; ++i) {
        char buf[512];
        rank_row(&rows[i], buf, sizeof(buf));
        printf("row %s\n", buf);
    }
    free(rows);
}
