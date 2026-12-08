#ifndef GRAPHICBUILDER_COMMON_H
#define GRAPHICBUILDER_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_SHAPES 512
#define JOURNAL_LIMIT 64
#define MAX_ARGS 8
#define MAX_TOKEN_LEN 32
#define MAX_LINE_LEN 1024

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_DUPLICATE, ST_FULL, ST_EMPTY
} StatusCode;

typedef struct {
    int64_t id;
    char kind[12];
    int64_t width;
    int64_t height;
    int64_t fill;
} Shape;

typedef struct {
    Shape items[MAX_SHAPES];
    int count;
} Registry;

typedef struct {
    Registry states[JOURNAL_LIMIT];
    int count;
} Journal;

typedef struct {
    Registry repo;
    Journal journal;
} OperationEngine;

typedef struct {
    bool ok;
    char name[24];
    int argc;
    char argv[MAX_ARGS][MAX_TOKEN_LEN];
} LexDecoded;

typedef struct {
    Shape items[MAX_SHAPES];
    int count;
} ShapeList;

typedef struct {
    int64_t count;
    int64_t total_area;
    int64_t mean_area;
    int64_t median_area;
    int64_t max_area;
    int64_t min_area;
    int64_t total_fill;
} MetStats;

int lex_decode(const char *line, LexDecoded *out);
bool lex_parse_i64(const char *token, int64_t *value);

int64_t dom_area(const Shape *shape);
bool dom_valid_id(int64_t value);
bool dom_valid_kind(const char *kind);
bool dom_valid_field(const char *field);
bool dom_valid_value(const char *field, int64_t value);
StatusCode dom_build_shape(int64_t id, const char *kind, int64_t width,
                           int64_t height, int64_t fill, Shape *out);
void dom_shape_line(const Shape *shape, char *out, size_t capacity);

StatusCode reg_add(Registry *reg, const Shape *shape);
Shape *reg_find(Registry *reg, int64_t id);
const Shape *reg_find_const(const Registry *reg, int64_t id);
StatusCode reg_remove(Registry *reg, int64_t id);
int reg_all(const Registry *reg, ShapeList *out);
void reg_snapshot(const Registry *reg, Registry *state);
void reg_restore(Registry *reg, const Registry *state);
void reg_counters(const Registry *reg, int64_t *count, int64_t *area,
                  int64_t *fill);

StatusCode ops_define(OperationEngine *engine, int64_t id, const char *kind,
                      int64_t width, int64_t height, int64_t fill);
StatusCode ops_update(OperationEngine *engine, int64_t id, const char *field,
                      int64_t value);
StatusCode ops_remove(OperationEngine *engine, int64_t id);
StatusCode ops_rollback(OperationEngine *engine, int steps);
void ops_engine_init(OperationEngine *engine);

bool jrn_record(Journal *journal, const Registry *repo);
void jrn_discard_last(Journal *journal);
int jrn_depth(const Journal *journal);
bool jrn_undo(Journal *journal, Registry *repo, int steps);

int srch_filter(const Registry *reg, const char *kind, int limit,
                ShapeList *selected, int64_t *total);
int srch_leaderboard(const Registry *reg, int count, ShapeList *selected);

void met_evaluate(const Registry *reg, MetStats *stats);
void met_report(const Registry *reg, char *out, size_t capacity);
#endif
