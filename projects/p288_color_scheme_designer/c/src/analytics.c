#include "app.h"

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int median_of(int *values, int size) {
    int result;
    if (size == 0) {
        return 0;
    }
    qsort(values, (size_t)size, sizeof(int), compare_ints);
    int mid = size / 2;
    if (size % 2 == 1) {
        result = values[mid];
    } else {
        result = (values[mid - 1] + values[mid]) / 2;
    }
    return result;
}

void collect_stats(Store *store, Output *out) {
    char ids[MAX_ITEMS][ID_MAX + 1];
    int hues[MAX_ITEMS];
    int total = sorted_ids(store, ids);
    int count = 0;
    int total_sat = 0;
    int total_bri = 0;
    int total_score = 0;
    int i = 0;
    while (i < total) {
        Item *item = store_get(store, ids[i]);
        if (item != NULL) {
            hues[count] = item->hue;
            count += 1;
            total_sat += item->sat;
            total_bri += item->bri;
            total_score += score_of(item);
        }
        i += 1;
    }
    int avg_sat = count > 0 ? total_sat / count : 0;
    int avg_bri = count > 0 ? total_bri / count : 0;
    int outliers = 0;
    i = 0;
    while (i < total) {
        Item *item = store_get(store, ids[i]);
        if (item != NULL) {
            int spread = item->sat - avg_sat;
            if (spread < 0) {
                spread = -spread;
            }
            if (spread > 250) {
                outliers += 1;
            }
        }
        i += 1;
    }
    int min_hue = 0;
    int max_hue = 0;
    if (count > 0) {
        min_hue = hues[0];
        max_hue = hues[0];
        for (i = 1; i < count; i += 1) {
            if (hues[i] < min_hue) {
                min_hue = hues[i];
            }
            if (hues[i] > max_hue) {
                max_hue = hues[i];
            }
        }
    }
    out_push(out, "STAT COUNT %d", count);
    out_push(out, "STAT AVG_SAT %d", avg_sat);
    out_push(out, "STAT AVG_BRI %d", avg_bri);
    out_push(out, "STAT MEDIAN_HUE %d", median_of(hues, count));
    out_push(out, "STAT MIN_HUE %d", min_hue);
    out_push(out, "STAT MAX_HUE %d", max_hue);
    out_push(out, "STAT TOTAL_SCORE %d", total_score);
    out_push(out, "STAT OUTLIERS %d", outliers);
}
