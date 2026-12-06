#include "app.h"

bool ranking_rank_less(const Racer *left, const Racer *right) {
    if (left->finished != right->finished) {
        return left->finished;
    }
    if (left->finished) {
        if (left->finish_tick != right->finish_tick) {
            return left->finish_tick < right->finish_tick;
        }
        return left->rid < right->rid;
    }
    if (left->progress != right->progress) {
        return left->progress > right->progress;
    }
    return left->rid < right->rid;
}

static int compare_rank(const void *left, const void *right) {
    const Racer *a = (const Racer *)left;
    const Racer *b = (const Racer *)right;
    if (ranking_rank_less(a, b)) {
        return -1;
    }
    if (ranking_rank_less(b, a)) {
        return 1;
    }
    return 0;
}

int ranking_sorted(const RaceState *state, Racer *ordered) {
    for (int index = 0; index < state->racer_count; index += 1) {
        ordered[index] = state->racers[index];
    }
    qsort(ordered, (size_t)state->racer_count, sizeof(Racer), compare_rank);
    return state->racer_count;
}

int ranking_leader_id(const RaceState *state) {
    if (state->racer_count <= 0) {
        return -1;
    }
    const Racer *best = &state->racers[0];
    for (int index = 1; index < state->racer_count; index += 1) {
        if (ranking_rank_less(&state->racers[index], best)) {
            best = &state->racers[index];
        }
    }
    return best->rid;
}

int ranking_finished_count(const RaceState *state) {
    int count = 0;
    for (int index = 0; index < state->racer_count; index += 1) {
        if (state->racers[index].finished) {
            count += 1;
        }
    }
    return count;
}

int ranking_best_progress(const RaceState *state) {
    int best = 0;
    for (int index = 0; index < state->racer_count; index += 1) {
        if (state->racers[index].progress > best) {
            best = state->racers[index].progress;
        }
    }
    return best;
}

void ranking_print(const RaceState *state, int limit) {
    Racer ordered[MAX_CAPACITY];
    int count = ranking_sorted(state, ordered);
    int shown = limit < count ? limit : count;
    printf("RANK %d\n", shown);
    for (int place = 0; place < shown; place += 1) {
        const Racer *racer = &ordered[place];
        const char *status = racer->finished ? "FIN" : "RUN";
        printf("%d %d %d %s\n", place + 1, racer->rid, racer->progress, status);
    }
}
