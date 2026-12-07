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

#define TOKEN_MAX 32
#define TOKEN_TEXT_MAX 64
#define MAX_EXPENSES 2048
#define MAX_BUDGETS 128
#define MAX_JOURNAL 4096
#define MAX_CATEGORIES 128
#define OUT_LINE_MAX 192
#define OUT_MAX_LINES 600

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char text[TOKEN_TEXT_MAX];
    int index;
    bool truncated;
} Token;

typedef struct {
    char ident[17];
    char category[17];
    int64_t amount;
    int day;
} Expense;

typedef struct {
    char category[17];
    int64_t limit_cents;
} Budget;

typedef struct {
    char action[16];
    char ident[17];
    char category[17];
    int64_t amount;
    int day;
    bool had_budget;
    int64_t limit_cents;
} Snapshot;

typedef struct {
    Expense items[MAX_EXPENSES];
    int count;
    Budget budgets[MAX_BUDGETS];
    int budget_count;
} Registry;

typedef struct {
    Snapshot items[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} OperationEngine;

typedef struct {
    char name[17];
} CategoryName;

typedef struct {
    char name[17];
    int64_t spent;
} CategoryRank;

typedef struct {
    char lines[OUT_MAX_LINES][OUT_LINE_MAX];
    int count;
    bool stop;
} CommandResult;

typedef struct {
    char category[17];
    int64_t spent;
    bool budgeted;
    int64_t limit_cents;
    char status[16];
    int64_t used_bps;
    int64_t over;
} BudgetAlert;

int lex_tokenize(const char *line, Token *tokens, int capacity);
StatusCode lex_decode_int(const Token *token, int64_t low, int64_t high,
                          const char *range_error, int64_t *value,
                          const char **error);
StatusCode lex_decode_positive(const Token *token, int64_t high,
                               const char *range_error, int64_t *value,
                               const char **error);
bool lex_valid_id(const Token *token);
bool lex_valid_category(const Token *token);

void dom_classify(int64_t spent, bool budgeted, int64_t limit_cents,
                  char *status, int64_t *used_bps);
bool dom_expense_valid(const Expense *expense);

void reg_init(Registry *registry);
int reg_find(const Registry *registry, const char *ident);
StatusCode reg_add(Registry *registry, const Expense *expense);
StatusCode reg_remove(Registry *registry, const char *ident, Expense *removed);
void reg_restore(Registry *registry, const Expense *expense);
StatusCode reg_update(Registry *registry, const char *ident, int64_t amount, int day);
void reg_set_budget(Registry *registry, const char *category, int64_t limit_cents);
void reg_drop_budget(Registry *registry, const char *category);
bool reg_budget(const Registry *registry, const char *category, int64_t *limit_cents);
int reg_names(const Registry *registry, CategoryName *out, int capacity);
int64_t reg_category_total(const Registry *registry, const char *category);
int reg_size(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const Snapshot *snapshot);
int jrn_size(const Journal *journal);
int64_t jrn_rollback(Journal *journal, Registry *registry, int64_t steps);

void ops_init(OperationEngine *engine);
StatusCode ops_register(OperationEngine *engine, const char *ident,
                        const char *category, int64_t amount, int day,
                        CommandResult *result, const char **error);
StatusCode ops_update(OperationEngine *engine, const char *ident, int64_t amount,
                      int day, CommandResult *result, const char **error);
StatusCode ops_remove(OperationEngine *engine, const char *ident,
                      CommandResult *result, const char **error);
StatusCode ops_budget(OperationEngine *engine, const char *category,
                      int64_t limit_cents, CommandResult *result, const char **error);
StatusCode ops_rollback(OperationEngine *engine, int64_t steps,
                        CommandResult *result, const char **error);
BudgetAlert ops_alert(const Registry *registry, const char *category);

int srch_category(const Registry *registry, const char *category, Expense *out, int capacity);
int srch_ranked(const Registry *registry, int64_t limit, Expense *out, int capacity);
int srch_category_ranks(const Registry *registry, CategoryRank *out, int capacity, int display);
int64_t srch_total(const Expense *expenses, int count);

void resp_init(CommandResult *result);
void resp_push(CommandResult *result, const char *line);
void met_summary(const Registry *registry, CommandResult *result);
void met_category(const Registry *registry, const char *category, CommandResult *result);
void met_render_top(const Registry *registry, int64_t limit, CommandResult *result);

void route_line(OperationEngine *engine, const char *line, CommandResult *result);
void run_engine(void);

#endif
