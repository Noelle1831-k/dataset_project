#include "app.h"

int compare_id(const Track *a, const Track *b) {
    return strcmp(a->id, b->id);
}

static int compare_id_q(const void *left, const void *right) {
    return compare_id((const Track *)left, (const Track *)right);
}

static int compare_beats(const void *left, const void *right) {
    const Track *a = (const Track *)left;
    const Track *b = (const Track *)right;
    if (a->beats != b->beats) {
        return b->beats - a->beats;
    }
    return compare_id(a, b);
}

static int compare_bars(const void *left, const void *right) {
    const Track *a = (const Track *)left;
    const Track *b = (const Track *)right;
    if (a->bars != b->bars) {
        return b->bars - a->bars;
    }
    if (a->beats != b->beats) {
        return b->beats - a->beats;
    }
    return compare_id(a, b);
}

void sort_tracks(Track *tracks, int count, const char *order) {
    if (count < 2) {
        return;
    }
    if (strcmp(order, "id") == 0) {
        qsort(tracks, (size_t)count, sizeof(Track), compare_id_q);
    } else if (strcmp(order, "beats") == 0) {
        qsort(tracks, (size_t)count, sizeof(Track), compare_beats);
    } else {
        qsort(tracks, (size_t)count, sizeof(Track), compare_bars);
    }
}

static int compare_int(const void *left, const void *right) {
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

int median_of(const int *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int ordered[MAX_TRACKS];
    for (int i = 0; i < count; i++) {
        ordered[i] = values[i];
    }
    qsort(ordered, (size_t)count, sizeof(int), compare_int);
    int mid = count / 2;
    if (count % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

int bar_span(const Track *tracks, int count) {
    int span = 0;
    for (int i = 0; i < count; i++) {
        span += tracks[i].bars;
    }
    return span;
}
