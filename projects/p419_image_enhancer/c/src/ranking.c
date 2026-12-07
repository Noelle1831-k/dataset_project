#include "app.h"

bool metric_supported(const char *metric) {
    return strcmp(metric, "luma") == 0 || strcmp(metric, "contrast") == 0 ||
           strcmp(metric, "color") == 0;
}

int rank_value(const Image *image, const char *metric) {
    Stats stats;
    stats_compute(image, &stats);
    if (strcmp(metric, "luma") == 0) {
        return stats.avg_l;
    }
    if (strcmp(metric, "contrast") == 0) {
        return stats.max_l - stats.min_l;
    }
    int high = stats.avg_r;
    if (stats.avg_g > high) {
        high = stats.avg_g;
    }
    if (stats.avg_b > high) {
        high = stats.avg_b;
    }
    int low = stats.avg_r;
    if (stats.avg_g < low) {
        low = stats.avg_g;
    }
    if (stats.avg_b < low) {
        low = stats.avg_b;
    }
    return high - low;
}

typedef struct Ranked {
    int value;
    const char *iid;
} Ranked;

void top_print(const Store *store, int k, const char *metric) {
    Ranked list[MAX_IMAGES];
    int count = 0;
    for (int index = 0; index < store->count; index += 1) {
        list[count].value = rank_value(store->items[index], metric);
        list[count].iid = store->items[index]->iid;
        count += 1;
    }
    for (int index = 1; index < count; index += 1) {
        Ranked key = list[index];
        int pos = index;
        while (pos > 0) {
            bool lower = list[pos - 1].value < key.value;
            bool tie_later = list[pos - 1].value == key.value &&
                             strcmp(list[pos - 1].iid, key.iid) > 0;
            if (!lower && !tie_later) {
                break;
            }
            list[pos] = list[pos - 1];
            pos -= 1;
        }
        list[pos] = key;
    }
    int limit = k < count ? k : count;
    printf("TOP %d\n", limit);
    for (int index = 0; index < limit; index += 1) {
        printf("RANK %d %s %d\n", index + 1, list[index].iid, list[index].value);
    }
}
