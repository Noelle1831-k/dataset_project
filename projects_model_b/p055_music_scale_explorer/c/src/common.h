#ifndef P055_COMMON_H
#define P055_COMMON_H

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
#include <errno.h>

#define MAX_SCALES 64
#define MAX_SNAPSHOTS 128
#define MAX_STEPS 12
#define MAX_TOKENS 16
#define MAX_TOKEN_LEN 64
#define MAX_FIELD_KEY 24
#define MAX_FIELD_VALUE 64
#define MAX_OUT_LINES 80
#define MAX_OUT_LEN 256

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_BAD_RANGE,
    ST_NOT_FOUND,
    ST_EXISTS,
    ST_FULL,
    ST_EMPTY,
    ST_BAD_COMMAND,
    ST_INTERNAL
} StatusCode;

typedef struct {
    char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    char key[MAX_FIELD_KEY];
    char value[MAX_FIELD_VALUE];
} Field;

typedef struct {
    Field fields[8];
    int count;
} FieldSet;

typedef struct {
    char lines[MAX_OUT_LINES][MAX_OUT_LEN];
    int count;
} Output;

typedef struct {
    char id[25];
    char name[25];
    int root;
    int rating;
    int steps[MAX_STEPS];
    int step_count;
} Scale;

typedef struct {
    Scale items[MAX_SCALES];
    int count;
    int64_t revision;
} Registry;

typedef struct {
    Registry snapshots[MAX_SNAPSHOTS];
    int count;
} Journal;

typedef struct {
    bool has_root;
    int root;
    int min_deg;
    int max_deg;
    int min_rating;
    int max_rating;
} SearchCriteria;

typedef struct {
    int matched;
    Scale rows[MAX_SCALES];
    int row_count;
} FilterResult;

typedef struct {
    int64_t count;
    int64_t total_rating;
    int64_t avg_bp;
    int64_t median;
    int64_t p90;
    char top[25];
    int64_t unique_min;
    int64_t unique_max;
} ReportValues;

const char *lex_status_code(StatusCode status);
void lex_tokenize(const char *line, TokenList *out);
StatusCode lex_parse_int(const char *raw, int64_t low, int64_t high,
                         int64_t *value);
StatusCode lex_parse_id(const char *raw);
StatusCode lex_parse_name(const char *raw);
StatusCode lex_parse_pattern(const char *raw, int *steps, int *step_count);
StatusCode lex_parse_enum(const char *raw, const char *const *allowed,
                          int allowed_count);
StatusCode lex_parse_flag(const char *raw, int *flag);
StatusCode lex_parse_fields(const TokenList *tokens,
                            const char *const *allowed, int allowed_count,
                            FieldSet *out);
const char *lex_get_field(const FieldSet *fields, const char *key);
bool lex_has_field(const FieldSet *fields, const char *key);
StatusCode lex_require_fields(const FieldSet *fields,
                              const char *const *names, int name_count);

StatusCode dom_make_scale(const char *id, const char *name, int root,
                          int rating, const int *steps, int step_count,
                          Scale *out);
void dom_copy_scale(Scale *dest, const Scale *source);
int dom_span(const Scale *scale);
int dom_degrees(const Scale *scale);
int dom_unique_count(const Scale *scale);
void dom_pattern_text(const Scale *scale, char *buffer, size_t size);
void dom_pitches_text(const Scale *scale, char *buffer, size_t size);

void reg_init(Registry *registry);
StatusCode reg_add(Registry *registry, const Scale *scale);
StatusCode reg_replace(Registry *registry, const Scale *scale);
StatusCode reg_remove(Registry *registry, const char *scale_id);
const Scale *reg_get(const Registry *registry, const char *scale_id);
int reg_count(const Registry *registry);
void reg_export(const Registry *registry, Registry *snapshot);
void reg_load(Registry *registry, const Registry *snapshot);

void jrn_init(Journal *journal, const Registry *registry);
StatusCode jrn_capture(Journal *journal, const Registry *registry);
int jrn_history(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int steps);

const char *const *srch_sort_fields(int *count);
StatusCode srch_filter(const Registry *registry,
                       const SearchCriteria *criteria,
                       const char *sort_field, bool descending, int limit,
                       FilterResult *out);
const Scale *srch_top(const Registry *registry);

void met_out_reset(Output *out);
void met_out_add(Output *out, const char *text);
void met_out_addf(Output *out, const char *format, ...);
int64_t met_average_bp(int64_t total, int64_t count);
int64_t met_percentile(const int *values, int count, int percent);
void met_report(const Registry *registry, char *buffer, size_t size);
void met_filter_row(const Scale *scale, char *buffer, size_t size);
void met_scale_line(const Scale *scale, char *buffer, size_t size);

void ops_init(void);
StatusCode ops_execute(const char *command, const TokenList *tokens,
                       Output *out);

#endif
