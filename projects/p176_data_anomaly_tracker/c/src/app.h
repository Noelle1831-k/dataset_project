#ifndef APP_H
#define APP_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SERIES 100
#define MAX_POINTS 2000
#define MAX_SNAPSHOTS 50
#define MAX_TOKENS 8
#define OUT_SIZE 8192

typedef struct {
    long long ts;
    long long value;
} Point;

typedef struct {
    char id[21];
    int window;
    long long threshold_bp;
    Point *points;
    int point_count;
    int point_cap;
} Series;

typedef struct {
    char aid[16];
    char sid[21];
    long long ts;
    long long value;
    long long score;
    int acked;
} Anomaly;

typedef struct {
    Series series[MAX_SERIES];
    int series_count;
    Anomaly *anomalies;
    int anomaly_count;
    long long next_anomaly;
} Snapshot;

typedef struct {
    Series series[MAX_SERIES];
    int series_count;
    Anomaly *anomalies;
    int anomaly_count;
    int anomaly_cap;
    long long next_anomaly;
    Snapshot snapshots[MAX_SNAPSHOTS];
    int snapshot_count;
} State;

typedef struct {
    char text[512];
    char *items[MAX_TOKENS];
    int count;
} TokenList;

long long parse_int(const char *text, int *ok);
int valid_id(const char *text);
void tokenize(const char *line, TokenList *tokens);
int parse_bounds(const TokenList *tokens, int index, long long *low, long long *high);
void state_init(State *state);
void state_free(State *state);
int find_series(State *state, const char *id);
int find_point(Series *series, long long timestamp);
int insert_point(Series *series, Point point);
int find_anomaly(State *state, const char *aid);
int find_anomaly_at(State *state, const char *sid, long long ts);
void clone_core(Snapshot *dst, const State *src);
void free_snapshot(Snapshot *snap);
void restore_core(State *state, Snapshot *snap);
long long trunc_div(long long num, long long den);
void take_snapshot(State *state);
void undo(State *state, char *out, int cap);
void create_series(State *state, const TokenList *tokens, char *out, int cap);
void delete_series(State *state, const TokenList *tokens, char *out, int cap);
void observe(State *state, const TokenList *tokens, char *out, int cap);
void analyze(State *state, const TokenList *tokens, char *out, int cap);
void acknowledge(State *state, const TokenList *tokens, char *out, int cap);
void query_range(State *state, Series *series, long long low, long long high,
                 char *out, int cap);
void range_summary(const Point *points, int count, long long *low,
                   long long *high, long long *mean);
void global_stats(State *state, char *out, int cap);
void rank_series(State *state, const TokenList *tokens, char *out, int cap);
#endif
