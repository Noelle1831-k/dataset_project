#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>

#define MAX_TASKS 128
#define HISTORY_LIMIT 256
#define TOKEN_MAX 64
#define MAX_TOKENS 16
#define LINE_TEXT 160
#define RESULT_MAX 160
#define DAY_LIMIT 1000000000LL
#define UNIT_LIMIT 1000000LL

typedef struct {
    int tid;
    int deadline;
    int priority;
    int effort;
    int progress;
    int done_day;
} Task;

typedef struct {
    int today;
    int count;
    Task tasks[MAX_TASKS];
} Store;

typedef struct {
    int today;
    int count;
    Task tasks[MAX_TASKS];
} StoreSnapshot;

typedef struct {
    StoreSnapshot frames[HISTORY_LIMIT];
    int count;
} History;

typedef struct {
    char lines[RESULT_MAX][LINE_TEXT];
    int count;
} Result;

void result_clear(Result *result);
void result_add(Result *result, const char *format, ...);
int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
int is_int_token(const char *token);
int parse_integer(const char *token, long long *value);
int parse_bounded(const char *token, long long low, long long high, long long *value);
int valid_arity(int token_count, int expected);
void to_upper(char *text);
void to_lower(char *text);

void task_init(Task *task, int tid, int deadline, int priority, int effort);
const char *task_status(const Task *task, int today);
void store_init(Store *store, int today);
void store_reset(Store *store, int today);
int store_count(const Store *store);
Task *store_get(Store *store, int tid);
int store_insert(Store *store, const Task *task);
int store_remove(Store *store, int tid);
void store_ordered(const Store *store, Task *out);
void take_snapshot(const Store *store, StoreSnapshot *snap);
void restore_snapshot(Store *store, const StoreSnapshot *snap);

void history_init(History *history);
void history_clear(History *history);
void history_record(History *history, Store *store);
int history_depth(const History *history);
int history_undo(History *history, Store *store);

void cmd_init(Store *store, History *history, char tokens[][TOKEN_MAX],
    int token_count, Result *result);
void cmd_add(Store *store, History *history, char tokens[][TOKEN_MAX],
    int token_count, Result *result);
void cmd_log(Store *store, History *history, char tokens[][TOKEN_MAX],
    int token_count, Result *result);
void cmd_del(Store *store, History *history, char tokens[][TOKEN_MAX],
    int token_count, Result *result);
void cmd_day(Store *store, History *history, char tokens[][TOKEN_MAX],
    int token_count, Result *result);
void cmd_undo(Store *store, History *history, char tokens[][TOKEN_MAX],
    int token_count, Result *result);

void format_task(const Task *task, int today, char *out, size_t capacity);
void report_all(Store *store, Result *result);
void report_open(Store *store, Result *result);
void report_done(Store *store, Result *result);
void report_overdue(Store *store, Result *result);
void report_due(Store *store, char tokens[][TOKEN_MAX], int token_count,
    Result *result);
void report_task(Store *store, char tokens[][TOKEN_MAX], int token_count,
    Result *result);
void report_top(Store *store, char tokens[][TOKEN_MAX], int token_count,
    Result *result);
void report_stats(Store *store, Result *result);

void handle_command(Store *store, History *history, char tokens[][TOKEN_MAX],
    int token_count, int *ready, Result *result);

#endif
