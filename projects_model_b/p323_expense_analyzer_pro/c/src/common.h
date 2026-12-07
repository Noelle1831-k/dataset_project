#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define AMOUNT_MAX 100000000LL
#define ID_MIN 1LL
#define ID_MAX 999999LL
#define DAY_MIN 1LL
#define DAY_MAX 31LL
#define K_MAX 64LL
#define HORIZON_MIN 1LL
#define HORIZON_MAX 365LL
#define MAX_RECORDS 512
#define MAX_CATS 64
#define MAX_JOURNAL 96

#define CAT_MAX 20
#define TOK_MAX 12
#define LINE_CAP 512
#define ARENA_CAP 512

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    int64_t rid;
    char category[CAT_MAX];
    int64_t cents;
    int64_t day;
} Expense;

typedef struct {
    char names[MAX_CATS][CAT_MAX];
    int64_t cents[MAX_CATS];
    int n;
} Budgets;

typedef struct {
    Expense records[MAX_RECORDS];
    int n_records;
    Budgets budgets;
} Snapshot;

typedef struct {
    Expense records[MAX_RECORDS];
    int n_records;
    Budgets budgets;
    int64_t total_cents;
} Registry;

typedef struct {
    Snapshot *slots;
    int cap;
    int start;
    int count;
    int dropped;
} Journal;

typedef struct {
    Registry *reg;
    Journal *jrn;
} Engine;

typedef struct {
    int has_category;
    char category[CAT_MAX];
    int64_t day_min;
    int64_t day_max;
    int64_t min_cents;
    int64_t max_cents;
    int64_t horizon;
} Scope;

typedef struct {
    int64_t count;
    int64_t total;
    int64_t avg;
    int64_t median;
    int64_t p90;
    int64_t max;
    int64_t min;
    int64_t outliers;
    int64_t threshold;
} Summary;

typedef struct {
    int64_t rank;
    char name[CAT_MAX];
    int64_t cents;
    int64_t share;
} RankRow;

int lex_tokenize(const char *line, char *arena, size_t cap, char *tokens[], int max_tokens);
StatusCode lex_verb(const char *raw, char *verb, size_t cap, const char **err);
StatusCode lex_int(const char *text, int64_t lo, int64_t hi, const char *code,
                   int64_t *out, const char **err);
StatusCode lex_category(const char *text, char *out, const char **err);
StatusCode lex_pair(const char *token, char *key, size_t kcap, char *value,
                    size_t vcap, const char **err);
StatusCode lex_arity(int ntok, int want, const char **err);

void dom_make(int64_t rid, const char *category, int64_t cents, int64_t day, Expense *out);
int64_t dom_utilization(int64_t spent, int64_t budget);
const char *dom_status_for(int64_t spent, int64_t budget);
const char *dom_alert_level(int64_t util_bps);
void dom_default_scope(Scope *scope);
bool dom_in_scope(const Expense *rec, const Scope *scope);

void reg_init(Registry *reg);
int reg_find(const Registry *reg, int64_t rid);
bool reg_has(const Registry *reg, int64_t rid);
StatusCode reg_insert(Registry *reg, const Expense *rec, const char **err);
StatusCode reg_replace(Registry *reg, int64_t rid, const Expense *rec, const char **err);
bool reg_remove(Registry *reg, int64_t rid);
StatusCode reg_set_budget(Registry *reg, const char *category, int64_t cents, const char **err);
int64_t reg_budget_of(const Registry *reg, const char *category);
int reg_categories(const Registry *reg, char names[][CAT_MAX], int max);
int64_t reg_spend_for(const Registry *reg, const char *category);
void reg_snapshot(const Registry *reg, Snapshot *snap);
void reg_restore(Registry *reg, const Snapshot *snap);

void jrn_init(Journal *jrn, Snapshot *slots, int cap);
void jrn_push(Journal *jrn, const Snapshot *state);
void jrn_pop(Journal *jrn);
const Snapshot *jrn_rollback(Journal *jrn, int n);
int jrn_size(const Journal *jrn);

StatusCode ops_register(Engine *eng, char *tokens[], int ntok, const char **err);
StatusCode ops_update(Engine *eng, char *tokens[], int ntok, const char **err);
StatusCode ops_remove(Engine *eng, char *tokens[], int ntok, const char **err);
StatusCode ops_budget(Engine *eng, char *tokens[], int ntok, const char **err);
StatusCode ops_rollback(Engine *eng, char *tokens[], int ntok, const char **err);
void ops_policy_print(const char *category, int64_t spent, int64_t budget);

int srch_filter(const Registry *reg, const Scope *scope, Expense out[], int max);
int srch_rank(const Registry *reg, int k, RankRow rows[], int max, int64_t *total,
              int *categories);
int64_t srch_scan_days(const Expense rows[], int n);

void met_summarize(const Expense rows[], int n, Summary *out);
void met_print_head(const Scope *scope, const Summary *summary, int64_t spend,
                    int64_t budget, int64_t remaining, int64_t util);
void met_print_tail(const Scope *scope, const Summary *summary, int categories,
                    int64_t basis, int64_t projected);
void met_print_leaderboard(const RankRow rows[], int nrows, int64_t total, int categories, int k);

#endif
