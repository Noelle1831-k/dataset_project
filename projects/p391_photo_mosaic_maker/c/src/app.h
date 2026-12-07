#ifndef APP_H
#define APP_H

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIDE 96
#define HISTORY_LIMIT 512
#define MAX_TILES 512
#define MAX_TOKENS 16
#define TOKEN_MAX 64
#define MAX_OUTPUT_LINES 513
#define OUTPUT_LINE_MAX 128

typedef struct {
    char id[17];
    int color;
    int width;
    int height;
    int focus;
} Tile;

typedef struct {
    int *colors;
    int *owners;
} Snapshot;

typedef struct {
    int width;
    int height;
    int style;
    int *colors;
    int *owners;
    Tile tiles[MAX_TILES];
    int tile_count;
    Snapshot history[HISTORY_LIMIT];
    int history_count;
} Canvas;

typedef struct {
    bool active;
    Canvas canvas;
} Engine;

typedef struct {
    int count;
    char lines[MAX_OUTPUT_LINES][OUTPUT_LINE_MAX];
} Output;

typedef struct {
    char id[17];
    int area;
    int focus;
    int share;
} RankRow;

typedef struct {
    int cells;
    int covered;
    int coverage_bp;
    int tiles;
    int mean_color;
    int median_color;
    int dominant_color;
    int style;
} Stats;

void output_init(Output *out);
void output_add(Output *out, const char *format, ...);

char *trim_text(char *text);
void upper_copy(const char *source, char *target, int max_length);
int tokenize(char *line, char tokens[MAX_TOKENS][TOKEN_MAX]);
bool parse_integer(const char *text, int low, int high, int *value, char *error);
bool parse_identifier(const char *text);
bool parse_style(const char *text, int *value, char *error);
int parse_scaled_span(int size, int scale);
bool clip_interval(int start, int span, int limit, int *lo, int *hi);

void engine_init(Engine *engine);
void engine_reset(Engine *engine, int width, int height, int style);
void engine_free(Engine *engine);
void canvas_clear_history(Canvas *canvas);
Tile *tile_lookup(Canvas *canvas, const char *tid);
int tile_register(Canvas *canvas, const char *tid, int color, int width, int height, int focus, bool *created);

bool push_snapshot(Canvas *canvas);
void restore_snapshot(Canvas *canvas, const Snapshot *snapshot);
void command_undo(Engine *engine, char tokens[MAX_TOKENS][TOKEN_MAX], int count, Output *out);

int apply_style(int color, int style);
void command_canvas(Engine *engine, char tokens[MAX_TOKENS][TOKEN_MAX], int count, Output *out);
void command_tile(Engine *engine, char tokens[MAX_TOKENS][TOKEN_MAX], int count, Output *out);
void command_place(Engine *engine, char tokens[MAX_TOKENS][TOKEN_MAX], int count, Output *out);
void command_erase(Engine *engine, char tokens[MAX_TOKENS][TOKEN_MAX], int count, Output *out);

int covered_total(const Canvas *canvas);
void color_histogram(const Canvas *canvas, int counts[256]);
int tile_area(const Canvas *canvas, int slot);
int used_tile_count(const Canvas *canvas);

int build_ranking(const Canvas *canvas, int limit, RankRow rows[MAX_TILES]);
void command_rank(Engine *engine, char tokens[MAX_TOKENS][TOKEN_MAX], int count, Output *out);

Stats summarize(const Canvas *canvas);
void command_stats(Engine *engine, char tokens[MAX_TOKENS][TOKEN_MAX], int count, Output *out);

void dispatch(Engine *engine, char tokens[MAX_TOKENS][TOKEN_MAX], int count, Output *out);
void run(void);

#endif
