#ifndef TURBO_RALLY_COMMON_H
#define TURBO_RALLY_COMMON_H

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

#define PARAM_MAX 24
#define PARAM_KEY 24
#define PARAM_VALUE 64
#define ID_SIZE 16
#define NAME_SIZE 28
#define CLASS_SIZE 10
#define WEATHER_SIZE 10
#define STATUS_SIZE 12
#define OUT_SIZE 32768
#define SNAP_MAX 256

typedef enum {
    ST_OK = 0, ST_SYNTAX, ST_BAD_KEY, ST_MISSING_ID, ST_DUP_ID,
    ST_UNKNOWN_ID, ST_BAD_CLASS, ST_BAD_VALUE, ST_BAD_WEATHER,
    ST_BAD_STATUS, ST_BAD_SORT, ST_BAD_ORDER, ST_BAD_RANGE,
    ST_EMPTY, ST_UNKNOWN_CMD, ST_INTERNAL
} StatusCode;

typedef struct {
    char key[PARAM_KEY];
    char value[PARAM_VALUE];
} Param;

typedef struct {
    Param items[PARAM_MAX];
    int count;
} ParamList;

typedef struct {
    char id[ID_SIZE];
    char name[NAME_SIZE];
    char klass[CLASS_SIZE];
    int64_t grip;
    int64_t power;
    int64_t mass;
    int64_t durability;
    int64_t tunes;
} Vehicle;

typedef struct {
    char id[ID_SIZE];
    int stage;
    char weather[WEATHER_SIZE];
    int64_t time_ms;
    int64_t wear;
    char status[STATUS_SIZE];
    int sequence;
} Attempt;

typedef struct {
    Vehicle *vehicles;
    int count;
    int cap;
    Attempt *results;
    int rcount;
    int rcap;
} Registry;

typedef struct {
    Vehicle *vehicles;
    int vcount;
    Attempt *results;
    int rcount;
} Snapshot;

typedef struct {
    Registry *registry;
    Snapshot *snaps;
    char (*labels)[12];
    int depth;
    int cap;
} Journal;

typedef struct {
    int64_t n;
    int64_t best;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t spread;
    int64_t outliers;
} Stats;

typedef struct {
    char data[OUT_SIZE];
    size_t len;
} OutBuf;

StatusCode lex_parse(const char *line, char *command, ParamList *params);
const char *lex_get(const ParamList *params, const char *key);
StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_id(const char *text, char *out, size_t cap);
StatusCode lex_name(const char *text, char *out, size_t cap);
const char *st_code_name(StatusCode code);

StatusCode dom_class(const char *text, char *out, size_t cap);
int dom_weather(const char *text);
StatusCode dom_simulate(const Vehicle *car, int stage, const char *weather,
                        int64_t surface, Attempt *out);

void reg_init(Registry *reg);
StatusCode reg_add(Registry *reg, const Vehicle *car);
Vehicle *reg_find(Registry *reg, const char *id);
StatusCode reg_append(Registry *reg, const Attempt *row);
int reg_attempts_for(const Registry *reg, const char *id);
int reg_status_for(const Registry *reg, const char *id, const char *status);
int reg_class_for(const Registry *reg, const char *klass);
StatusCode reg_snapshot(const Registry *reg, Snapshot *out);
StatusCode reg_restore(Registry *reg, const Snapshot *snap);
void reg_free(Registry *reg);
void snap_free(Snapshot *snap);

StatusCode jrn_init(Journal *journal, Registry *registry);
StatusCode jrn_capture(Journal *journal, const char *label);
int jrn_rollback(Journal *journal, int steps);
void jrn_free(Journal *journal);

StatusCode ops_register(Registry *reg, Journal *journal, const ParamList *params,
                        OutBuf *out);
StatusCode ops_tune(Registry *reg, Journal *journal, const ParamList *params,
                    OutBuf *out);
StatusCode ops_run(Registry *reg, Journal *journal, const ParamList *params,
                   OutBuf *out);
StatusCode ops_rollback(Journal *journal, const ParamList *params, OutBuf *out);

StatusCode search_query(Registry *reg, const ParamList *params, OutBuf *out);
StatusCode search_leaderboard(Registry *reg, const ParamList *params, OutBuf *out);

void out_init(OutBuf *out);
void out_add(OutBuf *out, const char *format, ...);
void met_summarize(const int64_t *values, int count, Stats *stats);
void met_report(Registry *reg, const Vehicle *car, OutBuf *out);

#endif
