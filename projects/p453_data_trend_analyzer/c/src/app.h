#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SERIES 512
#define MAX_POINTS 4096
#define MAX_VALUES 512
#define MAX_HISTORY 10000
#define MAX_NAME 24
#define MAX_LINE 16384
#define MAX_ARGS 8

typedef struct Series {
    int id;
    char name[MAX_NAME + 1];
    int *values;
    size_t len;
    size_t cap;
} Series;

typedef struct Store {
    Series **items;
    size_t len;
    size_t cap;
} Store;

typedef struct SetInfo {
    int pos;
    int old_value;
    size_t old_len;
} SetInfo;

typedef struct Trend {
    size_t window;
    int first;
    int last;
    int delta;
    long long gross;
    long long score;
    long long vol;
    int dir;
} Trend;

typedef struct Stats {
    int series;
    long long points;
    long long mean_len;
    int median;
    int up;
    int down;
    int flat;
    int best;
    long long best_score;
} Stats;

typedef struct HistoryRec {
    int kind;
    int id;
    size_t pos;
    int old_value;
    size_t old_len;
    Series *deleted;
} HistoryRec;

typedef struct History {
    HistoryRec *items;
    size_t len;
    size_t cap;
} History;

typedef struct RankEntry {
    Series *series;
    Trend trend;
} RankEntry;

void series_free(Series *series);
int store_init(Store *store);
void store_free(Store *store);
Series *store_find(Store *store, int id);
Series *store_create(Store *store, int id, const char *name, const int *values,
                     size_t count);
bool store_erase(Store *store, int id);
Series *store_detach(Store *store, int id);
bool store_restore(Store *store, Series *series);
size_t store_total_points(const Store *store);

int mutation_create(Store *store, int id, const char *name, const int *values,
                    size_t count, char *error);
bool mutation_set(Store *store, int id, int pos, int value, SetInfo *info,
                  char *error);
Series *mutation_delete(Store *store, int id, char *error);

int history_init(History *history);
void history_free(History *history);
int history_push_create(History *history, int id);
int history_push_set(History *history, int id, const SetInfo *info);
int history_push_delete(History *history, Series *series);
bool history_undo(History *history, Store *store, char *error, size_t *count);

int query_classify(long long score);
int query_direction(const char *text);
bool query_accepts(long long score, int direction);

Trend analytics_trend(const Series *series, size_t window);
Stats analytics_stats(const Store *store);

size_t ranking_entries(const Store *store, int direction, size_t limit,
                       RankEntry *out, size_t max_entries);

void trim_line(char *line);
int split_tokens(char *line, char **tokens, int max_tokens);
int parse_int(const char *text, int low, int high, int *out, char *error);
int validate_name(const char *text, char *error);
int parse_values(const char *csv, int **out, size_t *count, char *error);

#endif
