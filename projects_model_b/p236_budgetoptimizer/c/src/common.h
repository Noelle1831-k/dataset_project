#ifndef P236_BUDGET_COMMON_H
#define P236_BUDGET_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define P236_MAX_NAME 21
#define P236_MAX_TOKEN 64
#define P236_MAX_ARGS 16
#define P236_MAX_OPTIONS 8
#define P236_MAX_LINE 512
#define P236_MAX_RESULTS 1200

#define P236_MAX_BUDGET INT64_C(10000000000)
#define P236_MAX_EXPENSE INT64_C(10000000000)
#define P236_MAX_INCOME INT64_C(100000000000)
#define P236_SCAN_LIMIT INT64_C(1000000000000)
#define P236_MAX_TOP 100
#define P236_DEFAULT_TOP 5
#define P236_ADVICE_LIMIT 5

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef enum {
    LEX_OK = 0,
    LEX_SYNTAX,
    LEX_ARG,
    LEX_RANGE,
    LEX_UNKNOWN,
    LEX_DUP,
    LEX_EMPTY
} LexCode;

typedef struct {
    char name[P236_MAX_NAME];
    int64_t budget;
    int64_t spent;
    int64_t count;
} Category;

typedef struct {
    char name[P236_MAX_NAME];
    int64_t budget;
    int64_t spent;
    int64_t count;
} Snapshot;

typedef struct {
    char keys[P236_MAX_OPTIONS][P236_MAX_TOKEN];
    char vals[P236_MAX_OPTIONS][P236_MAX_TOKEN];
    int n;
} Options;

typedef struct {
    Category *items;
    size_t len;
    size_t cap;
} Registry;

typedef struct {
    char kind[16];
    char name[P236_MAX_NAME];
    bool has_before;
    Snapshot before;
    int64_t income;
    int64_t income_entries;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    size_t len;
    size_t cap;
} Journal;

typedef struct {
    Registry repo;
    Journal journal;
    int64_t income;
    int64_t income_entries;
} Engine;

const char *lex_code_text(LexCode code);
void lex_upper_copy(const char *src, char *dst, size_t cap);
int lex_tokenize(const char *line, char tokens[][P236_MAX_TOKEN], int max_tokens);
LexCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
LexCode lex_parse_name(const char *text, char out[P236_MAX_NAME]);
LexCode lex_parse_keyword(const char *text, const char *const *allowed, int nallowed,
                          char *out, size_t cap);
LexCode lex_split_options(char tokens[][P236_MAX_TOKEN], int ntokens,
                          const char *const *allowed, int nallowed, Options *opts);
bool lex_has_option(const Options *opts, const char *key);
const char *lex_option_value(const Options *opts, const char *key);

int64_t dom_util_bp(int64_t spent, int64_t budget);
const char *dom_status_of(int64_t spent, int64_t budget);
int64_t dom_overspend_of(int64_t spent, int64_t budget);
int64_t dom_remaining_of(int64_t spent, int64_t budget);
void dom_snapshot_of(const Category *category, Snapshot *out);
void dom_restore_category(const Snapshot *snapshot, Category *out);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
bool reg_contains(const Registry *reg, const char *name);
int reg_find(const Registry *reg, const char *name);
void reg_add(Registry *reg, const Category *category);
void reg_drop(Registry *reg, const char *name);
void reg_restore(Registry *reg, const Snapshot *snapshot);
Category *reg_require(Registry *reg, const char *name);
size_t reg_count(const Registry *reg);
int64_t reg_total_budget(const Registry *reg);
int64_t reg_total_spent(const Registry *reg);
int64_t reg_over_count(const Registry *reg);
int reg_budgets(const Registry *reg, int64_t *out, int cap);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
size_t jrn_size(const Journal *journal);
void jrn_record(Journal *journal, const char *kind, const char *name,
                const Snapshot *before, int64_t income, int64_t income_entries);
bool jrn_rollback(Journal *journal, size_t steps, Registry *repo,
                  int64_t *income, int64_t *income_entries);

int64_t srch_metric_value(const Category *category, const char *metric);
int srch_select(Registry *repo, const Options *opts, Category **picked, int cap,
                LexCode *err);
void srch_sort(Category **items, int count, const char *key);
int srch_filter(Registry *repo, char args[][P236_MAX_TOKEN], int nargs,
                char out[][P236_MAX_LINE], int cap, LexCode *err);
int srch_leaderboard(Registry *repo, char args[][P236_MAX_TOKEN], int nargs,
                     char out[][P236_MAX_LINE], int cap, LexCode *err);

int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int pct);
void met_format_row(const Category *category, char *buf, size_t cap);
void met_rank_line(int position, const Category *category, int64_t value,
                   char *buf, size_t cap);
int met_build_report(Engine *engine, char out[][P236_MAX_LINE], int cap);

void ops_init(Engine *engine);
void ops_free(Engine *engine);
int ops_dispatch(Engine *engine, const char *verb, char args[][P236_MAX_TOKEN],
                 int nargs, char out[][P236_MAX_LINE], int cap, LexCode *err);

#endif
