#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 4096
#define MAX_HISTORY 100
#define TITLE_LEN 64
#define LINE_BUF 512
#define MAX_TOKENS 8
#define BUCKET 120
#define BUCKETS 12
#define DAY_MINUTES 1440

typedef struct {
    int id;
    char title[TITLE_LEN];
    int priority;
    int duration;
    int slot;
    int progress;
} Task;

typedef struct {
    int count;
    int capacity;
    Task *tasks;
} Store;

typedef struct {
    char op[16];
    int count;
    Task *tasks;
} Snapshot;

typedef struct {
    Snapshot entries[MAX_HISTORY];
    int count;
    int head;
} History;

typedef struct {
    char tokens[MAX_TOKENS][TITLE_LEN];
    int count;
} TokenList;

int parse_int(const char *token, int *value);
int is_status_name(const char *name);
int is_field_name(const char *name);
int line_is_blank(const char *line);
int split_tokens(const char *line, TokenList *out);

int store_init(Store *store);
void store_destroy(Store *store);
int store_find(const Store *store, int id);
int store_add(Store *store, const Task *task);
int store_remove(Store *store, int id);
int store_free_slot(const Store *store, int index, int start);
int store_sorted(Store *store, Task **out);

int task_end(const Task *task);
int task_status(const Task *task);
const char *status_name(int status);

int history_init(History *history, int capacity);
void history_destroy(History *history);
int history_push(History *history, const Store *store, const char *op);
int history_pop(History *history, Store *store, char *op, int op_size);
void cmd_undo(Store *store, History *history, const TokenList *tokens);

void cmd_add(Store *store, History *history, const TokenList *tokens);
void cmd_set(Store *store, History *history, const TokenList *tokens);
void cmd_del(Store *store, History *history, const TokenList *tokens);
void cmd_alloc(Store *store, History *history, const TokenList *tokens);
void cmd_progress(Store *store, History *history, const TokenList *tokens);
void cmd_query(const Store *store, const TokenList *tokens);
void cmd_recommend(const Store *store, const TokenList *tokens);
void cmd_stats(const Store *store, const TokenList *tokens);
void cmd_report(const Store *store, const TokenList *tokens);

int recommend_score(const Task *task);
int compare_id(const Task *left, const Task *right);
int compare_recommend(const Task *left, const Task *right);
int compare_query(const Task *left, const Task *right);
int compare_alloc(const Task *left, const Task *right);
void sort_tasks(Task **items, int count, int (*compare)(const Task *left, const Task *right));

int average_hundredths(int total, int count);
void format_average(int total, int count, char *buffer, int size);
void load_buckets(const Task *tasks, int count, int *buckets);
void busiest_bucket(const int *buckets, int *minute, int *best);
int greedy_allocate(Task **pending, int count, int *interval_starts, int *interval_ends,
                    int *interval_count, Task **assigned, int *last_end);

void dispatch(Store *store, History *history, const TokenList *tokens);

#endif
