#include "app.h"

void layer_row(const Layer *layer, char *buf, size_t cap) {
    snprintf(buf, cap, "%s %lld %lld %lld %lld %s", layer->id, layer->w, layer->h,
             layer->pixels, layer->rev, layer->tag);
}

void layer_full(const Layer *layer, char *buf, size_t cap) {
    snprintf(buf, cap, "%s %lld %lld %lld %lld %lld %lld %s %s %lld %s %lld",
             layer->id, layer->w, layer->h, layer->bright, layer->contrast,
             layer->pixels, layer->rev, layer->parent, layer->tag, layer->font,
             layer->shape, layer->angle);
}

void show_print(const Layer *layer) {
    char buf[512];
    layer_full(layer, buf, sizeof(buf));
    printf("SHOW %s\n", buf);
}

void query_print(const Store *store, const char *tag, const char *prefix) {
    int count = 0;
    Layer *rows = store_sorted(store, &count);
    int matches = 0;
    for (int i = 0; i < count; ++i) {
        if (strcmp(tag, "-") != 0 && strcmp(rows[i].tag, tag) != 0) {
            continue;
        }
        if (!prefix_match(rows[i].id, prefix)) {
            continue;
        }
        matches += 1;
    }
    printf("QUERY %d\n", matches);
    for (int i = 0; i < count; ++i) {
        if (strcmp(tag, "-") != 0 && strcmp(rows[i].tag, tag) != 0) {
            continue;
        }
        if (!prefix_match(rows[i].id, prefix)) {
            continue;
        }
        char buf[512];
        layer_row(&rows[i], buf, sizeof(buf));
        printf("row %s\n", buf);
    }
    free(rows);
}

long long find_duplicates(const Store *store) {
    long long dup = 0;
    for (int i = 0; i < store->count; ++i) {
        for (int j = 0; j < i; ++j) {
            if (store->items[i].w == store->items[j].w &&
                store->items[i].h == store->items[j].h &&
                strcmp(store->items[i].tag, store->items[j].tag) == 0) {
                dup += 1;
                break;
            }
        }
    }
    return dup;
}
