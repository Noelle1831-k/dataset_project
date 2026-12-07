#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define CAPACITY 500
#define VALUE_MIN (-100000)
#define VALUE_MAX 100000
#define HISTORY_LIMIT 200
#define ID_MAX_LEN 16
#define ID_BUF 17
#define TOKEN_MAX 210
#define TOKEN_BUF 64
#define BATCH_MAX 100

typedef struct {
    char id[ID_BUF];
    int value;
} Record;

typedef struct {
    int kind;
    char id[ID_BUF];
    int value;
} InverseOp;

typedef struct {
    InverseOp ops[BATCH_MAX];
    int count;
} HistoryFrame;

typedef struct {
    char ids[CAPACITY][ID_BUF];
    int values[CAPACITY];
    int count;
    int capacity;
    long long version;
} Dataset;

typedef struct {
    HistoryFrame frames[HISTORY_LIMIT];
    int count;
    int limit;
} History;

typedef struct {
    char id[ID_BUF];
    int value;
    long long score;
} Anomaly;

typedef struct {
    int count;
    long long total;
    int minimum;
    int maximum;
    int mean;
    int median;
    int mad;
    int p10;
    int p90;
} Stats;

int tokenize_line(const char *line, char tokens[][TOKEN_BUF], int max);
int ci_equal(const char *left, const char *right);
int parse_integer(const char *token, int *out);
int parse_value(const char *token, int *out);
int parse_bounded(const char *token, int low, int high, int *out);
int parse_id(const char *token, char *out);

void dataset_init(Dataset *ds);
int ds_count(const Dataset *ds);
int ds_index(const Dataset *ds, const char *id);
int ds_get(const Dataset *ds, const char *id, int *out);
void ds_put(Dataset *ds, const char *id, int value);
void ds_remove(Dataset *ds, const char *id);
int ds_can_insert(const Dataset *ds, int extra);
void ds_touch(Dataset *ds);

void make_set(InverseOp *op, const char *id, int value);
void make_del(InverseOp *op, const char *id);
void history_init(History *history);
void hist_push(History *history, const InverseOp *ops, int count);
void hist_replay(Dataset *ds, const HistoryFrame *frame);
int hist_undo(Dataset *ds, History *history);

const char *add_record(Dataset *ds, History *history, const char *id, int value);
const char *set_record(Dataset *ds, History *history, const char *id, int value);
const char *del_record(Dataset *ds, History *history, const char *id);
const char *batch_apply(Dataset *ds, History *history, const Record *entries, int count);
int batch_limit_ok(int size);

int compare_pairs(const void *left, const void *right);
void sort_pairs(Record *pairs, int count);
int in_range(const Record *pair, int low, int high);
int scan_records(const Dataset *ds, int low, int high, Record *out);
int bounds_valid(int low, int high);

long long trunc_div(long long numer, long long denom);
void sort_values(int *values, int count);
int median_of(const int *values, int count);
int percentile_at(const int *values, int count, int percent);
long long score_of(long long deviation, int denominator);
int compare_anomalies(const void *left, const void *right);
int rank_anomalies(Anomaly *list, int count, int limit);

void compute_stats(const Dataset *ds, Stats *stats);
int deviation_scores(const Dataset *ds, long long alpha, Anomaly *out);
int detect_anomalies(const Dataset *ds, long long alpha, int limit, Anomaly *out, int *found);
void format_stats(const Stats *stats, char *buffer, size_t size);
int clamp_value(int value);

void dispatch_line(Dataset *ds, History *history, char tokens[][TOKEN_BUF], int count);
int main(void);

#endif
