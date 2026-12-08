#include "common.h"

static int compare_rank(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->value != b->value) return a->value > b->value ? -1 : 1;
    return strcmp(a->track.id, b->track.id);
}

int srch_rank(const Track *tracks, int count, const char *metric, int limit,
              RankRow *rows, int capacity) {
    int usable = count < capacity ? count : capacity;
    for (int i = 0; i < usable; ++i) {
        rows[i].position = 0;
        rows[i].track = tracks[i];
        rows[i].value = met_metric_value(&tracks[i], metric);
    }
    qsort(rows, (size_t)usable, sizeof(RankRow), compare_rank);
    int shown = limit < usable ? limit : usable;
    for (int i = 0; i < shown; ++i) rows[i].position = i + 1;
    return shown;
}

int srch_select_energy(const Track *tracks, int count, int64_t minimum,
                       Track *selected, int capacity) {
    int found = 0;
    for (int i = 0; i < count && found < capacity; ++i) {
        if (dom_energy(&tracks[i]) >= minimum) {
            selected[found] = tracks[i];
            ++found;
        }
    }
    return found;
}
