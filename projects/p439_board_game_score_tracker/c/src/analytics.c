#include "app.h"

int analytics_trunc_div(int numerator, int denominator)
{
    int magnitude = 0;
    if (denominator == 0) {
        return 0;
    }
    magnitude = abs(numerator) / denominator;
    if (numerator < 0) {
        return -magnitude;
    }
    return magnitude;
}

int analytics_lower_median(const int *values, int count)
{
    int copy[MAX_PLAYERS];
    int index = 0;
    int position = 0;
    if (count == 0) {
        return 0;
    }
    while (index < count) {
        copy[index] = values[index];
        index += 1;
    }
    index = 1;
    while (index < count) {
        int key = copy[index];
        position = index - 1;
        while (position >= 0 && copy[position] > key) {
            copy[position + 1] = copy[position];
            position -= 1;
        }
        copy[position + 1] = key;
        index += 1;
    }
    return copy[(count - 1) / 2];
}

void analytics_stats(const State *state, char *out, size_t cap)
{
    int totals[MAX_PLAYERS];
    int index = 0;
    int total = 0;
    int mean = 0;
    int median = 0;
    int high = 0;
    int lead = 0;
    const char *rule = "OFF";
    int threshold = 0;
    int bonus = 0;
    while (index < state->player_count) {
        totals[index] = state->players[index].total;
        index += 1;
    }
    total = store_total_score(state);
    mean = analytics_trunc_div(total, state->turn);
    median = analytics_lower_median(totals, state->player_count);
    high = totals[0];
    index = 1;
    while (index < state->player_count) {
        if (totals[index] > high) {
            high = totals[index];
        }
        index += 1;
    }
    lead = ranking_leader(state);
    if (state->rule_enabled) {
        rule = "ON";
        threshold = state->threshold;
        bonus = state->bonus;
    }
    snprintf(out, cap,
             "OK STATS players=%d turns=%d total=%d mean=%d median=%d "
             "high=%d leader=%s rule=%s threshold=%d bonus=%d",
             state->player_count, state->turn, total, mean, median, high,
             state->players[lead].name, rule, threshold, bonus);
}
