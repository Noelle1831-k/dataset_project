#ifndef SCHEDULEFLEX_COMMON_H
#define SCHEDULEFLEX_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define PRIORITY_MIN 0
#define PRIORITY_MAX 100
#define DURATION_MIN 1
#define DURATION_MAX 480
#define HORIZON_END 10080
#define MAX_ID 16
#define MAX_ARGS 16
#define MAX_KEY 23
#define MAX_VALUE 31
#define ERROR_SIZE 16

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char key[MAX_KEY + 1];
    char value[MAX_VALUE + 1];
} Argument;

typedef struct {
    bool blank;
    char command[MAX_ID + 1];
    Argument args[MAX_ARGS];
    size_t nargs;
} ParsedLine;

typedef struct {
    char id[MAX_ID + 1];
    char name[MAX_ID + 1];
    int64_t prio;
    int64_t dur;
    int64_t deadline;
    int64_t start;
} Task;

typedef struct {
    Task *tasks;
    size_t count;
    size_t capacity;
} TaskList;

typedef struct {
    int64_t window_begin;
    int64_t window_end;
    Task *tasks;
    size_t count;
} Snapshot;

typedef struct {
    Task *tasks;
    size_t count;
    size_t capacity;
    int64_t window_begin;
    int64_t window_end;
} Registry;

typedef struct {
    Snapshot *items;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    Registry repo;
    Journal journal;
} Engine;

typedef struct {
    bool has_predicate;
    char field[MAX_VALUE + 1];
    char op[4];
    char status[MAX_VALUE + 1];
    char sort[MAX_VALUE + 1];
    char order[5];
    bool has_limit;
    size_t limit;
    int64_t value;
} FilterSpec;

bool lex_parse(const char *line, ParsedLine *out, char error[ERROR_SIZE]);
bool lex_int(const char *text, int64_t *out, char error[ERROR_SIZE]);
bool lex_id(const char *text, size_t *length, char error[ERROR_SIZE]);
const char *lex_get(const ParsedLine *line, const char *key);
bool lex_require(const ParsedLine *line,
                 const char *required[], size_t nrequired,
                 const char *optional[], size_t noptional,
                 char error[ERROR_SIZE]);

Task dom_task_make(const char *id, const char *name, int64_t prio, int64_t dur,
                   int64_t deadline);
bool dom_scheduled(const Task *task);
int64_t dom_end(const Task *task);
const char *dom_status(const Task *task);
bool dom_valid_values(const char *name, int64_t prio, int64_t dur, int64_t deadline);
bool dom_valid_window(int64_t begin, int64_t end);
bool dom_fits_window(int64_t start, int64_t dur, int64_t begin, int64_t end);
bool dom_overlaps(int64_t start, int64_t dur, int64_t other_start, int64_t other_dur);
bool dom_conflicts(const Registry *registry, int64_t start, int64_t dur,
                   const char *exclude_id);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_add(Registry *registry, const Task *task);
Task *reg_get(Registry *registry, const char *id);
bool reg_contains(const Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id);
void reg_replace(Registry *registry, const Task *task);
size_t reg_count(const Registry *registry);
const Task *reg_at(const Registry *registry, size_t index);
size_t reg_scheduled_count(const Registry *registry);
void reg_set_window(Registry *registry, int64_t begin, int64_t end);
bool reg_snapshot(const Registry *registry, Snapshot *out);
void snapshot_free(Snapshot *snapshot);
bool reg_restore(Registry *registry, Snapshot *snapshot);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_push(Journal *journal, Snapshot snapshot);
size_t jrn_depth(const Journal *journal);
bool jrn_rollback(Journal *journal, size_t steps, size_t *applied,
                  Snapshot *restored);

void ops_init(Engine *engine);
void ops_free(Engine *engine);
bool ops_register(Engine *engine, const ParsedLine *line, char error[ERROR_SIZE],
                  char output[160]);
bool ops_update(Engine *engine, const ParsedLine *line, char error[ERROR_SIZE],
                char output[160]);
bool ops_remove(Engine *engine, const ParsedLine *line, char error[ERROR_SIZE],
                char output[160]);
bool ops_window(Engine *engine, const ParsedLine *line, char error[ERROR_SIZE],
                char output[160]);
bool ops_schedule(Engine *engine, const ParsedLine *line, char error[ERROR_SIZE],
                  char output[160]);
bool ops_rollback(Engine *engine, const ParsedLine *line, char error[ERROR_SIZE],
                  char output[160]);

bool srch_build_filter(const ParsedLine *line, FilterSpec *spec,
                       char error[ERROR_SIZE]);
bool srch_apply(const Registry *registry, const FilterSpec *spec, TaskList *out);
void task_list_free(TaskList *list);

void met_format_task(const Task *task, char output[256]);
void met_report(const Registry *registry, char output[256]);

#endif
