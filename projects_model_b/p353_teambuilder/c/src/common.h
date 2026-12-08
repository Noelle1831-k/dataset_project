#ifndef TEAMBUILDER_COMMON_H
#define TEAMBUILDER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define TB_MAX_ID 24
#define TB_MAX_ARGS 8
#define TB_KEY_CAP 32
#define TB_VALUE_CAP 64
#define TB_LINE_CAP 4096
#define TB_MAX_TEAMS 128
#define TB_MAX_ATHLETES 512
#define TB_MAX_ROSTER 32
#define TB_JOURNAL_CAP 320
#define TB_TRAIN_COST 10
#define TB_MAX_STAT 100

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_CONFLICT,
    ST_NOT_FOUND,
    ST_BUDGET,
    ST_EMPTY
} StatusCode;

typedef struct {
    char key[TB_KEY_CAP];
    char value[TB_VALUE_CAP];
} ArgPair;

typedef struct {
    char verb[16];
    ArgPair args[TB_MAX_ARGS];
    int argc;
} CommandLine;

typedef struct {
    char id[TB_MAX_ID + 1];
    char name[TB_MAX_ID + 1];
    int64_t budget;
    int64_t wins;
    int64_t losses;
    char roster[TB_MAX_ROSTER][TB_MAX_ID + 1];
    int roster_count;
} Team;

typedef struct {
    char id[TB_MAX_ID + 1];
    char team[TB_MAX_ID + 1];
    char role[12];
    int64_t skill;
    int64_t stamina;
    int64_t salary;
} Athlete;

typedef struct {
    Team teams[TB_MAX_TEAMS];
    int team_count;
    Athlete athletes[TB_MAX_ATHLETES];
    int athlete_count;
} Registry;

typedef struct {
    Registry states[TB_JOURNAL_CAP];
    int count;
} Journal;

typedef struct {
    int64_t count;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t top;
    int64_t outliers;
} Stats;

const char *lex_status_code(StatusCode status);
StatusCode lex_line(const char *line, CommandLine *command);
const char *lex_arg(const CommandLine *command, const char *key);
StatusCode lex_decode_int(const CommandLine *command, const char *key,
                          bool required, int64_t fallback, int64_t low,
                          int64_t high, int64_t *out);
StatusCode lex_decode_choice(const CommandLine *command, const char *key,
                             const char *const choices[], size_t choice_count,
                             bool required, const char *fallback,
                             const char **out);
StatusCode lex_decode_ident(const CommandLine *command, const char *key,
                            bool required, const char *fallback,
                            const char **out);
StatusCode lex_ensure_keys(const CommandLine *command,
                           const char *const allowed[], size_t allowed_count);

Team dom_make_team(const char *id, const char *name, int64_t budget);
Athlete dom_make_athlete(const char *id, const char *team, const char *role,
                         int64_t skill, int64_t stamina, int64_t salary);
int64_t dom_athlete_score(const Athlete *athlete);
int64_t dom_team_power(const Team *team, const Athlete *roster, int count);
int64_t dom_total_stamina(const Athlete *roster, int count);
int64_t dom_total_skill(const Athlete *roster, int count);
int64_t dom_team_rating(const Athlete *roster, int count);
void dom_apply_drill(Athlete *athlete, const char *drill);
int64_t dom_median(const int64_t *values, int count);

Team *reg_team(Registry *registry, const char *id);
Athlete *reg_athlete(Registry *registry, const char *id);
StatusCode reg_add_team(Registry *registry, const Team *team);
StatusCode reg_add_athlete(Registry *registry, const Athlete *athlete);
int reg_roster(Registry *registry, const Team *team, Athlete *out, int capacity);
int reg_collect_teams(Registry *registry, Team *out[], int capacity);
int reg_collect_athletes(Registry *registry, Athlete *out[], int capacity);

void jrn_record(Journal *journal, const Registry *registry);
int jrn_size(const Journal *journal);
int jrn_rollback(Journal *journal, Registry *registry, int64_t steps);

StatusCode ops_register(Registry *registry, Journal *journal,
                        const CommandLine *command);
StatusCode ops_recruit(Registry *registry, Journal *journal,
                       const CommandLine *command);
StatusCode ops_train(Registry *registry, Journal *journal,
                     const CommandLine *command);
StatusCode ops_match(Registry *registry, Journal *journal,
                     const CommandLine *command);
StatusCode ops_rollback(Registry *registry, Journal *journal,
                        const CommandLine *command);

Stats met_calculate(const int64_t *values, int count);
void met_filter_header(const Stats *stats, char *out, size_t capacity);
void met_athlete_row(const Athlete *athlete, char *out, size_t capacity);
void met_rank_header(const char *metric, int count, char *out, size_t capacity);
void met_rank_row(int position, const char *team, int64_t value,
                  char *out, size_t capacity);

StatusCode srch_filter(Registry *registry, const CommandLine *command);
StatusCode srch_leaderboard(Registry *registry, const CommandLine *command);

#endif
