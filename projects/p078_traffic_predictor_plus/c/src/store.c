#include "app.h"

static int compare_segment_ptr(const void *a, const void *b) {
    const Segment *left = *(const Segment *const *)a;
    const Segment *right = *(const Segment *const *)b;
    return strcmp(left->sid, right->sid);
}

void segment_init(Segment *seg, const char *sid, const char *from, const char *to,
                  int length, int capacity) {
    snprintf(seg->sid, MAX_ID + 1, "%s", sid);
    snprintf(seg->from, MAX_ID + 1, "%s", from);
    snprintf(seg->to, MAX_ID + 1, "%s", to);
    seg->length = length;
    seg->capacity = capacity;
    seg->inc_count = 0;
    int i = 0;
    while (i < OBS_HOURS) {
        seg->obs_cnt[i] = 0;
        seg->obs_sum[i] = 0;
        i += 1;
    }
}

void segment_add_observation(Segment *seg, int hour, int flow) {
    seg->obs_cnt[hour] += 1;
    seg->obs_sum[hour] += flow;
}

void store_init(Store *s) {
    s->count = 0;
    s->obs_total = 0;
    s->inc_total = 0;
}

bool store_has(const Store *s, const char *sid) {
    int i = 0;
    while (i < s->count) {
        if (strcmp(s->segments[i].sid, sid) == 0) {
            return true;
        }
        i += 1;
    }
    return false;
}

bool store_full(const Store *s) {
    return s->count >= MAX_SEGMENTS;
}

Segment *store_get(Store *s, const char *sid) {
    int i = 0;
    while (i < s->count) {
        if (strcmp(s->segments[i].sid, sid) == 0) {
            return &s->segments[i];
        }
        i += 1;
    }
    return NULL;
}

void store_insert(Store *s, const Segment *seg) {
    if (s->count >= MAX_SEGMENTS) {
        return;
    }
    s->segments[s->count] = *seg;
    s->count += 1;
}

int store_all(const Store *s, Segment *out[MAX_SEGMENTS]) {
    int i = 0;
    while (i < s->count) {
        out[i] = (Segment *)&s->segments[i];
        i += 1;
    }
    qsort(out, (size_t)s->count, sizeof(Segment *), compare_segment_ptr);
    return s->count;
}

int store_outgoing(const Store *s, const char *node, Segment *out[MAX_SEGMENTS]) {
    Segment *sorted[MAX_SEGMENTS];
    int total = store_all(s, sorted);
    int found = 0;
    int i = 0;
    while (i < total) {
        if (strcmp(sorted[i]->from, node) == 0) {
            out[found] = sorted[i];
            found += 1;
        }
        i += 1;
    }
    return found;
}
