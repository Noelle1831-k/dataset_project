#include "common.h"

StatusCode ops_register(Registry *registry, const Params *params, Output *output) {
    const char *required[] = {"id", "name", "budget", "rating"};
    char team_id[9];
    char name[13];
    char line[MAX_OUT_COL];
    int64_t budget = 0;
    int64_t rating = 0;
    StatusCode status = ST_OK;
    Team team;
    status = lex_ensure_keys(params, required, 4, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    status = lex_ident(params, "id", 8, team_id);
    if (status != ST_OK) {
        return status;
    }
    status = lex_ident(params, "name", 12, name);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(params, "budget", MIN_BUDGET, MAX_BUDGET, &budget);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(params, "rating", 0, MAX_RATING, &rating);
    if (status != ST_OK) {
        return status;
    }
    memset(&team, 0, sizeof(team));
    snprintf(team.team_id, sizeof(team.team_id), "%s", team_id);
    snprintf(team.name, sizeof(team.name), "%s", name);
    team.budget = budget;
    team.rating = rating;
    status = reg_add_team(registry, &team);
    if (status != ST_OK) {
        return status;
    }
    snprintf(line, sizeof(line), "OK TEAM id=%s name=%s budget=%" PRId64
             " rating=%" PRId64, team_id, name, budget, rating);
    met_out_add(output, line);
    return ST_OK;
}

StatusCode ops_contract(Registry *registry, const Params *params, Output *output) {
    const char *required[] = {"team", "player", "salary", "impact"};
    char team_id[9];
    char player_id[9];
    char line[MAX_OUT_COL];
    int64_t salary = 0;
    int64_t impact = 0;
    StatusCode status = ST_OK;
    Team *team = NULL;
    Contract contract;
    status = lex_ensure_keys(params, required, 4, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    status = lex_ident(params, "team", 8, team_id);
    if (status != ST_OK) {
        return status;
    }
    status = lex_ident(params, "player", 8, player_id);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(params, "salary", 0, 100000, &salary);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(params, "impact", 0, 100, &impact);
    if (status != ST_OK) {
        return status;
    }
    team = reg_find_team(registry, team_id);
    if (team == NULL) {
        return ST_NOT_FOUND;
    }
    if (reg_has_contract(registry, player_id)) {
        return ST_DUPLICATE;
    }
    if (team->players >= MAX_PLAYERS_PER_TEAM) {
        return ST_POLICY;
    }
    if (salary > team->budget) {
        return ST_POLICY;
    }
    memset(&contract, 0, sizeof(contract));
    snprintf(contract.player_id, sizeof(contract.player_id), "%s", player_id);
    snprintf(contract.team_id, sizeof(contract.team_id), "%s", team_id);
    contract.salary = salary;
    contract.impact = impact;
    status = reg_add_contract(registry, &contract);
    if (status != ST_OK) {
        return status;
    }
    snprintf(line, sizeof(line),
             "OK CONTRACT team=%s player=%s salary=%" PRId64 " impact=%" PRId64
             " budget=%" PRId64 " rating=%" PRId64,
             team_id, player_id, salary, impact, team->budget, team->rating);
    met_out_add(output, line);
    return ST_OK;
}

StatusCode ops_play(Registry *registry, const Params *params, Output *output) {
    const char *required[] = {"home", "away", "hg", "ag"};
    char home_id[9];
    char away_id[9];
    char line[MAX_OUT_COL];
    int64_t home_goals = 0;
    int64_t away_goals = 0;
    int64_t home_income = 0;
    int64_t away_income = 0;
    StatusCode status = ST_OK;
    Team *home = NULL;
    Team *away = NULL;
    const char *result = NULL;
    status = lex_ensure_keys(params, required, 4, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    status = lex_ident(params, "home", 8, home_id);
    if (status != ST_OK) {
        return status;
    }
    status = lex_ident(params, "away", 8, away_id);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(params, "hg", 0, MAX_GOALS, &home_goals);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(params, "ag", 0, MAX_GOALS, &away_goals);
    if (status != ST_OK) {
        return status;
    }
    if (strcmp(home_id, away_id) == 0) {
        return ST_POLICY;
    }
    home = reg_find_team(registry, home_id);
    away = reg_find_team(registry, away_id);
    if (home == NULL || away == NULL) {
        return ST_NOT_FOUND;
    }
    if (registry->matches >= MAX_MATCHES) {
        return ST_POLICY;
    }
    result = dom_outcome(home_goals, away_goals);
    dom_match_income(home_goals, away_goals, result, &home_income, &away_income);
    dom_record_score(home, home_goals, away_goals);
    dom_record_score(away, away_goals, home_goals);
    home->budget += home_income;
    away->budget += away_income;
    reg_record_match(registry, home_goals + away_goals);
    snprintf(line, sizeof(line),
             "OK MATCH home=%s away=%s hg=%" PRId64 " ag=%" PRId64
             " result=%s budget_home=%" PRId64 " budget_away=%" PRId64,
             home_id, away_id, home_goals, away_goals, result, home->budget,
             away->budget);
    met_out_add(output, line);
    return ST_OK;
}
