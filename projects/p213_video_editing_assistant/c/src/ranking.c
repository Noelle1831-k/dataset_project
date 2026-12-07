#include "app.h"

int score_of(const Item *item) {
    int base = item->quality * 100;
    int flow_distance = abs(item->transition_ms - 500);
    int flow = 1000 - (flow_distance < 1000 ? flow_distance : 1000);
    int target_cuts = item->duration_ms / 1000;
    int rhythm_distance = abs(item->cuts - target_cuts) * 20;
    int rhythm = 1000 - (rhythm_distance < 1000 ? rhythm_distance : 1000);
    int boost = item->boost * 10;
    int total = base + flow + rhythm + boost;
    return clamp_int(total, 0, 10000);
}

static int rank_compare(const void *left_pointer, const void *right_pointer) {
    const Item *left = (const Item *)left_pointer;
    const Item *right = (const Item *)right_pointer;
    int left_score = score_of(left);
    int right_score = score_of(right);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

int ranked_clips(const Store *store, int wanted, Item *out, int out_cap) {
    if (wanted < 1 || store->count == 0 || out == NULL || out_cap < 1) {
        return 0;
    }
    Item *work = (Item *)malloc(store->count * sizeof(Item));
    if (work == NULL) {
        return 0;
    }
    size_t i = 0;
    while (i < store->count) {
        work[i] = *store->items[i];
        i += 1;
    }
    qsort(work, store->count, sizeof(Item), rank_compare);
    int limit = wanted;
    if ((size_t)limit > store->count) {
        limit = (int)store->count;
    }
    if (limit > out_cap) {
        limit = out_cap;
    }
    i = 0;
    while ((int)i < limit) {
        out[i] = work[i];
        i += 1;
    }
    free(work);
    return limit;
}
