#ifndef P349_COMMON_H
#define P349_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_VALUE INT64_C(1000000000000)
#define SCALE INT64_C(1000000)
#define MAX_VARS 256
#define MAX_CALCS 512
#define MAX_SNAPSHOTS 1024
#define MAX_ID 32
#define MAX_EXPR 256
#define MAX_OUT 16384
#define MAX_TOKEN 256
#define MAX_PARTS 24
#define MAX_TOKENS 48

typedef int64_t i64;

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_DUP,
    ST_RANGE,
    ST_MATH,
    ST_UNKNOWN
} StatusCode;

typedef enum { TK_NUM, TK_IDENT, TK_OP, TK_LP, TK_RP, TK_COMMA, TK_EOF } TokenKind;
typedef struct { TokenKind kind; char text[MAX_TOKEN]; } Token;

typedef struct { char name[MAX_ID]; i64 value; } Variable;
typedef struct {
    char calc_id[MAX_ID];
    char expr[MAX_EXPR];
    i64 value;
    char band[8];
} Calculation;

typedef struct {
    int var_count;
    Variable variables[MAX_VARS];
    int calc_count;
    Calculation calculations[MAX_CALCS];
    i64 revision;
    i64 set_count;
    i64 eval_count;
} Registry;

typedef Registry Snapshot;

typedef struct {
    Snapshot **items;
    int count;
    int capacity;
    i64 total_rollbacks;
} Journal;

typedef struct {
    bool has_min;
    bool has_max;
    bool has_band;
    i64 minimum;
    i64 maximum;
    char band[8];
} FilterCriteria;

typedef struct {
    i64 count;
    i64 mean;
    i64 median;
    i64 minimum;
    i64 maximum;
    i64 spread;
} Report;

/* lexer */
int lex_split(const char *line, char parts[MAX_PARTS][MAX_TOKEN]);
StatusCode lex_parse_int(const char *text, i64 *out);
bool lex_is_identifier(const char *text);
StatusCode lex_tokenize(const char *expr, Token *tokens, int *count);
void lex_normalized(const Token *tokens, int count, char *out);

/* domain */
const char *dom_band(i64 value);
StatusCode dom_div(i64 a, i64 b, i64 *out);
StatusCode dom_mod(i64 a, i64 b, i64 *out);
StatusCode dom_mul(i64 a, i64 b, i64 *out);
StatusCode dom_isqrt(i64 n, i64 *out);
StatusCode dom_pow(i64 base, i64 exponent, i64 *out);
StatusCode dom_log10(i64 n, i64 *out);
StatusCode dom_exp2(i64 n, i64 *out);
i64 dom_sin_deg(i64 degrees);
i64 dom_cos_deg(i64 degrees);
void dom_build_calc(const char *calc_id, const char *expr, i64 value, Calculation *out);

/* registry */
void reg_init(Registry *reg);
void reg_set(Registry *reg, const char *name, i64 value);
Variable *reg_var(Registry *reg, const char *name);
void reg_add(Registry *reg, const Calculation *calc);
Calculation *reg_calc(Registry *reg, const char *calc_id);
void reg_export(const Registry *reg, Snapshot *out);
void reg_import(Registry *reg, const Snapshot *state);

/* journal */
void jrn_init(Journal *journal);
void jrn_capture(Journal *journal, const Registry *reg);
StatusCode jrn_rollback(Journal *journal, Registry *reg, i64 steps, i64 *restored);
void jrn_free(Journal *journal);

/* ops */
StatusCode ops_evaluate(Registry *reg, const char *expression, char *normalized, i64 *value);

/* search */
StatusCode srch_parse_filters(char parts[MAX_PARTS][MAX_TOKEN], int start, int end,
                              FilterCriteria *out);
int srch_filter(Registry *reg, const FilterCriteria *criteria, Calculation *out, int max);
int srch_leaderboard(Registry *reg, i64 limit, Calculation *out, int max, StatusCode *status);
void srch_format_ids(const Calculation *records, int count, char *out);
void srch_format_ranked(const Calculation *records, int count, char *out);

/* metrics */
StatusCode met_build(Registry *reg, Report *out);
void met_render(const Report *report, char *out);

#endif
