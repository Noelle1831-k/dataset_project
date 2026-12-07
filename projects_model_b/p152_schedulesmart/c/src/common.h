#ifndef SCHEDULESMART_COMMON_H
#define SCHEDULESMART_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ARGS 24
#define MAX_COMMAND 16
#define MAX_KEY 16
#define MAX_VALUE 64
#define MAX_TOKEN 80
#define ID_CAP 17
#define NAME_CAP 33

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_EXISTS } StatusCode;

typedef struct {
    char id[ID_CAP];
    char name[NAME_CAP];
    int64_t duration;
    int64_t priority;
    int64_t deadline;
} Task;

typedef struct {
    char command[MAX_COMMAND];
    char keys[MAX_ARGS][MAX_KEY];
    char values[MAX_ARGS][MAX_VALUE];
    int count;
} Args;

typedef struct {
    char **items;
    int count;
    int capacity;
} Lines;

typedef struct {
    Task *items;
    int count;
    int capacity;
} Registry;

typedef struct {
    Task *items;
    int count;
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

typedef struct {
    int64_t total;
    int64_t mean_duration;
    int64_t median_duration;
    int64_t mean_priority;
    int64_t p90_priority;
    int64_t high_priority;
} Stats;

bool lex_line(char *line, Args *out, char *error, size_t error_cap);
bool parse_nonneg(const char *text, int64_t low, int64_t high, int64_t *value);
const char *args_get(const Args *args, const char *key);
bool decode_int(const Args *args, const char *key, bool required,
                int64_t fallback, int64_t low, int64_t high, int64_t *value);
bool only_keys(const Args *args, const char *const *allowed, int allowed_count);

bool dom_identifier_ok(const char *text);
bool dom_name_ok(const char *text);
bool dom_make_task(const char *id, const char *name, int64_t duration,
                   int64_t priority, int64_t deadline, Task *out);
void dom_render_task(const Task *task, char *buffer, size_t capacity);

void lines_init(Lines *lines);
bool lines_add(Lines *lines, const char *text);
void lines_free(Lines *lines);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_add(Registry *registry, const Task *task);
Task *reg_get(Registry *registry, const char *id);
bool reg_replace(Registry *registry, const Task *task);
bool reg_remove(Registry *registry, const char *id);
const Task *reg_items(const Registry *registry, int *count);
bool reg_restore(Registry *registry, const Task *tasks, int count);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const Task *tasks, int count);
bool jrn_rollback(Journal *journal, int64_t steps, Task **restored, int *count);

void ops_init(Engine *engine);
void ops_free(Engine *engine);
StatusCode ops_register(Engine *engine, const Args *args, Lines *lines);
StatusCode ops_update(Engine *engine, const Args *args, Lines *lines);
StatusCode ops_remove(Engine *engine, const Args *args, Lines *lines);
StatusCode ops_rollback(Engine *engine, const Args *args, Lines *lines);

void srch_order(Task *tasks, int count, const char *mode);
bool srch_filter(Registry *registry, int64_t min_priority, int64_t max_deadline,
                 const char *mode, int64_t limit, Lines *lines);
bool srch_schedule(const Registry *registry, int64_t start, int64_t days,
                   int64_t capacity, Lines *lines);

void met_summarize(const Task *tasks, int count, Stats *stats);
void met_render(const Stats *stats, char *buffer, size_t capacity);

#endif
