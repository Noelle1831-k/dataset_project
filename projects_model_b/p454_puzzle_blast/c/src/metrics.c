#include "common.h"

static int met_compare_i64(const void *left, const void *right) {
    i64 a = *(const i64 *)left;
    i64 b = *(const i64 *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

i64 met_mean(const i64 *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    i64 total = 0;
    for (size_t index = 0; index < count; index += 1) {
        total += values[index];
    }
    return total / (i64)count;
}

i64 met_median(const i64 *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    i64 *copy = (i64 *)malloc(sizeof(i64) * count);
    if (copy == NULL) {
        return 0;
    }
    memcpy(copy, values, sizeof(i64) * count);
    qsort(copy, count, sizeof(i64), met_compare_i64);
    i64 result;
    if (count % 2 == 1) {
        result = copy[count / 2];
    } else {
        result = (copy[count / 2 - 1] + copy[count / 2]) / 2;
    }
    free(copy);
    return result;
}

void met_leading_color(const GameState *state, int *color, i64 *cleared) {
    int best_color = 1;
    i64 best_cleared = state->cleared[1];
    for (int current = 2; current <= state->colors; current += 1) {
        if (state->cleared[current] > best_cleared) {
            best_color = current;
            best_cleared = state->cleared[current];
        }
    }
    *color = best_color;
    *cleared = best_cleared;
}

void met_report(const GameState *state, char *out, size_t cap) {
    i64 best = 0;
    for (size_t index = 0; index < state->gains_len; index += 1) {
        if (state->gains[index] > best) {
            best = state->gains[index];
        }
    }
    int top_color = 1;
    i64 top_cleared = 0;
    met_leading_color(state, &top_color, &top_cleared);
    snprintf(out, cap,
             "REPORT score=%lld moves=%d level=%lld total=%lld max_cascade=%d "
             "avg=%lld median=%lld best=%lld top_color=%d top_cleared=%lld",
             state->score, state->moves, dom_level(state->score),
             state->total_cleared, state->max_cascade,
             met_mean(state->gains, state->gains_len),
             met_median(state->gains, state->gains_len),
             best, top_color, top_cleared);
}
