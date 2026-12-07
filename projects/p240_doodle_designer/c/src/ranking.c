#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Stroke *a = (const Stroke *)left;
    const Stroke *b = (const Stroke *)right;
    if (a->ink != b->ink) {
        return a->ink > b->ink ? -1 : 1;
    }
    if (a->id != b->id) {
        return a->id < b->id ? -1 : 1;
    }
    return 0;
}

int rank_limit(const Doodle *doodle, int limit) {
    int available = doodle->current.stroke_count;
    return limit < available ? limit : available;
}

void rank_line(int position, const Stroke *stroke) {
    printf("RANK %d %d %lld\n", position, stroke->id, stroke->ink);
}

void rank_view(Doodle *doodle, int limit) {
    int count = doodle->current.stroke_count;
    Stroke ordered[MAX_STROKES];
    int index = 0;
    while (index < count) {
        ordered[index] = doodle->current.strokes[index];
        index += 1;
    }
    qsort(ordered, (size_t)count, sizeof(Stroke), compare_rank);
    int actual = rank_limit(doodle, limit);
    printf("TOP %d %d\n", limit, actual);
    index = 0;
    while (index < actual) {
        rank_line(index + 1, &ordered[index]);
        index += 1;
    }
}
