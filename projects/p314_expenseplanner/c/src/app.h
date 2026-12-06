#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define EP_MAX_ID 1000000000
#define EP_MAX_AMOUNT 1000000000LL
#define EP_MAX_DAY 10000
#define EP_MAX_K 1000000
#define EP_MAX_LIMIT 1000000000LL
#define EP_CATEGORY_MAX 24
#define EP_MAX_CATEGORY_LENGTH 20
#define EP_MAX_ITEMS 4096
#define EP_MAX_BUDGETS 256
#define EP_MAX_HISTORY 4096
#define EP_MAX_CATEGORIES 256

enum {
    EP_OP_EMPTY = 0,
    EP_OP_ADD,
    EP_OP_UPDATE,
    EP_OP_DELETE,
    EP_OP_BUDGET,
    EP_OP_QUERY,
    EP_OP_TOP,
    EP_OP_REPORT,
    EP_OP_UNDO,
    EP_OP_QUIT,
    EP_OP_ERROR
};

enum {
    EP_ERR_NONE = 0,
    EP_ERR_ARG,
    EP_ERR_RANGE,
    EP_ERR_DUP_ID,
    EP_ERR_NOT_FOUND,
    EP_ERR_HISTORY_EMPTY,
    EP_ERR_CMD
};

enum {
    EP_ACTION_ADD = 0,
    EP_ACTION_UPDATE,
    EP_ACTION_DELETE,
    EP_ACTION_BUDGET
};

typedef struct {
    int id;
    char category[EP_CATEGORY_MAX];
    long long amount;
    int day;
} Expense;

typedef struct {
    char category[EP_CATEGORY_MAX];
    long long limit;
} Budget;

typedef struct {
    Expense expenses[EP_MAX_ITEMS];
    int expense_count;
    Budget budgets[EP_MAX_BUDGETS];
    int budget_count;
} Store;

typedef struct {
    int action;
    Expense expense;
    char category[EP_CATEGORY_MAX];
    long long old_limit;
    bool had_budget;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[EP_MAX_HISTORY];
    int count;
} History;

typedef struct {
    int op;
    int error;
    int id;
    char category[EP_CATEGORY_MAX];
    long long amount;
    long long limit;
    int day;
    int start;
    int end;
    int k;
} Command;

Command parse_line(const char *line);
bool parse_long_long(const char *token, long long *value);
bool normalize_category(const char *token, char *output, bool allow_all);
const char *error_name(int code);
void emit_error(int code);

int store_find(const Store *store, int id);
bool store_add(Store *store, const Expense *expense);
bool store_remove(Store *store, int id);
bool store_replace(Store *store, const Expense *expense);
int store_find_budget(const Store *store, const char *category);
bool store_set_budget(Store *store, const char *category, long long limit);
bool store_remove_budget(Store *store, const char *category);
bool store_has_budget(const Store *store, const char *category);
long long store_get_budget(const Store *store, const char *category);

void history_record_add(History *log, const Expense *expense);
void history_record_update(History *log, const Expense *expense);
void history_record_delete(History *log, const Expense *expense);
void history_record_budget(History *log, const char *category,
                          long long old_limit, bool had_budget);
void history_undo(Store *store, History *log);
const char *history_action_name(int action);

void cmd_add(Store *store, const Command *command, History *log);
void cmd_update(Store *store, const Command *command, History *log);
void cmd_delete(Store *store, const Command *command, History *log);
void cmd_budget(Store *store, const Command *command, History *log);

int collect_expenses(const Store *store, const char *category, bool match_all,
                     int start, int end, Expense *output, int capacity);
void print_expense(const Expense *expense);
void cmd_query(const Store *store, const Command *command);

void cmd_top(const Store *store, const Command *command);

void cmd_report(const Store *store, const Command *command);

#endif
