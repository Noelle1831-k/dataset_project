#ifndef TREND_COMMON_H
#define TREND_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <errno.h>
#include <stdarg.h>

#define MAX_SERIES 64
#define MAX_POINTS 48
#define MAX_ID 12
#define MAX_LABEL 16
#define MAX_FIELDS 8
#define MAX_FIELD 24
#define MAX_VALUE_TEXT 128
#define MAX_OUT_LINES 66
#define MAX_OUT_TEXT 192
#define JOURNAL_CAP 2048

#define VALUE_MIN INT64_C(-1000000)
#define VALUE_MAX INT64_C(1000000)
#define HORIZON_MAX 12
#define TOP_MAX 64

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_RANGE,
    ST_LIMIT,
    ST_DUP,
    ST_BAD_ID,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char id[MAX_ID + 1];
    char label[MAX_LABEL + 1];
    int64_t values[MAX_POINTS];
    size_t n;
} Series;

typedef struct {
    Series items[MAX_SERIES];
    size_t count;
} Registry;

typedef enum { J_REGISTER = 1, J_INGEST = 2, J_REVISE = 3 } JournalKind;

typedef struct {
    JournalKind kind;
    char id[MAX_ID + 1];
    int point;
    int64_t old_value;
} JournalEntry;

typedef struct {
    JournalEntry items[JOURNAL_CAP];
    size_t count;
} Journal;

typedef struct {
    char command[32];
    char keys[MAX_FIELDS][MAX_FIELD];
    char values[MAX_FIELDS][MAX_VALUE_TEXT];
    size_t count;
} ParsedLine;

typedef struct {
    char lines[MAX_OUT_LINES][MAX_OUT_TEXT];
    size_t count;
} Output;

const char *dom_status_code(StatusCode status);
bool dom_valid_token(const char *text, size_t maximum);
bool dom_valid_id(const char *text);
bool dom_make_series(const char *id, const char *label, Series *out);
bool dom_append_value(Series *series, int64_t value);
void dom_out_add(Output *out, const char *format, ...);

StatusCode lex_parse(const char *raw, ParsedLine *out);
const char *lex_get(const ParsedLine *line, const char *key);
StatusCode lex_require(const ParsedLine *line, const char *allowed[],
                       const char *required[]);
StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *value);
StatusCode lex_value(const char *text, int64_t *value);
StatusCode lex_horizon(const char *text, int *value);
StatusCode lex_top(const char *text, int *value);
StatusCode lex_steps(const char *text, int *value);

Series *reg_find(Registry *registry, const char *id);
const Series *reg_find_const(const Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const Series *series);
bool reg_remove(Registry *registry, const char *id);
size_t reg_count(const Registry *registry);
int64_t reg_total_points(const Registry *registry);

void jrn_record_register(Journal *journal, const char *id);
void jrn_record_ingest(Journal *journal, const char *id);
void jrn_record_revise(Journal *journal, const char *id, int point,
                       int64_t old_value);
size_t jrn_size(const Journal *journal);
size_t jrn_undo(Journal *journal, Registry *registry, size_t steps);

StatusCode ops_register(Registry *registry, Journal *journal,
                        const ParsedLine *line, Output *out);
StatusCode ops_ingest(Registry *registry, Journal *journal,
                      const ParsedLine *line, Output *out);
StatusCode ops_revise(Registry *registry, Journal *journal,
                      const ParsedLine *line, Output *out);
StatusCode ops_rollback(Registry *registry, Journal *journal,
                        const ParsedLine *line, Output *out);

int64_t met_trunc_div(int64_t total, int64_t count);
int64_t met_mean(const Series *series);
int64_t met_median(const Series *series);
int64_t met_latest(const Series *series);
int64_t met_trend(const Series *series);
void met_write_row(Output *out, const Series *series);
StatusCode met_forecast(const Registry *registry, const ParsedLine *line,
                        Output *out);
StatusCode srch_filter(const Registry *registry, const ParsedLine *line,
                       Output *out);

#endif
