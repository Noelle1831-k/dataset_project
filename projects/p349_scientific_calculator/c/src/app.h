#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LIMIT 1000000000LL
#define MAX_NAME 31
#define MAX_VARS 256
#define MAX_HISTORY 1024

typedef struct {
    char name[MAX_NAME + 1];
    long long value;
} Variable;

typedef struct {
    Variable items[MAX_VARS];
    int count;
} Store;

typedef struct {
    int kind;
    char name[MAX_NAME + 1];
    int old_exists;
    long long old_value;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

void store_init(Store *store);
int store_size(const Store *store);
int store_contains(const Store *store, const char *name);
int store_get(const Store *store, const char *name, long long *value);
int store_set(Store *store, const char *name, long long value);
int store_delete(Store *store, const char *name);
long long store_total(const Store *store);
long long store_minimum(const Store *store);
long long store_maximum(const Store *store);

void history_init(History *history);
void history_record_set(History *history, const Store *store, const char *name);
void history_record_delete(History *history, const Store *store, const char *name);
int history_depth(const History *history);
int history_undo(History *history, Store *store);

long long trunc_div(long long a, long long b);
int evaluate_expression(const char *text, const Store *store, long long *out, char *error, size_t error_cap);
void split_command(const char *line, char *command, size_t command_cap, char *rest, size_t rest_cap);
int split_first(const char *text, char *token, size_t token_cap, char *rest, size_t rest_cap);
int valid_name(const char *name);
int parse_count(const char *text);

void cmd_set(Store *store, History *history, const char *name, const char *expression, char *out, size_t out_cap);
void cmd_delete(Store *store, History *history, const char *name, char *out, size_t out_cap);
void cmd_eval(const Store *store, const char *expression, char *out, size_t out_cap);
int query_value(const Store *store, const char *name, long long *value);
void cmd_get(const Store *store, const char *name, char *out, size_t out_cap);
int query_count(const Store *store);
void cmd_top(const Store *store, int limit, char *out, size_t out_cap);
void cmd_stats(const Store *store, char *out, size_t out_cap);
void handle_command(const char *command, const char *rest, Store *store, History *history, char *out, size_t out_cap);

#endif
