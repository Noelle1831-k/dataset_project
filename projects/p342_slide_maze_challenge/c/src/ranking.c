#include "app.h"

int rank_cmp(const void *left, const void *right) {
    Level *first = *(Level **)left;
    Level *second = *(Level **)right;
    int firstSolved = first->status == 1 ? 0 : 1;
    int secondSolved = second->status == 1 ? 0 : 1;
    if (firstSolved != secondSolved) {
        return firstSolved - secondSolved;
    }
    if (first->score != second->score) {
        return second->score - first->score;
    }
    if (first->moves != second->moves) {
        return first->moves - second->moves;
    }
    return strcmp(first->id, second->id);
}

Level *rank_best(Store *store) {
    Level *best = NULL;
    int index;
    for (index = 0; index < store->count; index += 1) {
        Level *candidate = &store->levels[index];
        if (best == NULL) {
            best = candidate;
        } else {
            Level *left = candidate;
            Level *right = best;
            if (rank_cmp(&left, &right) < 0) {
                best = candidate;
            }
        }
    }
    return best;
}

void print_rank(Store *store, int top_k) {
    Level *items[MAX_LEVELS];
    int count = 0;
    int index;
    if (top_k <= 0) {
        return;
    }
    for (index = 0; index < store->count; index += 1) {
        items[count] = &store->levels[index];
        count += 1;
    }
    qsort(items, (size_t)count, sizeof(Level *), rank_cmp);
    if (top_k > count) {
        top_k = count;
    }
    for (index = 0; index < top_k; index += 1) {
        Level *level = items[index];
        const char *status = level->status == 1 ? "SOLVED" : "PLAYING";
        printf("RANK %d %s %s %d %d\n", index + 1, level->id, status,
               level->score, level->moves);
    }
}
