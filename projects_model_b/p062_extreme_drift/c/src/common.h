#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_DRIVERS 64
#define MAX_HISTORY 256
#define TOKEN_LIMIT 64
#define OUT_MAX_LINES 80
#define OUT_LINE_MAX 256

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_RANGE,
    ST_DUP,
    ST_NO_DRIVER,
    ST_NO_SESSION,
    ST_LIMIT,
    ST_EMPTY,
    ST_OVERFLOW
} StatusCode;

typedef struct {
    char id[9];
    char car_class[4];
    int64_t grip;
    int64_t power;
    int64_t runs;
    int64_t total;
    int64_t best;
    int64_t spins;
    char grade[8];
} DriftDriver;

typedef struct {
    char track[8];
    int64_t surface_grip;
    bool active;
} Session;

typedef struct {
    DriftDriver drivers[MAX_DRIVERS];
    int count;
    Session session;
} Snapshot;

typedef struct {
    char kind[12];
    Snapshot pre_state;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_HISTORY];
    int head;
    int size;
    int capacity;
} JournalLog;

typedef struct {
    DriftDriver drivers[MAX_DRIVERS];
    int count;
    Session session;
} Registry;

typedef struct {
    int64_t lo_speed;
    int64_t hi_speed;
    int64_t lo_angle;
    int64_t hi_angle;
    int64_t multiplier;
} TrackProfile;

typedef struct {
    int64_t score;
    char grade[8];
    bool spin;
} RunResult;

typedef struct {
    Registry *registry;
    JournalLog *journal;
} OperationEngine;

typedef struct {
    char lines[OUT_MAX_LINES][OUT_LINE_MAX];
    int count;
} Output;

int lex_split(char *line, char **tokens, int max_tokens);
StatusCode lex_check_arity(const char *head, int count);
bool lex_valid_id(const char *token);
StatusCode lex_parse_int(const char *token, int64_t lo, int64_t hi, int64_t *out);
StatusCode lex_parse_unsigned(const char *token, int64_t lo, int64_t hi, int64_t *out);
const char *lex_status_code(StatusCode status);

bool dom_is_class(const char *name);
const TrackProfile *dom_track_profile(const char *code);
int64_t dom_clamp(int64_t value, int64_t lo, int64_t hi);
StatusCode dom_create_driver(const char *id, const char *car_class, int64_t grip,
                             int64_t power, DriftDriver *out);
const char *dom_tier_for(int64_t total);
int64_t dom_control(const DriftDriver *driver, const TrackProfile *profile, int64_t angle,
                    int64_t taps);
RunResult dom_score_run(const DriftDriver *driver, const Session *session, int64_t sector,
                        int64_t speed, int64_t angle, int64_t taps);

void reg_init(Registry *reg);
int reg_count(const Registry *reg);
DriftDriver *reg_get(Registry *reg, const char *id);
StatusCode reg_add(Registry *reg, const DriftDriver *driver);
int64_t reg_total_runs(const Registry *reg);
void reg_snapshot(const Registry *reg, Snapshot *snap);
void reg_restore(Registry *reg, const Snapshot *snap);

void jrn_init(JournalLog *journal);
void jrn_record(JournalLog *journal, const char *kind, const Snapshot *pre);
int jrn_depth(const JournalLog *journal);
const char *jrn_last_kind(const JournalLog *journal);
StatusCode jrn_rollback(JournalLog *journal, int64_t steps, int *actual, Snapshot *out);

StatusCode ops_init(OperationEngine *engine, char **tokens, int count, Output *out);
StatusCode ops_register(OperationEngine *engine, char **tokens, int count, Output *out);
StatusCode ops_run(OperationEngine *engine, char **tokens, int count, Output *out);
StatusCode ops_tune(OperationEngine *engine, char **tokens, int count, Output *out);
StatusCode ops_inspect(OperationEngine *engine, char **tokens, int count, Output *out);
StatusCode ops_rollback(OperationEngine *engine, char **tokens, int count, Output *out);

void srch_filter(const Registry *reg, int64_t min_total, const char *car_class, Output *out);
void srch_leaderboard(const Registry *reg, int64_t top_k, Output *out);
void srch_sort_i64(int64_t *values, int count);
int64_t srch_count_below(const Registry *reg, int64_t threshold);

void met_render_stats(const Registry *reg, char *buffer, size_t capacity);

void out_reset(Output *out);
void out_push(Output *out, const char *text);

#endif
