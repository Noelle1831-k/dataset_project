#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_AMOUNT 100000000LL
#define MAX_ID 1000000LL
#define MAX_DAY 365LL
#define MAX_TOP 100LL
#define MAX_CAT 12
#define CAT_LEN 16
#define TOKEN_LEN 64
#define MAX_TOKENS 8
#define MAX_ITEMS 2048
#define MAX_BUDGETS 256
#define MAX_ACTIONS 2048

typedef struct {
    int eid;
    char cat[CAT_LEN];
    long long amount;
    int day;
} Expense;

typedef struct {
    char cat[CAT_LEN];
    long long limit;
} Budget;

typedef struct {
    Expense items[MAX_ITEMS];
    int count;
    Budget budgets[MAX_BUDGETS];
    int bcount;
} Store;

typedef enum {
    ACT_ADD = 1,
    ACT_UPDATE = 2,
    ACT_DELETE = 3,
    ACT_BUDGET = 4
} ActionKind;

typedef struct {
    ActionKind kind;
    int eid;
    long long old_amount;
    Expense rec;
    char cat[CAT_LEN];
    bool had;
    long long prev;
} Action;

typedef struct {
    Action entries[MAX_ACTIONS];
    int top;
} Hist;

/* parser.c */
int split_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens);
bool all_digits(const char *text);
bool parse_uint(const char *text, long long limit, long long *out);
bool valid_cat(const char *text);
const char *num_error(const char *text, long long limit, long long low, long long *out);

/* store.c */
void store_init(Store *store);
int store_find(const Store *store, int eid);
Expense *store_get(Store *store, int eid);
bool store_put(Store *store, const Expense *exp);
bool store_drop(Store *store, int eid, Expense *dropped);
long long store_category_total(const Store *store, const char *cat, long long *seen);
int budget_find(const Store *store, const char *cat);
long long budget_get(const Store *store, const char *cat, bool *found);
void budget_set(Store *store, const char *cat, long long limit, bool *had, long long *prev);
void budget_drop(Store *store, const char *cat);
int store_categories(const Store *store, char out[][CAT_LEN], int max);

/* mutations.c */
void cmd_add(Store *store, Hist *hist, char tokens[][TOKEN_LEN], int count);
void cmd_update(Store *store, Hist *hist, char tokens[][TOKEN_LEN], int count);
void cmd_delete(Store *store, Hist *hist, char tokens[][TOKEN_LEN], int count);
void cmd_budget(Store *store, Hist *hist, char tokens[][TOKEN_LEN], int count);

/* history.c */
void hist_init(Hist *hist);
void hist_record_add(Hist *hist, int eid);
void hist_record_update(Hist *hist, int eid, long long old_amount);
void hist_record_delete(Hist *hist, const Expense *exp);
void hist_record_budget(Hist *hist, const char *cat, bool had, long long prev);
void cmd_undo(Store *store, Hist *hist, char tokens[][TOKEN_LEN], int count);

/* query.c */
void cmd_list(Store *store, char tokens[][TOKEN_LEN], int count);
void cmd_top(Store *store, char tokens[][TOKEN_LEN], int count);

/* ranking.c */
int expense_cmp(const void *left, const void *right);
int amount_cmp(const void *left, const void *right);
int sort_expenses(Expense *items, int count);
int sort_amounts(long long *values, int count);

/* analytics.c */
void cmd_report(Store *store, char tokens[][TOKEN_LEN], int count);
void cmd_stats(Store *store, char tokens[][TOKEN_LEN], int count);

/* main.c */
void dispatch(Store *store, Hist *hist, char tokens[][TOKEN_LEN], int count);
int run_loop(void);

#endif
