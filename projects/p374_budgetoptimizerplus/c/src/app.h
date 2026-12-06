#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define MAX_MONEY 1000000000LL
#define MAX_BALANCE 1000000000000LL
#define MAX_ID 1000000
#define MAX_DAY 365
#define MAX_CATEGORY 16

typedef struct {
    int eid;
    char category[MAX_CATEGORY + 1];
    long long amount;
    int day;
} Expense;

typedef struct {
    int gid;
    long long target;
    long long monthly;
    long long saved;
} Goal;

typedef struct {
    char category[MAX_CATEGORY + 1];
    long long limit;
} Budget;

typedef enum {
    UNDO_ADD,
    UNDO_UPD,
    UNDO_DEL,
    UNDO_BUDGET,
    UNDO_GOAL,
    UNDO_SAVE
} UndoKind;

typedef struct {
    UndoKind kind;
    int id;
    long long amount;
    int day;
    char category[MAX_CATEGORY + 1];
    int has_prev;
    long long prev;
    Expense expense;
} UndoRecord;

typedef struct {
    int initialized;
    long long balance;
    Expense *expenses;
    int expense_count;
    int expense_cap;
    Budget *budgets;
    int budget_count;
    int budget_cap;
    Goal *goals;
    int goal_count;
    int goal_cap;
} State;

typedef struct {
    UndoRecord *records;
    int count;
    int cap;
} History;

typedef struct {
    char **lines;
    int count;
    int cap;
} Out;

void out_init(Out *out);
void out_add(Out *out, const char *line);
void out_addf(Out *out, const char *format, ...);
void out_clear(Out *out);

void state_init(State *state);
void state_free(State *state);
int state_find_expense(const State *state, int eid);
Expense *state_find_expense_ptr(State *state, int eid);
void state_add_expense(State *state, const Expense *expense);
void state_drop_expense(State *state, int eid);
int state_find_goal(const State *state, int gid);
Goal *state_find_goal_ptr(State *state, int gid);
void state_add_goal(State *state, const Goal *goal);
void state_drop_goal(State *state, int gid);
int state_find_budget(const State *state, const char *category);
void state_set_budget(State *state, const char *category, long long limit);
void state_remove_budget(State *state, const char *category);
long long state_category_spend(const State *state, const char *category);
int state_category_count(const State *state, const char *category);
long long state_total_spend(const State *state);
long long state_remaining(const State *state);

void history_init(History *history);
void history_push(History *history, const UndoRecord *record);
int history_pop(History *history, UndoRecord *out);
void history_free(History *history);
const char *undo_kind_name(UndoKind kind);
void apply_undo(State *state, const UndoRecord *record);

int is_digits(const char *text);
int parse_bounded(const char *text, long long limit, long long *out);
int parse_id(const char *text, int *out);
int parse_money(const char *text, long long *out);
int parse_day(const char *text, int *out);
int valid_category(const char *text);
int tokenize(char *line, char **tokens, int max_tokens);
char *read_line(FILE *stream);

void cmd_setup(State *state, char **args, int argc, Out *out);
void cmd_add(State *state, History *history, char **args, int argc, Out *out);
void cmd_upd(State *state, History *history, char **args, int argc, Out *out);
void cmd_del(State *state, History *history, char **args, int argc, Out *out);
void cmd_budget(State *state, History *history, char **args, int argc, Out *out);
void cmd_goal(State *state, History *history, char **args, int argc, Out *out);
void cmd_save(State *state, History *history, char **args, int argc, Out *out);
void cmd_undo(State *state, History *history, char **args, int argc, Out *out);

void report_list(State *state, char **args, int argc, Out *out);
void report_rank(State *state, char **args, int argc, Out *out);
void report_stats(State *state, Out *out);
void report_goals(State *state, Out *out);
void report_rec(State *state, Out *out);

#endif
