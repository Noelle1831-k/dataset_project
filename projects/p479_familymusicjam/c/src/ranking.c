#include "app.h"

long sort_value(const Track *track, int key) {
    if (key == SORT_SCORE) {
        return (long)track_score(track);
    }
    if (key == SORT_TEMPO) {
        return (long)track->tempo;
    }
    if (key == SORT_DURATION) {
        return (long)track->duration;
    }
    return 0;
}

static int g_sort_key = SORT_ID;
static int g_sort_desc = 0;

static int compare_tracks(const void *pa, const void *pb) {
    const Track *a = (const Track *)pa;
    const Track *b = (const Track *)pb;
    long va = 0;
    long vb = 0;
    int cmp = 0;
    if (g_sort_key == SORT_ID) {
        cmp = strcmp(a->id, b->id);
        return g_sort_desc ? -cmp : cmp;
    }
    va = sort_value(a, g_sort_key);
    vb = sort_value(b, g_sort_key);
    if (g_sort_desc) {
        va = -va;
        vb = -vb;
    }
    if (va != vb) {
        return va < vb ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void order_tracks(Track *rows, int n, int key, int descending) {
    g_sort_key = key;
    g_sort_desc = descending;
    if (n > 1) {
        qsort(rows, (size_t)n, sizeof(Track), compare_tracks);
    }
}

static int compare_by_start(const void *pa, const void *pb) {
    const Track *a = (const Track *)pa;
    const Track *b = (const Track *)pb;
    if (a->start != b->start) {
        return a->start < b->start ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static int lane_push(Lane *lane, const Track *track) {
    if (lane->row_count >= lane->capacity) {
        int capacity = lane->capacity == 0 ? 4 : lane->capacity * 2;
        Track *grown = (Track *)realloc(lane->rows, (size_t)capacity * sizeof(Track));
        if (grown == NULL) {
            return 0;
        }
        lane->rows = grown;
        lane->capacity = capacity;
    }
    lane->rows[lane->row_count] = *track;
    lane->row_count += 1;
    return 1;
}

void pack_lanes(const Track *rows, int n, Lane **out_lanes, int *lane_count, int *span) {
    Track *ordered = NULL;
    Lane *lanes = NULL;
    int count = 0;
    int capacity = 0;
    int i = 0;
    int total = 0;
    *out_lanes = NULL;
    *lane_count = 0;
    *span = 0;
    if (n <= 0) {
        return;
    }
    ordered = (Track *)malloc((size_t)n * sizeof(Track));
    if (ordered == NULL) {
        return;
    }
    memcpy(ordered, rows, (size_t)n * sizeof(Track));
    qsort(ordered, (size_t)n, sizeof(Track), compare_by_start);
    for (i = 0; i < n; i++) {
        Track current = ordered[i];
        int end = current.start + current.duration;
        int placed = 0;
        int idx = 0;
        while (idx < count) {
            if (lanes[idx].end <= current.start) {
                lanes[idx].end = end;
                lane_push(&lanes[idx], &current);
                placed = 1;
                break;
            }
            idx++;
        }
        if (!placed) {
            Lane fresh;
            if (count >= capacity) {
                int next = capacity == 0 ? 4 : capacity * 2;
                Lane *grown = (Lane *)realloc(lanes, (size_t)next * sizeof(Lane));
                if (grown == NULL) {
                    break;
                }
                lanes = grown;
                capacity = next;
            }
            memset(&fresh, 0, sizeof(fresh));
            fresh.end = end;
            lane_push(&fresh, &current);
            lanes[count] = fresh;
            count += 1;
        }
    }
    for (i = 0; i < count; i++) {
        if (lanes[i].end > total) {
            total = lanes[i].end;
        }
    }
    *out_lanes = lanes;
    *lane_count = count;
    *span = total;
    free(ordered);
}

void lanes_free(Lane *lanes, int lane_count) {
    int i = 0;
    for (i = 0; i < lane_count; i++) {
        free(lanes[i].rows);
    }
    free(lanes);
}
