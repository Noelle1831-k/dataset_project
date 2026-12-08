#ifndef PLANNER_COMMON_H
#define PLANNER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_CMD_MAX 16
#define LEX_ARG_MAX 8
#define LEX_VALUE_MAX 47
#define ID_MAX 24
#define TITLE_MAX 40
#define MAX_TASKS 256
#define MAX_JOURNAL 128

typedef enum {
    ST_OK = 0,
    ST_EMPTY,
    ST_BAD_ARG,
    ST_SYNTAX,
    ST_BAD_TOKEN,
    ST_BAD_INT,
    ST_RANGE,
    ST_BAD_STATUS,
    ST_DUP_ID,
    ST_CAPACITY,
    ST_NOT_FOUND,
    ST_SAME_STATUS,
    ST_BAD_TRANSITION,
    ST_EMPTY_JOURNAL,
    ST_UNKNOWN_CMD,
    ST_MISSING_ARG
} StatusCode;

typedef enum { TODO = 0, DOING, DONE, BLOCKED } TaskStatus;

typedef struct {
    char id[ID_MAX + 1];
    char title[TITLE_MAX + 1];
    int64_t prio;
    int64_t est;
    int64_t due;
    int64_t rev;
    TaskStatus status;
} Task;

typedef struct {
    Task items[MAX_TASKS];
    int count;
} Registry;

typedef struct {
    int64_t tick;
    Registry registry;
} Snapshot;

typedef struct {
    Snapshot *slots;
    int start;
    int count;
} Journal;

typedef struct {
    char cmd[LEX_CMD_MAX + 1];
    int nargs;
    char *keys[LEX_ARG_MAX];
    char *vals[LEX_ARG_MAX];
} LexLine;

typedef struct {
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t low;
    int64_t high;
} ScoreStats;

typedef struct {
    Registry *reg;
    Journal *journal;
    int64_t tick;
} Planner;

StatusCode lex_parse(char *line, LexLine *out);
int lex_find(const LexLine *line, const char *key);
StatusCode lex_check_keys(const LexLine *line, const char *const *allowed, int nallowed);
StatusCode lex_require(const LexLine *line, const char *const *keys, int nkeys);
StatusCode lex_int(const char *raw, int64_t lo, int64_t hi, int64_t *out);
bool lex_id_ok(const char *raw);
bool lex_title_ok(const char *raw);
const char *lex_status_name(StatusCode code);

void dom_make_task(Task *out, const char *id, const char *title, int64_t prio, int64_t est, int64_t due);
bool dom_status_parse(const char *raw, TaskStatus *out);
const char *dom_status_text(TaskStatus status);
int64_t dom_bonus(TaskStatus status);
int64_t dom_score(const Task *task);
bool dom_can_move(TaskStatus src, TaskStatus dst);
bool dom_is_late(const Task *task, int64_t tick);
int64_t dom_trunc_div(int64_t total, int64_t count);

void reg_init(Registry *reg);
Task *reg_get(Registry *reg, const char *id);
bool reg_add(Registry *reg, const Task *task);
bool reg_remove(Registry *reg, const char *id);
int reg_status_count(const Registry *reg, TaskStatus status);
int64_t reg_status_effort(const Registry *reg, TaskStatus status);

bool jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_push(Journal *journal, const Registry *reg, int64_t tick);
bool jrn_rollback(Journal *journal, Registry *reg, int64_t want,
                  int64_t *restored, int64_t *tick);

int srch_compare(const void *lhs, const void *rhs);
void srch_sort(Task *tasks, int n);
int srch_select(const Task *tasks, int n, const TaskStatus *status,
                const int64_t *prio_min, const int64_t *due_max, Task *out);

void met_scores(const Task *tasks, int n, ScoreStats *out);
void met_report(const Registry *reg, int64_t tick);

void plan_init(Planner *pl, Registry *reg, Journal *journal);
StatusCode plan_dispatch(Planner *pl, const LexLine *line);

#endif
