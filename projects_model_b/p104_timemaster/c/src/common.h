#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_MAX 12
#define CMD_MAX 16
#define KEY_MAX 16
#define VALUE_MAX 96
#define MAX_ARGS 8
#define MAX_PLAN 16
#define CAPACITY_PER_DAY 480
#define OVERLOAD_LIMIT 600

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { ST_PENDING = 0, ST_DONE, ST_SKIPPED } TaskState;

typedef struct {
    char id[ID_MAX + 1];
    int64_t day;
    int64_t start;
    int64_t dur;
    int64_t pri;
    TaskState state;
} Task;

typedef struct {
    char key[KEY_MAX];
    char value[VALUE_MAX];
} Arg;

typedef struct {
    bool bad;
    char cmd[CMD_MAX];
    Arg args[MAX_ARGS];
    int argc;
} LexResult;

typedef struct {
    Task **items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    char kind[12];
    char tid[ID_MAX + 1];
    bool had_before;
    Task before;
} JournalEntry;

typedef struct {
    JournalEntry *items;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OpsEngine;

typedef struct {
    const Task *task;
    int64_t at;
} PlanSlot;

typedef struct {
    PlanSlot slots[MAX_PLAN];
    int count;
    int64_t total;
    int64_t finish;
    int64_t score;
} PlanResult;

typedef struct {
    int64_t day;
    int64_t score;
    int64_t done;
    int64_t total;
} RankRow;

typedef struct {
    const char *scope;
    int64_t count;
    int64_t minutes;
    int64_t done;
    int64_t pending;
    int64_t skipped;
    int64_t util;
    int64_t median;
    int64_t p90;
    int64_t eff;
} ReportStats;

void lex_line(const char *line, LexResult *out);
void lex_print_error(const char *code);
bool lex_decode_int(const char *text, int64_t *out);
bool lex_valid_id(const char *text);
const char *lex_arg(const LexResult *args, const char *key);
bool lex_reject_unknown(const LexResult *args, const char *const *allowed, int allowed_count);
const char *lex_missing(const LexResult *args, const char *const *keys, int key_count);

bool dom_in_range(int64_t value, int64_t lo, int64_t hi);
bool dom_range_ok(const char *field, int64_t value);
const char *dom_state_name(TaskState state);
bool dom_parse_state(const char *text, TaskState *out);
int64_t dom_end(const Task *task);
bool dom_overlaps(const Task *a, const Task *b);
Task dom_task_make(const char *id, int64_t day, int64_t start, int64_t dur, int64_t pri);

void reg_init(Registry *registry);
bool reg_has(const Registry *registry, const char *id);
Task *reg_find(const Registry *registry, const char *id);
bool reg_insert(Registry *registry, const Task *task);
bool reg_replace(Registry *registry, const Task *task);
bool reg_remove(Registry *registry, const char *id);
int64_t reg_day_load(const Registry *registry, int64_t day);
void reg_free(Registry *registry);

void jrn_init(Journal *journal);
bool jrn_record(Journal *journal, const char *kind, const char *tid, bool had_before, const Task *before);
size_t jrn_size(const Journal *journal);
int64_t jrn_rollback(Journal *journal, Registry *registry, int64_t requested);
void jrn_free(Journal *journal);

void ops_init(OpsEngine *engine, Registry *registry, Journal *journal);
StatusCode ops_add_task(OpsEngine *engine, const LexResult *args);
StatusCode ops_update(OpsEngine *engine, const LexResult *args);
StatusCode ops_remove(OpsEngine *engine, const LexResult *args);

size_t srch_select_plan(const Registry *registry, int64_t day, int64_t limit, const Task **out);
PlanResult srch_build_plan(const Task *const *tasks, size_t count);
int64_t srch_task_score(const Task *task);
size_t srch_leaderboard(const Registry *registry, int64_t limit, bool has_day, int64_t day_filter, RankRow *rows);
void srch_print_plan(int64_t day, const PlanResult *plan);
void srch_print_leaderboard(const RankRow *rows, size_t count);

int64_t met_lower_median(const int64_t *values, size_t count);
int64_t met_nearest_rank(const int64_t *values, size_t count, int64_t pct);
ReportStats met_build_report(Task *const *items, size_t count, const char *scope, int64_t day_count);
void met_print_report(const ReportStats *stats);

#endif
