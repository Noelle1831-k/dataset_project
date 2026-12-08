#ifndef SCHEDULE_TRACKER_COMMON_H
#define SCHEDULE_TRACKER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define TOKEN_MAX 16
#define TOKEN_LEN 128
#define NAME_LEN 33
#define LINE_LEN 4096
#define DAY_MINUTES 1440

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_EMPTY,
    ST_NO_MEMORY
} StatusCode;

typedef struct {
    char text[TOKEN_MAX][TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    int64_t task_id;
    char name[NAME_LEN];
    int64_t start;
    int64_t duration;
    int64_t priority;
} Task;

typedef struct {
    int64_t count;
    int64_t minutes;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t conflicts;
    int64_t utilization;
    int64_t top_id;
} Metrics;

typedef struct {
    Task *tasks;
    size_t count;
} Snapshot;

typedef struct {
    Task *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    Snapshot *entries;
    size_t count;
    size_t capacity;
} Journal;

bool lex_tokens(const char *line, TokenList *tokens);
bool lex_parse_i64(const char *text, int64_t *value);
bool lex_id_ok(int64_t value);
bool lex_name_ok(const char *text);
bool lex_start_ok(int64_t value);
bool lex_duration_ok(int64_t value);
bool lex_priority_ok(int64_t value);
bool lex_window_ok(int64_t start, int64_t end);
bool lex_steps_ok(int64_t value);
bool lex_limit_ok(int64_t value);

void dom_make_task(Task *task, int64_t task_id, const char *name, int64_t start,
                   int64_t duration, int64_t priority);
void dom_build_update(Task *task, const Task *previous, int64_t start,
                      int64_t duration, int64_t priority);
const char *dom_priority_label(int64_t priority);
int64_t dom_finish(const Task *task);
int64_t dom_score(const Task *task);
bool dom_overlaps(const Task *left, const Task *right);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
size_t reg_count(const Registry *registry);
const Task *reg_get(const Registry *registry, int64_t task_id);
bool reg_contains(const Registry *registry, int64_t task_id);
StatusCode reg_add(Registry *registry, const Task *task);
bool reg_replace(Registry *registry, const Task *task);
bool reg_remove(Registry *registry, int64_t task_id);
Task *reg_all_sorted(const Registry *registry, int64_t *out_count);
StatusCode reg_snapshot(const Registry *registry, Snapshot *snapshot);
void snapshot_free(Snapshot *snapshot);
void reg_restore(Registry *registry, const Snapshot *snapshot);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
size_t jrn_depth(const Journal *journal);
StatusCode jrn_record(Journal *journal, const Registry *registry);
int64_t jrn_rollback(Journal *journal, Registry *registry, int64_t steps);

void ops_register(const TokenList *tokens, Registry *registry, Journal *journal,
                  char *out, size_t out_size);
void ops_update(const TokenList *tokens, Registry *registry, Journal *journal,
                char *out, size_t out_size);
void ops_remove(const TokenList *tokens, Registry *registry, Journal *journal,
                char *out, size_t out_size);
void ops_rollback(const TokenList *tokens, Registry *registry, Journal *journal,
                  char *out, size_t out_size);

int64_t srch_filter(const Task *tasks, int64_t count, int64_t from, int64_t to,
                    int64_t min_priority, Task **out);
int64_t srch_leaderboard(const Task *tasks, int64_t count, int64_t limit,
                         Task **out);
bool srch_best(const Task *tasks, int64_t count, Task *out);
void srch_print_filter(const Task *tasks, int64_t count);
void srch_print_leaderboard(const Task *tasks, int64_t count);

void met_compute(const Task *tasks, int64_t count, Metrics *metrics);
int64_t met_median(const int64_t *values, int64_t count);
int64_t met_percentile(const int64_t *values, int64_t count, int64_t numerator,
                       int64_t denominator);
int64_t met_conflicts(const Task *tasks, int64_t count);
void met_render_report(const Registry *registry, char *out, size_t out_size);

#endif
