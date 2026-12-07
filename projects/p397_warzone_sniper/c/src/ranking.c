#include "app.h"

int rank_score(const Target *target) {
    return target->priority * 1000 + target->value * 2 - target->distance;
}

int compare_targets(const void *left, const void *right) {
    const Target *a = (const Target *)left;
    const Target *b = (const Target *)right;
    int score_a = rank_score(a);
    int score_b = rank_score(b);
    if (score_a != score_b) {
        return score_b - score_a;
    }
    if (a->priority != b->priority) {
        return b->priority - a->priority;
    }
    if (a->value != b->value) {
        return b->value - a->value;
    }
    if (a->distance != b->distance) {
        return a->distance - b->distance;
    }
    return strcmp(a->id, b->id);
}

void sort_targets(Target *targets, int count) {
    if (count > 1) {
        qsort(targets, (size_t)count, sizeof(Target), compare_targets);
    }
}

const Target *best_active(const State *state) {
    const Target *best = NULL;
    int index = 0;
    while (index < state->target_count) {
        const Target *candidate = &state->targets[index];
        if (candidate->status == ACTIVE) {
            if (best == NULL || compare_targets(candidate, best) < 0) {
                best = candidate;
            }
        }
        index += 1;
    }
    return best;
}
