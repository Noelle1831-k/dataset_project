#ifndef SHAPE_COMMON_H
#define SHAPE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ARG_KEY_MAX 24
#define ARG_VAL_MAX 48
#define CMD_NAME_MAX 16
#define LEX_MAX_ARGS 12
#define REG_MAX 256
#define OUT_LINE_MAX 256

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef enum { KIND_RECT = 0, KIND_CIRCLE, KIND_POLYGON } ShapeKind;

typedef struct {
    char key[ARG_KEY_MAX];
    char value[ARG_VAL_MAX];
} Arg;

typedef struct {
    char name[CMD_NAME_MAX];
    Arg args[LEX_MAX_ARGS];
    int argc;
} Command;

typedef struct {
    char ident[17];
    ShapeKind kind;
    int64_t x;
    int64_t y;
    int64_t w;
    int64_t h;
    int64_t r;
    int sides;
    int scale;
    int rot;
    int skew;
    int distort;
    int transforms;
} Shape;

typedef struct {
    Shape items[REG_MAX];
    int count;
} Registry;

typedef struct {
    Shape *items;
    int count;
} Snapshot;

typedef struct {
    Snapshot *entries;
    int version;
    int capacity;
} Journal;

typedef struct {
    int64_t count;
    int64_t sum;
    int64_t mean;
    int64_t median;
    int64_t minimum;
    int64_t maximum;
    int64_t rect;
    int64_t circle;
    int64_t polygon;
    int64_t alerts;
} MetSummary;

StatusCode lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *out);
StatusCode lex_parse_line(const char *line, Command *out, char error[8]);
const char *lex_arg(const Command *cmd, const char *key);
bool lex_has_arg(const Command *cmd, const char *key);
StatusCode lex_require_keys(const Command *cmd, const char *allowed[], int allowed_n,
                            const char *required[], int required_n, char error[8]);

const char *dom_kind_name(ShapeKind kind);
int64_t dom_nominal_area(const Shape *shape);
int64_t dom_area(const Shape *shape);
const char *dom_status(const Shape *shape);
StatusCode dom_build_shape(const Command *cmd, Shape *out, char error[8]);

void reg_init(Registry *reg);
Shape *reg_get(Registry *reg, const char *ident);
bool reg_add(Registry *reg, const Shape *shape);
bool reg_remove(Registry *reg, const char *ident);
int reg_count(const Registry *reg);
int reg_ordered(Registry *reg, Shape *out, int capacity);
void reg_restore(Registry *reg, const Shape *items, int count);

bool jrn_init(Journal *journal);
int jrn_commit(Journal *journal, const Registry *reg);
int jrn_version(const Journal *journal);
bool jrn_restore(Journal *journal, Registry *reg, int target);

void ops_register(Registry *reg, Journal *journal, const Command *cmd,
                  char out[OUT_LINE_MAX]);
void ops_transform(Registry *reg, Journal *journal, const Command *cmd,
                   char out[OUT_LINE_MAX]);
void ops_remove(Registry *reg, Journal *journal, const Command *cmd,
                char out[OUT_LINE_MAX]);
void ops_rollback(Registry *reg, Journal *journal, const Command *cmd,
                  char out[OUT_LINE_MAX]);

StatusCode srch_filter(Registry *reg, const Command *cmd, Shape *rows, int *count,
                       char error[8]);
int srch_leaderboard(Registry *reg, Shape *rows, int wanted);

void met_summarize(const Shape *shapes, int count, MetSummary *summary);
void met_format_report(char out[OUT_LINE_MAX], const MetSummary *summary, int version);
void met_format_shape(char out[OUT_LINE_MAX], const Shape *shape);
void met_format_match(char out[OUT_LINE_MAX], const Shape *shape);
void met_format_top(char out[OUT_LINE_MAX], int rank, const Shape *shape);

#endif
