#include "app.h"

long long total_payroll(State *state, const Team *team) {
    long long total = 0;
    for (int index = 0; index < state->player_count; index += 1) {
        Player *player = &state->players[index];
        if (player->active && strcmp(player->team_id, team->id) == 0) {
            total += player->salary;
        }
    }
    return total;
}

int average_rating(const int *values, int count) {
    if (count == 0) {
        return 0;
    }
    int total = 0;
    for (int index = 0; index < count; index += 1) {
        total += values[index];
    }
    return total / count;
}

int median_rating(const int *values, int count) {
    if (count == 0) {
        return 0;
    }
    int ordered[MAX_ROSTER];
    for (int index = 0; index < count; index += 1) {
        ordered[index] = values[index];
    }
    for (int index = 1; index < count; index += 1) {
        int current = ordered[index];
        int scan = index - 1;
        while (scan >= 0 && ordered[scan] > current) {
            ordered[scan + 1] = ordered[scan];
            scan -= 1;
        }
        ordered[scan + 1] = current;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

int maximum_rating(const int *values, int count) {
    int best = 0;
    for (int index = 0; index < count; index += 1) {
        if (values[index] > best) {
            best = values[index];
        }
    }
    return best;
}

int win_percent_bp(const Team *team) {
    int matches = team->wins + team->draws + team->losses;
    if (matches == 0) {
        return 0;
    }
    return team->wins * 10000 / matches;
}

TeamStats team_stats(State *state, const Team *team) {
    int ratings[MAX_ROSTER];
    int count = 0;
    for (int index = 0; index < state->player_count; index += 1) {
        Player *player = &state->players[index];
        if (player->active && strcmp(player->team_id, team->id) == 0) {
            if (count < MAX_ROSTER) {
                ratings[count] = player->rating;
                count += 1;
            }
        }
    }
    TeamStats stats;
    memset(&stats, 0, sizeof(stats));
    stats.players = count;
    stats.payroll = total_payroll(state, team);
    stats.average = average_rating(ratings, count);
    stats.median = median_rating(ratings, count);
    stats.maximum = maximum_rating(ratings, count);
    stats.goals_for = team->gf;
    stats.goals_against = team->ga;
    stats.win_bp = win_percent_bp(team);
    stats.power = team_power(state, team);
    stats.points = team_points(team);
    return stats;
}
