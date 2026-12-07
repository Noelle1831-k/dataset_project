#ifndef TASKMASTER_COMMON_H
#define TASKMASTER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define TM_MAX_TASKS 256
#define TM_MAX_SNAPSHOTS 4096
#define TM_TEXT 65536
#define TM_TITLE 33
#define TM_TAG 17
#define TM_STATUS 8
#define LEX_MAX_PAIRS 8
#define LEX_KEY 24
#define LEX_VALUE 128

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_RANGE,
    ST_LIMIT,
    ST_SYNTAX
} StatusCode;

extern StatusCode st_error;
void st_set(StatusCode code);
const char *st_name(StatusCode code);

typedef struct {
    char key[LEX_KEY];
    char value[LEX_VALUE];
} LexPair;

typedef struct {
    char verb[16];
    int count;
    LexPair pairs[LEX_MAX_PAIRS];
} Token;

StatusCode lex_tokenize(const char *line, Token *out);
const char *lex_get(const Token *token, const char *key);
StatusCode lex_require(const Token *token, const char *const *allowed,
                       int allowed_count, int needed);
StatusCode lex_parse_uint(const char *raw, int64_t low, int64_t high, int64_t *out);
StatusCode lex_clean(const char *raw, size_t limit, char *out, size_t capacity);
void lex_lower(char *text);
bool lex_blank(const char *line);

typedef struct {
    int64_t id;
    int64_t pri;
    int64_t duration;
    int64_t slot;
    char status[TM_STATUS];
    char tag[TM_TAG];
    char title[TM_TITLE];
} Task;

StatusCode dom_build(const Token *token, int64_t task_id, Task *out);
StatusCode dom_update(Task *task, const Token *token, int *changed);
StatusCode dom_decode(const char *record, Task *out);
StatusCode dom_line(const Task *task, char *out, size_t capacity);
StatusCode dom_encode(const Task *task, char *out, size_t capacity);

typedef struct {
    Task tasks[TM_MAX_TASKS];
    int count;
    int64_t next_id;
} Registry;

void reg_init(Registry *registry);
int reg_size(const Registry *registry);
int reg_find(const Registry *registry, int64_t task_id);
StatusCode reg_insert(Registry *registry, const Task *task);
StatusCode reg_get(Registry *registry, int64_t task_id, Task **out);
StatusCode reg_remove(Registry *registry, int64_t task_id);
void reg_counts(const Registry *registry, int *total, int *pending, int *done,
                int64_t *duration);
StatusCode reg_encode(const Registry *registry, char *out, size_t capacity);
StatusCode reg_restore(Registry *registry, const char *blob);

typedef struct {
    char *snapshots[TM_MAX_SNAPSHOTS];
    char *events[TM_MAX_SNAPSHOTS];
    int count;
} Journal;

StatusCode jrn_init(Journal *journal, const char *initial);
int64_t jrn_revision(const Journal *journal);
StatusCode jrn_record(Journal *journal, const char *snapshot, const char *event,
                      int64_t *revision);
StatusCode jrn_rollback(Journal *journal, int64_t steps, char **snapshot,
                        int64_t *revision);
void jrn_free(Journal *journal);

typedef struct {
    Registry *repo;
    Journal *journal;
} OperationEngine;

void ops_init(OperationEngine *engine, Registry *repo, Journal *journal);
StatusCode ops_add(OperationEngine *engine, const Token *token, char *out, size_t capacity);
StatusCode ops_update(OperationEngine *engine, const Token *token, char *out, size_t capacity);
StatusCode ops_remove(OperationEngine *engine, const Token *token, char *out, size_t capacity);
StatusCode ops_rollback(OperationEngine *engine, const Token *token, char *out, size_t capacity);

StatusCode srch_filter(Registry *repo, const Token *token, char *out, size_t capacity);
StatusCode srch_schedule(Registry *repo, const Token *token, char *out, size_t capacity);

typedef struct {
    int tasks;
    int pending;
    int done;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int long_tasks;
    int64_t load;
    const char *alert;
} MetricData;

void met_calculate(Registry *repo, MetricData *out);
StatusCode met_render(MetricData *data, char *out, size_t capacity);

#endif
