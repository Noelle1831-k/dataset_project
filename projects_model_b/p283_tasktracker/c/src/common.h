#ifndef TASKTRACKER_COMMON_H
#define TASKTRACKER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

enum {
    MIN_PRIORITY = 1,
    MAX_PRIORITY = 5,
    MIN_DURATION = 1,
    MAX_DURATION = 480,
    MIN_START = 0,
    MAX_MINUTE = 1440,
    MIN_PROGRESS = 0,
    MAX_PROGRESS = 100,
    TOKEN_LIMIT = 256
};

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_BAD_RANGE,
    ST_BAD_FIELD,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_CONFLICT,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char id[17];
    char title[25];
    int64_t priority;
    int64_t duration;
    int64_t start;
    int64_t progress;
} Task;

typedef struct {
    char status[8];
    bool has_priority;
    bool has_min_priority;
    bool has_min_start;
    bool has_max_start;
    int64_t priority;
    int64_t min_priority;
    int64_t min_start;
    int64_t max_start;
} Filter;

typedef struct {
    Task *items;
    size_t len;
    size_t cap;
} Registry;

typedef struct {
    Task *items;
    size_t len;
} Snapshot;

typedef struct {
    Snapshot *items;
    size_t len;
    size_t cap;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} Ops;

int lex_split(char *line, char *tokens[], size_t max_tokens);
StatusCode lex_parse_uint(const char *text, int64_t low, int64_t high,
                          int64_t *out);
bool lex_parse_pair(char *token, char **key, char **value);
const char *st_code(StatusCode status);

bool dom_valid_atom(const char *text, size_t limit);
void dom_make_task(Task *task, const char *id, const char *title,
                   int64_t priority, int64_t duration, int64_t start);
int64_t dom_end(const Task *task);
const char *dom_status(const Task *task);
int64_t dom_score(const Task *task);
bool dom_overlap(const Task *left, const Task *right);
StatusCode dom_validate(const Task *task);

void reg_init(Registry *registry);
void reg_clear(Registry *registry);
bool reg_add(Registry *registry, const Task *task);
bool reg_replace(Registry *registry, const Task *task);
Task *reg_get(Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id);
size_t reg_count(const Registry *registry);
Task *reg_at(Registry *registry, size_t index);
bool reg_valid_ident(const char *id);
void reg_snapshot(const Registry *registry, Snapshot *snapshot);
void reg_restore(Registry *registry, const Snapshot *snapshot);
void snap_free(Snapshot *snapshot);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_push(Journal *journal, const Registry *registry);
size_t jrn_size(const Journal *journal);
bool jrn_rollback(Journal *journal, int64_t amount, Snapshot *state);

StatusCode ops_register(Ops *ops, char *words[], size_t count, char *out,
                        size_t out_size);
StatusCode ops_update(Ops *ops, const char *id, char *pairs[], size_t count,
                      char *out, size_t out_size);
StatusCode ops_remove(Ops *ops, const char *id, char *out, size_t out_size);
StatusCode ops_rollback(Ops *ops, int64_t amount, char *out, size_t out_size);

StatusCode srch_parse_filter(char *pairs[], size_t count, Filter *filter);
size_t srch_filter(Registry *registry, const Filter *filter, Task **items);
size_t srch_rank(Registry *registry, int64_t limit, Task **items);

void met_render_task(const Task *task, char *out, size_t out_size);
void met_render_rank(int64_t position, const Task *task, char *out,
                     size_t out_size);
void met_render_report(Registry *registry, char *out, size_t out_size);

#endif
