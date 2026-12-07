#include "app.h"

int integer_average(int total, int count) {
    if (count == 0) {
        return 0;
    }
    if (total >= 0) {
        return total / count;
    }
    return -((-total) / count);
}

Stats compute_stats(const GameState *state) {
    Stats stats;
    Player ordered[MAX_PLAYERS];
    int scores[MAX_PLAYERS];
    int i;
    int j;
    int total = 0;
    int energy = 0;
    int completed = 0;
    for (i = 0; i < state->count; i += 1) {
        ordered[i] = state->players[i];
        scores[i] = state->players[i].score;
        total += scores[i];
        energy += state->players[i].energy;
        if (scores[i] >= state->target) {
            completed += 1;
        }
    }
    sort_players(ordered, state->count);
    for (i = 1; i < state->count; i += 1) {
        int current = scores[i];
        j = i - 1;
        while (j >= 0 && scores[j] > current) {
            scores[j + 1] = scores[j];
            j -= 1;
        }
        scores[j + 1] = current;
    }
    stats.count = state->count;
    stats.target = state->target;
    stats.leader = state->count > 0 ? ordered[0].pid : 0;
    stats.best = state->count > 0 ? ordered[0].score : 0;
    stats.sum = total;
    stats.avg = integer_average(total, state->count);
    stats.median = state->count > 0 ? scores[(state->count - 1) / 2] : 0;
    stats.energy = energy;
    stats.completed = completed;
    return stats;
}

void format_stats(const Stats *stats, char *buffer, size_t size) {
    snprintf(buffer, size, "STATS %d %d %d %d %d %d %d %d %d", stats->count,
             stats->target, stats->leader, stats->best, stats->sum, stats->avg,
             stats->median, stats->energy, stats->completed);
}
