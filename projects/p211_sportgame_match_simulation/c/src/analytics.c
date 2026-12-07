#include "app.h"

int mean_of(const int *values, int count) {
    if (count == 0) {
        return 0;
    }
    int total = 0;
    for (int index = 0; index < count; index += 1) {
        total += values[index];
    }
    return total / count;
}

int lower_median(const int *values, int count) {
    if (count == 0) {
        return 0;
    }
    int scratch[MAX_PLAYERS];
    for (int index = 0; index < count; index += 1) {
        scratch[index] = values[index];
    }
    int position = 1;
    while (position < count) {
        int held = scratch[position];
        int scan = position - 1;
        while (scan >= 0 && scratch[scan] > held) {
            scratch[scan + 1] = scratch[scan];
            scan -= 1;
        }
        scratch[scan + 1] = held;
        position += 1;
    }
    return scratch[(count - 1) / 2];
}

int margin_of(const MatchState *state) {
    int diff = state->home_score - state->away_score;
    if (diff < 0) {
        return -diff;
    }
    return diff;
}

const char *leader_of(const MatchState *state) {
    if (state->home_score > state->away_score) {
        return "HOME";
    }
    if (state->away_score > state->home_score) {
        return "AWAY";
    }
    return "TIE";
}

const char *best_scorer(MatchState *state) {
    int order[MAX_PLAYERS];
    int count = 0;
    build_rank_order(state, order, &count);
    if (count == 0) {
        return "NONE";
    }
    return state->players[order[0]].name;
}

void stats_command(MatchState *state, const Tokens *args) {
    if (!state->ready) {
        printf("ERR NOINIT\n");
        return;
    }
    if (args->count != 0) {
        printf("ERR ARGS\n");
        return;
    }
    int values[MAX_PLAYERS];
    for (int index = 0; index < state->player_count; index += 1) {
        values[index] = state->players[index].points;
    }
    int total = state->home_score + state->away_score;
    printf("STATS ticks=%d home=%d away=%d margin=%d leader=%s total=%d mean=%d median=%d best=%s\n",
           state->tick, state->home_score, state->away_score, margin_of(state),
           leader_of(state), total, mean_of(values, state->player_count),
           lower_median(values, state->player_count), best_scorer(state));
}
