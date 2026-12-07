#include "common.h"

void met_out_init(Output *output) {
    output->count = 0;
}

void met_out_add(Output *output, const char *line) {
    if (output->count >= MAX_OUT_LINES) {
        return;
    }
    snprintf(output->lines[output->count], MAX_OUT_COL, "%s", line);
    output->count++;
}

void met_out_print(const Output *output) {
    int index = 0;
    for (index = 0; index < output->count; ++index) {
        printf("%s\n", output->lines[index]);
    }
}

int64_t met_median_points(const Registry *registry) {
    int64_t values[MAX_TEAMS];
    int count = registry->team_count;
    int index = 0;
    int position = 0;
    for (index = 0; index < count; ++index) {
        values[index] = registry->teams[index].points;
    }
    for (index = 1; index < count; ++index) {
        int64_t item = values[index];
        position = index;
        while (position > 0 && values[position - 1] > item) {
            values[position] = values[position - 1];
            position--;
        }
        values[position] = item;
    }
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

StatusCode met_league_report(const Registry *registry, Output *output) {
    const Team *ranked[MAX_TEAMS];
    int count = registry->team_count;
    int index = 0;
    int position = 0;
    int64_t total_rating = 0;
    int64_t avg_rating = 0;
    const char *leader = "NONE";
    int64_t max_points = 0;
    char line[MAX_OUT_COL];
    for (index = 0; index < count; ++index) {
        ranked[index] = &registry->teams[index];
        total_rating += registry->teams[index].rating;
    }
    for (index = 1; index < count; ++index) {
        const Team *item = ranked[index];
        position = index;
        while (position > 0 && dom_rank_less(item, ranked[position - 1])) {
            ranked[position] = ranked[position - 1];
            position--;
        }
        ranked[position] = item;
    }
    avg_rating = count == 0 ? 0 : total_rating / count;
    if (count > 0) {
        leader = ranked[0]->team_id;
        max_points = ranked[0]->points;
    }
    snprintf(line, sizeof(line),
             "REPORT teams=%d contracts=%" PRId64 " matches=%" PRId64
             " goals=%" PRId64 " avg_rating=%" PRId64
             " median_points=%" PRId64 " leader=%s max_points=%" PRId64,
             count, reg_contract_count(registry), registry->matches,
             registry->goals, avg_rating, met_median_points(registry), leader,
             max_points);
    met_out_add(output, line);
    return ST_OK;
}

StatusCode met_team_report(const Registry *registry, const char *team_id,
                           Output *output) {
    const Team *team = reg_find_team_const(registry, team_id);
    Contract contracts[MAX_PLAYERS_PER_TEAM];
    int contract_count = 0;
    int index = 0;
    char line[MAX_OUT_COL];
    if (team == NULL) {
        return ST_NOT_FOUND;
    }
    snprintf(line, sizeof(line),
             "TEAM id=%s name=%s budget=%" PRId64 " rating=%" PRId64
             " played=%" PRId64 " wins=%" PRId64 " draws=%" PRId64
             " losses=%" PRId64 " gf=%" PRId64 " ga=%" PRId64
             " gd=%" PRId64 " points=%" PRId64 " pos=%" PRId64
             " players=%" PRId64 " payroll=%" PRId64,
             team->team_id, team->name, team->budget, team->rating,
             team->played, team->wins, team->draws, team->losses,
             team->goals_for, team->goals_against, dom_goal_diff(team),
             team->points, srch_team_position(registry, team_id),
             team->players, team->payroll);
    met_out_add(output, line);
    contract_count = reg_team_contracts(registry, team_id, contracts,
                                         MAX_PLAYERS_PER_TEAM);
    for (index = 0; index < contract_count; ++index) {
        snprintf(line, sizeof(line), "PLAYER name=%s salary=%" PRId64
                 " impact=%" PRId64, contracts[index].player_id,
                 contracts[index].salary, contracts[index].impact);
        met_out_add(output, line);
    }
    return ST_OK;
}
