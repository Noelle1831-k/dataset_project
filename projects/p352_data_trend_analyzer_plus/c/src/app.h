#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SERIES 100
#define MAX_POINTS 2000
#define ID_CAP 16
#define LABEL_CAP 24
#define OP_CAP 16
#define HISTORY_LIMIT 200
#define INTEGER_BASE 1000

#define REQ_BLANK 0
#define REQ_CALL 1
#define REQ_ERROR 2

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    char id[ID_CAP];
    char label[LABEL_CAP];
    Point *points;
    int count;
    int cap;
} Series;

typedef struct {
    Series *items;
    int count;
    int cap;
} Store;

typedef struct {
    char op[OP_CAP];
    Store snap;
} HistoryEntry;

typedef struct {
    HistoryEntry *entries;
    int count;
    int cap;
} History;

typedef struct {
    int kind;
    char cmd[16];
    char id[ID_CAP];
    char label[LABEL_CAP];
    long long x;
    long long y;
    long long lo;
    long long hi;
    long long steps;
    long long k;
    const char *err;
} Request;

typedef struct {
    int n;
    long long sum;
    long long min;
    long long max;
    long long mean;
    long long median;
    long long mad;
} Stats;

typedef struct {
    int n;
    long long slope;
    const char *dir;
} Trend;

typedef struct {
    char id[ID_CAP];
    long long slope;
} RankRow;

/* parser.c */
int parse_int_arg(const char *text, long long low, long long high, long long *out);
bool valid_id(const char *text);
bool valid_name(const char *text);
int command_arity(const char *cmd, int *arity);
int parse_line(const char *line, Request *req);

/* store.c */
void store_init(Store *st);
void store_free(Store *st);
Series *store_find(Store *st, const char *id);
int store_create_series(Store *st, const char *id, const char *label);
int point_find(const Series *sr, int x);
int point_set(Store *st, const char *id, int x, int y);
int point_drop(Store *st, const char *id, int x);
int series_sorted(const Series *sr, Point **out);
int series_count(const Series *sr);
void store_ids_sorted(const Store *st, Series **out);
void store_clone(Store *dst, const Store *src);

/* mutations.c */
const char *apply_create(Store *st, History *hist, const char *id, const char *label);
const char *apply_add(Store *st, History *hist, const char *id, int x, int y);
const char *apply_del(Store *st, History *hist, const char *id, int x);

/* history.c */
void history_init(History *h);
void history_record(History *h, const Store *st, const char *op);
int history_undo(History *h, Store *st, char *op_out, size_t cap);
void history_clear(History *h);

/* query.c */
int lower_bound(const Point *pts, int n, int target);
int query_list(const Store *st, Series **out);
int query_range(const Store *st, const char *id, int lo, int hi, Point **out);

/* ranking.c */
int rank_series(const Store *st, int limit, RankRow *out);

/* analytics.c */
long long div_trunc(long long a, long long b);
int compute_stats(const Series *sr, Stats *out);
int compute_trend(const Series *sr, Trend *out);
int forecast(const Series *sr, int steps, Point *out);

#endif
