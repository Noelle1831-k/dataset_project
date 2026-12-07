#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLS 12
#define MAX_ROWS 200
#define MAX_SETS 20
#define MAX_HISTORY 150
#define MAX_UNDO 100
#define MAX_TOKENS 32
#define VALUE_MIN (-1000000LL)
#define VALUE_MAX 1000000LL
#define MAX_ROW_ID 1000000LL

typedef long long ll;

typedef struct {
    ll id;
    ll v[MAX_COLS];
} Row;

typedef struct {
    char name[25];
    int cols;
    Row rows[MAX_ROWS];
    int nrows;
} Dataset;

typedef struct {
    Dataset sets[MAX_SETS];
    int nsets;
    ll seq;
} Store;

typedef struct {
    Store *frames[MAX_HISTORY];
    int depth;
} History;

typedef struct {
    ll row;
    ll d;
    ll a;
    ll b;
    ll v[MAX_COLS];
} DiffRow;

typedef struct {
    int col;
    ll diffs;
    ll delta;
    ll maxd;
} ColStat;

typedef struct {
    ll rows;
    ll cols;
    ll cells;
    ll sum;
    ll mean;
    ll minv;
    ll maxv;
    ll distinct;
} Stats;

typedef struct {
    int ok;
    char err[16];
    char name[25];
    ll row;
    ll val;
    int col;
    int cols;
    ll n;
    ll depth;
    ll k;
    ll common;
    ll miss_a;
    ll miss_b;
    ll diffs;
    ll delta;
    Stats stats;
    DiffRow rows_out[MAX_ROWS];
    int nrows;
    ColStat cols_out[MAX_COLS];
    int ncols;
} Outcome;

Outcome ok_outcome(void);
Outcome err_outcome(const char *code);

int tokenize(char *line, char *tokens[], int max_tokens);
bool is_name(const char *tok);
bool parse_int(const char *tok, ll *out);
bool parse_value(const char *tok, ll *out);
bool parse_row_id(const char *tok, ll *out);
bool parse_count(const char *tok, ll *out);

void store_init(Store *store);
Dataset *get_set(Store *store, const char *name);
Dataset *create_set(Store *store, const char *name, int cols);
Row *get_row(Dataset *ds, ll row_id);
bool add_row(Dataset *ds, ll row_id, ll *vals, int nvals);
bool del_row(Dataset *ds, ll row_id);
void set_cell(Dataset *ds, ll row_id, int col, ll val);
void clone_store(const Store *src, Store *dst);

void hist_init(History *hist);
void hist_push(History *hist, const Store *store);
int hist_depth(const History *hist);
int hist_undo(History *hist, Store *store, int count);

Outcome cmd_create(Store *store, History *hist, char *args[], int nargs);
Outcome cmd_add(Store *store, History *hist, char *args[], int nargs);
Outcome cmd_set(Store *store, History *hist, char *args[], int nargs);
Outcome cmd_del(Store *store, History *hist, char *args[], int nargs);
Outcome cmd_undo(Store *store, History *hist, char *args[], int nargs);

ll abs_int(ll x);
ll trunc_div(ll num, ll den);
void row_overlap(const Dataset *a, const Dataset *b, ll *common, int *ncommon,
                 ll *miss_a, ll *miss_b);
void col_delta(const Dataset *a, const Dataset *b, int col, const ll *ids,
               int nids, ll *diffs, ll *delta, ll *peak);
Stats stats_of(const Dataset *ds);

Outcome cmd_compare(Store *store, char *args[], int nargs);
Outcome cmd_diffs(Store *store, char *args[], int nargs);
Outcome cmd_dump(Store *store, char *args[], int nargs);
Outcome cmd_rank(Store *store, char *args[], int nargs);
Outcome cmd_stats(Store *store, char *args[], int nargs);

#endif
