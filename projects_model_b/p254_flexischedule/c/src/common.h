#ifndef FLEXI_COMMON_H
#define FLEXI_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_PAIRS 12
#define LEX_KEY 32
#define LEX_VALUE 64
#define LEX_COMMAND 32
#define DOM_TITLE 25
#define DOM_TOKEN 16
#define REG_MAX_TASKS 512
#define MET_LINE 256
#define MET_REPORT 512

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char key[LEX_KEY];
    char value[LEX_VALUE];
} Pair;

typedef struct {
    char command[LEX_COMMAND];
    Pair pairs[LEX_MAX_PAIRS];
    int pair_count;
    char error[DOM_TOKEN];
    bool blank;
} Parsed;

typedef struct {
    int id;
    char title[DOM_TITLE];
    int priority;
    int duration;
    int window_start;
    int window_end;
    char category[DOM_TOKEN];
    char status[DOM_TOKEN];
    int slot_start;
} Task;

typedef struct {
    bool has_title, has_priority, has_duration, has_window, has_category, has_status;
    char title[DOM_TITLE], category[DOM_TOKEN], status[DOM_TOKEN];
    int priority, duration, window_start, window_end;
} TaskPatch;

typedef struct {
    bool has_category, has_status, has_priority, has_priority_min, has_priority_max;
    bool has_window, has_min_slack;
    char category[DOM_TOKEN], status[DOM_TOKEN];
    int priority, priority_min, priority_max, window_start, window_end, min_slack;
} FilterSpec;

typedef struct {
    bool ok;
    char code[DOM_TOKEN];
    char message[MET_LINE];
} Reply;

typedef struct {
    Task items[REG_MAX_TASKS];
    int count;
} Registry;

typedef struct {
    Task *items;
    int count;
} Snapshot;

typedef struct {
    Snapshot *entries;
    int depth;
    int capacity;
    Registry *registry;
} Journal;

void lex_tokenize(const char *line, Parsed *parsed);
bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_parse_window(const char *text, int *start, int *end);
bool lex_parse_title(const char *text, char *out);
const char *lex_pair(const Parsed *parsed, const char *key);
bool lex_require(const Parsed *parsed, const char *const *keys, int count);

bool dom_is_category(const char *text);
bool dom_is_status(const char *text);
int dom_slot_end(const Task *task);
int dom_slack(const Task *task);
bool dom_occupies(const Task *task);
bool dom_overlaps(int start_a, int end_a, int start_b, int end_b);
StatusCode dom_validate(const Task *task);

void reg_init(Registry *registry);
int reg_find(const Registry *registry, int id);
Task *reg_get(Registry *registry, int id);
bool reg_has(const Registry *registry, int id);
bool reg_add(Registry *registry, const Task *task);
bool reg_replace(Registry *registry, const Task *task);
bool reg_remove(Registry *registry, int id);
void reg_sorted(const Registry *registry, Task *out, int *count);
void reg_active(const Registry *registry, Task *out, int *count);
Snapshot reg_snapshot(const Registry *registry);
void reg_restore(Registry *registry, const Snapshot *snapshot);

void jrn_init(Journal *journal, Registry *registry);
bool jrn_record(Journal *journal, Snapshot snapshot);
bool jrn_rollback(Journal *journal, int steps, Reply *reply);
void jrn_free(Journal *journal);

Reply ops_register(Registry *registry, Journal *journal, const Task *task);
Reply ops_update(Registry *registry, Journal *journal, int id, const TaskPatch *patch);
Reply ops_remove(Registry *registry, Journal *journal, int id);

void srch_filter(const Task *tasks, int count, const FilterSpec *spec, Task *out, int *out_count);
void srch_leaderboard(const Task *tasks, int count, const char *metric, int rank_count,
                      const char *category, const char *status, Task *out, int *out_count);
int srch_metric_value(const Task *task, const char *metric);

void met_render_task(const Task *task, char *out, size_t capacity);
void met_render_rank(int position, const Task *task, const char *metric, int value,
                     char *out, size_t capacity);
void met_report(const Task *tasks, int count, char *out, size_t capacity);

#endif
