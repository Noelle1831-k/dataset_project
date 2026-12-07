#ifndef EXPENSEPLANNER_COMMON_H
#define EXPENSEPLANNER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID INT64_C(1000000000)
#define MAX_CENTS INT64_C(1000000000)
#define MAX_STEPS INT64_C(1000)
#define MAX_FILTER_LIMIT INT64_C(500)
#define MAX_TOKENS 16
#define MAX_TOKEN_LEN 40
#define OUT_MAX_LINES 1001
#define OUT_LINE_MAX 96

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_NO_MEMORY
} StatusCode;

typedef struct {
    char items[MAX_TOKENS][MAX_TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    char lines[OUT_MAX_LINES][OUT_LINE_MAX];
    size_t count;
    bool stop;
} Output;

static inline void out_reset(Output *out) {
    out->count = 0;
    out->stop = false;
}

static inline bool out_add(Output *out, const char *text) {
    if (out->count >= OUT_MAX_LINES) {
        return false;
    }
    snprintf(out->lines[out->count], OUT_LINE_MAX, "%s", text);
    out->count += 1;
    return true;
}

typedef struct {
    bool has_category;
    char category[25];
    bool has_min;
    int64_t min;
    bool has_max;
    int64_t max;
    char sort[8];
    char order[8];
    bool has_limit;
    int64_t limit;
} FilterOptions;

bool lex_tokenize(const char *line, TokenList *tokens);
bool lex_parse_int(const char *text, int64_t *out);
bool lex_valid_period(const char *text);
bool lex_normalize_category(const char *text, char *out);
bool lex_in_range(int64_t value, int64_t low, int64_t high);
bool lex_parse_filter_options(TokenList *tokens, int start, FilterOptions *options,
                              const char **bad);

typedef struct {
    int64_t ident;
    char period[8];
    char category[25];
    int64_t amount;
    int64_t day;
    int64_t essential;
} Expense;

void dom_make_expense(Expense *expense, int64_t ident, const char *period,
                      const char *category, int64_t amount, int64_t day,
                      int64_t essential);
bool dom_invariants_hold(const Expense *expense);
void dom_row_line(const Expense *expense, char *buffer, size_t capacity);
const char *dom_budget_status(int64_t total, bool has_limit, int64_t limit);
bool dom_utilization_bps(int64_t total, bool has_limit, int64_t limit, int64_t *out);

typedef struct {
    Expense *items;
    size_t count;
    size_t capacity;
} ExpenseVec;

typedef struct {
    char period[8];
    int64_t limit;
} Budget;

typedef struct {
    Budget *items;
    size_t count;
    size_t capacity;
} BudgetVec;

typedef struct {
    ExpenseVec expenses;
    BudgetVec budgets;
    int64_t revision;
} Registry;

void reg_init(Registry *registry);
void reg_free(Registry *registry);
const Expense *reg_find(const Registry *registry, int64_t ident);
bool reg_contains(const Registry *registry, int64_t ident);
bool reg_put(Registry *registry, const Expense *expense);
bool reg_drop(Registry *registry, int64_t ident);
bool reg_budget_for(const Registry *registry, const char *period, int64_t *out);
void reg_set_budget(Registry *registry, const char *period, int64_t limit);
void reg_clear_budget(Registry *registry, const char *period);
int reg_period_rows(const Registry *registry, const char *period, Expense **rows,
                    size_t *count);
size_t reg_expense_count(const Registry *registry);

typedef enum {
    JRN_BUDGET = 0,
    JRN_ADD,
    JRN_UPDATE,
    JRN_REMOVE
} JournalKind;

typedef struct {
    JournalKind kind;
    int64_t ident;
    char period[8];
    bool had_value;
    int64_t previous;
    Expense expense;
} JournalEntry;

typedef struct {
    JournalEntry *items;
    size_t count;
    size_t capacity;
} Journal;

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record_budget(Journal *journal, const char *period, bool had_value,
                       int64_t previous);
bool jrn_record_add(Journal *journal, const Expense *expense);
bool jrn_record_update(Journal *journal, const Expense *expense);
bool jrn_record_remove(Journal *journal, const Expense *expense);
int64_t jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                     Output *output);
size_t jrn_depth(const Journal *journal);

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal);
void ops_set_budget(OperationEngine *engine, const char *period, int64_t limit,
                    Output *output);
void ops_add(OperationEngine *engine, const Expense *expense, Output *output);
void ops_update(OperationEngine *engine, int64_t ident, int64_t amount, int64_t day,
                const char *category, int64_t essential, Output *output);
void ops_remove(OperationEngine *engine, int64_t ident, Output *output);

int srch_filter(const Registry *registry, const char *period,
                const FilterOptions *options, Output *output);
int64_t met_median(const int64_t *values, size_t count);
int64_t met_nearest_rank(const int64_t *values, size_t count, int64_t tenths);
int met_report(const Registry *registry, const char *period, Output *output);

void main_route(TokenList *tokens, OperationEngine *engine, Output *output);
int main_run(FILE *input, FILE *output);

#endif
