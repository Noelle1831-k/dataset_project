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

int median_skill(const State *state) {
    if (state->roster_count == 0) {
        return 0;
    }
    int values[CAPACITY];
    for (int index = 0; index < state->roster_count; index += 1) {
        values[index] = state->roster[index].skill;
    }
    qsort(values, (size_t)state->roster_count, sizeof(int), int_compare);
    int mid = state->roster_count / 2;
    if (state->roster_count % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

int peak_skill(const State *state) {
    if (state->roster_count == 0) {
        return 0;
    }
    int best = state->roster[0].skill;
    for (int index = 1; index < state->roster_count; index += 1) {
        if (state->roster[index].skill > best) {
            best = state->roster[index].skill;
        }
    }
    return best;
}

void stats_line(const State *state, char *out, int cap) {
    int mean = 0;
    if (state->roster_count > 0) {
        mean = total_skill(state) / state->roster_count;
    }
    int wins = 0;
    int draws = 0;
    int losses = 0;
    int points = 0;
    for (int index = 0; index < state->match_count; index += 1) {
        const char *result = state->matches[index].result;
        if (strcmp(result, "WIN") == 0) {
            wins += 1;
        } else if (strcmp(result, "DRAW") == 0) {
            draws += 1;
        } else {
            losses += 1;
        }
        points += state->matches[index].points;
    }
    out_append(out, cap,
               "STATS budget=%d tick=%d roster=%d wins=%d draws=%d losses=%d "
               "points=%d mean_skill=%d median_skill=%d top_skill=%d spent=%d",
               state->budget, state->tick, state->roster_count, wins, draws,
               losses, points, mean, median_skill(state), peak_skill(state),
               total_spent(state));
}
