#ifndef TIMER_COMMON_H
#define TIMER_COMMON_H

#include <ctype.h>
#include <inttypes.h>
#include <limits.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 16
#define MAX_TASKS 64
#define MAX_DEPS 8
#define MAX_VALUES 16
#define MAX_KEY 16
#define MAX_VALUE 64
#define MAX_LINE 8192
#define MAX_VERSIONS 768
#define DUR_MIN 1
#define DUR_MAX 480
#define PR_MIN 1
#define PR_MAX 5
#define DUE_MAX 100000
#define LIMIT_MAX 1000

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_CONFLICT,
    ST_CYCLE,
    ST_LIMIT,
    ST_SYNTAX,
    ST_COMMAND
} StatusCode;

typedef struct {
    char cmd[32];
    char keys[MAX_VALUES][MAX_KEY];
    char vals[MAX_VALUES][MAX_VALUE];
    int nvalues;
    char error[16];
} ParseResult;

typedef struct {
    char id[MAX_ID + 1];
    int dur;
    int prio;
    int due;
    int done;
    char deps[MAX_DEPS][MAX_ID + 1];
    int ndeps;
} DomTask;

typedef struct {
    DomTask tasks[MAX_TASKS];
    int count;
} Registry;

typedef struct {
    DomTask tasks[MAX_TASKS];
    int count;
} RegSnapshot;

typedef struct {
    RegSnapshot *snaps;
    int count;
} Journal;

typedef struct {
    int count;
    int64_t makespan;
    int late;
    int64_t total_late;
    char order[MAX_TASKS][MAX_ID + 1];
} Plan;

typedef struct {
    int64_t total;
    int64_t avg;
    int64_t median;
    int64_t p90;
} Stats;

typedef struct {
    Registry *reg;
} OperationEngine;

const char *dom_code(StatusCode code);
bool lex_decode_id(const char *text, char *out);
bool lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out);
int lex_decode_flag(const char *text);
bool lex_decode_deps(const char *text, char deps[MAX_DEPS][MAX_ID + 1], int *ndeps);
ParseResult lex_parse_line(const char *line);
const char *parse_value(const ParseResult *request, const char *key);

DomTask dom_clone(const DomTask *source);
StatusCode dom_build_task(const ParseResult *request, DomTask *out);
StatusCode dom_apply_update(const DomTask *current, const ParseResult *request, DomTask *out);

void reg_init(Registry *reg);
int reg_find(const Registry *reg, const char *id);
StatusCode reg_insert(Registry *reg, const DomTask *task);
StatusCode reg_replace(Registry *reg, const DomTask *task);
StatusCode reg_remove(Registry *reg, const char *id, DomTask *removed, int *detached);
bool reg_missing_dep(const Registry *reg, const char *id);
bool reg_creates_cycle(const Registry *reg, const char *id,
                       char deps[MAX_DEPS][MAX_ID + 1], int ndeps);

StatusCode jrn_init(Journal *journal);
void jrn_free(Journal *journal);
int jrn_version(const Journal *journal);
bool jrn_can_record(const Journal *journal);
StatusCode jrn_record(Journal *journal, const Registry *reg);
StatusCode jrn_restore(const Journal *journal, int target, Registry *reg);

StatusCode ops_add(OperationEngine *engine, const ParseResult *request, DomTask *added);
StatusCode ops_update(OperationEngine *engine, const ParseResult *request, DomTask *updated);
StatusCode ops_remove(OperationEngine *engine, const ParseResult *request,
                      DomTask *removed, int *detached);
StatusCode ops_schedule(OperationEngine *engine, Plan *plan);
StatusCode ops_filter(OperationEngine *engine, const ParseResult *request,
                      char ids[MAX_TASKS][MAX_ID + 1], int *nids);
StatusCode ops_report(OperationEngine *engine, int version, char *out, size_t cap);
StatusCode ops_rollback(OperationEngine *engine, Journal *journal, int target, int *new_version);

StatusCode srch_plan(Registry *reg, Plan *plan);
StatusCode srch_filter(Registry *reg, const ParseResult *request,
                       char ids[MAX_TASKS][MAX_ID + 1], int *nids);

Stats met_stats(const Registry *reg);
void met_format_plan(const Plan *plan, char *out, size_t cap);
void met_format_filter(char ids[MAX_TASKS][MAX_ID + 1], int nids, char *out, size_t cap);
void met_report(const Registry *reg, const Plan *plan, int version, char *out, size_t cap);

#endif
