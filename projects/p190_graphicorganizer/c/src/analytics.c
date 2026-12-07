#include "app.h"

void compute_stats(const Store *store, Stats *summary) {
    Item items[MAX_ITEMS];
    int count = store_ordered(store, items, MAX_ITEMS);
    memset(summary, 0, sizeof(Stats));
    if (count == 0) {
        return;
    }
    summary->count = (long long)count;
    summary->minx = items[0].x;
    summary->miny = items[0].y;
    summary->maxx = items[0].x + items[0].w;
    summary->maxy = items[0].y + items[0].h;
    int index = 0;
    while (index < count) {
        const Item *item = &items[index];
        summary->total += item->w * item->h;
        if (item->x < summary->minx) {
            summary->minx = item->x;
        }
        if (item->y < summary->miny) {
            summary->miny = item->y;
        }
        long long right = item->x + item->w;
        long long bottom = item->y + item->h;
        if (right > summary->maxx) {
            summary->maxx = right;
        }
        if (bottom > summary->maxy) {
            summary->maxy = bottom;
        }
        index += 1;
    }
    summary->mean = summary->total / summary->count;
    summary->layer_count = store_layers(store, summary->layers,
                                        summary->layer_counts, LAYER_CAP);
}

long long intersection_area(const Item *first, const Item *second) {
    long long left = first->x > second->x ? first->x : second->x;
    long long first_right = first->x + first->w;
    long long second_right = second->x + second->w;
    long long right = first_right < second_right ? first_right : second_right;
    long long top = first->y > second->y ? first->y : second->y;
    long long first_bottom = first->y + first->h;
    long long second_bottom = second->y + second->h;
    long long bottom = first_bottom < second_bottom ? first_bottom : second_bottom;
    long long width = right - left;
    long long height = bottom - top;
    if (width <= 0 || height <= 0) {
        return 0;
    }
    return width * height;
}

void compute_overlap(const Store *store, Overlap *result) {
    Item items[MAX_ITEMS];
    int count = store_ordered(store, items, MAX_ITEMS);
    memset(result, 0, sizeof(Overlap));
    int first = 0;
    while (first < count) {
        int second = first + 1;
        while (second < count) {
            long long area = intersection_area(&items[first], &items[second]);
            if (area > 0) {
                result->pairs += 1;
                result->total += area;
                const char *left = strcmp(items[first].id, items[second].id) < 0
                                       ? items[first].id : items[second].id;
                const char *right = strcmp(items[first].id, items[second].id) < 0
                                        ? items[second].id : items[first].id;
                int take = area > result->maximum;
                if (!take && area == result->maximum) {
                    if (!result->has_best) {
                        take = 1;
                    } else if (strcmp(left, result->first) < 0 ||
                               (strcmp(left, result->first) == 0 &&
                                strcmp(right, result->second) < 0)) {
                        take = 1;
                    }
                }
                if (take) {
                    result->maximum = area;
                    result->has_best = 1;
                    copy_text(result->first, ID_CAP, left);
                    copy_text(result->second, ID_CAP, right);
                }
            }
            second += 1;
        }
        first += 1;
    }
}
