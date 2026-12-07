#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TS 1000000
#define MAX_BUDGET 1000000
#define MAX_NAME_LEN 16
#define MAX_ALARMS 8
#define HISTORY_DEPTH 64
#define MAX_TASKS 128
#define MAX_TOKENS 8
#define TOKEN_LEN 32

typedef struct {
    int tid;
    char name[MAX_NAME_LEN + 1];
    long long budget;
    long long elapsed;
    long long since;
    long long alarms[MAX_ALARMS];
    int alarm_count;
} Task;

typedef struct {
    Task items[MAX_TASKS];
    int count;
} Store;

typedef struct {
    Store frames[HISTORY_DEPTH];
    int count;
} History;

void tokenize_line(char *line, char tokens[][TOKEN_LEN], int *count);
bool parse_int(const char *text, long long *out);
bool parse_range(const char *text, long long low, long long high,
                 long long *out, const char **error);
bool parse_id(const char *text, int *out, const char **error);
bool valid_name(const char *text);

void store_init(Store *store);
Task *store_get(Store *store, int tid);
int store_add(Store *store, const Task *task);
int store_remove(Store *store, int tid);
long long usage_bps(const Task *task);

void history_init(History *history);
void history_push(History *history, const Store *snapshot);
int history_undo(History *history, Store *store);

int cmd_create(Store *store, char tokens[][TOKEN_LEN], int count);
int cmd_delete(Store *store, char tokens[][TOKEN_LEN], int count);
int cmd_start(Store *store, char tokens[][TOKEN_LEN], int count);
int cmd_stop(Store *store, char tokens[][TOKEN_LEN], int count);
int cmd_alarm(Store *store, char tokens[][TOKEN_LEN], int count);

int cmd_query(Store *store, char tokens[][TOKEN_LEN], int count);
int cmd_rank(Store *store, char tokens[][TOKEN_LEN], int count);
int cmd_stats(Store *store, char tokens[][TOKEN_LEN], int count);

int run_engine(FILE *input);

#endif
