#include "app.h"

static bool candidate_better(const Candidate *a, const Candidate *b) {
    if (a->matches != b->matches) {
        return a->matches > b->matches;
    }
    if (a->r1 != b->r1) {
        return a->r1 < b->r1;
    }
    if (a->c1 != b->c1) {
        return a->c1 < b->c1;
    }
    if (a->r2 != b->r2) {
        return a->r2 < b->r2;
    }
    return a->c2 < b->c2;
}

Candidate best_swap(const Candidate *candidates, int count) {
    Candidate empty;
    memset(&empty, 0, sizeof(Candidate));
    empty.r1 = -1;
    empty.c1 = -1;
    empty.r2 = -1;
    empty.c2 = -1;
    if (count <= 0) {
        return empty;
    }
    Candidate ordered[MAX_CANDIDATES];
    int cap = count < MAX_CANDIDATES ? count : MAX_CANDIDATES;
    for (int i = 0; i < cap; i += 1) {
        ordered[i] = candidates[i];
    }
    for (int i = 1; i < cap; i += 1) {
        Candidate key = ordered[i];
        int j = i - 1;
        while (j >= 0 && candidate_better(&key, &ordered[j])) {
            ordered[j + 1] = ordered[j];
            j -= 1;
        }
        ordered[j + 1] = key;
    }
    return ordered[0];
}

int rank_colors(const int *counts, int count, int *order) {
    for (int i = 0; i < count; i += 1) {
        order[i] = i;
    }
    for (int i = 1; i < count; i += 1) {
        int key = order[i];
        int j = i - 1;
        while (j >= 0 && (counts[order[j]] < counts[key] ||
               (counts[order[j]] == counts[key] && order[j] > key))) {
            order[j + 1] = order[j];
            j -= 1;
        }
        order[j + 1] = key;
    }
    return count;
}

int top_color(const int *counts, int count) {
    int order[MAX_CELLS];
    if (count <= 0) {
        return -1;
    }
    rank_colors(counts, count, order);
    return order[0];
}
