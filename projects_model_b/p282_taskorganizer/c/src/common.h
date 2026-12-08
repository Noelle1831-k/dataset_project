#ifndef TASKORGANIZER_COMMON_H
#define TASKORGANIZER_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TASKS 1024
#define MAX_ARGS 12
#define MAX_SNAPSHOTS 512
#define MAX_ID 16
#define OUT_ROWS 24
#define OUT_WIDTH 192

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct { char key[24]; char value[64]; } Arg;
typedef struct { char command[24]; Arg args[MAX_ARGS]; int nargs; } Line;
typedef struct { char id[MAX_ID + 1]; int pri; int start; int dur; int done; } Task;
typedef struct { Task items[MAX_TASKS]; int count; } Registry;
typedef struct { int total; int pending; int done; } Counts;
typedef struct { char label[24]; Registry state; } Snapshot;
typedef struct { Snapshot *slots; int count; int capacity; } Journal;
typedef struct { Registry reg; Journal jrn; } OpEngine;
typedef struct { char rows[OUT_ROWS][OUT_WIDTH]; int count; } OutList;

StatusCode lex_line(const char *text, Line *out, const char **err);
StatusCode lex_int(const char *value, int lo, int hi, int *out, const char **err);
StatusCode lex_id(const char *value, char *out, const char **err);
StatusCode lex_ensure(const Line *line, const char *allowed, const char *required, const char **err);
const char *lex_find(const Line *line, const char *key);

StatusCode dom_build(const Line *line, const Task *base, Task *out, const char **err);
int dom_score(const Task *task);
bool dom_overlaps(const Task *left, const Task *right);

void reg_init(Registry *reg);
StatusCode reg_add(Registry *reg, const Task *task, const char **err);
Task *reg_get(Registry *reg, const char *id);
StatusCode reg_remove(Registry *reg, const char *id, Task *out, const char **err);
Task *reg_find_conflict(const Registry *reg, const Task *candidate, const char *exclude);
void reg_clone(const Registry *source, Registry *target);
Counts reg_counters(const Registry *reg);

StatusCode jrn_init(Journal *journal, const Registry *initial);
void jrn_record(Journal *journal, const Registry *reg, const char *label);
StatusCode jrn_rollback(Journal *journal, int steps, Registry *out, const char **err);
void jrn_free(Journal *journal);

StatusCode ops_init(OpEngine *engine);
StatusCode ops_register(OpEngine *engine, const Line *line, char *out, size_t cap, const char **err);
StatusCode ops_update(OpEngine *engine, const Line *line, char *out, size_t cap, const char **err);
StatusCode ops_remove(OpEngine *engine, const Line *line, char *out, size_t cap, const char **err);
StatusCode ops_rollback(OpEngine *engine, int steps, char *out, size_t cap, const char **err);

StatusCode srch_filter(const Registry *reg, const Line *line, OutList *out, const char **err);
StatusCode srch_leaderboard(const Registry *reg, const Line *line, OutList *out, const char **err);
void met_task_line(const Task *task, char *out, size_t cap);
void met_report(const Registry *reg, char *out, size_t cap);
#endif
