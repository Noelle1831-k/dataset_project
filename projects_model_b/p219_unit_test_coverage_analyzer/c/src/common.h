#ifndef COVERAGE_COMMON_H
#define COVERAGE_COMMON_H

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

#define LEX_MAX_ID 64
#define LEX_MAX_TOKEN 220
#define LEX_MAX_TOKENS 10
#define DOM_MAX_LINES 10000000LL
#define JRN_MAX_HISTORY 10000

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { BAND_PASS = 0, BAND_WARN, BAND_GAP } Band;

typedef struct {
    char code[32];
} ErrorCode;

static inline void err_set(ErrorCode *err, const char *code) {
    if (err == NULL) {
        return;
    }
    snprintf(err->code, sizeof(err->code), "%s", code);
}

static inline bool err_fail(ErrorCode *err, const char *code) {
    err_set(err, code);
    return false;
}

typedef struct {
    char items[LEX_MAX_TOKENS][LEX_MAX_TOKEN + 1];
    size_t count;
} TokenList;

typedef struct {
    char id[LEX_MAX_ID + 1];
    char path[LEX_MAX_TOKEN + 1];
    int64_t total;
    int64_t covered;
    int64_t threshold;
    int64_t bps;
    Band band;
} CoverageUnit;

typedef struct {
    CoverageUnit *items;
    size_t len;
    size_t cap;
} UnitVec;

typedef struct {
    int64_t low;
    int64_t high;
    bool has_band;
    char band[8];
} FilterSpec;

typedef struct {
    size_t count;
    size_t gaps;
    int64_t total;
    int64_t covered;
    int64_t overall;
    int64_t mean;
    int64_t median;
    int64_t p90;
    CoverageUnit best;
    CoverageUnit worst;
} ReportData;

typedef struct {
    char **items;
    size_t len;
    size_t cap;
} LineList;

typedef struct {
    UnitVec units;
} Registry;

typedef struct {
    CoverageUnit *items;
    size_t count;
} Snapshot;

typedef struct {
    Snapshot *slots;
    size_t len;
    size_t cap;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} OperationEngine;

void lex_split(const char *line, TokenList *tokens);
bool lex_is_ident(const char *token);
bool lex_integer(const char *token, int64_t *out, ErrorCode *err);
bool lex_positive(const char *token, int64_t *out, ErrorCode *err);
bool lex_nonnegative(const char *token, int64_t *out, ErrorCode *err);
bool lex_key_value(const char *token, char *key, size_t key_size, char *value,
                   size_t value_size, ErrorCode *err);
bool lex_path(const char *token, const char **out, ErrorCode *err);

int64_t dom_coverage_bps(int64_t total, int64_t covered);
Band dom_band(int64_t bps, int64_t threshold);
const char *dom_band_text(Band band);
bool dom_parse_band(const char *text, Band *out);
bool dom_build(const char *id, const char *path, int64_t total, int64_t covered,
               int64_t threshold, CoverageUnit *out, ErrorCode *err);
void dom_line(const CoverageUnit *unit, char *buffer, size_t size);
void dom_upper(char *text);
void dom_lower(char *text);

void reg_vec_init(UnitVec *vec);
void reg_vec_free(UnitVec *vec);
bool reg_vec_push(UnitVec *vec, const CoverageUnit *unit, ErrorCode *err);
bool reg_vec_copy(UnitVec *dest, const UnitVec *source, ErrorCode *err);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_contains(const Registry *registry, const char *id);
const CoverageUnit *reg_find(const Registry *registry, const char *id);
bool reg_add(Registry *registry, const CoverageUnit *unit, ErrorCode *err);
bool reg_replace(Registry *registry, const CoverageUnit *unit, ErrorCode *err);
bool reg_remove(Registry *registry, const char *id, ErrorCode *err);
bool reg_list(const Registry *registry, UnitVec *out, ErrorCode *err);
bool reg_load(Registry *registry, const CoverageUnit *items, size_t count, ErrorCode *err);
size_t reg_size(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const Registry *registry, ErrorCode *err);
size_t jrn_depth(const Journal *journal);
bool jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                  size_t *remaining, ErrorCode *err);

bool srch_filter(const UnitVec *units, const FilterSpec *spec, UnitVec *out,
                 ErrorCode *err);
bool srch_top_k(const UnitVec *units, int64_t count, UnitVec *out, ErrorCode *err);

int64_t met_median(const int64_t *values, size_t count);
int64_t met_percentile(const int64_t *values, size_t count, int64_t percent);
bool met_report(const UnitVec *units, LineList *out, ErrorCode *err);

void out_init(LineList *list);
void out_free(LineList *list);
bool out_add(LineList *list, const char *text);
bool out_addf(LineList *list, const char *format, ...);

void ops_init(OperationEngine *engine);
void ops_free(OperationEngine *engine);
bool ops_execute(OperationEngine *engine, const TokenList *tokens, LineList *out,
                 bool *stop, ErrorCode *err);

#endif
