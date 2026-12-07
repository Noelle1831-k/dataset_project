#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_MAX 24
#define ID_BUF 32
#define TOKEN_MAX 32
#define LINE_MAX 2048
#define TILE_MAX 8192
#define HIST_MAX 512
#define BORDER_MAX 64
#define TONE_MAX 255
#define Z_MAX 999
#define DEFAULT_CW 1200
#define DEFAULT_CH 800
#define MAXINT 1099511627776LL

typedef struct {
    char tid[ID_BUF];
    int x;
    int y;
    int w;
    int h;
    int z;
    int border;
    int tone;
} Tile;

typedef struct {
    int cw;
    int ch;
    Tile tiles[TILE_MAX];
    int count;
} Store;

typedef struct {
    int has;
    Tile tile;
} Snapshot;

typedef struct {
    char kind[16];
    Snapshot before;
    Snapshot after;
} Entry;

typedef struct {
    Entry undo_stack[HIST_MAX];
    Entry redo_stack[HIST_MAX];
    int depth;
    int rdepth;
} History;

int split_line(char *line, char **tokens, int max);
int parse_int(const char *tok, long long *out);
int parse_args(char **tokens, int lo, int hi, long long *out, int max);
int in_range(long long value, long long lo, long long hi);
int parse_id(const char *tok);
const char *validate_box(long long x, long long y, long long w, long long h,
                         int cw, int ch);
int tile_area(const Tile *tile);
int tile_outer_area(const Tile *tile);

void store_init(Store *st);
int store_count(const Store *st);
Tile *store_find(Store *st, const char *tid);
Tile *store_get(Store *st, const char *tid);
int store_has(const Store *st, const char *tid);
int store_add(Store *st, const Tile *tile);
void store_drop(Store *st, const char *tid);
void store_put(Store *st, const Tile *tile);
int store_all(const Store *st, Tile *out, int max);
int store_sorted_list(const Store *st, Tile *out, int max);
void snapshot_of(const Store *st, const char *tid, Snapshot *out);
int snapshot_empty(const Snapshot *snap);

const char *do_canvas(Store *st, long long w, long long h);
const char *do_create(Store *st, const char *tid, long long x, long long y,
                      long long w, long long h, long long z, long long border,
                      long long tone);
const char *do_move(Store *st, const char *tid, long long x, long long y);
const char *do_resize(Store *st, const char *tid, long long w, long long h,
                      long long border);
const char *do_delete(Store *st, const char *tid);

void history_init(History *hist);
void history_record(History *hist, const char *kind, const Snapshot *before,
                    const Snapshot *after);
int history_take_undo(History *hist, Entry *out);
int history_take_redo(History *hist, Entry *out);
void history_apply(Store *st, const Entry *entry);

void query_list(const Store *st);
void query_point(const Store *st, long long px, long long py);
int query_contains(const Tile *tile, long long px, long long py);
int query_rect(const Store *st, long long x0, long long y0, long long x1,
               long long y1, Tile *out, int max);
int query_prefix(const Store *st, const char *prefix, Tile *out, int max);

long long rank_score(const Tile *tile);
int rank_all(const Store *st, Tile *out, int max);
int rank_top(const Store *st, long long k, Tile *out, int max);
void rank_render(const Store *st, long long k);
int rank_best_tone(const Store *st, Tile *out);

int analytics_areas(const Store *st, long long *out, int max);
long long analytics_median(const long long *areas, int count);
long long analytics_coverage(long long total, int cw, int ch);
void analytics_stats(const Store *st);
void analytics_histogram(const Store *st, long long bucket);
long long analytics_outer_total(const Store *st);

void dispatch(Store *st, History *hist, char **tokens, int ntok);
void run_stream(FILE *stream);

#endif
