#include "common.h"

static bool car_before(const RaceState *state, int left_index, int right_index, int sort_mode) {
    const Car *left = &state->cars[left_index];
    const Car *right = &state->cars[right_index];
    if (sort_mode == 1) {
        if (left->dist != right->dist) return left->dist > right->dist;
        if (left->score != right->score) return left->score > right->score;
    } else if (sort_mode == 2) {
        if (left->energy != right->energy) return left->energy > right->energy;
        if (left->score != right->score) return left->score > right->score;
    } else {
        if (left->score != right->score) return left->score > right->score;
        if (left->dist != right->dist) return left->dist > right->dist;
    }
    return strcmp(left->cid, right->cid) < 0;
}

int srch_select(const RaceState *state, const char *team, int64_t min_score, int *indices) {
    int i;
    int count = 0;
    for (i = 0; i < state->count; ++i) {
        const Car *car = &state->cars[i];
        if (team != NULL && strcmp(car->team, team) != 0) {
            continue;
        }
        if (car->score < min_score) {
            continue;
        }
        indices[count] = i;
        count += 1;
    }
    return count;
}

void srch_sort(const RaceState *state, int *indices, int count, int sort_mode) {
    int i;
    for (i = 1; i < count; ++i) {
        int key = indices[i];
        int j = i - 1;
        while (j >= 0 && !car_before(state, indices[j], key, sort_mode)) {
            indices[j + 1] = indices[j];
            j -= 1;
        }
        indices[j + 1] = key;
    }
}

int srch_rank(const RaceState *state, const char *team, int64_t min_score,
              int sort_mode, int top, int *indices) {
    int count = srch_select(state, team, min_score, indices);
    srch_sort(state, indices, count, sort_mode);
    if (count > top) {
        count = top;
    }
    return count;
}

int64_t srch_distance_span(const RaceState *state, const int *indices, int count) {
    int64_t low;
    int64_t high;
    int i;
    if (count == 0) {
        return 0;
    }
    low = state->cars[indices[0]].dist;
    high = low;
    for (i = 1; i < count; ++i) {
        int64_t value = state->cars[indices[i]].dist;
        if (value < low) low = value;
        if (value > high) high = value;
    }
    return high - low;
}
