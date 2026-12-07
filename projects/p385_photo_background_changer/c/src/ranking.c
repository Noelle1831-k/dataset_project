#include "app.h"

int rank_before(const Canvas *a, const Canvas *b) {
    int bp_a = coverage_bp(a);
    int bp_b = coverage_bp(b);
    if (bp_a != bp_b) {
        return bp_a > bp_b;
    }
    if (a->subject != b->subject) {
        return a->subject > b->subject;
    }
    return strcmp(a->id, b->id) < 0;
}

void rank_print(const State *st, int limit, int floor) {
    const Canvas *picked[MAX_CANVASES];
    int used = select_by_coverage(st, floor, picked);
    for (int i = 1; i < used; i += 1) {
        const Canvas *hold = picked[i];
        int j = i - 1;
        while (j >= 0 && !rank_before(picked[j], hold)) {
            picked[j + 1] = picked[j];
            j -= 1;
        }
        picked[j + 1] = hold;
    }
    int shown = used < limit ? used : limit;
    printf("OK %d\n", shown);
    for (int i = 0; i < shown; i += 1) {
        printf("%d %s %d %d\n", i + 1, picked[i]->id,
               coverage_bp(picked[i]), picked[i]->subject);
    }
}
