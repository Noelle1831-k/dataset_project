#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COORD 100
#define MAX_NAME 24
#define MAX_DATASETS 128
#define MAX_POINTS 512
#define UNDO_LIMIT 256
#define BPS 10000
#define MAX_TOKENS 8
#define MAX_LINE 1024

extern const char *ERR_SYNTAX;
extern const char *ERR_ARG;
extern const char *ERR_EXISTS;
extern const char *ERR_NO_DS;
extern const char *ERR_FULL;
extern const char *ERR_RANGE;
extern const char *ERR_SMALL;
extern const char *ERR_DEGENERATE;
extern const char *ERR_EMPTY;
extern const char *ERR_LIMIT;
extern const char *ERR_UNKNOWN;

typedef struct {
    char id[MAX_NAME + 1];
    char name[MAX_NAME + 1];
    int n;
    int xs[MAX_POINTS];
    int ys[MAX_POINTS];
} Dataset;

typedef struct {
    Dataset items[MAX_DATASETS];
    int count;
} Store;

typedef struct {
    int kind;
    char ds[MAX_NAME + 1];
    int idx;
    int x;
    int y;
} UndoRec;

typedef struct {
    UndoRec items[UNDO_LIMIT];
    int count;
} History;

int split_tokens(char *line, char *toks[], int max);
int parse_number(const char *text, long long *out);
int parse_coord(const char *text, int *out);
int parse_positive(const char *text, int lo, int hi, int *out);
int valid_name(const char *text);

Store *store_instance(void);
Dataset *store_find(Store *st, const char *id);
int store_create(Store *st, const char *id, const char *name);
void store_drop(Store *st, const char *id);
int store_sorted_ids(Store *st, char *out[], int max);

void hist_push(History *h, int kind, const char *ds, int idx, int x, int y);
int hist_pop(History *h, UndoRec *out);
void apply_undo(Store *st, const UndoRec *rec, char *out, size_t cap);

void cmd_create(Store *st, History *h, char *toks[], int nt);
void cmd_add(Store *st, History *h, char *toks[], int nt);
void cmd_del(Store *st, History *h, char *toks[], int nt);
void cmd_undo(Store *st, History *h, char *toks[], int nt);
void cmd_range(Store *st, char *toks[], int nt);
void cmd_list(Store *st, char *toks[], int nt);
void cmd_corr(Store *st, char *toks[], int nt);
void cmd_stats(Store *st, char *toks[], int nt);
void cmd_top(Store *st, char *toks[], int nt);

long long isqrt_ll(long long value);
int pearson_bps(const Dataset *d, int *out);
int spearman_bps(const Dataset *d, int *out);

#endif
