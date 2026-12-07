#ifndef SUITE_COMMON_H
#define SUITE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define NAME_MAX_LEN 16
#define TOKEN_MAX 96
#define MAX_TOKENS 16
#define JOURNAL_CAP 256
#define SUITE_ROWS_MAX 512
#define CASES_MAX 2048

typedef enum { LEX_OK = 0, LEX_SYNTAX, LEX_RANGE, LEX_ARG } LexCode;
typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum {
    STAT_PENDING = 0,
    STAT_PASS,
    STAT_FAIL,
    STAT_SKIP,
    STAT_BLOCK,
    STAT_COUNT
} CaseStatus;

typedef struct {
    char id[NAME_MAX_LEN + 1];
    char suite[NAME_MAX_LEN + 1];
    int priority;
    int64_t duration_ms;
    CaseStatus status;
    int attempts;
} TestCase;

typedef struct {
    TestCase *items;
    int count;
    int cap;
} Registry;

typedef struct {
    TestCase *cases;
    int count;
} Snapshot;

typedef struct {
    Snapshot states[JOURNAL_CAP];
    int length;
} Journal;

typedef struct {
    bool has_suite;
    bool has_status;
    bool has_priority;
    bool has_min;
    bool has_max;
    char suite[NAME_MAX_LEN + 1];
    CaseStatus status;
    int priority;
    int64_t min_duration;
    int64_t max_duration;
} Filters;

typedef struct {
    char name[NAME_MAX_LEN + 1];
    int count;
    int64_t score;
} SuiteRow;

const char *lex_code_name(LexCode code);
int lex_split(const char *line, char (*tokens)[TOKEN_MAX], int max_tokens);
bool lex_is_name(const char *token);
LexCode lex_decode_int(const char *token, int64_t low, int64_t high, int64_t *out);
bool lex_decode_command(const char *token, char *out);
void lex_upper_copy(const char *src, char *dst);

extern const char *const kStatusNames[STAT_COUNT];
int64_t dom_score(const TestCase *item);
bool dom_status_from_token(const char *token, CaseStatus *out);
bool dom_build_case(const char *id, const char *suite, const char *priority_token,
                    const char *duration_token, TestCase *out, char *err);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
bool reg_add(Registry *reg, const TestCase *item);
StatusCode reg_find(const Registry *reg, const char *id, TestCase *out);
bool reg_remove(Registry *reg, const char *id, TestCase *out);
int reg_total(const Registry *reg);
int reg_all_cases(const Registry *reg, TestCase *out, int max_items);
int reg_suite_cases(const Registry *reg, const char *suite, TestCase *out, int max_items);
int reg_suite_names(const Registry *reg, char (*names)[NAME_MAX_LEN + 1], int max_items);
void reg_status_counts(const Registry *reg, int counts[STAT_COUNT]);
bool reg_restore(Registry *reg, const TestCase *records, int count);

void jrn_init(Journal *log);
void jrn_free(Journal *log);
void jrn_push(Journal *log, const Registry *reg);
int jrn_length(const Journal *log);
bool jrn_empty(const Journal *log);
Snapshot jrn_rewind(Journal *log, int steps);

bool ops_create(Registry *reg, Journal *log, char (*args)[TOKEN_MAX], int argc, char *err);
bool ops_update(Registry *reg, Journal *log, char (*args)[TOKEN_MAX], int argc, char *err);
bool ops_remove(Registry *reg, Journal *log, char (*args)[TOKEN_MAX], int argc, char *err);
bool ops_rollback(Registry *reg, Journal *log, char (*args)[TOKEN_MAX], int argc, char *err);

bool srch_parse_filters(char (*tokens)[TOKEN_MAX], int count, Filters *out, char *err);
bool srch_matches(const TestCase *item, const Filters *filters);
int srch_filter(const Registry *reg, const Filters *filters, TestCase *out, int max_items);
void srch_run_plan(TestCase *cases, int count);
int srch_rank_suites(const Registry *reg, SuiteRow *rows, int max_rows);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int pct);
int64_t met_average_score(const TestCase *cases, int count);
void met_format_summary(char *buf, size_t cap, const char *suite, const TestCase *cases, int count);
void met_format_report(char *buf, size_t cap, const Registry *reg, const SuiteRow *rows, int row_count);

#endif
