#ifndef P276_APP_H
#define P276_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IMAGES 32
#define MAX_DIM 64
#define MAX_PIXELS 4096
#define MAX_HISTORY 1000
#define MAX_TOKENS 8
#define MAX_TOKEN 64

typedef struct {
    char ident[17];
    int w;
    int h;
    int seed;
    int *pixels;
    int **history;
    int history_count;
    int history_capacity;
} Image;

typedef struct {
    Image images[MAX_IMAGES];
    int count;
} Store;

typedef struct {
    char command[32];
    int argc;
    char args[MAX_TOKENS][MAX_TOKEN];
} ParsedLine;

typedef struct {
    char ident[17];
    int focus;
    long long total;
} RankRow;

typedef struct {
    int count;
    int smallest;
    int largest;
    long long total;
    int mean;
    int focus;
} ImageStats;

void store_init(Store *store);
Image *store_get(Store *store, const char *ident);
const char *store_create(Store *store, const char *ident, int w, int h, int seed);
int pixel_index(const Image *image, int x, int y);

bool parse_line(const char *line, ParsedLine *out);
bool parse_int(const char *token, long long *value);
bool parse_args_ints(const ParsedLine *line, int start, int count, long long *values);
bool valid_id(const char *token);

void command_load(Store *store, const char *ident, long long w, long long h, long long seed);
void command_set(Store *store, const char *ident, long long x, long long y, long long value);
void command_enhance(Store *store, const char *ident, long long radius, long long strength);
void command_undo(Store *store, const char *ident);
void command_scan(Store *store, const char *ident, long long low, long long high);
void command_rank(Store *store, long long limit);
void command_stats(Store *store, const char *ident);

int push_snapshot(Image *image);
int pop_snapshot(Image *image, int **snapshot);
int history_size(const Image *image);
int focus_score(const Image *image);
int rank_rows(Store *store, int limit, RankRow *rows);
ImageStats image_statistics(const Image *image);
long long *build_integral(const int *pixels, int w, int h);
long long square_sum(const long long *prefix, int stride, int x0, int y0, int x1, int y1);

#endif
