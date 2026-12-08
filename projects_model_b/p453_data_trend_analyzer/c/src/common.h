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

#define MAX_TOKENS 8
#define TOKEN_SIZE 48
#define MAX_ID 32
#define MAX_LABEL 40
#define MAX_SERIES 128
#define MAX_POINTS 128
#define MAX_JOURNAL 4096
#define MAX_LINE 512
#define OUT_SIZE 4096

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUP,
    ST_ORDER,
    ST_RANGE,
    ST_BADINT,
    ST_BAD_ID,
    ST_BAD_LABEL,
    ST_FULL,
    ST_SYNTAX
} StatusCode;

typedef struct {
    int64_t period;
    int64_t value;
} Point;

typedef struct {
    char id[MAX_ID + 1];
    char label[MAX_LABEL + 1];
    Point points[MAX_POINTS];
    int npoints;
} Series;

typedef struct {
    char kind[16];
    char id[MAX_ID + 1];
    char label[MAX_LABEL + 1];
    int64_t period;
    int64_t value;
} JournalEntry;

typedef struct {
    Series items[MAX_SERIES];
    int count;
} Registry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} JournalLog;

typedef struct {
    Registry reg;
    JournalLog journal;
} Engine;

typedef struct {
    bool valid;
    bool empty;
    int count;
    char words[MAX_TOKENS][TOKEN_SIZE];
} Tokens;

typedef struct {
    bool eligible;
    int64_t value;
} MetricValue;

typedef struct {
    Series *series;
    int64_t value;
} Ranked;

typedef struct {
    bool valid;
    int64_t count;
    int64_t minimum;
    int64_t maximum;
    int64_t mean;
    int64_t median;
    int64_t p25;
    int64_t p75;
    int64_t first_period;
    int64_t first_value;
    int64_t last_period;
    int64_t last_value;
    int64_t delta;
} Stats;

/* lexer.c */
void lex_split(const char *line, Tokens *out);
bool lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_valid_name(const char *text);
bool lex_valid_label(const char *text);
const char *lex_shape_error(const Tokens *tokens);

/* domain.c */
void dom_init(Series *series, const char *ident, const char *label);
int64_t dom_latest_period(const Series *series);
int dom_find_index(const Series *series, int64_t period);
bool dom_can_append(const Series *series, int64_t period);
StatusCode dom_append(Series *series, int64_t period, int64_t value);
StatusCode dom_remove_point(Series *series, int64_t period);
int dom_values(const Series *series, int64_t *out, int capacity);
int dom_window_start(const Series *series, int64_t window);

/* registry.c */
void reg_init(Registry *registry);
Series *reg_find(Registry *registry, const char *ident);
Series *reg_create(Registry *registry, const char *ident, const char *label);
bool reg_remove(Registry *registry, const char *ident);
void reg_clear(Registry *registry);
int reg_count(const Registry *registry);
Series *reg_at(Registry *registry, int index);
int64_t reg_point_total(const Registry *registry);

/* journal.c */
bool jrn_record(JournalLog *journal, const char *kind, const char *ident,
                int64_t period, int64_t value, const char *label);
int64_t jrn_trim(JournalLog *journal, int64_t steps);
int jrn_depth(const JournalLog *journal);
void jrn_replay(JournalLog *journal, Registry *registry);
void jrn_apply(Registry *registry, const JournalEntry *entry);

/* ops.c */
StatusCode ops_register(Engine *engine, const char *ident, const char *label,
                        char *out, size_t cap);
StatusCode ops_append(Engine *engine, const char *ident, int64_t period,
                      int64_t value, char *out, size_t cap);
StatusCode ops_remove(Engine *engine, const char *ident, bool has_period,
                      int64_t period, char *out, size_t cap);
StatusCode ops_trend(Engine *engine, const char *ident, int64_t window,
                     char *out, size_t cap);
StatusCode ops_rollback(Engine *engine, int64_t steps, char *out, size_t cap);

/* search.c */
int64_t srch_signed_div(int64_t numerator, int64_t denominator);
int srch_metric(const Series *series, const char *metric, MetricValue *result);
int srch_rank(Registry *registry, const char *metric, int64_t topk,
              Ranked *rows, int capacity);
void srch_render(const Ranked *rows, int count, const char *metric,
                 char *out, size_t cap);
int srch_select(Registry *registry, int64_t min_points, Ranked *rows, int cap);

/* metrics.c */
bool met_analyze(const Series *series, Stats *stats);
StatusCode met_render(const Series *series, char *out, size_t cap);

#endif
