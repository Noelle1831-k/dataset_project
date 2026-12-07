#ifndef MOSAIC_COMMON_H
#define MOSAIC_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <stdarg.h>

#define MIN_DURATION_MS 100
#define MAX_DURATION_MS 60000
#define MIN_MOTION 0
#define MAX_MOTION 1000
#define MIN_GRID 1
#define MAX_GRID 12
#define MAX_CELLS 144
#define MAX_CLIPS 200
#define MIN_SPEED_BP 100
#define MAX_SPEED_BP 40000
#define SPEED_UNIT 10000
#define ID_MAX_LEN 16
#define TAG_MAX_LEN 8
#define MAX_TOKEN_LEN 24
#define MAX_TOKENS 12
#define MAX_LINE 160
#define MAX_OUT_LINES 210
#define TAG_ANY "*"
#define ALERT_MOTION 900

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_RANGE,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_LIMIT,
    ST_DUP
} StatusCode;

typedef struct {
    char id[ID_MAX_LEN + 1];
    int64_t duration_ms;
    int64_t motion;
    char tag[TAG_MAX_LEN + 1];
} Clip;

typedef struct {
    bool used;
    char clip_id[ID_MAX_LEN + 1];
} Cell;

typedef struct {
    Clip clips[MAX_CLIPS];
    int clip_count;
    int64_t rows;
    int64_t cols;
    Cell cells[MAX_CELLS];
    int cell_count;
} Registry;

typedef struct {
    Registry state;
} Snapshot;

typedef struct {
    Snapshot *entries;
    int count;
    int capacity;
} Journal;

typedef struct {
    Registry *reg;
    Journal *jrn;
} OperationEngine;

typedef struct {
    int cell;
    Clip clip;
    int64_t eff;
} Effect;

typedef struct {
    int64_t filled;
    int64_t capacity;
    int64_t loop_ms;
    int64_t total_ms;
    int64_t mean_ms;
    int64_t median_ms;
    int64_t p90_ms;
    int64_t outliers;
    int64_t util_bp;
} RenderStats;

typedef struct {
    char lines[MAX_OUT_LINES][MAX_LINE];
    int count;
} OutBuf;

int lex_tokenize(const char *line, char tokens[][MAX_TOKEN_LEN], int max_tokens);
bool lex_is_decimal(const char *token);
bool lex_decode_int(const char *token, int64_t *out);
bool lex_in_range(int64_t value, int64_t low, int64_t high);
bool lex_decode_id(const char *token, char *out);
bool lex_decode_tag(const char *token, char *out);
int lex_decode_command(const char *token, char *out);

Clip dom_make_clip(const char *id, int64_t duration_ms, int64_t motion, const char *tag);
int64_t dom_capacity(int64_t rows, int64_t cols);
int64_t dom_effective_ms(int64_t duration_ms, int64_t speed_bp);
int64_t dom_average(int64_t total, int64_t count);
const char *dom_motion_band(int64_t motion);
bool dom_fits_grid(int64_t rows, int64_t cols);

void reg_init(Registry *reg);
int64_t reg_capacity(const Registry *reg);
int reg_clip_count(const Registry *reg);
int reg_cell_count(const Registry *reg);
const Clip *reg_find_clip(const Registry *reg, const char *clip_id);
int reg_cell_of(const Registry *reg, const char *clip_id);
StatusCode reg_add_clip(Registry *reg, Clip clip);
StatusCode reg_drop_clip(Registry *reg, const char *clip_id);
StatusCode reg_place(Registry *reg, int index, const char *clip_id, int *previous);
int reg_resize(Registry *reg, int64_t rows, int64_t cols);
void reg_snapshot(const Registry *reg, Snapshot *snap);
void reg_restore(Registry *reg, const Snapshot *snap);

void jrn_init(Journal *jrn);
StatusCode jrn_record(Journal *jrn, const Snapshot *snap);
int jrn_depth(const Journal *jrn);
StatusCode jrn_rollback(Journal *jrn, int steps, Snapshot *out);
void jrn_free(Journal *jrn);

bool srch_matches(const Clip *clip, int64_t min_motion, const char *tag);
int srch_filter(const Registry *reg, int64_t min_motion, const char *tag,
                const Clip *found[], int max_found);
int srch_effects(const Registry *reg, int64_t speed_bp, Effect *rows, int max_rows);
int srch_top(const Effect *rows, int n, Effect *out, int limit);

int64_t met_median(const int64_t *values, int n);
int64_t met_percentile(const int64_t *values, int n, int percent);
int64_t met_outliers(const int64_t *values, int n, int64_t median_value);
void met_summarize(const Effect *rows, int n, int64_t capacity, RenderStats *stats);
void met_emit(OutBuf *out, const char *fmt, ...);
void met_format_filter(OutBuf *out, int64_t min_motion, const char *tag, int matched);
void met_format_match(OutBuf *out, const Clip *clip, int cell);
void met_format_render(OutBuf *out, const RenderStats *stats, int64_t speed_bp);
void met_format_top(OutBuf *out, int rank, const Effect *row);

void ops_register(OperationEngine *eng, char tokens[][MAX_TOKEN_LEN], int ntok, OutBuf *out);
void ops_remove(OperationEngine *eng, char tokens[][MAX_TOKEN_LEN], int ntok, OutBuf *out);
void ops_grid(OperationEngine *eng, char tokens[][MAX_TOKEN_LEN], int ntok, OutBuf *out);
void ops_layer(OperationEngine *eng, char tokens[][MAX_TOKEN_LEN], int ntok, OutBuf *out);
void ops_filter(OperationEngine *eng, char tokens[][MAX_TOKEN_LEN], int ntok, OutBuf *out);
void ops_render(OperationEngine *eng, char tokens[][MAX_TOKEN_LEN], int ntok, OutBuf *out);
void ops_rollback(OperationEngine *eng, char tokens[][MAX_TOKEN_LEN], int ntok, OutBuf *out);

int route(OperationEngine *eng, const char *line, OutBuf *out);

#endif
