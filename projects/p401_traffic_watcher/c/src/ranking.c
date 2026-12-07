#include "app.h"

static int comes_before(const Segment *left, const Segment *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    return strcmp(left->id, right->id) < 0;
}

void rank_segments(Segment *items[], int count) {
    for (int i = 1; i < count; i += 1) {
        Segment *held = items[i];
        int j = i - 1;
        while (j >= 0 && comes_before(held, items[j])) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = held;
    }
}

int top_segments(const Store *store, int limit, const char *wanted,
                 Segment *out[], int capacity) {
    Segment *chosen[MAX_SEGMENTS];
    int count = select_segments(store, wanted, chosen, MAX_SEGMENTS);
    rank_segments(chosen, count);
    int used = 0;
    for (int i = 0; i < count && used < limit && used < capacity; i += 1) {
        out[used] = chosen[i];
        used += 1;
    }
    return used;
}

void rank_line(char *buffer, size_t size, int position,
               const Segment *segment) {
    snprintf(buffer, size, "RANK %d %s %d %s %d %d", position, segment->id,
             segment->score, segment->status, segment->delay,
             segment->incidents);
}
