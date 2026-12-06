#include "app.h"

static int compare_rank_rows(const void *left_ptr, const void *right_ptr) {
    const RankRow *left = (const RankRow *)left_ptr;
    const RankRow *right = (const RankRow *)right_ptr;
    if (left->points != right->points) {
        return left->points > right->points ? -1 : 1;
    }
    if (left->team->wins != right->team->wins) {
        return left->team->wins > right->team->wins ? -1 : 1;
    }
    if (left->power != right->power) {
        return left->power > right->power ? -1 : 1;
    }
    return strcmp(left->team->id, right->team->id);
}

int ranking_rows(State *state, const char *sport, int limit, RankRow *rows) {
    RankRow candidates[MAX_TEAMS];
    int count = 0;
    for (int index = 0; index < state->team_count; index += 1) {
        Team *team = &state->teams[index];
        if (strcmp(sport, "ALL") != 0 &&
            strcmp(team->sport, sport) != 0) {
            continue;
        }
        candidates[count].position = 0;
        candidates[count].team = team;
        candidates[count].points = team_points(team);
        candidates[count].power = team_power(state, team);
        count += 1;
    }
    qsort(candidates, (size_t)count, sizeof(RankRow), compare_rank_rows);
    int selected = 0;
    while (selected < count && selected < limit) {
        rows[selected] = candidates[selected];
        rows[selected].position = selected + 1;
        selected += 1;
    }
    return selected;
}
