#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SCORE_SCALE 1000
#define LATE_PENALTY 50
#define MAX_RANK 512
#define MAX_TASKS 512
#define MAX_INDEX 768
#define MAX_HISTORY 128
#define MAX_INT_VALUE 1000000000
#define MAX_BUDGET 100000000
#define NO_DAY (-1)

#define MAX_WORD 32
#define MAX_TOKEN 64
#define MAX_TOKENS 12
#define MAX_LINE_LEN 256
#define MAX_LINES (MAX_TASKS + 4)

#define STATUS_OPEN "OPEN"
#define STATUS_ACTIVE "ACTIVE"
#define STATUS_DONE "DONE"

typedef struct {
    char tid[MAX_WORD + 1];
    char name[MAX_WORD + 1];
    char category[MAX_WORD + 1];
    int deadline;
    int estimate;
    int spent;
    char status[8];
    int done_day;
} Task;

typedef struct {
    char tid[MAX_WORD + 1];
    int pos;
} IndexEntry;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
    IndexEntry index[MAX_INDEX];
    int index_count;
} Store;

typedef struct {
    Task tasks[MAX_TASKS];
    int count;
} Frame;

typedef struct {
    Frame frames[MAX_HISTORY];
    int count;
    int undos;
} History;

typedef struct {
    bool ok;
    char code[8];
    char lines[MAX_LINES][MAX_LINE_LEN];
    int nlines;
    bool keep_frame;
} Outcome;

void task_init(Task *task, const char *tid, const char *name,
               const char *category, int deadline, int estimate);
bool task_finished(const Task *task);
bool task_overdue(const Task *task);

void store_init(Store *store);
int store_size(const Store *store);
int store_lookup(Store *store, const char *tid);
Task *store_find(Store *store, const char *tid);
bool store_has(Store *store, const char *tid);
bool store_insert(Store *store, const Task *task);
int store_remove(Store *store, const char *tid);
void store_rebuild_index(Store *store);
void store_status_counts(Store *store, int *open_count,
                         int *active_count, int *done_count);

void history_init(History *history);
int history_depth(const History *history);
void history_record(History *history, const Store *store);
void history_discard(History *history);
int history_undo(History *history, Store *store);
void history_reset(History *history);

int tokenize_line(const char *line, char tokens[MAX_TOKENS][MAX_TOKEN + 1]);
bool is_word(const char *token);
bool parse_integer(const char *token, long long *out);
bool parse_nonneg(const char *token, int *out);
bool parse_positive(const char *token, int *out);
bool parse_filter(const char *token, bool *wildcard);

void outcome_init(Outcome *out);
void outcome_ok(Outcome *out, const char *line);
void outcome_err(Outcome *out, const char *code);
void outcome_add(Outcome *out, const char *line);

void apply_mutation(Store *store, const char *verb,
                    char args[MAX_TOKENS][MAX_TOKEN + 1], int argc,
                    Outcome *out);

int score_of(const Task *task);
int rank_compare(const void *left, const void *right);
int rank_tasks(Task *tasks, int count, int limit, Task *picked);
void run_rank(Store *store, char args[MAX_TOKENS][MAX_TOKEN + 1], int argc,
              Outcome *out);

bool matches_filter(const Task *task, const char *category, bool wild_category,
                    const char *status, bool wild_status);
int select_tasks(Store *store, const char *category, bool wild_category,
                 const char *status, bool wild_status, Task *picked);
int listing_compare(const void *left, const void *right);
int sort_listing(Task *tasks, int count);
void format_task(const Task *task, char *buffer, size_t size);
void run_list(Store *store, char args[MAX_TOKENS][MAX_TOKEN + 1], int argc,
              Outcome *out);

int mean_score(const int *scores, int count);
int median_score(int *scores, int count);
void score_extremes(const int *scores, int count, int *high, int *low);
int due_candidates(Store *store, int day, Task *picked);
int plan_compare(const void *left, const void *right);
void run_stats(Store *store, char args[MAX_TOKENS][MAX_TOKEN + 1], int argc,
               Outcome *out);
void run_plan(Store *store, char args[MAX_TOKENS][MAX_TOKEN + 1], int argc,
              Outcome *out);

void dispatch(Store *store, History *history, const char *verb,
              char args[MAX_TOKENS][MAX_TOKEN + 1], int argc, Outcome *out);
void execute(Store *store, History *history, const char *line, Outcome *out);

#endif
