#ifndef COLLAGE_COMMON_H
#define COLLAGE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_CAP 17
#define TOKEN_CAP 64
#define MAX_TOKENS 48
#define FIELD_CAP 24
#define SORT_CAP 8

#define MAX_SIDE 10000
#define MAX_BORDER 64
#define MAX_COLOR 16777215
#define MAX_STEPS 1000000

typedef long long i64;

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef enum {
    EC_NONE = 0,
    EC_SYNTAX,
    EC_TYPE,
    EC_ARG,
    EC_RANGE,
    EC_DUP,
    EC_NOT_FOUND,
    EC_STATE
} ErrorCode;

typedef struct {
    char items[MAX_TOKENS][TOKEN_CAP];
    int count;
} TokenList;

typedef struct {
    char image_id[ID_CAP];
    int x;
    int y;
    int w;
    int h;
    int rotation;
    int border;
} Placement;

typedef struct {
    Placement *items;
    int count;
} Snapshot;

typedef struct {
    char canvas_id[ID_CAP];
    int width;
    int height;
    int background;
    Placement *placements;
    int count;
    int capacity;
    Snapshot *history;
    int history_count;
    int history_capacity;
} Canvas;

typedef struct {
    Canvas *items;
    int count;
    int capacity;
} Registry;

typedef struct {
    int min_w;
    int max_w;
    int rotation;
    int border_min;
    int border_max;
    int limit;
    char sort[SORT_CAP];
} FilterSpec;

typedef struct {
    i64 images;
    i64 area;
    i64 coverage_bp;
    i64 overlap;
    i64 mean_area;
    i64 median_area;
    i64 p90_area;
    i64 outliers;
    i64 score;
} ReportStats;

typedef struct {
    Registry *registry;
} OperationEngine;

ErrorCode lex_tokenize(const char *raw, TokenList *tokens);
ErrorCode lex_command(const char *token);
ErrorCode lex_id(const char *token, char *out);
ErrorCode lex_uint(const char *token, int maximum, int *out);
ErrorCode lex_field(const char *token, char *out);
ErrorCode lex_arity(int actual, int expected);

ErrorCode dom_canvas(const char *canvas_id, int width, int height, int background, Canvas *out);
bool dom_fits(const Canvas *canvas, int x, int y, int w, int h);
ErrorCode dom_placement(const Canvas *canvas, const char *image_id, int x, int y,
                        int w, int h, Placement *out);
ErrorCode dom_rotation(int value);

ErrorCode reg_add_canvas(Registry *registry, const Canvas *canvas);
ErrorCode reg_canvas(Registry *registry, const char *canvas_id, Canvas **out);
ErrorCode reg_image(Canvas *canvas, const char *image_id, Placement **out);
ErrorCode reg_add_image(Canvas *canvas, const Placement *placement);
ErrorCode reg_drop_image(Canvas *canvas, const char *image_id, Placement *out);
int reg_total_images(const Registry *registry);

ErrorCode jrn_record(Canvas *canvas);
ErrorCode jrn_rollback(Canvas *canvas, int steps, int *count);

void ops_init(OperationEngine *engine, Registry *registry);
ErrorCode ops_create(OperationEngine *engine, const char *canvas_id, int width,
                     int height, int background);
ErrorCode ops_place(OperationEngine *engine, const char *canvas_id, const char *image_id,
                    int x, int y, int w, int h);
ErrorCode ops_adjust(OperationEngine *engine, const char *canvas_id, const char *image_id,
                     const char *field, int value);
ErrorCode ops_remove(OperationEngine *engine, const char *canvas_id, const char *image_id);
ErrorCode ops_rollback(OperationEngine *engine, const char *canvas_id, int steps, int *count);

ErrorCode srch_parse(const TokenList *tokens, FilterSpec *spec);
bool srch_matches(const Placement *placement, const FilterSpec *spec);
ErrorCode srch_select(const Canvas *canvas, const FilterSpec *spec,
                      const Placement ***out, int *count);

i64 met_intersection(const Placement *left, const Placement *right);
i64 met_overlap(const Canvas *canvas);
i64 met_percentile(const i64 *ordered, int count, int percent);
ErrorCode met_calculate(const Canvas *canvas, ReportStats *stats);
void met_print_item(const Placement *placement);
void met_print_report(const char *canvas_id, const ReportStats *stats, int background);
void met_print_create(const char *canvas_id, int width, int height, int background);
void met_print_place(const char *canvas_id, const Placement *placement);
void met_print_adjust(const char *canvas_id, const char *image_id, const char *field, int value);

#endif
