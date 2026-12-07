#ifndef BUDGET_OPTIMIZER_COMMON_H
#define BUDGET_OPTIMIZER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <errno.h>

#define MAX_USERS 128
#define MAX_CATS 24
#define MAX_HISTORY 64
#define MAX_TOKENS 12
#define TOKEN_LEN 64
#define MAX_PAIRS 11

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { SORT_SPENT = 0, SORT_BUDGET, SORT_ID, SORT_NAME } SortField;
typedef enum { ORDER_ASC = 0, ORDER_DESC } SortOrder;

typedef struct {
    char key[16];
    char value[48];
} Pair;

typedef struct {
    int count;
    Pair items[MAX_PAIRS];
} Pairs;

typedef struct {
    int count;
    char items[MAX_TOKENS][TOKEN_LEN];
} LexLine;

typedef struct {
    char id[16];
    char name[28];
    int64_t income;
    int64_t savings;
    int nb;
    char bcat[MAX_CATS][16];
    int64_t blimit[MAX_CATS];
    int64_t bspent[MAX_CATS];
} User;

typedef struct {
    User users[MAX_USERS];
    int count;
} Registry;

typedef struct {
    User snaps[MAX_USERS][MAX_HISTORY];
    int counts[MAX_USERS];
} Journal;

typedef struct {
    char uid[16];
    char category[16];
    int64_t limit;
} BudgetArgs;

typedef struct {
    char uid[16];
    char category[16];
    int64_t amount;
} SpendArgs;

typedef struct {
    char uid[16];
    int steps;
} RollbackArgs;

typedef struct {
    char category[16];
    int64_t minimum;
    int64_t maximum;
    SortField sort;
    SortOrder order;
} FilterQuery;

typedef struct {
    int count;
    bool has_category;
    char category[16];
} TopQuery;

typedef struct {
    int64_t income;
    int64_t spent;
    int64_t remaining;
    int64_t target;
    int64_t utilization;
    int64_t mean;
    int64_t median;
    int64_t p95;
    int over;
    const char *status;
} Report;

bool lex_blank(const char *line);
StatusCode lex_split(const char *line, LexLine *out, const char **err);
StatusCode lex_pairs(const LexLine *line, int start, Pairs *out, const char **err);
const char *lex_get(const Pairs *pairs, const char *key);
StatusCode lex_word(const char *raw, char *out, size_t cap, size_t low, size_t high,
                    const char **err);
StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *out,
                   const char **err);
void lex_upper(char *text);
StatusCode lex_check_keys(const Pairs *pairs, const char *const *required, int nreq,
                          const char *const *optional, int nopt, const char **err);

StatusCode dom_category(const char *raw, char *out, const char **err);
StatusCode dom_user(const Pairs *pairs, User *user, const char **err);
StatusCode dom_budget(const Pairs *pairs, BudgetArgs *args, const char **err);
StatusCode dom_spend(const Pairs *pairs, SpendArgs *args, const char **err);
StatusCode dom_rollback(const Pairs *pairs, RollbackArgs *args, const char **err);
StatusCode dom_filter(const Pairs *pairs, FilterQuery *query, const char **err);
StatusCode dom_top(const Pairs *pairs, TopQuery *query, const char **err);

void reg_init(Registry *reg);
StatusCode reg_add(Registry *reg, const User *user, const char **err);
int reg_find(const Registry *reg, const char *uid);
User *reg_get(Registry *reg, const char *uid);
int64_t reg_total_spent(const User *user);
int64_t reg_total_limit(const User *user);

void jrn_push(Journal *journal, const Registry *reg, int user_index);
int jrn_depth(const Journal *journal, int user_index);
StatusCode jrn_rollback(Journal *journal, int user_index, int steps, User *out,
                        int *remaining, const char **err);

StatusCode ops_register(Registry *reg, const Pairs *pairs, const char **err);
StatusCode ops_budget(Registry *reg, Journal *journal, const Pairs *pairs, const char **err);
StatusCode ops_spend(Registry *reg, Journal *journal, const Pairs *pairs, const char **err);
StatusCode ops_rollback(Registry *reg, Journal *journal, const Pairs *pairs, const char **err);
const char *ops_state(int64_t spent, int64_t limit);

StatusCode srch_filter(Registry *reg, const FilterQuery *query, const char **err);
StatusCode srch_top(Registry *reg, const TopQuery *query, const char **err);

int64_t met_percentile(const int64_t *values, int count, int percent);
void met_calculate(const User *user, Report *report);
void met_render(const char *uid, const Report *report, char *out, size_t cap);

#endif
