#include "app.h"

static int int_cmp(const void *left, const void *right) {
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

static int median_of(int *values, int count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int), int_cmp);
    int mid = count / 2;
    if (count % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

static int best_cell(const GameState *state) {
    int best = 0;
    for (int index = 0; index < state->n; ++index) {
        if (state->cells[index] > best) {
            best = state->cells[index];
        }
    }
    return best;
}

void cmd_stats(GameState *state, char tokens[][TOKEN_LEN], int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!is_ready(state)) {
        printf("ERR NOBOARD\n");
        return;
    }
    int players = player_count(state);
    int *scores = NULL;
    if (players > 0) {
        scores = (int *)malloc(sizeof(int) * (size_t)players);
        if (scores == NULL) {
            printf("ERR RANGE\n");
            return;
        }
    }
    int total = 0;
    int high = 0;
    int low = 0;
    for (int index = 0; index < players; ++index) {
        int value = state->players[index].score;
        scores[index] = value;
        total += value;
        if (index == 0) {
            high = value;
            low = value;
        } else if (value < low) {
            low = value;
        } else if (value > high) {
            high = value;
        }
    }
    int mean = players > 0 ? total / players : 0;
    int median = median_of(scores, players);
    printf("STATS %d %d %d %d %d %d %d %d %d %d\n", state->n, players, state->tick,
           total, mean, median, high, low, state->consumed, best_cell(state));
    if (scores != NULL) {
        free(scores);
    }
}
