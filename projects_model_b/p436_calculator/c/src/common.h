#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define VALUE_LIMIT INT64_C(1000000000000000)
#define BP_LIMIT INT64_C(10000)
#define PCT_BASE INT64_C(1000000)
#define MANTISSA_LIMIT INT64_C(1000000000)
#define EXP_LIMIT 9
#define JOURNAL_CAPACITY 64
#define REG_CAPACITY 2048
#define TOKEN_MAX 24
#define TOKEN_LEN 96
#define LEADERBOARD_CAP 20
#define BUFFER_LEN 4096

#define SCOPE_ALL "ALL"
#define STATUS_ACTIVE "ACTIVE"
#define STATUS_ARCHIVED "ARCHIVED"

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    int64_t rid;
    char name[32];
    char kind[8];
    char status[16];
    int64_t value;
    int64_t ops;
    int64_t rev;
    bool used;
} Record;

typedef struct {
    int64_t rid;
    bool existed;
    Record image;
} JournalEntry;

typedef struct {
    JournalEntry entries[JOURNAL_CAPACITY];
    int count;
} Journal;

typedef struct {
    Record slots[REG_CAPACITY];
    int64_t issued;
} Registry;

/* lexer.c */
int lex_tokenize(char *line, char **tokens, int max_tokens);
bool lex_is_int(const char *token);
bool lex_parse_int(const char *token, int64_t limit, int64_t *value);
bool lex_parse_uint(const char *token, int64_t limit, int64_t *value);
bool lex_valid_name(const char *token);
bool lex_valid_kind(const char *token);
bool lex_split_pair(const char *token, char *left, size_t left_cap, char *right, size_t right_cap);

/* domain.c */
int64_t dom_trunc_div(int64_t numerator, int64_t denominator);
bool dom_calc_sci(int64_t mantissa, int64_t exponent, int64_t *value);
bool dom_calc_pct(int64_t basis_points, int64_t *value);
bool dom_calc_unit(int64_t amount, const char *unit, int64_t *value);
void dom_make_record(Record *record, int64_t rid, const char *name, const char *kind, int64_t value);
void dom_touch(Record *record);
bool dom_is_status(const char *status);
bool dom_is_kind(const char *kind);
void out_err(const char *code);

/* registry.c */
void reg_init(Registry *reg);
int64_t reg_allocate(Registry *reg);
Record *reg_get(Registry *reg, int64_t rid);
Record *reg_find(Registry *reg, const char *name);
bool reg_insert(Registry *reg, const Record *record);
bool reg_drop(Registry *reg, int64_t rid);
void reg_rename(Registry *reg, Record *record, const char *new_name);
int reg_count(const Registry *reg);
int reg_count_status(const Registry *reg, const char *status);
int reg_collect(const Registry *reg, Record *out, int cap, bool active_only);

/* journal.c */
void jrn_init(Journal *journal);
int jrn_push(Journal *journal, int64_t rid, bool existed, const Record *image);
int jrn_depth(const Journal *journal);
const JournalEntry *jrn_pop(Journal *journal);

/* ops.c */
void ops_register(Registry *reg, Journal *journal, char **tokens, int count);
void ops_update(Registry *reg, Journal *journal, char **tokens, int count);
void ops_remove(Registry *reg, Journal *journal, char **tokens, int count);
void ops_rollback(Registry *reg, Journal *journal, char **tokens, int count);

/* search.c */
bool srch_compare(const char *op, int64_t left, int64_t right);
int srch_filter(Registry *reg, const char *kind, const char *status, const char *op,
                int64_t target, Record *out, int cap);
int srch_leaderboard(Registry *reg, int64_t limit, const char *kind, Record *out, int cap);
void srch_render_filter(const Record *records, int count);
void srch_render_leaderboard(const Record *records, int count);
int64_t srch_kind_total(const Registry *reg, const char *kind);
bool srch_is_kind(const char *token);

/* metrics.c */
int64_t met_mean(const int64_t *values, int n);
int64_t met_median(const int64_t *values, int n);
int64_t met_percentile(const int64_t *values, int n, int pct);
int64_t met_deviation(const int64_t *values, int n, int64_t center);
int64_t met_outliers(const int64_t *values, int n, int64_t center, int64_t spread);
void met_report(const Registry *reg, const char *kind);
void met_inspect(Registry *reg, int64_t rid);

#endif
