#include "app.h"

int global_mean(const Store *store) {
    int total = 0;
    int count = 0;
    for (int i = 0; i < store->count; ++i) {
        const Image *image = &store->images[i];
        int limit = image->width * image->height;
        for (int j = 0; j < limit; ++j) {
            total += image->pixels[j];
            count += 1;
        }
    }
    if (count == 0) {
        return 0;
    }
    return total / count;
}

void totals(const Store *store, int *pixels, int *subject, int *background) {
    int pixel_sum = 0;
    int subject_sum = 0;
    for (int i = 0; i < store->count; ++i) {
        const Image *image = &store->images[i];
        int limit = image->width * image->height;
        pixel_sum += limit;
        for (int j = 0; j < limit; ++j) {
            if (image->mask[j] == 0) {
                subject_sum += 1;
            }
        }
    }
    *pixels = pixel_sum;
    *subject = subject_sum;
    *background = pixel_sum - subject_sum;
}

int cmd_stats(Store *store, History *history, char **args, int argc) {
    (void)history;
    (void)args;
    if (!need_argc(argc, 0)) {
        return 0;
    }
    int pixels = 0;
    int subject = 0;
    int background = 0;
    totals(store, &pixels, &subject, &background);
    int mean = global_mean(store);
    printf("STATS images=%d pixels=%d subject=%d background=%d mean=%d\n",
           store_count(store), pixels, subject, background, mean);
    return 1;
}
