#ifndef ART_RENDERER_APP_H
#define ART_RENDERER_APP_H

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LAYERS 64
#define MAX_DIM 64
#define MAX_PIXELS 4096
#define MAX_HISTORY 256
#define MAX_ID_LEN 24
#define MAX_ID_BUF 32
#define MAX_OUT_LINES 80
#define MAX_LINE_LEN 200
#define INK_LEVEL 127
#define SEED_MOD 2147483647LL
#define SEED_MUL 48271LL
#define MAX_TOKENS 24

typedef struct {
    char lid[MAX_ID_BUF];
    int w;
    int h;
    int base;
    int texture;
    int stroke;
    int edits;
    char palette[8];
    int pixels[MAX_PIXELS];
} Layer;

typedef struct {
    char kind[8];
    char lid[MAX_ID_BUF];
    int present;
    Layer layer;
} Snapshot;

typedef struct {
    Layer layers[MAX_LAYERS];
    int count;
    Snapshot history[MAX_HISTORY];
    int hist_count;
} Store;

typedef struct {
    int count;
    int low;
    int high;
    int total;
    int ink;
} Metrics;

typedef struct {
    int score;
    char lid[MAX_ID_BUF];
} RankEntry;

typedef struct {
    char lines[MAX_OUT_LINES][MAX_LINE_LEN];
    int count;
} OutBuf;

/* parser.c */
int tokenize_line(char *line, char *tokens[], int max_tokens);
int is_ascii_alnum(char ch);
int is_valid_id(const char *tok);
int parse_int(const char *tok, int *value);
const char *parse_in_range(const char *tok, int low, int high, int *value);
void uppercase_copy(const char *src, char *dst, size_t cap);
int streq_ci(const char *a, const char *b);
const char *match_enum(const char *tok, const char *const *allowed, int count);
int trunc_div(int numerator, int denominator);
int clamp_int(int value, int low, int high);

/* store.c */
long long id_seed(const char *lid);
void seed_pixels(const char *lid, int total, int base, int texture, int *pixels);
void layer_init(Layer *layer, const char *lid, int w, int h, int base, int texture, int stroke);
void layer_copy(Layer *dst, const Layer *src);
Layer *store_find(Store *store, const char *lid);
void store_insert(Store *store, const Layer *layer);
int store_drop(Store *store, const char *lid);
int store_size(const Store *store);
void store_record(Store *store, const char *kind, const char *lid, const Layer *layer);
void store_restore(Store *store, const Snapshot *entry);
int store_history_size(const Store *store);

/* mutations.c */
int neighbor_avg(const int *pixels, int w, int h, int x, int y, int radius);
void filter_targets(const Layer *layer, const char *kind, int strength, int *targets);
void handle_create(Store *store, char *args[], int argc, OutBuf *out);
void handle_set(Store *store, char *args[], int argc, OutBuf *out);
void handle_filter(Store *store, char *args[], int argc, OutBuf *out);
void handle_palette(Store *store, char *args[], int argc, OutBuf *out);
void handle_del(Store *store, char *args[], int argc, OutBuf *out);

/* history.c */
void handle_undo(Store *store, char *args[], int argc, OutBuf *out);
int undo_steps(Store *store, int steps);

/* query.c */
void scan_layer(const Layer *layer, Metrics *metrics);
void sorted_values(const Layer *layer, int *values);
int ink_bps(const Metrics *metrics);
void layer_header(const Layer *layer, char *buf, size_t cap);

/* ranking.c */
int compute_score(const Layer *layer, const Metrics *metrics);
void handle_rank(Store *store, char *args[], int argc, OutBuf *out);

/* analytics.c */
void out_reset(OutBuf *out);
void out_add(OutBuf *out, const char *text);
void out_addf(OutBuf *out, const char *fmt, ...);
void out_err(OutBuf *out, const char *code);
int median_of(const int *values, int size);
int variance_of(const int *values, int size, int mean);
void handle_stats(Store *store, char *args[], int argc, OutBuf *out);

/* main.c */
int dispatch(Store *store, char *tokens[], int count, OutBuf *out);
int run_stream(void);

#endif
