#ifndef TRAINING_COMMON_H
#define TRAINING_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ATHLETES 64
#define MAX_PLANS 512
#define MAX_JOURNAL 1024
#define MAX_FIELD_PAIRS 7
#define ID_CAP 17
#define PLAN_ID_CAP 16
#define ENUM_CAP 12
#define KEY_CAP 16
#define VALUE_CAP 32
#define CMD_CAP 16
#define PLAN_PENDING 0
#define PLAN_COMPLETED 1

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUP,
    ST_STATE,
    ST_CAP
} StatusCode;

typedef enum {
    LEX_BLANK = 0,
    LEX_OK,
    LEX_SYNTAX
} LexResult;

typedef struct {
    char command[CMD_CAP];
    char keys[MAX_FIELD_PAIRS][KEY_CAP];
    char vals[MAX_FIELD_PAIRS][VALUE_CAP];
    int count;
} LexCommand;

typedef struct {
    char id[ID_CAP];
    char sport[ENUM_CAP];
    char equipment[ENUM_CAP];
    int64_t total;
    int fatigue;
    int completed;
} Athlete;

typedef struct {
    char id[PLAN_ID_CAP];
    char athlete_id[ID_CAP];
    char goal[ENUM_CAP];
    int sets;
    int reps;
    int64_t target;
    int status;
    int64_t score;
} Plan;

typedef struct {
    Athlete athletes[MAX_ATHLETES];
    Plan plans[MAX_PLANS];
    int athlete_count;
    int plan_count;
    int next_plan;
} Registry;

typedef struct {
    char athlete_id[ID_CAP];
    char plan_id[PLAN_ID_CAP];
    int64_t total;
    int fatigue;
    int completed;
    bool used;
} Snapshot;

typedef struct {
    Snapshot entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    int64_t sessions;
    int64_t total;
    int64_t average;
    int64_t best;
    int64_t median;
    const char *band;
} Summary;

LexResult lex_parse_line(const char *line, LexCommand *out);
bool lex_require(const LexCommand *cmd, const char *const *required, int required_count,
                 const char *const *optional, int optional_count);
const char *lex_get(const LexCommand *cmd, const char *key);
bool lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *value);
bool lex_decode_int(const LexCommand *cmd, const char *key, int64_t low, int64_t high,
                    int64_t *value);

bool dom_valid_athlete_id(const char *value);
bool dom_is_sport(const char *value);
bool dom_is_equipment(const char *value);
bool dom_is_goal(const char *value);
int64_t dom_plan_target(int64_t minutes, int64_t readiness);
void dom_build_athlete(Athlete *out, const char *id, const char *sport,
                       const char *equipment);
void dom_build_plan(Plan *out, const char *plan_id, const char *athlete_id,
                    const char *goal, int64_t readiness, int64_t minutes,
                    const char *equipment);

void reg_init(Registry *registry);
bool reg_add_athlete(Registry *registry, const Athlete *athlete);
Athlete *reg_find_athlete(Registry *registry, const char *id);
Plan *reg_find_plan(Registry *registry, const char *id);
bool reg_issue_plan_id(Registry *registry, char *out, size_t cap);
bool reg_add_plan(Registry *registry, const Plan *plan);
int reg_pending_count(const Registry *registry, const char *athlete_id);
int reg_completed_plans(const Registry *registry, const char *athlete_id,
                        Plan *out, int cap);
int reg_all_athletes(const Registry *registry, Athlete *out, int cap);

StatusCode ops_init(Registry *registry, const LexCommand *cmd, char *out, size_t cap);
StatusCode ops_plan(Registry *registry, const LexCommand *cmd, char *out, size_t cap);
StatusCode ops_complete(Registry *registry, Journal *journal, const LexCommand *cmd,
                        char *out, size_t cap);
StatusCode ops_rollback(Registry *registry, Journal *journal, const LexCommand *cmd,
                        char *out, size_t cap);
StatusCode ops_inspect(Registry *registry, const LexCommand *cmd, char *out, size_t cap);

bool jrn_record(Journal *journal, const Athlete *athlete, const char *plan_id);
int jrn_take_last(Journal *journal, const char *athlete_id, int steps,
                  Snapshot *out, int cap);
void jrn_replay(Athlete *athlete, const Snapshot *snapshots, int count,
                Registry *registry);

int srch_top_k(const Athlete *athletes, int count, int limit, const char *sport,
               Athlete *out, int cap);
int srch_range_scan(const Athlete *athletes, int count, int64_t low_total,
                    int64_t high_total, Athlete *out, int cap);

void met_evaluate(const Athlete *athlete, const Plan *plans, int count,
                  Summary *summary);
void met_report(const Athlete *athlete, const Plan *plans, int count,
                char *out, size_t cap);
void met_leaderboard_header(int count, char *out, size_t cap);
void met_leaderboard_line(const Athlete *athlete, int rank, char *out, size_t cap);

#endif
