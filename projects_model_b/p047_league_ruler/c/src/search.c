#include "common.h"

static int srch_rank_rows(const Registry *registry, const Team **rows) {
    int count = registry->team_count;
    int index = 0;
    int position = 0;
    for (index = 0; index < count; ++index) {
        rows[index] = &registry->teams[index];
    }
    for (index = 1; index < count; ++index) {
        const Team *item = rows[index];
        position = index;
        while (position > 0 && dom_rank_less(item, rows[position - 1])) {
            rows[position] = rows[position - 1];
            position--;
        }
        rows[position] = item;
    }
    return count;
}

StatusCode srch_filter(const Registry *registry, int64_t min_points,
                       int64_t max_budget, Output *output) {
    const Team *ranked[MAX_TEAMS];
    const Team *selected[MAX_TEAMS];
    int count = srch_rank_rows(registry, ranked);
    int selected_count = 0;
    int index = 0;
    char line[MAX_OUT_COL];
    for (index = 0; index < count; ++index) {
        if (ranked[index]->points >= min_points &&
            ranked[index]->budget <= max_budget) {
            selected[selected_count++] = ranked[index];
        }
    }
    snprintf(line, sizeof(line), "FILTER count=%d", selected_count);
    met_out_add(output, line);
    for (index = 0; index < selected_count; ++index) {
        const Team *team = selected[index];
        snprintf(line, sizeof(line), "TEAM id=%s points=%" PRId64
                 " gd=%" PRId64 " budget=%" PRId64, team->team_id, team->points,
                 dom_goal_diff(team), team->budget);
        met_out_add(output, line);
    }
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *registry, int limit,
                            Output *output) {
    const Team *ranked[MAX_TEAMS];
    int count = srch_rank_rows(registry, ranked);
    int shown = limit < count ? limit : count;
    int index = 0;
    char line[MAX_OUT_COL];
    snprintf(line, sizeof(line), "LEADERBOARD count=%d", shown);
    met_out_add(output, line);
    for (index = 0; index < shown; ++index) {
        snprintf(line, sizeof(line), "RANK pos=%d id=%s points=%" PRId64
                 " gd=%" PRId64, index + 1, ranked[index]->team_id,
                 ranked[index]->points, dom_goal_diff(ranked[index]));
        met_out_add(output, line);
    }
    return ST_OK;
}

int64_t srch_team_position(const Registry *registry, const char *team_id) {
    const Team *ranked[MAX_TEAMS];
    int count = srch_rank_rows(registry, ranked);
    int index = 0;
    for (index = 0; index < count; ++index) {
        if (strcmp(ranked[index]->team_id, team_id) == 0) {
            return (int64_t)index + 1;
        }
    }
    return 0;
}
