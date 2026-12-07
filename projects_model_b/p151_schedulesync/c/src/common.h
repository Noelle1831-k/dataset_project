#ifndef COMMON_H
#define COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_TOKENS 40
#define LEX_TOKEN_MAX 64
#define PAIR_KEY_MAX 24
#define PAIR_VALUE_MAX 48
#define MAX_PAIRS 32
#define MAX_TASKS 1024
#define MAX_ID_LEN 20
#define MAX_TITLE_LEN 24
#define MIN_PRIORITY 1
#define MAX_PRIORITY 5
#define MIN_START 0
#define MAX_START 1439
#define MIN_DURATION 1
#define MAX_DURATION 480
#define MAX_NUMBER 1000000000LL

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_FORMAT,
    ST_RANGE,
    ST_EXISTS,
    ST_NOT_FOUND,
    ST_CONFLICT,
    ST_STATE,
    ST_EMPTY,
    ST_UNKNOWN
} StatusCode;

typedef enum {
    TS_PLANNED = 0,
    TS_DONE,
    TS_SKIPPED
} TaskState;

typedef struct {
    char key[PAIR_KEY_MAX];
    char value[PAIR_VALUE_MAX];
} Pair;

typedef struct {
    Pair items[MAX_PAIRS];
    int count;
} Pairs;

typedef struct {
    char id[MAX_ID_LEN + 1];
    char title[MAX_TITLE_LEN + 1];
    int priority;
    int start;
    int duration;
    TaskState status;
} Task;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
    int64_t revision;
} Registry;

typedef struct {
    Task *tasks;
    int count;
    int64_t revision;
} Snapshot;

typedef struct {
    Snapshot *items;
    int count;
    int capacity;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Engine;

int lex_split(const char *line, char tokens[][LEX_TOKEN_MAX], int max_tokens,
              int *count);
int lex_parse_pairs(char tokens[][LEX_TOKEN_MAX], int count, Pairs *pairs);
int lex_pair_has(const Pairs *pairs, const char *key);
const char *lex_pair_get(const Pairs *pairs, const char *key);
int lex_parse_uint(const char *text, int64_t *value);
int lex_valid_token(const char *text, size_t limit);

StatusCode dom_build_task(const Pairs *pairs, Task *out);
StatusCode dom_update_task(const Task *task, const Pairs *pairs, Task *out);
bool dom_overlaps(const Task *first, const Task *second);
bool dom_state_from(const char *text, TaskState *state);
const char *dom_state_name(TaskState state);
const char *dom_error_name(StatusCode code);

void reg_init(Registry *registry);
Task *reg_find(Registry *registry, const char *id);
void reg_add(Registry *registry, const Task *task);
void reg_replace(Registry *registry, const Task *task);
bool reg_remove(Registry *registry, const char *id);
int reg_count(const Registry *registry);
int reg_export_sorted(const Registry *registry, Task *dest, int capacity);
void reg_restore(Registry *registry, const Snapshot *snapshot);
Task *reg_conflict(const Registry *registry, const Task *candidate,
                   const char *exclude_id);
int64_t reg_planned_count(const Registry *registry);

int jrn_capture(Journal *journal, const Registry *registry);
bool jrn_rollback(Journal *journal, Registry *registry, int64_t steps);
int jrn_depth(const Journal *journal);
void jrn_free(Journal *journal);

void ops_init(Engine *engine);
void ops_handle(Engine *engine, const char *command, const Pairs *pairs);

void srch_run_filter(const Task *tasks, int count, const Pairs *pairs);
void met_run_report(const Task *tasks, int count, const Pairs *pairs);

#endif
