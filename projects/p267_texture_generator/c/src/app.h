#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_MAX 16
#define OUT_SIZE 256
#define MAX_TOKENS 24
#define TOKEN_MAX 40
#define MODULUS 1000003
#define BUCKETS 8

typedef struct {
    char id[ID_MAX + 1];
    int w;
    int h;
    int seed;
    int *pixels;
} Layer;

typedef struct {
    Layer *items;
    int count;
    int capacity;
} Store;

typedef struct {
    char id[ID_MAX + 1];
    bool created;
    Layer prev;
} Snapshot;

typedef struct {
    Snapshot *items;
    int count;
    int capacity;
} History;

typedef struct {
    int low;
    int high;
    long long total;
} Totals;

typedef struct {
    int low;
    int high;
    long long total;
    int mean;
    int median;
    int distinct;
    int sum;
} Stats;

typedef struct {
    long long total;
    int high;
    int low;
    int distinct;
    char id[ID_MAX + 1];
} RankRow;

typedef struct {
    int counts[BUCKETS];
} Histogram;

int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int limit);
bool parse_uint(const char *text, long long *out);
bool valid_id(const char *text);
bool in_range(long long value, long long low, long long high);
int clamp_int(int value, int low, int high);

void layer_new(Layer *layer, const char *id, int w, int h, int seed);
void layer_clone(Layer *dst, const Layer *src);
void layer_free(Layer *layer);
int layer_get(const Layer *layer, int x, int y);
void layer_put(Layer *layer, int x, int y, int value);

void store_init(Store *store);
void store_free(Store *store);
Layer *store_find(Store *store, const char *id);
bool store_add(Store *store, const Layer *layer);
bool store_replace(Store *store, const char *id, const Layer *layer);
void store_remove(Store *store, const char *id);

int checksum(const Layer *layer);
Totals totals(const Layer *layer);
int distinct_count(const Layer *layer);

void history_init(History *history);
void history_free(History *history);
void history_record(History *history, const char *id, const Layer *previous);
int history_depth(const History *history);
bool history_can_undo(const History *history, int count);
int history_undo(History *history, Store *store, int count);

void set_err(char *out, const char *code);
void set_ok(char *out, const char *head);
void append_field(char *out, const char *field);

void do_layer(Store *store, History *history, char **args, int argc, char *out);
void do_set(Store *store, History *history, char **args, int argc, char *out);
void do_fill(Store *store, History *history, char **args, int argc, char *out);
void do_noise(Store *store, History *history, char **args, int argc, char *out);
void do_blend(Store *store, History *history, char **args, int argc, char *out);
void do_tile(Store *store, History *history, char **args, int argc, char *out);

Stats layer_stats(const Layer *layer);
Histogram layer_histogram(const Layer *layer);
void stats_line(const Layer *layer, char *out);
void hist_line(const Layer *layer, char *out);

int ranking_rows(const Store *store, RankRow *rows, int limit);
void rank_line(const Store *store, int limit, char *out);

void global_stats(const Store *store, long long out[5]);
void global_line(const Store *store, char *out);

void do_undo(Store *store, History *history, char **args, int argc, char *out);
void dispatch(Store *store, History *history, char **tokens, int argc, char *out);
int run(void);

#endif
