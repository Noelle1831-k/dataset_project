#include "app.h"

static int int_compare(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int median_of(int *values, int size) {
    if (size == 0) {
        return 0;
    }
    qsort((void *)values, (size_t)size, sizeof(int), int_compare);
    int mid = size / 2;
    if (size % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

static int max_of(const int *values, int size) {
    if (size == 0) {
        return 0;
    }
    int best = values[0];
    int i = 1;
    while (i < size) {
        if (values[i] > best) {
            best = values[i];
        }
        i += 1;
    }
    return best;
}

void analytics_stats(const State *state, Out *out) {
    int kills = 0;
    int misses = 0;
    int score = 0;
    int i = 0;
    while (i < state->sniper_count) {
        kills += state->snipers[i].kills;
        misses += state->snipers[i].misses;
        score += state->snipers[i].score;
        i += 1;
    }
    int shots = kills + misses;
    int accuracy = 0;
    if (shots > 0) {
        accuracy = kills * 10000 / shots;
    }
    int values[MAX_TARGETS];
    int size = 0;
    i = 0;
    while (i < state->target_count) {
        if (strcmp(state->targets[i].state, "ELIMINATED") == 0) {
            values[size] = state->targets[i].value;
            size += 1;
        }
        i += 1;
    }
    int value_sum = 0;
    i = 0;
    while (i < size) {
        value_sum += values[i];
        i += 1;
    }
    int mean = 0;
    if (size > 0) {
        mean = value_sum / size;
    }
    int median = median_of(values, size);
    int best = max_of(values, size);
    char line[OUT_LINE];
    snprintf(line, sizeof(line), "STATS shots %d kills %d misses %d accuracy %d",
             shots, kills, misses, accuracy);
    out_add(out, line);
    snprintf(line, sizeof(line), "STATS score %d value %d", score, value_sum);
    out_add(out, line);
    snprintf(line, sizeof(line), "STATS mean %d median %d best %d", mean, median, best);
    out_add(out, line);
    snprintf(line, sizeof(line), "STATS alert %d status %s top %s",
             state->alert, state->status, ranking_leader(state));
    out_add(out, line);
}
