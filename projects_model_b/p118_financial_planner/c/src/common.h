#ifndef PLANNER_COMMON_H
#define PLANNER_COMMON_H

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

#define TOKEN_MAX 128
#define MAX_TOKENS 14
#define DOM_NAME_MAX 24
#define RESP_MAX 8
#define RESP_LINE_MAX 256
#define MAX_CENTS 100000000LL
#define MAX_DAY 100000LL
#define DEFAULT_TOP 3

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_BAD_SYNTAX,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_EMPTY
} StatusCode;

enum { DOM_CHECKING = 0, DOM_SAVINGS, DOM_CREDIT, DOM_INVESTMENT };
enum { DOM_EXPENSE = 0, DOM_INCOME = 1 };
enum { TBL_ACCOUNTS = 0, TBL_BUDGETS, TBL_ENTRIES, TBL_GOALS };
enum { PERIOD_ALL = 0, PERIOD_RANGE, PERIOD_TAIL };

typedef struct {
    char id[DOM_NAME_MAX + 1];
    char name[DOM_NAME_MAX + 1];
    int type;
    long long open_day;
} Account;

typedef struct {
    char cat[DOM_NAME_MAX + 1];
    long long limit;
} Budget;

typedef struct {
    char id[DOM_NAME_MAX + 1];
    char acct[DOM_NAME_MAX + 1];
    int kind;
    char cat[DOM_NAME_MAX + 1];
    long long amt;
    long long day;
} Entry;

typedef struct {
    char id[DOM_NAME_MAX + 1];
    char name[DOM_NAME_MAX + 1];
    long long target;
    long long by_day;
    long long funded;
} Goal;

typedef struct {
    char key[TOKEN_MAX];
    char value[TOKEN_MAX];
} Pair;

typedef struct {
    Pair items[MAX_TOKENS];
    int count;
} PairList;

typedef struct {
    char items[MAX_TOKENS][TOKEN_MAX];
    int count;
} TokenList;

typedef struct {
    char lines[RESP_MAX][RESP_LINE_MAX];
    int count;
} Response;

typedef struct {
    int mode;
    long long lo;
    long long hi;
    int n;
} Period;

typedef struct {
    char key[DOM_NAME_MAX + 1];
    long long value;
} Row;

typedef struct {
    Row *rows;
    int count;
    int cap;
} RowList;

typedef struct {
    char label[TOKEN_MAX];
    int count;
    long long income;
    long long expense;
    long long net;
    long long savings_bp;
    long long avg;
    long long median;
    long long p90;
} Summary;

typedef struct {
    Account *accounts;
    int account_count;
    int account_cap;
    Budget *budgets;
    int budget_count;
    int budget_cap;
    Entry *entries;
    int entry_count;
    int entry_cap;
    Goal *goals;
    int goal_count;
    int goal_cap;
} Registry;

typedef struct {
    int table;
    char key[DOM_NAME_MAX + 1];
    int has_snapshot;
    union {
        Account account;
        Budget budget;
        Entry entry;
        Goal goal;
    } snap;
} JournalRecord;

typedef struct {
    JournalRecord *records;
    int count;
    int cap;
    Registry *registry;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

extern const char *const DOM_ACCOUNT_TYPES[4];
extern const char *const DOM_ENTRY_KINDS[2];
extern const char *const DOM_REMOVE_KINDS[3];
extern const char *const DOM_BOARD_METRICS[3];

StatusCode lex_tokenize(const char *line, TokenList *out);
StatusCode lex_parse_pairs(const TokenList *tokens, const char *const *allowed,
                           int allowed_count, PairList *out);
StatusCode lex_require(const PairList *pairs, const char *const *keys, int key_count);
const char *lex_pair(const PairList *pairs, const char *key);
StatusCode lex_decode_int(const char *text, long long low, long long high, long long *out);
StatusCode lex_decode_name(const char *text, char *out);
StatusCode lex_decode_choice(const char *text, const char *const *options, int count,
                             int *out);

void dom_make_account(Account *out, const char *id, const char *name, int type,
                      long long open_day);
void dom_make_budget(Budget *out, const char *cat, long long limit);
void dom_make_entry(Entry *out, const char *id, const char *acct, int kind,
                    const char *cat, long long amt, long long day);
void dom_make_goal(Goal *out, const char *id, const char *name, long long target,
                   long long by_day);
bool dom_goal_met(const Goal *goal);
long long dom_util_bp(long long part, long long whole);
long long dom_signed_bp(long long value, long long base);

StatusCode reg_init(Registry *reg);
void reg_free(Registry *reg);
Account *reg_find_account(Registry *reg, const char *key);
Budget *reg_find_budget(Registry *reg, const char *key);
Entry *reg_find_entry(Registry *reg, const char *key);
Goal *reg_find_goal(Registry *reg, const char *key);
StatusCode reg_add_account(Registry *reg, const Account *account);
StatusCode reg_put_budget(Registry *reg, const Budget *budget);
StatusCode reg_add_entry(Registry *reg, const Entry *entry);
StatusCode reg_add_goal(Registry *reg, const Goal *goal);
void reg_capture(Registry *reg, int table, const char *key, JournalRecord *out);
StatusCode reg_remove_any(Registry *reg, int table, const char *key);
StatusCode reg_restore(Registry *reg, const JournalRecord *snapshot);
long long reg_category_spend(Registry *reg, const char *cat);

void jrn_init(Journal *journal, Registry *registry);
void jrn_free(Journal *journal);
void jrn_record(Journal *journal, const JournalRecord *item);
int jrn_depth(const Journal *journal);
long long jrn_rollback(Journal *journal, long long requested);

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal);
StatusCode ops_apply(OperationEngine *engine, const char *command,
                     const TokenList *tokens, Response *resp);

StatusCode srch_parse_period(const char *text, Period *out);
int srch_select(Registry *reg, const Period *spec, const Entry **out, int cap);
void srch_rows_init(RowList *list);
void srch_rows_free(RowList *list);
void srch_spend_rows(Registry *reg, RowList *out);
void srch_util_rows(Registry *reg, RowList *out);
void srch_funded_rows(Registry *reg, RowList *out);
void srch_top_k(RowList *list, int requested);

void met_respond(Response *resp, const char *format, ...);
long long met_median(const long long *values, int count);
long long met_percentile90(const long long *values, int count);
void met_summarize(const Entry **entries, int count, const char *label, Summary *out);
void met_format_report(const Summary *summary, Response *resp);
void met_format_leaderboard(const char *metric, const RowList *rows, const char *unit,
                            Response *resp);

#endif
