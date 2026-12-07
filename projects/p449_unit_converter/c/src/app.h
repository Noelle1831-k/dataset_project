#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define UNIT_NAME_MAX 24
#define TOK_LEN 32
#define TOK_MAX 32
#define UNIT_CAP 256
#define BATCH_MAX 12
#define CONV_LIMIT 50
#define VALUE_MAX 100000000LL
#define FACTOR_MIN 1LL
#define FACTOR_MAX 1000000LL
#define OFFSET_ABS 1000000LL

typedef struct {
    char name[TOK_LEN];
    char dim[TOK_LEN];
    long long factor;
    long long offset;
    bool builtin;
} Unit;

typedef struct {
    Unit units[UNIT_CAP];
    int count;
} Store;

typedef struct {
    char src[TOK_LEN];
    char dst[TOK_LEN];
    long long value;
    long long out;
} ConvRecord;

typedef struct {
    int kind;
    Unit rec;
} UndoEntry;

typedef struct {
    UndoEntry log[UNIT_CAP];
    int log_count;
    ConvRecord convs[CONV_LIMIT];
    int conv_count;
    int undone;
} UnitHistory;

extern const char *DIM_TABLE[5];
extern const char *DIM_SORTED[5];

/* parser.c */
void split_line(const char *line, char toks[][TOK_LEN], int *ntok, int max);
bool parse_signed_int(const char *tok, long long *out);
bool parse_name(const char *tok, char *out);
bool parse_dim(const char *tok, char *out);
void buf_append(char *out, size_t cap, const char *fmt, ...);

/* store.c */
void store_init(Store *store);
Unit *store_get(Store *store, const char *name);
bool store_exists(Store *store, const char *name);
bool store_is_builtin(Store *store, const char *name);
bool store_insert(Store *store, const char *name, const char *dim, long long factor,
                  long long offset, bool builtin);
bool store_remove(Store *store, const char *name, Unit *removed);
int store_dim_count(Store *store);

/* ranking.c */
int dim_rank(const char *dim);
int unit_compare(const Unit *left, const Unit *right);
void sort_units(Unit *arr, int n);
long long scaled_div(long long num, long long den, bool *ok);
void unit_extremes(const Unit *arr, int n, long long *low, long long *high);

/* mutations.c */
const char *check_unit_args(long long factor, long long offset);
void define_unit(char *out, size_t cap, Store *store, const char *name,
                 const char *dim, long long factor, long long offset);
void remove_unit(char *out, size_t cap, Store *store, const char *name);
bool convert_value(Store *store, long long value, const char *src, const char *dst,
                   long long *out, const char **err);
bool batch_values(Store *store, const char *src, const char *dst,
                  const long long *values, int n, long long *results, const char **err);

/* history.c */
void history_init(UnitHistory *hist);
bool history_push_define(UnitHistory *hist, const Unit *rec);
bool history_push_remove(UnitHistory *hist, const Unit *rec);
void history_record_conv(UnitHistory *hist, const char *src, const char *dst,
                         long long value, long long out);
int history_undo(UnitHistory *hist, Store *store, int count);

/* query.c */
int query_select(Store *store, const char *dim, bool filtered, Unit *out, int cap);
void format_unit(char *out, size_t cap, const Unit *u);
void list_units(char *out, size_t cap, Store *store, const char *dim, bool filtered);
int scan_factor(Store *store, const char *dim, long long low, long long high,
                Unit *hits, int cap);
int count_matches(Store *store, const char *dim, long long low, long long high);

/* analytics.c */
int count_units(Store *store);
void factor_span(Store *store, long long *low, long long *high);
void format_stats(char *out, size_t cap, Store *store, UnitHistory *hist);
void format_dim_report(char *out, size_t cap, Store *store);

/* main.c */
int dispatch(Store *store, UnitHistory *hist, const char *line, char *out, size_t cap);

#endif
