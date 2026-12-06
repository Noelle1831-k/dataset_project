#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CENTS 1000000000000000LL
#define OP_ADD 0
#define OP_DELETE 1
#define OP_GOAL 2

typedef struct Entry {
    char id[16];
    char kind[4];
    char cat[20];
    long long cents;
} Entry;

typedef struct Goal {
    char cat[20];
    long long cents;
} Goal;

typedef struct LedgerAction {
    int op;
    char name[16];
    Entry old;
    char id[16];
    char cat[20];
    int has_prev;
    long long prev;
} LedgerAction;

typedef struct State {
    Entry *entries;
    int entry_count;
    int entry_cap;
    Goal *goals;
    int goal_count;
    int goal_cap;
    LedgerAction *ledger;
    int ledger_count;
    int ledger_cap;
} State;

typedef struct CatTotal {
    char cat[20];
    long long total;
} CatTotal;

typedef struct CutPlan {
    int possible;
    Entry **chosen;
    int chosen_count;
    long long acc;
    long long max_cut;
} CutPlan;

int split_line(char *line, char *toks[], int max_toks);
int is_int_token(const char *tok);
int to_cents(const char *tok, long long *out);
int valid_cat(const char *cat);
int valid_id(const char *ident);
int is_command(const char *cmd);
int arity_bad(const char *cmd, int count);

void state_init(State *state);
void state_free(State *state);
Entry *find_entry(State *state, const char *ident);
int add_entry(State *state, const Entry *entry);
int remove_entry(State *state, const char *ident, Entry *removed);
int collect_entries(State *state, Entry **out, int cap);
int collect_expenses(State *state, Entry **out, int cap);
int collect_incomes(State *state, Entry **out, int cap);
long long expense_total(State *state);
long long income_total(State *state);
long long *goal_find(State *state, const char *cat);
void goal_set(State *state, const char *cat, long long cents);
int goal_remove(State *state, const char *cat);
int ledger_push(State *state, const LedgerAction *action);

void record_add(State *state, const char *op, const char *ident);
void record_delete(State *state, const Entry *entry);
void record_goal(State *state, const char *cat, int has_prev, long long prev);
void undo(State *state, char *out, size_t cap);

void do_income(State *state, char **toks, char *out, size_t cap);
void do_expense(State *state, char **toks, char *out, size_t cap);
void do_del(State *state, char **toks, char *out, size_t cap);
void do_setgoal(State *state, char **toks, char *out, size_t cap);

void do_list(State *state, char **toks, int count, char *out, size_t cap);

int compare_rank(const void *a, const void *b);
int compare_cat_total(const void *a, const void *b);
CutPlan greedy_cut(Entry **expenses, int n, long long target);

CatTotal *aggregate_expenses(State *state, int *count);
void sort_categories(CatTotal *items, int n);
long long category_sum(CatTotal *items, int n);
void format_pct(long long part, long long whole, char *out, size_t cap);
void format_avg(double value, char *out, size_t cap);
void report(State *state, char *out, size_t cap);
void suggest(State *state, char **toks, char *out, size_t cap);
void stats(State *state, char *out, size_t cap);

void run_command(State *state, char *line, char *out, size_t cap);

#endif
