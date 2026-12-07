#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIM 64
#define MAX_IMAGES 32
#define MAX_PIXELS (MAX_DIM * MAX_DIM)
#define MAX_TOKENS 12
#define TOKEN_LEN 64
#define HISTORY_LIMIT 200

typedef struct {
    char code[16];
    char detail[16];
    int has_detail;
} Err;

extern Err g_err;

int fail(const char *code, const char *detail);
const char *err_render(void);

typedef struct {
    char image_id[16];
    int width;
    int height;
    int pixels[MAX_PIXELS];
    int mask[MAX_PIXELS];
    int replace_color;
    int bg_tone;
} Image;

typedef struct {
    Image images[MAX_IMAGES];
    int count;
} Store;

typedef struct {
    char op[8];
    char image_id[16];
    int has_snapshot;
    Image snapshot;
} Entry;

typedef struct {
    Entry entries[HISTORY_LIMIT];
    int count;
} History;

typedef struct {
    int ratio;
    char image_id[16];
    int subj;
} RankRow;

typedef struct {
    int found;
    int x1;
    int y1;
    int x2;
    int y2;
} Box;

int tokenize(char *line, char tokens[MAX_TOKENS][TOKEN_LEN]);
int parse_int(const char *tok, long long *out);
int in_range(long long value, long long low, long long high);
int valid_id(const char *text);
int need_id(const char *text);
int need_argc(int argc, int count);

int store_find(const Store *store, const char *image_id);
Image *store_lookup(Store *store, const char *image_id);
Image *store_create(Store *store, const char *image_id, int width, int height, int seed);
void store_restore(Store *store, const Image *image);
void store_discard(Store *store, const char *image_id);
int store_count(const Store *store);

int corners_tone(const Image *image);
Box bbox_of(const Image *image);

int history_push_absent(History *history, const char *op, const char *image_id);
int history_push_snapshot(History *history, const char *op, const char *image_id, const Image *state);
int history_undo(History *history, Store *store, char op_out[8]);

int cmd_def(Store *store, History *history, char **args, int argc);
int cmd_bg(Store *store, History *history, char **args, int argc);
int cmd_select(Store *store, History *history, char **args, int argc);
int cmd_replace(Store *store, History *history, char **args, int argc);
int cmd_crop(Store *store, History *history, char **args, int argc);

int coverage_bps(int subject, int pixels);
int subject_mean(const Image *image);
void bbox_text(const Image *image, char *out, size_t cap);
int cmd_query(Store *store, History *history, char **args, int argc);

int rank_entries(const Store *store, RankRow *rows);
int cmd_top(Store *store, History *history, char **args, int argc);
int best_subject_mean(const Store *store);

int global_mean(const Store *store);
void totals(const Store *store, int *pixels, int *subject, int *background);
int cmd_stats(Store *store, History *history, char **args, int argc);

int dispatch(Store *store, History *history, char **tokens, int count);
int run(FILE *input, Store *store, History *history);

#endif
