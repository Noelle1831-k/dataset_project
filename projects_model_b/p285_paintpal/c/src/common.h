#ifndef PAINTPAL_COMMON_H
#define PAINTPAL_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define PP_MAX_TOKENS 16
#define PP_LINE_CAP 200
#define PP_MAX_ID 16
#define PP_NAME_CAP 16
#define PP_MAX_SIZE 512
#define PP_MAX_OPACITY 10000
#define PP_MAX_ROLLBACK 100000
#define PP_LOW_OPACITY 2500
#define PP_HIGH_OPACITY 7500
#define PP_OVERSIZE_LIMIT 256
#define PP_MAX_FILTER_ARGS 6
#define PP_MAX_LIMIT 50
#define PP_FILTER_LINES 56
#define PP_REPORT_LINES 8
#define PP_BRUSH_COUNT 5
#define PP_BLEND_COUNT 4
#define PP_SORT_COUNT 4

#define PP_ERR_SYNTAX "ERR BAD_SYNTAX"
#define PP_ERR_VALUE "ERR BAD_VALUE"
#define PP_ERR_KEY "ERR BAD_KEY"
#define PP_ERR_DUPLICATE "ERR DUPLICATE"
#define PP_ERR_NOT_FOUND "ERR NOT_FOUND"
#define PP_ERR_UNKNOWN "ERR UNKNOWN_CMD"

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_BAD_KEY,
    ST_UNKNOWN_CMD
} StatusCode;

typedef struct Stroke {
    char id[PP_MAX_ID + 1];
    char brush[PP_NAME_CAP];
    char blend[PP_NAME_CAP];
    int size;
    int opacity;
    long long sequence;
} Stroke;

typedef struct Registry {
    Stroke *rows;
    int count;
    int capacity;
    long long next_sequence;
} Registry;

typedef struct Snapshot {
    Stroke *rows;
    int count;
} Snapshot;

typedef struct Journal {
    Snapshot *frames;
    int count;
    int capacity;
} Journal;

typedef struct OperationEngine {
    Registry *registry;
    Journal *journal;
} OperationEngine;

typedef struct StrokeSearch {
    Registry *registry;
} StrokeSearch;

typedef struct MetricsCalculator {
    Registry *registry;
    OperationEngine *engine;
} MetricsCalculator;

extern const char *const PP_BRUSHES[PP_BRUSH_COUNT];
extern const char *const PP_BLENDS[PP_BLEND_COUNT];
extern const char *const PP_SORTS[PP_SORT_COUNT];

int lex_tokenize(char *line, char **tokens, int max_tokens);
bool lex_is_identifier(const char *text);
int lex_decode_int(const char *text, long long *out);
int lex_decode_bounded(const char *text, long long low, long long high,
                       long long *out);
int lex_decode_choice(const char *text, const char *const *choices, int count);
int lex_split_key_value(char *token, char **key, char **value);
int lex_equals_ci(const char *left, const char *right);

bool dom_valid_identifier(const char *text);
const char *dom_build_stroke(Stroke *out, const char *id, const char *brush,
                             int size, int opacity, const char *blend);
void dom_clone_stroke(const Stroke *source, Stroke *target);
bool dom_is_low(int opacity);
bool dom_is_high(int opacity);
bool dom_is_oversize(int size);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
int reg_count(const Registry *registry);
bool reg_contains(const Registry *registry, const char *id);
Stroke *reg_get(Registry *registry, const char *id);
bool reg_add(Registry *registry, const Stroke *stroke);
bool reg_remove(Registry *registry, const char *id);
void reg_snapshot(const Registry *registry, Snapshot *snapshot);
bool reg_restore(Registry *registry, const Snapshot *snapshot);
void reg_free_snapshot(Snapshot *snapshot);
void reg_count_by_brush(const Registry *registry, int totals[PP_BRUSH_COUNT]);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
int jrn_depth(const Journal *journal);
bool jrn_capture(Journal *journal, Registry *registry);
long long jrn_rollback(Journal *journal, Registry *registry, long long steps);

const char *ops_add(OperationEngine *engine, char **args, int nargs,
                    char *out, size_t out_cap);
const char *ops_update(OperationEngine *engine, char **args, int nargs,
                       char *out, size_t out_cap);
const char *ops_remove(OperationEngine *engine, char **args, int nargs,
                       char *out, size_t out_cap);
const char *ops_rollback(OperationEngine *engine, char **args, int nargs,
                         char *out, size_t out_cap);
void ops_alert_counts(OperationEngine *engine, int *low, int *high,
                      int *oversize);

int srch_execute(StrokeSearch *search, char **args, int nargs,
                 char lines[][PP_LINE_CAP], int max_lines);
int met_report(MetricsCalculator *metrics, char lines[][PP_LINE_CAP],
               int max_lines);

#endif
