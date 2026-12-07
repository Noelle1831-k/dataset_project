#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define VALUE_LIMIT 1000000000LL
#define NAME_LIMIT 16
#define MAX_POW 12
#define MAX_VARS 4096
#define MAX_HIST 4096
#define MAX_TOKENS 12
#define TOKEN_LIMIT 64
#define OUT_LINE 200
#define OUT_MAX 2048
#define UNIT_TOTAL 15

typedef struct {
    char name[NAME_LIMIT + 1];
    long long value;
} Variable;

typedef struct {
    Variable vars[MAX_VARS];
    int count;
    long long revision;
} Store;

typedef struct {
    long long seq;
    char kind[8];
    char name[NAME_LIMIT + 1];
    bool existed;
    long long prev;
    char text[160];
} Entry;

typedef struct {
    Entry entries[MAX_HIST];
    int count;
    long long seq;
} History;

typedef struct {
    char items[MAX_TOKENS][TOKEN_LIMIT];
    int count;
} Tokens;

typedef struct {
    char lines[OUT_MAX][OUT_LINE];
    int count;
} Output;

typedef struct {
    char name[NAME_LIMIT + 1];
    long long value;
} Pair;

typedef struct {
    long long count;
    long long sum;
    long long min_value;
    long long max_value;
    long long mean;
    long long median;
} Stats;

int parse_line(char *line, Tokens *tokens);
bool is_comment(const Tokens *tokens);
bool is_name(const char *tok);
bool parse_integer(const char *tok, long long *out);
long long trunc_div(long long a, long long b);
const char *op_code(const char *tok);
bool parse_bound(const char *tok, long long low, long long high, long long *out);
const char *classify(const char *tok);
bool resolve_operand(Store *store, const char *tok, long long *value, const char **status);

void store_init(Store *store);
int store_find(Store *store, const char *name);
bool store_get(Store *store, const char *name, long long *out);
bool store_put(Store *store, const char *name, long long value);
bool store_remove(Store *store, const char *name);

void hist_init(History *hist);
void hist_record(History *hist, const char *kind, const char *name, bool existed, long long previous);
int hist_size(const History *hist);
int hist_tail(const History *hist, int limit, Entry *out, int max);
bool hist_undo(History *hist, Store *store, char *kind, char *name);
void hist_annotate_text(History *hist, const char *text);

int history_window(const History *hist, int limit, Entry *out, int max);
void entry_line(const Entry *entry, char *out, size_t cap);
int describe(const Entry *entries, int n, Output *out);

int cmd_set(Store *store, History *hist, char **args, int argc, Output *out);
int cmd_del(Store *store, History *hist, char **args, int argc, Output *out);
int cmd_calc(Store *store, History *hist, char **args, int argc, Output *out);
int cmd_conv(Store *store, History *hist, char **args, int argc, Output *out);
long long apply_op(const char *op, long long a, long long b, const char **err);
void out_add(Output *out, const char *text);

bool precedes(const Pair *left, const Pair *right);
void sort_ranked(Pair *items, int n);
int rank_top(Store *store, int k, Pair *out, int max);

long long median_of(long long *values, int n);
void summary(Store *store, Stats *stats);
void format_stats(const Stats *stats, char *out, size_t cap);

#endif
