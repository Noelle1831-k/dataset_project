#ifndef TIMETRACK_COMMON_H
#define TIMETRACK_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define TT_IDENT_MAX 12
#define TT_CATEGORY_MIN 2
#define TT_CATEGORY_MAX 8
#define TT_MIN_MINUTES 1
#define TT_MAX_MINUTES 1440
#define TT_MAX_ACTIVE 2000
#define TT_MAX_PERIOD 1000000
#define TT_MAX_LIMIT 10000
#define TT_MAX_ROLLBACK 1000
#define TT_MAX_TOKENS 10
#define TT_MAX_OPTIONS 8
#define TT_LINE_CAP 8192

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_RANGE,
    ST_EXISTS,
    ST_NOT_FOUND,
    ST_LIMIT,
    ST_UNKNOWN,
    ST_EMPTY
} StatusCode;

typedef struct {
    char ident[TT_IDENT_MAX + 1];
    char category[TT_CATEGORY_MAX + 1];
    int64_t minutes;
} Activity;

typedef struct {
    char *items[TT_MAX_TOKENS];
    int count;
    bool overflow;
} TokenList;

typedef struct {
    const char *key;
    const char *value;
} Option;

typedef struct {
    Option items[TT_MAX_OPTIONS];
    int count;
} OptionMap;

void lex_tokenize(char *line, TokenList *tokens);
StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *value);
StatusCode lex_decode_ident(const char *text, char *output);
StatusCode lex_decode_category(const char *text, char *output);
StatusCode lex_parse_options(char **tokens, int count, const char *const *allowed,
                             int allowed_count, OptionMap *options);
const char *lex_option(const OptionMap *options, const char *key);
StatusCode lex_require_arity(int actual, int expected);

const char *dom_status_line(StatusCode status);
int dom_compare_text(const char *left, const char *right);
int dom_direction(const char *order);
Activity dom_make_activity(const char *ident, const char *category, int64_t minutes);
void dom_format_row(const Activity *activity, char *buffer, size_t capacity);

typedef struct {
    Activity *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    Activity *items;
    size_t count;
} Snapshot;

typedef struct {
    Snapshot *items;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

typedef struct {
    char category[TT_CATEGORY_MAX + 1];
    int64_t total;
    int64_t count;
} CategoryRow;

typedef struct {
    int64_t count;
    int64_t total;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t maximum;
    int64_t minimum;
} Report;

void reg_init(Registry *registry);
void reg_free(Registry *registry);
const Activity *reg_find(const Registry *registry, const char *ident);
StatusCode reg_insert(Registry *registry, const Activity *activity);
StatusCode reg_replace(Registry *registry, const char *ident, int64_t minutes,
                       Activity *updated);
StatusCode reg_remove(Registry *registry, const char *ident, Activity *removed);
size_t reg_count(const Registry *registry);
int64_t reg_total(const Registry *registry);
StatusCode reg_snapshot(const Registry *registry, Snapshot *snapshot);
void snap_free(Snapshot *snapshot);
StatusCode reg_restore(Registry *registry, const Snapshot *snapshot);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
StatusCode jrn_record(Journal *journal, const Registry *registry);
size_t jrn_depth(const Journal *journal);
size_t jrn_rollback(Journal *journal, Registry *registry, size_t steps);

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal);
StatusCode ops_add(OperationEngine *engine, const char *ident, const char *category,
                   int64_t minutes, char *output, size_t capacity);
StatusCode ops_update(OperationEngine *engine, const char *ident, int64_t minutes,
                      char *output, size_t capacity);
StatusCode ops_remove(OperationEngine *engine, const char *ident,
                      char *output, size_t capacity);
StatusCode ops_rollback(OperationEngine *engine, size_t steps,
                        char *output, size_t capacity);

StatusCode srch_query(const Registry *registry, const char *category, int64_t low,
                      int64_t high, const char *field, const char *order,
                      size_t limit, Activity **rows, size_t *matched, size_t *returned);
StatusCode srch_aggregate(const Activity *entries, size_t count, CategoryRow **rows,
                          size_t *row_count);
void srch_free(Activity *rows);

void met_compute_report(const Activity *entries, size_t count, Report *report);
void met_print_report(FILE *output, const Report *report);
void met_print_query(FILE *output, size_t matched, const Activity *rows, size_t count);
void met_print_board(FILE *output, const CategoryRow *rows, size_t total,
                     size_t selected);

#endif
