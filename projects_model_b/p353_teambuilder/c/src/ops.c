#include "common.h"

static const char *const OPS_TEAM_KEYS[] = {"team", "name", "budget"};
static const char *const OPS_RECRUIT_KEYS[] = {
    "team", "athlete", "role", "skill", "stamina", "salary"
};
static const char *const OPS_TRAIN_KEYS[] = {"team", "athlete", "drill"};
static const char *const OPS_MATCH_KEYS[] = {"home", "away"};
static const char *const OPS_ROLLBACK_KEYS[] = {"steps"};
static const char *const OPS_ROLES[] = {"guard", "wing", "post"};
static const char *const OPS_DRILLS[] = {"offense", "defense", "condition"};

StatusCode ops_register(Registry *registry, Journal *journal,
                        const CommandLine *command) {
    StatusCode status = lex_ensure_keys(command, OPS_TEAM_KEYS, 3);
    const char *team_id = NULL;
    const char *name = NULL;
    int64_t budget = 0;
    if (status == ST_OK) {
        status = lex_decode_ident(command, "team", true, NULL, &team_id);
    }
    if (status == ST_OK) {
        status = lex_decode_ident(command, "name", true, NULL, &name);
    }
    if (status == ST_OK) {
        status = lex_decode_int(command, "budget", true, 0, 0, 1000000, &budget);
    }
    if (status != ST_OK) {
        return status;
    }
    if (reg_team(registry, team_id) != NULL) {
        return ST_CONFLICT;
    }
    jrn_record(journal, registry);
    Team team = dom_make_team(team_id, name, budget);
    status = reg_add_team(registry, &team);
    if (status != ST_OK) {
        return status;
    }
    printf("OK REGISTERED team=%s name=%s budget=%" PRId64 "\n",
           team_id, name, budget);
    return ST_OK;
}

StatusCode ops_recruit(Registry *registry, Journal *journal,
                       const CommandLine *command) {
    StatusCode status = lex_ensure_keys(command, OPS_RECRUIT_KEYS, 6);
    const char *team_id = NULL;
    const char *athlete_id = NULL;
    const char *role = NULL;
    int64_t skill = 0;
    int64_t stamina = 0;
    int64_t salary = 0;
    if (status == ST_OK) {
        status = lex_decode_ident(command, "team", true, NULL, &team_id);
    }
    if (status == ST_OK) {
        status = lex_decode_ident(command, "athlete", true, NULL, &athlete_id);
    }
    if (status == ST_OK) {
        status = lex_decode_choice(command, "role", OPS_ROLES, 3, true, NULL, &role);
    }
    if (status == ST_OK) {
        status = lex_decode_int(command, "skill", true, 0, 0, 100, &skill);
    }
    if (status == ST_OK) {
        status = lex_decode_int(command, "stamina", true, 0, 0, 100, &stamina);
    }
    if (status == ST_OK) {
        status = lex_decode_int(command, "salary", true, 0, 0, 100000, &salary);
    }
    if (status != ST_OK) {
        return status;
    }
    Team *team = reg_team(registry, team_id);
    if (team == NULL) {
        return ST_NOT_FOUND;
    }
    if (reg_athlete(registry, athlete_id) != NULL) {
        return ST_CONFLICT;
    }
    if (team->budget < salary) {
        return ST_BUDGET;
    }
    jrn_record(journal, registry);
    team->budget -= salary;
    Athlete athlete = dom_make_athlete(athlete_id, team_id, role,
                                       skill, stamina, salary);
    status = reg_add_athlete(registry, &athlete);
    if (status != ST_OK) {
        return status;
    }
    printf("OK RECRUITED athlete=%s team=%s role=%s skill=%" PRId64
           " stamina=%" PRId64 " salary=%" PRId64 "\n",
           athlete_id, team_id, role, skill, stamina, salary);
    return ST_OK;
}

StatusCode ops_train(Registry *registry, Journal *journal,
                     const CommandLine *command) {
    StatusCode status = lex_ensure_keys(command, OPS_TRAIN_KEYS, 3);
    const char *team_id = NULL;
    const char *athlete_id = NULL;
    const char *drill = NULL;
    if (status == ST_OK) {
        status = lex_decode_ident(command, "team", true, NULL, &team_id);
    }
    if (status == ST_OK) {
        status = lex_decode_ident(command, "athlete", true, NULL, &athlete_id);
    }
    if (status == ST_OK) {
        status = lex_decode_choice(command, "drill", OPS_DRILLS, 3, true, NULL, &drill);
    }
    if (status != ST_OK) {
        return status;
    }
    Team *team = reg_team(registry, team_id);
    Athlete *athlete = reg_athlete(registry, athlete_id);
    if (team == NULL || athlete == NULL || strcmp(athlete->team, team_id) != 0) {
        return ST_NOT_FOUND;
    }
    if (team->budget < TB_TRAIN_COST) {
        return ST_BUDGET;
    }
    jrn_record(journal, registry);
    dom_apply_drill(athlete, drill);
    team->budget -= TB_TRAIN_COST;
    printf("OK TRAINED athlete=%s skill=%" PRId64 " stamina=%" PRId64
           " budget=%" PRId64 "\n",
           athlete_id, athlete->skill, athlete->stamina, team->budget);
    return ST_OK;
}

static const char *ops_choose_winner(const char *home_id, const char *away_id,
                                     int64_t home_score, int64_t away_score,
                                     const Athlete *home_roster, int home_count,
                                     const Athlete *away_roster, int away_count) {
    if (home_score != away_score) {
        return home_score > away_score ? home_id : away_id;
    }
    int64_t home_stamina = dom_total_stamina(home_roster, home_count);
    int64_t away_stamina = dom_total_stamina(away_roster, away_count);
    if (home_stamina != away_stamina) {
        return home_stamina > away_stamina ? home_id : away_id;
    }
    int64_t home_skill = dom_total_skill(home_roster, home_count);
    int64_t away_skill = dom_total_skill(away_roster, away_count);
    if (home_skill != away_skill) {
        return home_skill > away_skill ? home_id : away_id;
    }
    return strcmp(home_id, away_id) <= 0 ? home_id : away_id;
}

StatusCode ops_match(Registry *registry, Journal *journal,
                     const CommandLine *command) {
    StatusCode status = lex_ensure_keys(command, OPS_MATCH_KEYS, 2);
    const char *home_id = NULL;
    const char *away_id = NULL;
    if (status == ST_OK) {
        status = lex_decode_ident(command, "home", true, NULL, &home_id);
    }
    if (status == ST_OK) {
        status = lex_decode_ident(command, "away", true, NULL, &away_id);
    }
    if (status != ST_OK) {
        return status;
    }
    if (strcmp(home_id, away_id) == 0) {
        return ST_BAD_ARG;
    }
    Team *home = reg_team(registry, home_id);
    Team *away = reg_team(registry, away_id);
    if (home == NULL || away == NULL) {
        return ST_NOT_FOUND;
    }
    Athlete home_roster[TB_MAX_ROSTER];
    Athlete away_roster[TB_MAX_ROSTER];
    int home_count = reg_roster(registry, home, home_roster, TB_MAX_ROSTER);
    int away_count = reg_roster(registry, away, away_roster, TB_MAX_ROSTER);
    if (home_count < 3 || away_count < 3) {
        return ST_EMPTY;
    }
    jrn_record(journal, registry);
    int64_t home_power = dom_team_power(home, home_roster, home_count);
    int64_t away_power = dom_team_power(away, away_roster, away_count);
    int64_t home_score = 5 + home_power / 10;
    int64_t away_score = away_power / 10;
    const char *winner = ops_choose_winner(home_id, away_id, home_score, away_score,
                                           home_roster, home_count,
                                           away_roster, away_count);
    if (strcmp(winner, home_id) == 0) {
        home->wins += 1;
        away->losses += 1;
    } else {
        away->wins += 1;
        home->losses += 1;
    }
    printf("OK MATCH home=%s away=%s score=%" PRId64 "-%" PRId64
           " winner=%s power_home=%" PRId64 " power_away=%" PRId64 "\n",
           home_id, away_id, home_score, away_score, winner, home_power, away_power);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal,
                        const CommandLine *command) {
    StatusCode status = lex_ensure_keys(command, OPS_ROLLBACK_KEYS, 1);
    int64_t steps = 0;
    if (status == ST_OK) {
        status = lex_decode_int(command, "steps", true, 0, 1, 1000, &steps);
    }
    if (status != ST_OK) {
        return status;
    }
    if (jrn_size(journal) == 0) {
        return ST_EMPTY;
    }
    int restored = jrn_rollback(journal, registry, steps);
    printf("OK ROLLBACK steps=%" PRId64 " restored=%d history=%d\n",
           steps, restored, jrn_size(journal));
    return ST_OK;
}
