#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAT_MAX 20
#define TOK_MAX 16
#define LINE_MAX_LEN 256
#define OUT_MAX 160
#define MAX_HISTORY 4096
#define MAX_ROWS 512

typedef struct {
    int id;
    char category[CAT_MAX];
    long long amount;
    int day;
} Item;

typedef struct {
    char name[CAT_MAX];
    long long cents;
} Budget;

typedef struct {
    char kind[12];
    int id;
    char category[CAT_MAX];
    long long amount;
    long long cents;
    int day;
} Action;

typedef struct {
    Item **items;
    int count;
    int cap;
    Budget *budgets;
    int budget_count;
    int budget_cap;
} Store;

typedef struct {
    Action *acts;
    int count;
    int cap;
} History;

typedef struct {
    char name[CAT_MAX];
    long long spend;
    long long budget;
    long long delta;
} Row;

typedef struct {
    long long total;
    int categories;
    int over;
    long long avg;
} Header;

/* parser.c */
int tokenize(char *line, char *toks[], int max_toks);
bool parse_signed(const char *tok, long long *out);
bool parse_id(const char *tok, int *out);
bool parse_amount(const char *tok, long long *out);
bool parse_day(const char *tok, int *out);
bool parse_budget(const char *tok, long long *out);
bool parse_rank_k(const char *tok, int *out);
bool valid_category(const char *name);
void upper_copy(const char *src, char *dst, int cap);

/* store.c */
void store_init(Store *st);
void store_free(Store *st);
Item *store_get(Store *st, int id);
bool store_put(Store *st, const Item *item);
Item *store_drop(Store *st, int id);
long long store_set_budget(Store *st, const char *cat, long long cents);
long long store_get_budget(Store *st, const char *cat);
int store_totals(Store *st, char names[][CAT_MAX], long long *sums, int max);
int store_sorted_ids(Store *st, int *ids, int max);

/* mutations.c */
const char *mut_add(Store *st, History *h, int id, const char *cat,
                    long long amount, int day);
const char *mut_update(Store *st, History *h, int id, long long amount, int day);
const char *mut_del(Store *st, History *h, int id);
const char *mut_budget(Store *st, History *h, const char *cat, long long cents);
bool mut_restore(Store *st, const Action *act);

/* history.c */
void history_init(History *h);
void history_free(History *h);
void history_push(History *h, const Action *act);
int history_undo(Store *st, History *h);
int history_depth(History *h);
void history_clear(History *h);

/* query.c */
long long query_total(Store *st);
int query_rows(Store *st, Row *rows, int max);
int query_over_budget(Store *st);

/* ranking.c */
void rank_sort(Row *rows, int n);
int rank_top(Row *rows, int n, int k);

/* analytics.c */
Header analytics_header(Row *rows, int n, long long total);
long long analytics_basis_points(long long part, long long whole);
const char *analytics_advice(long long spend, long long budget);
void analytics_format_header(const Header *h, char *out, size_t cap);
void analytics_format_cat(const Row *row, long long total, char *out, size_t cap);

/* main.c */
int dispatch(Store *st, History *h, const char *line);
int run_stream(void);

#endif
