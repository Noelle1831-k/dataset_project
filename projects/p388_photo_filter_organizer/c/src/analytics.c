#include "app.h"

static int median_value(int *values, int count) {
    if (count == 0) {
        return 0;
    }
    int mid = count / 2;
    if (count % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

void stats_print(Store *store, const char *category) {
    int count = 0;
    int total = 0;
    int favorites = 0;
    int tag_total = 0;
    int strengths[MAX_FILTERS];
    char cat_names[MAX_FILTERS][MAX_CATEGORY_LEN + 1];
    int cat_counts[MAX_FILTERS];
    int cat_total = 0;
    for (int idx = 0; idx < store->count; idx += 1) {
        Filter *item = &store->items[idx];
        if (strcmp(category, "*") != 0 &&
            strcmp(item->category, category) != 0) {
            continue;
        }
        count += 1;
        total += item->strength;
        strengths[count - 1] = item->strength;
        favorites += item->favorite;
        tag_total += item->tag_count;
        int slot = -1;
        for (int cidx = 0; cidx < cat_total; cidx += 1) {
            if (strcmp(cat_names[cidx], item->category) == 0) {
                slot = cidx;
                break;
            }
        }
        if (slot < 0) {
            slot = cat_total;
            strcpy(cat_names[slot], item->category);
            cat_counts[slot] = 0;
            cat_total += 1;
        }
        cat_counts[slot] += 1;
    }
    for (int pos = 1; pos < count; pos += 1) {
        int value = strengths[pos];
        int scan = pos - 1;
        while (scan >= 0 && strengths[scan] > value) {
            strengths[scan + 1] = strengths[scan];
            scan -= 1;
        }
        strengths[scan + 1] = value;
    }
    int mean = count > 0 ? total / count : 0;
    char top_name[MAX_CATEGORY_LEN + 1];
    strcpy(top_name, "NONE");
    int top_count = 0;
    for (int idx = 0; idx < cat_total; idx += 1) {
        if (cat_counts[idx] > top_count ||
            (cat_counts[idx] == top_count &&
             strcmp(cat_names[idx], top_name) < 0)) {
            strcpy(top_name, cat_names[idx]);
            top_count = cat_counts[idx];
        }
    }
    printf("COUNT %d\n", count);
    printf("TOTAL_STRENGTH %d\n", total);
    printf("MEAN_STRENGTH %d\n", mean);
    printf("MEDIAN_STRENGTH %d\n", median_value(strengths, count));
    printf("MIN_STRENGTH %d\n", count > 0 ? strengths[0] : 0);
    printf("MAX_STRENGTH %d\n", count > 0 ? strengths[count - 1] : 0);
    printf("FAVORITES %d\n", favorites);
    printf("TAG_TOTAL %d\n", tag_total);
    printf("CATEGORIES %d\n", cat_total);
    printf("TOP_CATEGORY %s %d\n", top_name, top_count);
}
