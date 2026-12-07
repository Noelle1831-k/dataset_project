#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IDENT_MAX 24
#define TOKEN_MAX 64
#define MAX_TOKENS 12
#define MAX_SALES 1000
#define MAX_GOALS 4096
#define MAX_HISTORY 512
#define AMOUNT_MAX 100000000LL
#define UNITS_MAX 100000
#define GOAL_MAX 100000000LL
#define MONTH_MIN 1
#define MONTH_MAX 12
#define OUT_SIZE 262144

typedef struct Sale {
    char id[IDENT_MAX + 1];
    char rep[IDENT_MAX + 1];
    char region[IDENT_MAX + 1];
    long long amount;
    int units;
    int month;
} Sale;

typedef struct Goal {
    char rep[IDENT_MAX + 1];
    long long target;
} Goal;

typedef struct HistEntry {
    int seq;
    char kind[8];
    char key[IDENT_MAX + 1];
    Sale before;
    long long prev_target;
    int has_before;
    int had_goal;
} HistEntry;

typedef struct Ledger {
    Sale sales[MAX_SALES];
    int sale_count;
    Goal goals[MAX_GOALS];
    int goal_count;
    HistEntry history[MAX_HISTORY];
    int hist_count;
    int seq;
} Ledger;

typedef struct RepAgg {
    char rep[IDENT_MAX + 1];
    long long amount;
    long long units;
} RepAgg;

typedef struct RankRow {
    int pos;
    char rep[IDENT_MAX + 1];
    long long amount;
    long long units;
    long long bp;
} RankRow;

typedef struct HistView {
    int seq;
    char kind[8];
    char key[IDENT_MAX + 1];
} HistView;

int split_tokens(const char *line, char tokens[][TOKEN_MAX], int max);
bool is_ident(const char *tok);
bool parse_int(const char *tok, long long *value);
const char *check_ident(const char *tok, char *value);
const char *check_amount(const char *tok, long long high, long long *value);
const char *check_units(const char *tok, int *value);
const char *check_month(const char *tok, bool allow_zero, int *value);
int arity(int token_count);

int find_sale(const Ledger *ledger, const char *sid);
int insert_sale(Ledger *ledger, const Sale *rec);
int erase_sale(Ledger *ledger, const char *sid, Sale *out);
int get_goal(const Ledger *ledger, const char *rep, long long *target);
bool has_goal(const Ledger *ledger, const char *rep);
void set_goal(Ledger *ledger, const char *rep, long long target);
void drop_goal(Ledger *ledger, const char *rep);
int next_seq(Ledger *ledger);

const char *do_add(Ledger *ledger, char tokens[][TOKEN_MAX], int count);
const char *do_update(Ledger *ledger, char tokens[][TOKEN_MAX], int count);
const char *do_del(Ledger *ledger, char tokens[][TOKEN_MAX], int count);
const char *do_goal(Ledger *ledger, char tokens[][TOKEN_MAX], int count);

void record_action(Ledger *ledger, const char *kind, const char *key,
                   const Sale *before, long long prev_target, bool had_goal);
bool undo_last(Ledger *ledger, char *kind, char *key);
int recent_actions(const Ledger *ledger, int limit, HistView *rows);

bool matches(const Sale *rec, const char *rep, int month, const char *region);
int select_rows(const Ledger *ledger, const char *rep, int month,
                const char *region, Sale **rows, int cap);
const char *run_query(const Ledger *ledger, char tokens[][TOKEN_MAX], int count);

int aggregate(const Ledger *ledger, int month, RepAgg *out, int cap);
long long ratio_bp(long long achieved, long long target, bool has_target);
int rank_rows(const Ledger *ledger, const RepAgg *totals, int total_count,
              int limit, RankRow *rows, int cap);
const char *run_rank(const Ledger *ledger, char tokens[][TOKEN_MAX], int count);

long long median_cents(long long *amounts, int count);
const char *top_region(const RepAgg *region_totals, int count);
int outlier_count(const long long *amounts, int count, long long mean);
const char *run_stats(const Ledger *ledger, char tokens[][TOKEN_MAX], int count);

const char *run_history(const Ledger *ledger, char tokens[][TOKEN_MAX], int count);
const char *run_undo(Ledger *ledger, char tokens[][TOKEN_MAX], int count);
const char *dispatch(Ledger *ledger, char tokens[][TOKEN_MAX], int count);
int execute_stream(FILE *input, Ledger *ledger);

#endif
