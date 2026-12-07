#include "app.h"

long long trunc_div(long long numerator, long long denominator) {
    if (denominator == 0) {
        return 0;
    }
    if (numerator >= 0) {
        return numerator / denominator;
    }
    return -((-numerator) / denominator);
}

void summarize(const State *state, char *output, size_t capacity) {
    Counts counts = status_counts(state);
    int settled = counts.won + counts.lost;
    long long turnover = 0;
    long long profit = 0;
    long long max_win = 0;
    for (int index = 0; index < state->bet_count; index += 1) {
        const Bet *bet = &state->bets[index];
        if (!is_settled(bet)) {
            continue;
        }
        turnover += bet->stake;
        profit += bet->payout - bet->stake;
        if (bet->payout > max_win) {
            max_win = bet->payout;
        }
    }
    long long open = open_stake(state);
    long long avg_stake = settled > 0 ? turnover / settled : 0;
    long long roi = turnover > 0 ? trunc_div(profit * 10000, turnover) : 0;
    long long win_rate = settled > 0 ? (long long)counts.won * 10000LL / settled : 0;
    snprintf(output, capacity, "STATS %lld %d %d %d %d %d %lld %lld %lld %lld %lld %lld %lld",
             state->bankroll, state->bet_count, counts.pending, settled, counts.won,
             counts.lost, turnover, profit, roi, win_rate, avg_stake, open, max_win);
}
