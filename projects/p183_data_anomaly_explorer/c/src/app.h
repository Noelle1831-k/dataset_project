#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID_LEN 16
#define MAX_METRIC_LEN 16
#define VALUE_LIMIT 1000000LL
#define MAX_BP 1000000LL
#define MAX_POINTS 256
#define MAX_TOKENS 12
#define BUFFER_SIZE 8192

typedef struct {
    char id[MAX_ID_LEN + 1];
    char metric[MAX_METRIC_LEN + 1];
    long long value;
} Point;

typedef struct {
    Point items[MAX_POINTS];
    int count;
} Store;

typedef struct {
    char kind[8];
    char id[MAX_ID_LEN + 1];
    char metric[MAX_METRIC_LEN + 1];
    long long old_value;
    long long value;
} HistoryEntry;

typedef struct {
    HistoryEntry *entries;
    int count;
    int capacity;
} History;

typedef struct {
    bool ok;
    char payload[MAX_ID_LEN + 1];
} Outcome;

typedef struct {
    long long n;
    long long sum;
    long long min_value;
    long long max_value;
    long long mean;
    long long median;
    long long mad;
    long long span;
    long long scale;
} Stats;

typedef struct {
    long long score;
    long long dev;
    char id[MAX_ID_LEN + 1];
    long long value;
} RankRow;

int is_ascii_alnum(char ch);
int tokenize(char *line, char **tokens, int max_tokens);
int valid_ident(const char *token, int limit);
int valid_metric(const char *token);
int parse_integer(const char *token, long long *out);
int in_value_range(long long value);
long long trunc_div(long long num, long long den);
int parse_count(const char *token, long long *out);
int parse_bp(const char *token, long long *out);

void store_init(Store *store);
int store_count(const Store *store);
const Point *store_lookup(const Store *store, const char *pid);
int store_insert(Store *store, const char *pid, const char *metric, long long value);
int store_remove(Store *store, const char *pid, Point *out);
int store_overwrite(Store *store, const char *pid, long long value, long long *old_value);
int store_collect(const Store *store, const char *metric, Point *out, int max_out);

void history_init(History *hist);
int history_record(History *hist, const HistoryEntry *entry);
int history_undo(Store *store, History *hist, char *pid_out);
void history_free(History *hist);

Outcome apply_add(Store *store, History *hist, const char *pid, const char *metric,
                  const char *value_token);
Outcome apply_upd(Store *store, History *hist, const char *pid, const char *value_token);
Outcome apply_del(Store *store, History *hist, const char *pid);

int in_bounds(long long value, long long lo, long long hi);
int bounds_ok(long long lo, long long hi);
int select_points(const Store *store, const char *metric, long long lo, long long hi,
                  Point *out, int max_out);
int range_scan(const Store *store, const char *metric, long long lo, long long hi,
               Point *out, int max_out);

Stats describe_metric(const Store *store, const char *metric);
void format_stats(const Stats *stats, char *out, size_t size);
long long deviation(long long value, long long mean);
long long score_bp(long long dev, long long scale);

int rank_top(const Store *store, const char *metric, long long k, RankRow *out, int max_out);
int scan_anomalies(const Store *store, const char *metric, long long bp, long long k,
                   long long *total, RankRow *out, int max_out);

#endif
