#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 1000
#define MAX_BUDGETS 64
#define MAX_HISTORY 4096
#define TOKEN_CAP 64
#define MAX_TOKENS 16

typedef struct {
    char id[17];
    char cat[17];
    long long amount;
    int day;
} Expense;

typedef struct {
    char cat[17];
    long long limit;
} Budget;

typedef struct {
    Expense expenses[MAX_EXPENSES];
    int count;
    Budget budgets[MAX_BUDGETS];
    int budget_count;
} Store;

typedef struct {
    char kind[8];
    char id[17];
    Expense prev;
    char cat[17];
    long long prev_limit;
    int has_prev_limit;
} UndoRecord;

typedef struct {
    UndoRecord records[MAX_HISTORY];
    int count;
} History;

typedef struct {
    long long count;
    long long total;
    long long mean;
    long long max_amount;
    long long min_amount;
    int over;
} CategoryReport;

int token_ok(const char *text);
int as_int(const char *text, long long *out);
int parse_line(const char *line, char tokens[][TOKEN_CAP], int max_tokens);
int in_range(long long value, long long low, long long high);

void store_init(Store *store);
int store_count(const Store *store);
int store_find(const Store *store, const char *id);
int store_has(const Store *store, const char *id);
Expense *store_get(Store *store, const char *id);
void store_insert(Store *store, const Expense *expense);
void store_remove(Store *store, const char *id);
void store_set_budget(Store *store, const char *category, long long limit);
void store_drop_budget(Store *store, const char *category);
int store_budget_of(const Store *store, const char *category, long long *limit);
int store_category_items(const Store *store, const char *category, Expense *out, int cap);

void history_init(History *history);
void history_push(History *history, const UndoRecord *record);
const UndoRecord *history_peek(const History *history);
void history_pop(History *history);
int history_depth(const History *history);
int history_empty(const History *history);
void history_clear(History *history);

const char *add_expense(Store *store, History *history, const char *id, const char *category,
                        long long amount, int day);
const char *update_expense(Store *store, History *history, const char *id, long long amount,
                           const char *category);
const char *delete_expense(Store *store, History *history, const char *id);
const char *set_budget(Store *store, History *history, const char *category, long long limit);
int undo_last(Store *store, History *history, char *kind_out);

int range_scan(const Store *store, int low, int high, Expense *out, int cap);
long long count_in_range(const Store *store, int low, int high);
int category_expenses(const Store *store, const char *category, Expense *out, int cap);

int rank_all(const Store *store, Expense *out, int cap);
int top_expenses(const Store *store, long long k, Expense *out, int cap);
int rank_category(const Store *store, const char *category, Expense *out, int cap);

CategoryReport category_report(const Store *store, const char *category);
void format_report(const char *category, const CategoryReport *report, char *out, size_t cap);
void overall_stats(const Store *store, char *out, size_t cap);

int handle_command(Store *store, History *history, char tokens[][TOKEN_CAP], int count);

#endif
