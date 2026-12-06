
#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GFX_MAX_DIM 4096
#define GFX_MAX_ADJUST 100
#define GFX_MAX_ID 16
#define GFX_MAX_TOKEN 12
#define GFX_MAX_HISTORY 32
#define GFX_MAX_TOKENS 64
#define GFX_ID_CAP 17
#define GFX_TAG_CAP 13
#define GFX_PARENT_CAP 40

typedef struct Layer {
    char id[GFX_ID_CAP];
    char parent[GFX_PARENT_CAP];
    char tag[GFX_TAG_CAP];
    char shape[GFX_TAG_CAP];
    long long w;
    long long h;
    long long bright;
    long long contrast;
    long long pixels;
    long long rev;
    long long font;
    long long angle;
} Layer;

typedef struct Store {
    Layer *items;
    int count;
    int cap;
} Store;

typedef struct Snapshot {
    Layer *items;
    int count;
} Snapshot;

typedef struct History {
    Store *store;
    Snapshot frames[GFX_MAX_HISTORY];
    int count;
} History;

typedef struct Stats {
    long long n;
    long long total_w;
    long long total_h;
    long long mean_pixels;
    long long median_pixels;
    long long max_pixels;
    long long min_pixels;
    long long mean_bright;
    long long mean_contrast;
} Stats;

int tokenize(char *line, char **tokens, int max_tokens);
bool valid_id(const char *tok);
bool valid_token(const char *tok);
bool parse_int(const char *tok, long long *out);
bool parse_ranged(const char *tok, long long lo, long long hi, long long *out);

Layer build_layer(const char *ident, long long w, long long h);
void store_init(Store *store);
void store_reset(Store *store);
int store_count(const Store *store);
Layer *store_find(Store *store, const char *ident);
bool store_add(Store *store, const Layer *layer);
bool store_remove(Store *store, const char *ident);
int store_collect(const Store *store, Layer *out, int max);
Layer *store_sorted(const Store *store, int *out_count);
Snapshot store_capture(const Store *store);
void store_restore(Store *store, const Snapshot *snap);
void snapshot_free(Snapshot *snap);

void history_init(History *history, Store *store);
void history_push(History *history);
bool history_drop(History *history);
bool history_undo(History *history);
void history_free(History *history);

const char *make_layer(Store *store, const char *ident, const char *w_tok, const char *h_tok);
const char *crop_layer(Store *store, const char *ident, const char *x_tok, const char *y_tok, const char *cw_tok, const char *ch_tok);
const char *resize_layer(Store *store, const char *ident, const char *nw_tok, const char *nh_tok);
const char *rotate_layer(Store *store, const char *ident, const char *deg_tok);
const char *adjust_layer(Store *store, const char *ident, const char *field, const char *delta_tok);
const char *annotate_layer(Store *store, const char *ident, const char *tag, const char *font_tok, const char *shape);
const char *apply_filter(Store *store, const char *ident, const char *kind);

bool prefix_match(const char *value, const char *prefix);
void query_print(const Store *store, const char *tag, const char *prefix);
void show_print(const Layer *layer);
void layer_row(const Layer *layer, char *buf, size_t cap);
void layer_full(const Layer *layer, char *buf, size_t cap);
long long find_duplicates(const Store *store);

long long score_of(const Layer *layer);
int rank_compare(const void *a, const void *b);
Layer *rank_top(const Store *store, long long k, int *out_count);
void rank_print(const Store *store, long long k);
void rank_row(const Layer *layer, char *buf, size_t cap);

long long signed_floor_mean(const long long *values, int n);
long long signed_floor_pair(long long a, long long b);
long long median_of(const long long *values, int n);
Stats summarize(const Store *store);
void stats_print(const Store *store);
void band_counts(const Store *store, long long *out);

#endif
