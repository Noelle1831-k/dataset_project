#ifndef GRADIENT_APP_H
#define GRADIENT_APP_H

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GRADIENTS 64
#define MAX_STOPS 8
#define HISTORY_LIMIT 128
#define TOP_LIMIT 64
#define DARK_LIMIT 128
#define ID_MAX 16
#define OUT_MAX 80
#define OUT_LINE 200
#define MAX_TOKENS 32

typedef struct Stop {
    int pos;
    int r;
    int g;
    int b;
} Stop;

typedef struct Gradient {
    char gid[ID_MAX + 1];
    int type;
    int angle;
    int opacity;
    Stop stops[MAX_STOPS];
    int stop_count;
} Gradient;

typedef struct Store {
    Gradient items[MAX_GRADIENTS];
    int count;
} Store;

typedef struct Snapshot {
    Gradient items[MAX_GRADIENTS];
    int count;
} Snapshot;

typedef struct History {
    Snapshot *slots;
    int start;
    int count;
} History;

typedef struct RankRow {
    int value;
    char gid[ID_MAX + 1];
} RankRow;

typedef struct Out {
    char lines[OUT_MAX][OUT_LINE];
    int count;
} Out;

int split_tokens(char *line, char **toks, int max_toks);
int parse_int(const char *tok, int *value);
int in_range(int value, int low, int high);
int valid_id(const char *tok);
int norm_hex(const char *tok, char *out);
int pick_option(const char *tok, const char *const *opts, int nopts);

void rgb_of(const char *hx, int *r, int *g, int *b);
int lum_of(int r, int g, int b);
int gradient_find(const Store *store, const char *gid);
int store_create(Store *store, const char *gid, int type, int angle, int opacity);
int store_remove(Store *store, const char *gid);
void store_snapshot(const Store *store, Snapshot *snap);
void store_restore(Store *store, const Snapshot *snap);
int stop_index(const Gradient *g, int pos);
int put_stop(Gradient *g, int pos, const char *hx);
int stop_count(const Gradient *g);
int span_width(const Gradient *g);
int mean_lum(const Gradient *g);
void sorted_stops(const Gradient *g, Stop *out);

void handle_def(Store *store, History *hist, char **args, int argc, Out *out);
void handle_stop(Store *store, History *hist, char **args, int argc, Out *out);
void handle_set(Store *store, History *hist, char **args, int argc, Out *out);
void handle_del(Store *store, History *hist, char **args, int argc, Out *out);

void history_push(History *hist, const Store *store);
int history_undo(Store *store, History *hist, int k);
void handle_undo(Store *store, History *hist, char **args, int argc, Out *out);

int match_filter(const Gradient *g, const char *flt);
int candidate_indices(const Store *store, const char *flt, int *out);
int coverage_index(const Stop *stops, int n, int pos);
int filtered_stop_total(const Store *store, const char *flt);

int metric_value(const Gradient *g, const char *metric);
int rank_rows(const Store *store, const char *flt, const char *metric, RankRow *rows);
void handle_top(const Store *store, char **args, int argc, Out *out);

void hex_of(int r, int g, int b, char *out);
int lerp_channel(int a, int b, int num, int den);
void sample_lines(const Gradient *g, int n, Out *out);
void handle_sample(const Store *store, char **args, int argc, Out *out);
void stats_lines(const Store *store, Out *out);

void out_push(Out *out, const char *text);
void out_pushf(Out *out, const char *fmt, ...);
void dispatch_command(Store *store, History *hist, char **toks, int ntok, Out *out);

#endif
