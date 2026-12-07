#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_MOD 1000003
#define HASH_SUB 1000033
#define UNDO_CAP 64
#define MAX_RANK 16
#define MAX_DIM 64
#define MAX_TOKENS 64
#define REPLY_CAP 512

typedef struct {
    int width;
    int height;
    int *grid;
} Canvas;

typedef struct {
    int width;
    int height;
    int *grid;
} Frame;

typedef struct {
    Frame *frames;
    int count;
    int capacity;
} History;

typedef struct {
    int x0;
    int y0;
    int x1;
    int y1;
} Region;

typedef struct {
    int value;
    int count;
} RankPair;

int is_blank(const char *line);
int split_line(char *line, char **tokens, int max_tokens);
int to_int(const char *tok, int *out);
int int_arg(char **args, int argc, int pos, int *out);
int in_range(int value, int low, int high);
int valid_value(int value);
int valid_coord(int value, int limit);
int valid_dim(int value);
void upper_copy(const char *src, char *dst, int cap);

int mix_hash(int seed, int x, int y, int cell);
int clamp_value(int value);
void canvas_init(Canvas *canvas);
void canvas_destroy(Canvas *canvas);
void canvas_reset(Canvas *canvas, int width, int height, int base);
int canvas_index(const Canvas *canvas, int x, int y);
int canvas_get(const Canvas *canvas, int x, int y);
void canvas_put(Canvas *canvas, int x, int y, int value);
int canvas_pixels(const Canvas *canvas);

void history_init(History *history);
void history_clear(History *history);
void history_push(History *history, const Canvas *canvas);
int history_depth(const History *history);
int history_undo(History *history, Canvas *canvas, int steps);

int resolve_region(const Canvas *canvas, char **args, int argc, Region *region,
                   const char **err);
int range_stat(const Canvas *canvas, const Region *region, int *out_min,
               int *out_max, int *out_sum, int *out_count);
void seam_metrics(const Canvas *canvas, int *out_h, int *out_v);

int do_new(Canvas *canvas, History *history, char **args, int argc, char *out, int cap);
void do_set(Canvas *canvas, History *history, char **args, int argc, char *out, int cap);
void do_rect(Canvas *canvas, History *history, char **args, int argc, char *out, int cap);
void do_noise(Canvas *canvas, History *history, char **args, int argc, char *out, int cap);
void do_blend(Canvas *canvas, History *history, char **args, int argc, char *out, int cap);
int blend_target(const char *mode, int current, int value);

int color_counts(const Canvas *canvas, int *counts);
int comes_before(const RankPair *left, const RankPair *right);
int top_pairs(const Canvas *canvas, int limit, RankPair *pairs, int cap);
void rank_report(const Canvas *canvas, int limit, char *out, int cap);

int integer_mean(int total, int count);
int palette_spread(const Canvas *canvas);
void stats_report(const Canvas *canvas, char *out, int cap);
void region_report(const Canvas *canvas, const Region *region, char *out, int cap);

#endif
