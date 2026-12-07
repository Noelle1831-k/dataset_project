#ifndef EXPENSE_COMMON_H
#define EXPENSE_COMMON_H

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

#define MAX_ID 16
#define MAX_CAT 20
#define MAX_TOKEN 64
#define MAX_TOKENS 8
#define MAX_EXPENSES 1024
#define MAX_BUDGETS 64
#define MAX_CATEGORIES 128
#define MAX_JOURNAL 2048
#define MAX_OUTPUT_LINES 1200
#define MAX_LINE_TEXT 192

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef enum {
    EC_OK = 0,
    EC_SYNTAX,
    EC_UNKNOWN_COMMAND,
    EC_BAD_ARG,
    EC_BAD_ID,
    EC_BAD_CATEGORY,
    EC_BAD_AMOUNT,
    EC_BAD_STEPS,
    EC_BAD_K,
    EC_EXISTS,
    EC_NOT_FOUND
} ErrCode;

typedef struct {
    char tokens[MAX_TOKENS][MAX_TOKEN];
    int count;
} TokenList;

typedef struct {
    char id[MAX_ID + 1];
    char category[MAX_CAT + 1];
    int64_t amount;
    bool used;
} Expense;

typedef struct {
    char category[MAX_CAT + 1];
    int64_t limit;
    bool used;
} Budget;

typedef struct {
    Expense expenses[MAX_EXPENSES];
    int expense_count;
    Budget budgets[MAX_BUDGETS];
    int budget_count;
} Registry;

typedef struct {
    char category[MAX_CAT + 1];
    int64_t spend;
    int64_t limit;
    int64_t remaining;
    char status[12];
} CategoryRow;

typedef struct {
    char kind[10];
    char key[MAX_CAT + 1];
    bool had_prev;
    char category[MAX_CAT + 1];
    int64_t amount;
    int64_t limit;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    char lines[MAX_OUTPUT_LINES][MAX_LINE_TEXT];
    int count;
    bool stop;
} Response;

ErrCode lex_tokenize(const char *line, TokenList *out);
ErrCode lex_command(const TokenList *tokens, char out[16]);
ErrCode lex_id(const char *token, char out[MAX_ID + 1]);
ErrCode lex_category(const char *token, char out[MAX_CAT + 1]);
ErrCode lex_amount(const char *token, int64_t *out);
ErrCode lex_steps(const char *token, int64_t *out);
ErrCode lex_k(const char *token, int64_t *out);
ErrCode lex_uint(const char *token, int64_t low, int64_t high, ErrCode code,
                 int64_t *out);
const char *lex_err_name(ErrCode code);

ErrCode dom_build_expense(const char *id, const char *category, int64_t amount,
                          Expense *out);
ErrCode dom_build_budget(const char *category, int64_t limit, Budget *out);
const char *dom_status_text(int64_t spend, int64_t limit);
void dom_project_row(const char *category, int64_t spend, int64_t limit,
                     CategoryRow *row);
int64_t dom_overrun(int64_t spend, int64_t limit);

void reg_init(Registry *registry);
int reg_expense_count(const Registry *registry);
bool reg_has_expense(const Registry *registry, const char *id);
const Expense *reg_get_expense(const Registry *registry, const char *id);
StatusCode reg_add_expense(Registry *registry, const Expense *expense);
StatusCode reg_replace_expense(Registry *registry, const Expense *expense);
StatusCode reg_remove_expense(Registry *registry, const char *id);
int reg_budget_count(const Registry *registry);
int reg_find_budget(const Registry *registry, const char *category);
int64_t reg_budget_limit(const Registry *registry, const char *category);
StatusCode reg_set_budget(Registry *registry, const Budget *budget);
StatusCode reg_clear_budget(Registry *registry, const char *category);
bool reg_has_category(const Registry *registry, const char *category);
int64_t reg_total_spend(const Registry *registry);
int64_t reg_spend_for(const Registry *registry, const char *category);
int64_t reg_budget_total(const Registry *registry);
int reg_collect_categories(const Registry *registry,
                           char names[][MAX_CAT + 1], int maximum);

void jrn_init(Journal *journal);
void jrn_record_register(Journal *journal, const char *id);
void jrn_record_update(Journal *journal, const Expense *previous);
void jrn_record_remove(Journal *journal, const Expense *previous);
void jrn_record_budget(Journal *journal, const char *category, int64_t old_limit);
int jrn_rewind(Journal *journal, Registry *registry, int steps);
int jrn_depth(const Journal *journal);

void ops_register(Registry *registry, Journal *journal, const char *id,
                  const char *category, int64_t amount, Response *out);
void ops_update(Registry *registry, Journal *journal, const char *id,
                const char *category, int64_t amount, Response *out);
void ops_remove(Registry *registry, Journal *journal, const char *id, Response *out);
void ops_budget(Registry *registry, Journal *journal, const char *category,
                int64_t limit, Response *out);
void ops_rollback(Registry *registry, Journal *journal, int steps, Response *out);
void ops_report(Registry *registry, const char *category, Response *out);
void ops_leaderboard(Registry *registry, int width, const char *category,
                     Response *out);

int srch_build_rows(const Registry *registry, const char *category,
                    CategoryRow *rows, int maximum);
int srch_collect_leaderboard(const Registry *registry, int width,
                             const char *category, Expense *selected, int maximum);
int srch_derive_amounts(const Registry *registry, const char *category,
                        int64_t *values, int maximum);

void resp_reset(Response *response);
void resp_add(Response *response, const char *text);
void resp_format(Response *response, const char *format, ...);
void resp_err(Response *response, ErrCode code);
void met_format_report(Response *response, const CategoryRow *rows, int count);
void met_summary(Response *response, const CategoryRow *rows, int count);
void met_stats(Response *response, const int64_t *values, int count);
void met_leaderboard(Response *response, const Expense *selected, int count,
                     int64_t overall_total);

#endif
