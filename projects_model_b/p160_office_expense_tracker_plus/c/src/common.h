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

#define DOM_TOKEN_CAP 25
#define LEX_TOKEN_CAP 64
#define LEX_MAX_ARGS 8
#define LEX_MAX_COMMAND 16
#define MAX_AMOUNT 1000000000LL
#define MAX_STEPS 1000
#define UNSET_BUDGET (-1LL)
#define JOURNAL_CAP 4096

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE,
    ST_SYNTAX,
    ST_RANGE
} StatusCode;

typedef struct {
    char command[LEX_MAX_COMMAND];
    char args[LEX_MAX_ARGS][LEX_TOKEN_CAP];
    int argc;
} LexLine;

typedef struct {
    char expense_id[DOM_TOKEN_CAP];
    char category[DOM_TOKEN_CAP];
    int64_t amount_cents;
    int64_t revision;
} DomExpense;

typedef struct {
    char category[DOM_TOKEN_CAP];
    int64_t limit_cents;
} DomBudget;

typedef struct {
    char name[DOM_TOKEN_CAP];
} CategoryName;

typedef struct {
    DomExpense *expenses;
    size_t expense_count;
    size_t expense_capacity;
    DomBudget *budgets;
    size_t budget_count;
    size_t budget_capacity;
    int64_t revision;
} Registry;

typedef struct {
    DomExpense *expenses;
    size_t expense_count;
    DomBudget *budgets;
    size_t budget_count;
    int64_t revision;
} RegistrySnapshot;

typedef struct {
    RegistrySnapshot *snapshots;
    size_t count;
    size_t capacity;
} JournalLog;

typedef struct {
    char name[DOM_TOKEN_CAP];
    int64_t spend_cents;
    int64_t budget_cents;
    size_t count;
    int over_budget;
} CategoryRow;

StatusCode lex_parse(const char *line, LexLine *out);
StatusCode lex_expect_arity(int argc, int low, int high);
StatusCode lex_decode_id(const char *token, char out[DOM_TOKEN_CAP]);
StatusCode lex_decode_scope(const char *token, char out[DOM_TOKEN_CAP]);
StatusCode lex_decode_amount(const char *token, int64_t *out);
StatusCode lex_decode_steps(const char *token, int *out);
StatusCode lex_decode_top(const char *token, int *out);
const char *lex_status_text(StatusCode status);

bool dom_value_ok(int64_t value);
DomExpense dom_build(const char *expense_id, const char *category, int64_t amount, int64_t revision);
bool dom_budget_defined(int64_t limit_cents);
bool dom_over_budget(int64_t spend_cents, int64_t limit_cents);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
DomExpense *reg_find(Registry *registry, const char *expense_id);
bool reg_add(Registry *registry, const DomExpense *expense);
bool reg_remove(Registry *registry, const char *expense_id);
void reg_set_budget(Registry *registry, const char *category, int64_t limit);
int64_t reg_budget_for(const Registry *registry, const char *category);
int64_t reg_spend_for(const Registry *registry, const char *scope);
size_t reg_active_count(const Registry *registry);
DomExpense *reg_active_items(const Registry *registry, size_t *count_out);
CategoryName *reg_category_names(const Registry *registry, size_t *count_out);
bool reg_snapshot(const Registry *registry, RegistrySnapshot *out);
void reg_restore(Registry *registry, const RegistrySnapshot *snapshot);
void reg_snapshot_free(RegistrySnapshot *snapshot);

void jrn_init(JournalLog *journal);
void jrn_free(JournalLog *journal);
bool jrn_record(JournalLog *journal, const Registry *registry);
int jrn_rollback(JournalLog *journal, Registry *registry, int steps);

StatusCode ops_register(Registry *registry, JournalLog *journal, const char *id,
                        const char *category, int64_t amount);
StatusCode ops_update(Registry *registry, JournalLog *journal, const char *id,
                      int64_t amount, const char *category, bool change_category);
StatusCode ops_remove(Registry *registry, JournalLog *journal, const char *id);
StatusCode ops_budget(Registry *registry, JournalLog *journal, const char *category, int64_t limit);
StatusCode ops_rollback(Registry *registry, JournalLog *journal, int steps);

DomExpense *srch_filter(Registry *registry, const char *scope, int64_t minimum,
                        int64_t maximum, size_t *count_out);
CategoryRow *srch_ranked(Registry *registry, int limit, size_t *count_out);
CategoryRow *srch_category_rows(Registry *registry, size_t *count_out);
int srch_expense_order(const void *left, const void *right);
int srch_category_order(const void *left, const void *right);

void met_print_filter(const DomExpense *items, size_t count);
void met_print_stats(const char *scope, const DomExpense *items, size_t count, int64_t budget);
void met_print_top(const CategoryRow *rows, size_t count);
void met_print_categories(const Registry *registry);

#endif
