#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Quest *a = *(Quest *const *)left;
    const Quest *b = *(Quest *const *)right;
    int progress_a = progress_bp(a);
    int progress_b = progress_bp(b);
    if (progress_a != progress_b) {
        return progress_a > progress_b ? -1 : 1;
    }
    if (a->reward != b->reward) {
        return a->reward > b->reward ? -1 : 1;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

void print_rank(State *state, int limit) {
    Quest *items[MAX_QUESTS];
    int count = collect_quests(state, items);
    qsort(items, (size_t)count, sizeof(Quest *), compare_rank);
    int shown = limit < count ? limit : count;
    printf("RANK %d\n", shown);
    for (int i = 0; i < shown; i += 1) {
        printf("R %d %d %d %d %s\n", i + 1, items[i]->id, progress_bp(items[i]),
               items[i]->reward, items[i]->title);
    }
}
