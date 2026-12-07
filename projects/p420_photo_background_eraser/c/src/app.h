#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define APP_MAX_DIM 64
#define APP_MAX_CELLS 4096
#define APP_MAX_UNDO 128
#define APP_MAX_TOP 64
#define APP_INT_LIMIT 1000000000LL

#define APP_MAX_WORDS 8
#define APP_MAX_NUMS 6
#define APP_TEXT 1024

#define APP_KIND_SKIP 0
#define APP_KIND_QUIT 1
#define APP_KIND_ERR 2
#define APP_KIND_CALL 3

typedef struct {
    int w;
    int h;
    int *cells;
} Canvas;

typedef struct {
    int live;
    Canvas canvas;
} Engine;

typedef struct {
    int has_canvas;
    int w;
    int h;
    int *cells;
} Snapshot;

typedef struct {
    Snapshot *entries;
    int limit;
    int count;
} History;

typedef struct {
    int kind;
    char code[24];
    char cmd[8];
    char *words[APP_MAX_WORDS];
    int nwords;
    int nums[APP_MAX_NUMS];
    int nnums;
} ParsedLine;

typedef struct {
    int ok;
    char text[APP_TEXT];
} Reply;

/* parser */
void text_append(char *out, size_t cap, const char *piece);
int app_parse_int(const char *token, long long *out);
int app_in_range(long long value, long long low, long long high);
int app_capacity_ok(int width, int height);
int app_is_command(const char *name);
int app_fixed_arity(const char *name);
ParsedLine app_parse_line(char *raw);

/* store */
void canvas_reset(Canvas *canvas);
void canvas_init(Canvas *canvas, int width, int height, int fill);
int canvas_index(const Canvas *canvas, int x, int y);
int canvas_get(const Canvas *canvas, int x, int y);
void canvas_put(Canvas *canvas, int x, int y, int value);
int canvas_inside(const Canvas *canvas, int x, int y);
int canvas_area(const Canvas *canvas);
int canvas_build(Canvas *canvas, int width, int height, int fill);
void canvas_move(Canvas *dst, Canvas *src);
void engine_reset(Engine *engine);
int row_counts(const Canvas *canvas, int *rows, int cap);
int count_value(const Canvas *canvas, int value);
void dims_text(const Canvas *canvas, char *out, size_t cap);
void snapshot_empty(Snapshot *snap);
void snapshot_from_canvas(Snapshot *snap, const Canvas *canvas);
void snapshot_free(Snapshot *snap);
void engine_load(Engine *engine, const Snapshot *snap);

/* history */
void history_init(History *history, int limit);
void history_push(History *history, Snapshot *snap);
int history_undo(History *history, Snapshot *out);
void history_capture(const Engine *engine, Snapshot *snap);
int history_rollback(History *history, Engine *engine);

/* mutations */
Reply op_init(Engine *engine, const ParsedLine *line);
Reply op_set(Engine *engine, const ParsedLine *line);
Reply op_rect(Engine *engine, const ParsedLine *line);
Reply op_flood(Engine *engine, const ParsedLine *line);
Reply op_crop(Engine *engine, const ParsedLine *line);

/* ranking */
int label_components(const Canvas *canvas, int *areas, int *minx, int *miny, int cap);
int component_before(const int *areas, const int *minx, const int *miny, int a, int b);
void rank_line(const Canvas *canvas, int depth, char *out, size_t cap);

/* analytics */
long long coverage_bp(long long foreground, long long total);
long long mean_row_milli(long long foreground, long long rows);
int median_of(int *values, int count);
void stats_line(const Canvas *canvas, char *out, size_t cap);

/* query */
int query_bbox(const Canvas *canvas, int *minx, int *miny, int *maxx, int *maxy);
void bbox_line(const Canvas *canvas, char *out, size_t cap);
void hist_line(const Canvas *canvas, char *out, size_t cap);
Reply op_query(Engine *engine, const ParsedLine *line);

/* main */
Reply dispatch(Engine *engine, History *history, const ParsedLine *line);
int run(void);

#endif
