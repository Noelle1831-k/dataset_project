#ifndef SCHEDULE_COMMON_H
#define SCHEDULE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <errno.h>

#define SCHED_MAX_TASKS 900
#define SCHED_MAX_ARGS 12
#define SCHED_MAX_TOKEN 64
#define SCHED_MAX_TOKENS 32
#define SCHED_NAME 16
#define SCHED_LINE 1024

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_UNKNOWN,
    ST_ARG,
    ST_TYPE,
    ST_DOMAIN,
    ST_CONFLICT,
    ST_NOT_FOUND,
    ST_ROLLBACK_DEPTH
} StatusCode;

typedef struct {
    int count;
    char keys[SCHED_MAX_ARGS][SCHED_NAME];
    char values[SCHED_MAX_ARGS][SCHED_MAX_TOKEN];
} Args;

typedef struct {
    char id[SCHED_NAME];
    int64_t priority;
    int64_t effort;
    int64_t deadline;
    char category[SCHED_NAME];
} Task;

typedef struct {
    int64_t version;
    int count;
    Task tasks[SCHED_MAX_TASKS];
} Snapshot;

typedef struct {
    Task tasks[SCHED_MAX_TASKS];
    int count;
    int64_t version;
} Registry;

typedef struct {
    Snapshot *items;
    size_t depth;
    size_t capacity;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

const char *lex_status_text(StatusCode status);
int lex_tokenize(const char *line, char tokens[][SCHED_MAX_TOKEN], int capacity);
StatusCode lex_parse_args(char tokens[][SCHED_MAX_TOKEN], int start, int count, Args *args);
const char *args_get(const Args *args, const char *key);
bool args_has(const Args *args, const char *key);
StatusCode lex_require(const Args *args, const char *const *allowed, int allowed_count,
                       const char *const *required, int required_count);
StatusCode lex_decode_int(const Args *args, const char *key, bool required,
                          int64_t *value, bool *present);
bool lex_name_ok(const char *value);

int64_t dom_score(const Task *task);
StatusCode dom_make_task(const char *id, int64_t priority, int64_t effort,
                         int64_t deadline, const char *category, Task *out);
StatusCode dom_from_args(const Args *args, Task *out);
StatusCode dom_changed_task(const Task *task, const Args *args, Task *out);

void reg_init(Registry *registry);
Task *reg_find(Registry *registry, const char *id);
StatusCode reg_insert(Registry *registry, const Task *task);
void reg_replace(Registry *registry, const Task *task);
bool reg_remove(Registry *registry, const char *id);
void reg_snapshot(const Registry *registry, Snapshot *out);
void reg_restore(Registry *registry, const Snapshot *snapshot);
int64_t reg_advance(Registry *registry);

void jrn_init(Journal *journal);
StatusCode jrn_record(Journal *journal, const Snapshot *snapshot);
StatusCode jrn_rewind(Journal *journal, int64_t steps, Snapshot *out);
void jrn_free(Journal *journal);

StatusCode ops_register(OperationEngine *engine, const Args *args, char *out, size_t size);
StatusCode ops_update(OperationEngine *engine, const Args *args, char *out, size_t size);
StatusCode ops_remove(OperationEngine *engine, const Args *args, char *out, size_t size);
StatusCode ops_rollback(OperationEngine *engine, const Args *args, char *out, size_t size);

StatusCode srch_filter(const Registry *registry, const Args *args,
                       Task *out, int *out_count);
void srch_leaderboard(const Registry *registry, int64_t k, Task *out, int *out_count);
bool srch_before_score(const Task *left, const Task *right);
bool srch_same_id(const Task *left, const Task *right);

void met_task_line(char *out, size_t size, const Task *task);
void met_rank_line(char *out, size_t size, int64_t position, const Task *task);
void met_report_line(char *out, size_t size, const Registry *registry);

#endif
