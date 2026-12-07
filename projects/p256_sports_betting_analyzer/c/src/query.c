#include "app.h"

Match *find_match(State *state, const char *mid) {
    for (int index = 0; index < state->match_count; index += 1) {
        if (strcmp(state->matches[index].mid, mid) == 0) {
            return &state->matches[index];
        }
    }
    return NULL;
}

Bet *find_bet(State *state, const char *bid) {
    for (int index = 0; index < state->bet_count; index += 1) {
        if (strcmp(state->bets[index].bid, bid) == 0) {
            return &state->bets[index];
        }
    }
    return NULL;
}

Counts status_counts(const State *state) {
    Counts counts;
    counts.pending = 0;
    counts.won = 0;
    counts.lost = 0;
    for (int index = 0; index < state->bet_count; index += 1) {
        int status = state->bets[index].status;
        if (status == 0) {
            counts.pending += 1;
        } else if (status == 1) {
            counts.won += 1;
        } else {
            counts.lost += 1;
        }
    }
    return counts;
}

long long open_stake(const State *state) {
    long long total = 0;
    for (int index = 0; index < state->bet_count; index += 1) {
        if (state->bets[index].status == 0) {
            total += state->bets[index].stake;
        }
    }
    return total;
}

int settled_count(const State *state) {
    int total = 0;
    for (int index = 0; index < state->bet_count; index += 1) {
        if (state->bets[index].status != 0) {
            total += 1;
        }
    }
    return total;
}

bool is_settled(const Bet *bet) {
    return bet->status != 0;
}
