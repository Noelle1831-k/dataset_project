#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_MAX 48
#define TOKEN_MAX 64
#define MAX_TOKENS 16
#define MAX_ITEMS 4096
#define MAX_HISTORY 256
#define MAX_LINE 8192
#define MAX_OUT 600
#define OUT_LEN 256

typedef struct {
    int sid;
    char name[NAME_MAX + 1];
    int lane;
    int power;
    int games;
    int wins;
    int turns;
} Snapshot;

typedef struct {
    int sid;
    char name[NAME_MAX + 1];
    int lane;
    int power;
    int games;
    int wins;
    int turns;
} Strategy;

typedef struct {
    int lanes;
    int capacity;
    int count;
    Strategy items[MAX_ITEMS];
} Store;

typedef struct {
    char kind;
    Snapshot snap;
} HistoryEntry;

typedef struct {
    int count;
    HistoryEntry entries[MAX_HISTORY];
} History;

typedef struct {
    int count;
    char lines[MAX_OUT][OUT_LEN];
} Output;

int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
int parse_int(const char *tok, int *out);
int in_range(int value, int low, int high);
int valid_name(const char *tok);
void upper_copy(const char *src, char *dst, int cap);
void out_push(Output *out, const char *text);

void store_reset(Store *store, int lanes, int capacity);
int store_count(const Store *store);
Strategy *store_find(Store *store, int sid);
int store_insert(Store *store, const Strategy *strat);
void store_remove(Store *store, int sid);
int store_ordered(const Store *store, Strategy *out);
long store_total_power(const Store *store);

void history_clear(History *history);
int history_push(History *history, char kind, const Snapshot *snap);
int history_undo(History *history, int steps, Store *store);

void add_strategy(Store *store, History *history, char tokens[][TOKEN_MAX], int argc, Output *out);
void move_strategy(Store *store, History *history, char tokens[][TOKEN_MAX], int argc, Output *out);
void delete_strategy(Store *store, History *history, char tokens[][TOKEN_MAX], int argc, Output *out);

void run_query(Store *store, char tokens[][TOKEN_MAX], int argc, Output *out);

int winrate_bp(const Strategy *strat);
int score_of(const Strategy *strat);
void order_rows(Strategy *rows, int n);
int median_power(int *values, int n);
void spread_values(const int *values, int n, int *high, int *low);

void format_eval(const Strategy *strat, char *buf, int cap);
void format_state(const Strategy *strat, char *buf, int cap);
void format_stats(const Store *store, char *buf, int cap);

#endif
