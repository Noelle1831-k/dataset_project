#ifndef LEAGUE_COMMON_H
#define LEAGUE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TEAMS 24
#define MAX_PLAYERS_PER_TEAM 8
#define MAX_PLAYERS 192
#define MAX_RATING 1000
#define MAX_GOALS 30
#define MAX_MATCHES 800
#define MAX_STEPS 500
#define MIN_BUDGET 1000
#define MAX_BUDGET 1000000
#define WIN_POINTS 3
#define DRAW_POINTS 1
#define MAX_ARGS 9
#define KEY_LEN 16
#define VALUE_LEN 128
#define MAX_OUT_LINES 32
#define MAX_OUT_COL 512

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_BOUNDS,
    ST_DUPLICATE,
    ST_POLICY,
    ST_ROLLBACK
} StatusCode;

typedef struct {
    char key[KEY_LEN];
    char value[VALUE_LEN];
} Pair;

typedef struct {
    char command[KEY_LEN];
    Pair args[MAX_ARGS];
    int argc;
} Params;

typedef struct {
    char lines[MAX_OUT_LINES][MAX_OUT_COL];
    int count;
} Output;

typedef struct {
    char team_id[9];
    char name[13];
    int64_t budget;
    int64_t rating;
    int64_t played;
    int64_t wins;
    int64_t draws;
    int64_t losses;
    int64_t goals_for;
    int64_t goals_against;
    int64_t points;
    int64_t payroll;
    int64_t players;
} Team;

typedef struct {
    char player_id[9];
    char team_id[9];
    int64_t salary;
    int64_t impact;
} Contract;

typedef struct {
    Team teams[MAX_TEAMS];
    int team_count;
    Contract contracts[MAX_PLAYERS];
    int contract_count;
    int64_t matches;
    int64_t goals;
} Registry;

typedef struct {
    Registry *states;
    int len;
    int cap;
} Journal;

const char *st_code(StatusCode status);

StatusCode lex_parse(const char *line, Params *params);
bool lex_has(const Params *params, const char *key);
StatusCode lex_ensure_keys(const Params *params, const char *const *required,
                           int required_count, const char *const *optional,
                           int optional_count);
StatusCode lex_int(const Params *params, const char *key, int64_t low,
                   int64_t high, int64_t *value);
StatusCode lex_ident(const Params *params, const char *key, size_t max_len,
                     char *out);

int64_t dom_goal_diff(const Team *team);
const char *dom_outcome(int64_t home_goals, int64_t away_goals);
void dom_match_income(int64_t home_goals, int64_t away_goals,
                      const char *result, int64_t *home_income,
                      int64_t *away_income);
void dom_record_score(Team *team, int64_t goals_for, int64_t goals_against);
void dom_apply_contract(Team *team, const Contract *contract);
bool dom_rank_less(const Team *left, const Team *right);

void reg_init(Registry *registry);
int64_t reg_team_count(const Registry *registry);
int64_t reg_contract_count(const Registry *registry);
StatusCode reg_add_team(Registry *registry, const Team *team);
Team *reg_find_team(Registry *registry, const char *team_id);
const Team *reg_find_team_const(const Registry *registry, const char *team_id);
bool reg_has_contract(const Registry *registry, const char *player_id);
StatusCode reg_add_contract(Registry *registry, const Contract *contract);
int reg_team_contracts(const Registry *registry, const char *team_id,
                       Contract *out, int capacity);
void reg_restore(Registry *registry, const Registry *snapshot);
void reg_record_match(Registry *registry, int64_t total_goals);

StatusCode ops_register(Registry *registry, const Params *params, Output *output);
StatusCode ops_contract(Registry *registry, const Params *params, Output *output);
StatusCode ops_play(Registry *registry, const Params *params, Output *output);

StatusCode jrn_begin(Journal *journal, const Registry *registry);
void jrn_discard(Journal *journal);
int jrn_depth(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int steps,
                        Output *output);
void jrn_free(Journal *journal);

StatusCode srch_filter(const Registry *registry, int64_t min_points,
                       int64_t max_budget, Output *output);
StatusCode srch_leaderboard(const Registry *registry, int limit,
                            Output *output);
int64_t srch_team_position(const Registry *registry, const char *team_id);

void met_out_init(Output *output);
void met_out_add(Output *output, const char *line);
void met_out_print(const Output *output);
int64_t met_median_points(const Registry *registry);
StatusCode met_league_report(const Registry *registry, Output *output);
StatusCode met_team_report(const Registry *registry, const char *team_id,
                           Output *output);

#endif
