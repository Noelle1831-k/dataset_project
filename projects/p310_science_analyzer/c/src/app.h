#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 4096
#define MAX_HISTORY 10000
#define MAX_ID_LEN 31
#define MAX_METRIC_LEN 31
#define MAX_LINE 1024
#define MAX_TOKENS 12
#define MIN_VALUE (-1000000LL)
#define MAX_VALUE (1000000LL)

typedef struct {
    char ident[MAX_ID_LEN + 1];
    char metric[MAX_METRIC_LEN + 1];
    long long value;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
} Store;

typedef struct {
    char kind[8];
    char ident[MAX_ID_LEN + 1];
    Item item;
    long long old_value;
    bool has_item;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

typedef struct {
    long long count;
    long long total;
    long long minimum;
    long long maximum;
    long long mean;
    long long median;
} Statistics;

int split_tokens(char *line, char **tokens, int max_tokens);
bool parse_integer(const char *text, long long *out, long long low, long long high);
bool valid_id(const char *text);
bool valid_metric(const char *text);
void normalize_metric(const char *src, char *dst, size_t cap);
void uppercase_command(const char *src, char *dst, size_t cap);
bool arity_ok(int count, int expected);

int store_find(Store *store, const char *ident);
bool store_add(Store *store, const Item *item);
bool store_remove(Store *store, const char *ident, Item *removed);
bool store_update(Store *store, const char *ident, long long value, long long *old_value);
void store_restore(Store *store, const Item *item);
int store_for_metric(Store *store, const char *metric, Item **out, int cap);
int store_metrics(Store *store, char names[][MAX_METRIC_LEN + 1], int cap);
int store_size(Store *store);

void history_record_add(History *history, const Item *item);
void history_record_update(History *history, const char *ident, long long old_value);
void history_record_delete(History *history, const Item *item);
bool history_empty(History *history);
bool history_undo(Store *store, History *history, HistoryEntry *action);
int history_depth(History *history);

void cmd_add(Store *store, History *history, const char *ident,
             const char *metric, long long value);
void cmd_update(Store *store, History *history, const char *ident, long long value);
void cmd_delete(Store *store, History *history, const char *ident);
void cmd_undo(Store *store, History *history);

void print_item_lines(Item **items, int count);
void cmd_list(Store *store, const char *metric);
void cmd_rank(Store *store, const char *metric, long long count);
void ranking_sort_desc(Item **items, int count);
void ranking_sort_asc(Item **items, int count);
void ranking_by_deviation(Item **items, int count, long long center);

long long trunc_div(long long numerator, long long denominator);
long long median_of_sorted(const long long *values, int count);
Statistics compute_stats(Store *store, const char *metric);
void cmd_stats(Store *store, const char *metric);
void cmd_outliers(Store *store, const char *metric, long long factor);
void cmd_report(Store *store);

#endif
