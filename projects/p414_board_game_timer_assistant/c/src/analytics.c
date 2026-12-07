#include "app.h"

long long median_remaining(const GameState *state) {
    long long values[MAX_PLAYERS];
    int count = state->count;
    for (int index = 0; index < count; index += 1) {
        values[index] = state->players[index].remaining;
    }
    for (int index = 1; index < count; index += 1) {
        long long value = values[index];
        int position = index - 1;
        while (position >= 0 && values[position] > value) {
            values[position + 1] = values[position];
            position -= 1;
        }
        values[position + 1] = value;
    }
    if (count == 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

void cmd_stats(const GameState *state, char *out, size_t cap) {
    long long total_remaining = 0;
    long long total_used = 0;
    long long low_count = 0;
    long long maximum = 0;
    long long minimum = 0;
    for (int index = 0; index < state->count; index += 1) {
        const Player *player = &state->players[index];
        total_remaining += player->remaining;
        total_used += player->used;
        if (player->remaining <= state->alert_ms) {
            low_count += 1;
        }
        if (index == 0 || player->remaining > maximum) {
            maximum = player->remaining;
        }
        if (index == 0 || player->remaining < minimum) {
            minimum = player->remaining;
        }
    }
    long long mean_remaining = total_remaining / state->count;
    int leader = best_player(state);
    snprintf(out, cap, "STATS %lld %lld %lld %lld %lld %lld %lld %d", total_remaining, total_used,
             mean_remaining, median_remaining(state), maximum, minimum, low_count, leader);
}
