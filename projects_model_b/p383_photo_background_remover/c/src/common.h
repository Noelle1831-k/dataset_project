#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_TOKENS 8
#define ID_MAX 24
#define MAX_DIM 32
#define MAX_PIXELS (MAX_DIM * MAX_DIM)
#define JOURNAL_CAP 8
#define TRANSPARENT_COLOR (-1)
#define OUT_MAX_LINES 3
#define OUT_LINE_CAP 512

#define ERR_SYNTAX "ERR SYNTAX"
#define ERR_BAD_ARG "ERR BAD_ARG"
#define ERR_DUP_ID "ERR DUP_ID"
#define ERR_NO_PHOTO "ERR NO_PHOTO"
#define ERR_NO_HISTORY "ERR NO_HISTORY"
#define ERR_BAD_MODE "ERR BAD_MODE"
#define ERR_BAD_FILTER "ERR BAD_FILTER"

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUP,
    ST_NO_HISTORY
} StatusCode;

typedef struct {
    int64_t *colors;
    int *masks;
    int version;
} Snapshot;

typedef struct {
    Snapshot states[JOURNAL_CAP];
    int count;
} Journal;

typedef struct {
    char id[ID_MAX + 1];
    int w;
    int h;
    int64_t *colors;
    int *masks;
    int version;
    Journal history;
} Photo;

typedef struct {
    Photo **items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    Registry *reg;
} OperationEngine;

typedef struct {
    char lines[OUT_MAX_LINES][OUT_LINE_CAP];
    int count;
} Output;

int lex_tokenize(char *line, char **tokens, int *count);
bool lex_parse_int(const char *text, int64_t *value);
bool lex_id_valid(const char *text);
bool lex_parse_range(const char *text, int64_t low, int64_t high, int64_t *value);

bool dom_valid_dim(int64_t value);
bool dom_valid_color(int64_t value);
void dom_upper_copy(const char *text, char *out, size_t cap);
bool dom_mode_of(const char *text, char mode[8]);
Photo *dom_photo_create(const char *id, int w, int h, int64_t bg);
void dom_photo_free(Photo *photo);
int dom_index(const Photo *photo, int x, int y);
bool dom_inside(const Photo *photo, int x, int y);
bool dom_check_invariants(const Photo *photo);

void jrn_init(Journal *journal);
void jrn_push(Journal *journal, const Photo *photo);
int jrn_depth(const Journal *journal);
bool jrn_rollback(Journal *journal, Photo *photo, int steps);
void jrn_free(Journal *journal);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_add(Registry *registry, Photo *photo);
Photo *reg_find(const Registry *registry, const char *id);
Photo *reg_get(const Registry *registry, size_t index);
size_t reg_count(const Registry *registry);

void eng_init(OperationEngine *engine, Registry *registry);
StatusCode ops_load(OperationEngine *engine, char **tokens, int count, Output *out);
StatusCode ops_paint(OperationEngine *engine, char **tokens, int count, Output *out);
StatusCode ops_mask(OperationEngine *engine, char **tokens, int count, Output *out);
StatusCode ops_apply(OperationEngine *engine, char **tokens, int count, Output *out);
StatusCode ops_rollback(OperationEngine *engine, char **tokens, int count, Output *out);

bool srch_resolve_key(const char *text, char key[16]);
bool srch_resolve_op(const char *text, char op[8]);
bool srch_matches(const Photo *photo, const char *key, const char *op, int64_t value);
int srch_filter(Registry *registry, const char *key, const char *op,
                int64_t value, char *listing, size_t cap);

int met_subject_count(const Photo *photo);
int met_removed_count(const Photo *photo);
int64_t met_coverage_bp(const Photo *photo);
int met_subject_colors(const Photo *photo, int64_t *values, int cap);
int64_t met_mean(const Photo *photo);
int64_t met_percentile(const Photo *photo, int pct);
bool met_bbox(const Photo *photo, int *x0, int *y0, int *x1, int *y1);
void met_render_inspect(const Photo *photo, char *line, size_t cap);
void out_reset(Output *out);
void out_add(Output *out, const char *text);

#endif
