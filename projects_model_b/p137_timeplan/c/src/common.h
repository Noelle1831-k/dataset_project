#ifndef TIMEPLAN_COMMON_H
#define TIMEPLAN_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID_LEN 16
#define MAX_TITLE_LEN 24
#define MAX_TOKEN 64
#define MAX_TOKENS 16
#define MAX_FIELDS 8
#define MAX_KEY 24
#define MAX_TASKS 64
#define JOURNAL_CAP 256
#define DAY_MINUTES 1440
#define MAX_DAY 3650
#define MAX_START (3660 * DAY_MINUTES)

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_DUP, ST_CONFLICT,
               ST_RANGE, ST_SYNTAX, ST_CMD } StatusCode;
typedef enum { STATUS_OPEN = 0, STATUS_PLANNED, STATUS_DONE } TaskStatus;

typedef struct {
    char id[MAX_ID_LEN + 1];
    char title[MAX_TITLE_LEN + 1];
    int64_t priority;
    int64_t est;
    int64_t deadline;
    int64_t spent;
    int64_t start;
    int64_t length;
} Task;

typedef struct {
    char keys[MAX_FIELDS][MAX_KEY];
    char vals[MAX_FIELDS][MAX_TOKEN + 1];
    int count;
} Fields;

typedef struct {
    Task items[MAX_TASKS];
    int count;
} Registry;

typedef struct {
    Task items[MAX_TASKS];
    int count;
} Snapshot;

typedef struct {
    Snapshot snaps[JOURNAL_CAP];
    int count;
} Journal;

typedef struct {
    int has_status;
    TaskStatus status;
    int has_priority;
    int64_t priority;
    char sort_key[16];
    char order[8];
    int has_top;
    int64_t top;
} Query;

typedef struct {
    int64_t count;
    int64_t done;
    int64_t planned;
    int64_t open;
    int64_t total_est;
    int64_t total_spent;
    int64_t mean;
    int64_t median;
    int64_t util;
    int64_t completion;
    int has_top;
    Task top;
} Stats;

int lex_split(const char *line, char tokens[][MAX_TOKEN + 1], int max_tokens);
int lex_name(const char *value, int limit);
int lex_parse_fields(char tokens[][MAX_TOKEN + 1], int count, Fields *fields);
int lex_int(const char *raw, int64_t low, int64_t high, int64_t *out);
int lex_require(const Fields *fields, const char *const *names, int count);
int lex_unknown(const Fields *fields, const char *const *allowed, int count);
int lex_has(const Fields *fields, const char *key);
const char *lex_get(const Fields *fields, const char *key);

const char *dom_status_name(TaskStatus status);
TaskStatus dom_status(const Task *task);
int64_t dom_remaining(const Task *task);
int64_t dom_deadline_limit(const Task *task);
void dom_init_task(Task *task, const char *id, const char *title, int64_t priority,
                   int64_t est, int64_t deadline);
void dom_copy_task(Task *dest, const Task *source);

void reg_init(Registry *reg);
int reg_add(Registry *reg, const Task *task);
Task *reg_get(Registry *reg, const char *id);
int reg_remove(Registry *reg, const char *id);
int reg_all(const Registry *reg, Task *rows, int max);
void reg_snapshot(const Registry *reg, Snapshot *snap);
void reg_restore(Registry *reg, const Snapshot *snap);
int64_t reg_count_status(const Registry *reg, TaskStatus status);
Task *reg_find_conflict(Registry *reg, const char *id, int64_t start, int64_t end);

void jrn_init(Journal *journal);
void jrn_capture(Journal *journal, const Registry *reg);
int jrn_rollback(Journal *journal, int64_t steps, Registry *reg, int64_t *restored);

int srch_decode_filter(const Fields *fields, Query *query);
int srch_select(const Task *tasks, int count, const Query *query, Task *rows, int max);

int64_t met_median(const int64_t *values, int count);
void met_report(const Registry *reg);
void met_render_task(const Task *task);
const char *met_error_text(StatusCode code);

StatusCode ops_register(Registry *reg, Journal *journal, const Fields *fields);
StatusCode ops_update(Registry *reg, Journal *journal, const Fields *fields);
StatusCode ops_plan(Registry *reg, Journal *journal, const Fields *fields);
StatusCode ops_log(Registry *reg, Journal *journal, const Fields *fields);
StatusCode ops_remove(Registry *reg, Journal *journal, const Fields *fields);
StatusCode ops_filter(const Registry *reg, const Fields *fields);
StatusCode ops_rollback(Registry *reg, Journal *journal, const Fields *fields);
#endif
