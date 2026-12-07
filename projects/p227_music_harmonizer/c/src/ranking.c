#include "app.h"

int precedes(const Track *left, const Track *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->level != right->level) {
        return left->level > right->level;
    }
    return strcmp(left->id, right->id) < 0;
}

static int compare_rank(const void *left, const void *right) {
    const Track *first = *(const Track *const *)left;
    const Track *second = *(const Track *const *)right;
    if (precedes(first, second)) {
        return -1;
    }
    if (precedes(second, first)) {
        return 1;
    }
    return 0;
}

void ranking_print(Store *store, int limit) {
    Track *ordered[MAX_TRACKS];
    int index = 0;
    while (index < store->count) {
        ordered[index] = &store->tracks[index];
        index += 1;
    }
    qsort(ordered, (size_t)store->count, sizeof(Track *), compare_rank);
    int selected = store->count;
    if (limit < selected) {
        selected = limit;
    }
    char line[256];
    index = 0;
    while (index < selected) {
        track_line(ordered[index], line, sizeof(line));
        printf("%s\n", line);
        index += 1;
    }
    printf("TOTAL %d\n", selected);
}
