#include "app.h"

int selected_ids(Store *store, const char *filter_name, bool use_filter, char ids[][MAX_TOKEN]) {
    char all[MAX_IMAGES][MAX_TOKEN];
    int count = store_ids(store, all);
    int picked = 0;
    for (int idx = 0; idx < count; idx += 1) {
        int slot = store_find(store, all[idx]);
        if (slot < 0) {
            continue;
        }
        if (use_filter && strcmp(store->items[slot].last_filter, filter_name) != 0) {
            continue;
        }
        strcpy(ids[picked], all[idx]);
        picked += 1;
    }
    return picked;
}

int histogram_count(const Image *image, int bucket) {
    int count = 0;
    for (int idx = 0; idx < image->count; idx += 1) {
        int base = idx * CHANNELS;
        int tone = luma(image->pixels[base], image->pixels[base + 1], image->pixels[base + 2]);
        if (tone / BUCKET_WIDTH == bucket) {
            count += 1;
        }
    }
    return count;
}
