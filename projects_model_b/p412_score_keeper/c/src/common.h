#ifndef P412_COMMON_H
#define P412_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <stdarg.h>

#define MAX_TEAMS 64
#define MAX_SCORE INT64_C(1000000)
#define MAX_TICKS INT64_C(1000000)
#define MAX_DELTA INT64_C(1000)
#define MAX_TICK_STEP INT64_C(1000)
#define MAX_STEPS INT64_C(100)
#define MAX_JOURNAL 1024
#define TEAM_NAME_CAP 17
#define MAX_ARGS 6
#define KEY_CAP 16
#define VALUE_CAP 32
#define LINE_CAP 161
#define RESULT_CAP 80

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_LIMIT,
    ST_DOMAIN,
    ST_SYNTAX
} StatusCode;

typedef enum {
    TEAM_ACTIVE = 0
} TeamState;

typedef struct {
    char team[TEAM_NAME_CAP];
    int64_t score;
    int64_t ticks;
    int64_t updates;
    TeamState status;
} Team;

typedef struct {
    char team[TEAM_NAME_CAP];
    int64_t score;
    int64_t ticks;
    int64_t updates;
} Snapshot;

typedef struct {
    Team rows[MAX_TEAMS];
    int count;
} Registry;

typedef struct {
    Snapshot entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    char key[KEY_CAP];
    char value[VALUE_CAP];
} ArgPair;

typedef struct {
    ArgPair items[MAX_ARGS];
    int count;
} Args;

typedef struct {
    char command[KEY_CAP];
    Args args;
    bool syntax_error;
} LexResult;

typedef struct {
    char lines[RESULT_CAP][LINE_CAP];
    int count;
} LineBuffer;

typedef struct {
    Registry *registry;
    Journal *journal;
} OpsContext;

typedef struct {
    int teams;
    int64_t updates;
    int64_t score_sum;
    int64_t score_mean;
    int64_t score_median;
    int64_t score_p90;
    int64_t outliers;
    int64_t ticks_sum;
    int64_t ticks_mean;
    int64_t spread;
    int64_t history;
} MetricStats;

bool lex_is_team(const char *text);
bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_line(const char *line, LexResult *out);
const char *args_get(const Args *args, const char *key);
bool args_shape(const Args *args, const char *const required[], size_t count);

bool dom_make_team(const char *team_id, Team *out);
StatusCode dom_apply_update(Team *team, int64_t delta, int64_t ticks);

StatusCode reg_add(Registry *reg, const Team *team);
Team *reg_get(Registry *reg, const char *team_id);
const Team *reg_get_const(const Registry *reg, const char *team_id);
bool reg_contains(const Registry *reg, const char *team_id);
int reg_collect(const Registry *reg, const Team **rows, int cap);
int64_t reg_updates_total(const Registry *reg);
bool reg_restore(Registry *reg, const Snapshot *snapshot);

bool jrn_has_capacity(const Journal *journal);
Snapshot jrn_capture(const Team *team);
bool jrn_append(Journal *journal, const Snapshot *snapshot);
int jrn_history(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps, int64_t *count);

void ops_register(OpsContext *ctx, const Args *args, LineBuffer *out);
void ops_update(OpsContext *ctx, const Args *args, LineBuffer *out);
void ops_rollback(OpsContext *ctx, const Args *args, LineBuffer *out);

void srch_filter(const Registry *reg, const Args *args, LineBuffer *out);
void srch_leaderboard(const Registry *reg, const Args *args, LineBuffer *out);

MetricStats met_compute(const Team **teams, int count, int64_t history);
void met_render(const MetricStats *stats, char *out, size_t cap);

void lb_clear(LineBuffer *out);
void lb_add(LineBuffer *out, const char *format, ...);
void route_command(const char *command, const Args *args, OpsContext *ctx,
                   LineBuffer *out, bool *stop);

#endif
