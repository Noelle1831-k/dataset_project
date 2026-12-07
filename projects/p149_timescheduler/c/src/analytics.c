#include "app.h"

static int duration_compare(const void *left, const void *right) {
    int first = *(const int *)left;
    int second = *(const int *)right;
    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

static int median_duration(const State *state) {
    if (state->count == 0) {
        return 0;
    }
    int values[CAPACITY];
    for (int index = 0; index < state->count; index += 1) {
        values[index] = state->tasks[index].duration;
    }
    qsort(values, (size_t)state->count, sizeof(int), duration_compare);
    return values[(state->count - 1) / 2];
}

static int utilization_bps(const State *state) {
    if (!state->has_plan) {
        return 0;
    }
    int width = state->last_end - state->last_start;
    if (width <= 0) {
        return 0;
    }
    return state->last_used * 10000 / width;
}

void command_stats(State *state, char tokens[MAX_TOKENS][TOKEN_MAX], int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR ARG\n");
        return;
    }
    int total = state->count;
    int pending = 0;
    for (int index = 0; index < state->count; index += 1) {
        if (is_pending(&state->tasks[index])) {
            pending += 1;
        }
    }
    int done = count_done(state);
    int scheduled = count_scheduled(state);
    int minutes = 0;
    for (int index = 0; index < state->count; index += 1) {
        minutes += state->tasks[index].duration;
    }
    int average = total > 0 ? minutes / total : 0;
    int median = median_duration(state);
    int utilization = utilization_bps(state);
    printf("STATS %d %d %d %d %d %d %d %d\n", total, pending, done,
           scheduled, minutes, average, median, utilization);
}
