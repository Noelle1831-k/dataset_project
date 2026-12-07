#include "app.h"

static int pp_compare_rank(const void *left, const void *right) {
    const RankEntry *a = (const RankEntry *)left;
    const RankEntry *b = (const RankEntry *)right;
    if (a->value != b->value) {
        return a->value > b->value ? -1 : 1;
    }
    return strcmp(a->item->id, b->item->id);
}

long long pp_metric_value(const Store *state, const Item *item, const char *metric) {
    long long area = pp_clipped_area(state, item);
    if (strcmp(metric, "area") == 0) {
        return area;
    }
    if (strcmp(metric, "weight") == 0) {
        return area * (long long)item->opacity;
    }
    if (strcmp(metric, "opacity") == 0) {
        return item->opacity;
    }
    return item->size;
}

int pp_ranked(const Store *state, const char *metric, int layer,
              RankEntry *out, int cap) {
    const Item *items[PP_MAX_ITEMS];
    int total = pp_collect_sorted(state, items, PP_MAX_ITEMS);
    int count = 0;
    int i = 0;
    for (i = 0; i < total; i += 1) {
        if (layer >= 0 && items[i]->layer != layer) {
            continue;
        }
        if (count >= cap) {
            break;
        }
        out[count].value = pp_metric_value(state, items[i], metric);
        out[count].item = items[i];
        count += 1;
    }
    qsort(out, (size_t)count, sizeof(RankEntry), pp_compare_rank);
    return count;
}

int pp_top_items(const Store *state, const char *metric, int k, int layer,
                 RankEntry *out, int cap) {
    int count = pp_ranked(state, metric, layer, out, cap);
    if (count > k) {
        count = k;
    }
    return count;
}
