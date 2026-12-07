#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIDE 64
#define MAX_PATTERN_SIDE 8
#define MAX_CELLS 4096
#define MAX_PATTERNS 64
#define MAX_HISTORY 200
#define MAX_TOKENS 8
#define COLOR_SLOTS 10
#define INT_LIMIT 1000000000LL

typedef struct {
    int width;
    int height;
    int *cells;
} Canvas;

typedef struct {
    char name[17];
    int width;
    int height;
    int *cells;
} Pattern;

typedef struct {
    Pattern items[MAX_PATTERNS];
    int count;
} PatternLibrary;

typedef struct {
    int **snapshots;
    int depth;
    int cell_count;
} History;

int tokenize(char *line, char **tokens, int max_tokens);
int parse_int(const char *token, long long *out);
int parse_uint(const char *token, long long *out);
int in_range(long long value, long long low, long long high);
int valid_color(long long value);
int valid_rotation(long long value);
int valid_dims(long long width, long long height);
int valid_pattern_dims(long long width, long long height);
int parse_cells(const char *text, int count, int *out);

Canvas *canvas_new(int width, int height);
void canvas_free(Canvas *canvas);
int canvas_index(const Canvas *canvas, int x, int y);
int canvas_inside(const Canvas *canvas, int x, int y);
int canvas_get(const Canvas *canvas, int x, int y);
void canvas_put(Canvas *canvas, int x, int y, int value);
int canvas_fill_from(Canvas *canvas, const int *cells);
void library_init(PatternLibrary *library);
int library_add(PatternLibrary *library, const Pattern *pattern);
Pattern *library_find(PatternLibrary *library, const char *name);
int pattern_build(Pattern *out, const char *name, int width, int height, const int *cells);
int pattern_cell(const Pattern *pattern, int px, int py);
int inside_ll(const Canvas *canvas, long long x, long long y);

void history_init(History *history);
void history_bind(History *history, int cell_count);
void history_clear(History *history);
void history_push(History *history, const Canvas *canvas);
int history_depth(const History *history);
int history_undo(History *history, Canvas *canvas, long long steps, const char **err);

void source_point(int tx, int ty, int sw, int sh, int rot, int *sx, int *sy);
void pattern_extent(const Pattern *pattern, int scale, int rot, int *bw, int *bh);
int sample_transformed(const Pattern *pattern, int tx, int ty, int scale, int rot);
int pixel_value(const Canvas *canvas, long long x, long long y, int *value);

int blend_value(int old_value, int color, int opacity);
int apply_pattern(Canvas *canvas, PatternLibrary *library, History *history,
                  const char *name, long long x, long long y, long long scale,
                  long long rot, long long opacity, const char **err);
int fill_rect(Canvas *canvas, History *history, long long x0, long long y0,
              long long x1, long long y1, long long color, const char **err);

int histogram_counts(const Canvas *canvas, int counts[COLOR_SLOTS]);
void rank_colors(const int counts[COLOR_SLOTS], int colors[COLOR_SLOTS],
                 int values[COLOR_SLOTS], int *total);
void rank_line(const int counts[COLOR_SLOTS], char *buf, int size);

void stats_print(const Canvas *canvas);

#endif
