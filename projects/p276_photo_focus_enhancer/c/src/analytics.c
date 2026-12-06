#include "app.h"

ImageStats image_statistics(const Image *image) {
    ImageStats stats;
    stats.count = image->w * image->h;
    stats.smallest = 255;
    stats.largest = 0;
    stats.total = 0;
    for (int i = 0; i < stats.count; i += 1) {
        int value = image->pixels[i];
        stats.total += value;
        if (value < stats.smallest) {
            stats.smallest = value;
        }
        if (value > stats.largest) {
            stats.largest = value;
        }
    }
    stats.mean = (int)(stats.total / stats.count);
    stats.focus = focus_score(image);
    return stats;
}

void command_stats(Store *store, const char *ident) {
    Image *image = store_get(store, ident);
    if (image == NULL) {
        printf("ERR NO_IMAGE\n");
        return;
    }
    ImageStats stats = image_statistics(image);
    printf("STATS %s %d %d %d %lld %d %d\n", image->ident, stats.count,
           stats.smallest, stats.largest, stats.total, stats.mean, stats.focus);
}
