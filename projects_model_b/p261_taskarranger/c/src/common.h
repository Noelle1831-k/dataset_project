#ifndef TASKARRANGER_COMMON_H
#define TASKARRANGER_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TASKS 2048
#define MAX_FIELDS 12
#define TITLE_CAP 33
#define CATEGORY_CAP 10
#define STATUS_CAP 9

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_DUPLICATE, ST_NO_HISTORY,
    ST_SYNTAX, ST_UNKNOWN_CMD, ST_FULL
} StatusCode;

typedef struct {
    char key[48];
    char value[96];
} LexPair;

typedef struct {
    bool blank;
    char command[24];
    LexPair fields[MAX_FIELDS];
    size_t field_count;
} LexLine;

typedef struct {
    int64_t id;
    char title[TITLE_CAP];
    char category[CATEGORY_CAP];
    int64_t priority;
    int64_t duration;
    int64_t deadline;
    char status[STATUS_CAP];
    int64_t start;
} Task;

typedef struct {
    Task items[MAX_TASKS];
    size_t count;
} Registry;

typedef struct {
    Task *items;
    size_t count;
} Snapshot;

typedef struct {
    Snapshot *snaps;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    Registry *reg;
    Journal *journal;
} OperationEngine;

typedef struct {
    bool has_category;
    bool has_status;
    bool has_min_priority;
    char category[CATEGORY_CAP];
    char status[STATUS_CAP];
    int64_t min_priority;
} FilterSpec;

typedef struct {
    bool numeric;
    int64_t number;
    char text[64];
} UpdateValue;

typedef struct {
    int64_t total;
    int64_t pending;
    int64_t planned;
    int64_t duration;
    int64_t average;
    int64_t median;
    int64_t p90;
} Metrics;

StatusCode lex_tokenize(const char *line, LexLine *out);
StatusCode lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out);
const char *lex_find(const LexLine *line, const char *key);
StatusCode lex_permit(const LexLine *line, const char *const *allowed, size_t count);
StatusCode lex_need(const LexLine *line, const char *const *required, size_t count);
StatusCode lex_exact(const LexLine *line, const char *const *names, size_t count);
const char *st_error_name(StatusCode status);

StatusCode dom_parse_title(const char *text, char *out);
StatusCode dom_parse_category(const char *text, char *out);
StatusCode dom_parse_status(const char *text, char *out);
StatusCode dom_build_task(const LexLine *line, Task *out);
StatusCode dom_decode_update(const char *key, const char *value, UpdateValue *out);
StatusCode dom_assign_field(Task *task, const char *key, const UpdateValue *value);

void reg_init(Registry *reg);
StatusCode reg_add(Registry *reg, const Task *task);
Task *reg_get(Registry *reg, int64_t task_id);
bool reg_remove(Registry *reg, int64_t task_id);
size_t reg_count(const Registry *reg);
size_t reg_task_list(Registry *reg, Task **out, size_t capacity);
void reg_counts(const Registry *reg, int64_t *pending, int64_t *planned);
int64_t reg_total_duration(const Registry *reg);
StatusCode reg_snapshot(const Registry *reg, Task **out, size_t *count);
void reg_restore(Registry *reg, const Task *items, size_t count);

void jrn_init(Journal *journal);
StatusCode jrn_capture(Journal *journal, const Registry *reg);
uint64_t jrn_depth(const Journal *journal);
bool jrn_can_rollback(const Journal *journal, int64_t steps);
StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps, size_t *total);
void jrn_free(Journal *journal);

StatusCode ops_register(OperationEngine *engine, const LexLine *line);
StatusCode ops_update(OperationEngine *engine, const LexLine *line);
StatusCode ops_remove(OperationEngine *engine, const LexLine *line);
StatusCode ops_schedule(OperationEngine *engine, const LexLine *line);
StatusCode ops_rollback(OperationEngine *engine, const LexLine *line);

StatusCode srch_read_filter(const LexLine *line, FilterSpec *out);
size_t srch_select(Task **tasks, size_t count, const FilterSpec *spec, Task **out);
StatusCode srch_print_filter(Task **tasks, size_t count, const LexLine *line);

void met_compute(Task **tasks, size_t count, Metrics *out);
void met_print_report(Task **tasks, size_t count);
#endif
