#ifndef CLI_COMMON_H
#define CLI_COMMON_H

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

#define MAX_OBS 400
#define MAX_VARS 6
#define MAX_K 10
#define JOURNAL_LIMIT 100
#define MAX_TOKENS 12
#define TOKEN_CAP 32
#define TOKEN_LEN 32
#define KV_CAP 10
#define KEY_LEN 12
#define VAL_LEN 20
#define LINE_COUNT 16
#define LINE_LEN 160
#define NAME_LEN 9
#define ID_LEN 17

#define INT_MIN_VALUE (-1000LL)
#define INT_MAX_VALUE (1000LL)
#define STRONG_BP 8000LL
#define MODERATE_BP 5000LL
#define WEAK_BP 2000LL
#define BASIS_POINTS 10000LL

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    const char *code;
} CliErr;

typedef struct {
    char items[TOKEN_CAP][TOKEN_LEN];
    int count;
    bool overflow;
} TokenList;

typedef struct {
    char keys[KV_CAP][KEY_LEN];
    char vals[KV_CAP][VAL_LEN];
    int count;
    bool overflow;
} KvList;

typedef struct {
    char name[NAME_LEN];
    int64_t value;
} Field;

typedef struct {
    char id[ID_LEN];
    Field fields[MAX_VARS];
    int count;
} Obs;

typedef struct {
    Obs rows[MAX_OBS];
    int count;
} Registry;

typedef struct {
    Registry *frames[JOURNAL_LIMIT];
    int depth;
} Journal;

typedef struct {
    char a[NAME_LEN];
    char b[NAME_LEN];
    int64_t n;
    int64_t r_bp;
    const char *dir;
    const char *klass;
} CorrResult;

typedef struct {
    int64_t n;
    int64_t mean_mu;
    int64_t median_mu;
    int64_t lowest;
    int64_t highest;
    int64_t spread;
} Stats;

typedef struct {
    char lines[LINE_COUNT][LINE_LEN];
    int count;
} LineBuf;

void lb_reset(LineBuf *buf);
void lb_add(LineBuf *buf, const char *text);
void lb_addf(LineBuf *buf, const char *fmt, ...);

StatusCode err_set(CliErr *err, const char *code);

StatusCode lex_split(const char *raw, TokenList *out);
StatusCode lex_decode_kv(const TokenList *list, int start, KvList *out,
                         CliErr *err);
int lex_kv_find(const KvList *kv, const char *key);
StatusCode lex_parse_id(const char *raw, char *out, CliErr *err);
StatusCode lex_parse_var(const char *raw, char *out, CliErr *err);
StatusCode lex_parse_bounded(const char *raw, int64_t low, int64_t high,
                             const char *range_code, int64_t *out, CliErr *err);

StatusCode dom_build_obs(const char *oid, const KvList *kv, Obs *out,
                         CliErr *err);
StatusCode dom_validate_patch(const KvList *kv, Field *fields, int *count,
                              CliErr *err);
int64_t dom_magnitude(int64_t r_bp);
const char *dom_direction(int64_t r_bp);
const char *dom_classify(int64_t r_bp);

void reg_init(Registry *reg);
int reg_count(const Registry *reg);
int reg_find(const Registry *reg, const char *oid);
StatusCode reg_add(Registry *reg, const Obs *obs, CliErr *err);
StatusCode reg_remove(Registry *reg, const char *oid, CliErr *err);
StatusCode reg_patch(Registry *reg, const char *oid, const Field *fields,
                     int count, int *changed, CliErr *err);
int reg_variables(const Registry *reg, char names[][NAME_LEN], int capacity);
Registry *reg_snapshot(const Registry *reg);
void reg_restore(Registry *reg, const Registry *snap);

void jrn_init(Journal *journal);
int jrn_depth(const Journal *journal);
StatusCode jrn_push(Journal *journal, Registry *snap);
Registry *jrn_pop(Journal *journal, int64_t window, int *restored);
void jrn_clear(Journal *journal);

StatusCode ops_take_id(const KvList *kv, char *oid, KvList *fields,
                        CliErr *err);
StatusCode ops_register(Registry *reg, Journal *journal, const KvList *kv,
                        LineBuf *out, CliErr *err);
StatusCode ops_update(Registry *reg, Journal *journal, const KvList *kv,
                      LineBuf *out, CliErr *err);
StatusCode ops_remove(Registry *reg, Journal *journal, const KvList *kv,
                      LineBuf *out, CliErr *err);
StatusCode ops_rollback(Registry *reg, Journal *journal, const KvList *kv,
                        LineBuf *out, CliErr *err);

int64_t srch_isqrt(int64_t value);
int64_t srch_trunc_div(int64_t numerator, int64_t denominator);
StatusCode srch_correlate(const Registry *reg, const char *left,
                          const char *right, CorrResult *out, CliErr *err);
StatusCode srch_rank(const Registry *reg, int k, CorrResult *out, int *count,
                     CliErr *err);

StatusCode met_describe(const int64_t *values, int count, Stats *out,
                        CliErr *err);
void met_format_correlate(const CorrResult *entry, LineBuf *out);
void met_format_report(const char *var_name, const Stats *stats, LineBuf *out);
void met_format_pair(int position, const CorrResult *entry, LineBuf *out);
void met_format_error(const char *code, LineBuf *out);

#endif
