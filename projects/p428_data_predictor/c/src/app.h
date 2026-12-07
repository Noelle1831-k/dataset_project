#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define APP_CAPACITY 10000
#define TOKEN_COUNT 10
#define TOKEN_SIZE 32
#define ID_MIN 1
#define ID_MAX 1000000000
#define VALUE_MIN (-100000)
#define VALUE_MAX 100000

typedef struct {
    int id;
    long long x1;
    long long x2;
    long long y;
} Row;

typedef struct {
    Row *rows;
    int len;
    int cap;
} Store;

typedef struct {
    int kind;
    int id;
    Row old_row;
} HistoryAction;

typedef struct {
    HistoryAction *actions;
    int len;
    int cap;
} History;

typedef struct {
    int id;
    long long y;
    long long distance;
} Neighbor;

typedef struct {
    int count;
    long long mean_x1;
    long long mean_x2;
    long long mean_y;
    int median_y;
    int min_y;
    int max_y;
} Stats;

int tokenize_line(const char *line, char tokens[][TOKEN_SIZE], int max_tokens);
bool parse_int_bounded(const char *text, long long low, long long high,
                       long long *value);
bool parse_id(const char *text, int *value);
bool parse_value(const char *text, int *value);
bool parse_k(const char *text, int *value);

bool store_init(Store *store);
void store_free(Store *store);
int store_size(const Store *store);
Row *store_find(Store *store, int record_id);
bool store_add(Store *store, const Row *row);
bool store_replace(Store *store, const Row *row);
bool store_remove(Store *store, int record_id);

const char *mut_add(Store *store, History *history, int record_id,
                    int x1, int x2, int y);
const char *mut_update(Store *store, History *history, int record_id,
                       int x1, int x2, int y);
const char *mut_delete(Store *store, History *history, int record_id);

bool history_init(History *history);
void history_free(History *history);
bool history_record_add(History *history, int record_id);
bool history_record_update(History *history, const Row *old_row);
bool history_record_delete(History *history, const Row *old_row);
const char *history_undo(Store *store, History *history);

bool in_range(const Row *row, int low, int high);
void query_command(Store *store, int low, int high);

long long squared_distance(const Row *row, int x1, int x2);
void predict_command(Store *store, int k, int x1, int x2);

long long floor_div(long long total, long long count);
void stats_snapshot(Store *store, Stats *stats);
void stats_command(Store *store);

#endif
