#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUITES 8
#define MAX_CASES 24
#define MAX_HISTORY 32
#define MAX_ARITY 4
#define MAX_WEIGHT 10000
#define MAX_NAME 16
#define MAX_GEN 12
#define MODULUS 10007
#define MIN_ARG (-1000)
#define MAX_ARG 1000
#define MAX_TOKENS 20
#define MAX_TOKEN 24
#define OUT_CAP 2048

typedef struct {
    char cid[8];
    int kind;
    int weight;
    int arity;
    int args[MAX_ARITY];
    int expected;
} Case;

typedef struct {
    char name[MAX_NAME + 1];
    int arity;
    int lo;
    int hi;
    int next_id;
    int case_count;
    Case cases[MAX_CASES];
} Suite;

typedef struct {
    int suite_count;
    Suite suites[MAX_SUITES];
} Store;

typedef struct {
    int depth;
    Store snaps[MAX_HISTORY];
} History;

int tokenize(const char *line, char tokens[MAX_TOKENS][MAX_TOKEN]);
bool parse_int(const char *tok, int *out);
int parse_kind(const char *tok);
const char *kind_name(int idx);
bool valid_name(const char *tok);
bool parse_vector(char tokens[][MAX_TOKEN], int start, int n, int arity, int *out);
bool parse_range(const char *lo_tok, const char *hi_tok, int *lo_out, int *hi_out);
void append_str(char *dst, size_t cap, const char *src);

int expect_of(const int *args, int n);
void case_fill(Case *c, int next_id, int kind, int weight, const int *args, int arity);
Suite *store_find(Store *store, const char *name);
bool store_put(Store *store, const Suite *suite);
Case *suite_find(Suite *suite, const char *cid);

void op_suite(Store *store, char tokens[][MAX_TOKEN], int n, char *out);
void op_add(Store *store, char tokens[][MAX_TOKEN], int n, char *out);
void op_upd(Store *store, char tokens[][MAX_TOKEN], int n, char *out);
void op_del(Store *store, char tokens[][MAX_TOKEN], int n, char *out);
void op_gen(Store *store, char tokens[][MAX_TOKEN], int n, char *out);

void history_push(History *history, const Store *store, const char *label);
int history_depth(const History *history);
bool history_undo(History *history, Store *out);

void sort_cases(const Suite *suite, int kind_filter, int min_weight, const Case *rows[], int *count);
void format_case(const Case *c, char *out, size_t cap);
void op_list(Store *store, char tokens[][MAX_TOKEN], int n, char *out);
void op_find(Store *store, char tokens[][MAX_TOKEN], int n, char *out);

int id_num(const char *cid);
bool case_less(const Case *a, const Case *b);
void op_top(Store *store, char tokens[][MAX_TOKEN], int n, char *out);

int median_weight(const Suite *suite);
void op_stats(Store *store, char tokens[][MAX_TOKEN], int n, char *out);
void csv_line(const Case *c, char *out, size_t cap);
void json_line(const Case *c, char *out, size_t cap);
void op_export(Store *store, char tokens[][MAX_TOKEN], int n, char *out);

void commit(Store *store, History *history, char tokens[][MAX_TOKEN], int n, char *out);
void route(Store *store, History *history, char tokens[][MAX_TOKEN], int n, char *out);

#endif
