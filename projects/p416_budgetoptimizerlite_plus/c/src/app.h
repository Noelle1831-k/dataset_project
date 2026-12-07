#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1024
#define MAX_LIMITS 64
#define MAX_HIST 4096
#define ID_MAX 16
#define CAT_MAX 25
#define TOK_MAX 16

typedef struct {
    char eid[ID_MAX];
    char kind[4];
    char cat[CAT_MAX];
    long long amount;
    int day;
    int used;
} Entity;

typedef struct {
    char cat[CAT_MAX];
    long long limit;
    int used;
} LimitRec;

typedef struct {
    int op;
    Entity ent;
    char cat[CAT_MAX];
    long long oldLimit;
    int had;
} Rec;

typedef struct {
    Entity items[MAX_ITEMS];
    LimitRec limits[MAX_LIMITS];
    Rec hist[MAX_HIST];
    int histLen;
    int itemCount;
} Store;

typedef struct {
    char **lines;
    int count;
    int cap;
} Out;

typedef struct {
    char cat[CAT_MAX];
    long long spent;
} CatStat;

int split_ws(char *line, char *toks[], int cap);
int parse_ll(const char *tok, long long *out);
int valid_id(const char *text);
int valid_category(const char *text);
int parse_kind(const char *tok, char *out);
int parse_amount(const char *tok, long long *out);
int parse_day(const char *tok, int *out);
int parse_limit(const char *tok, long long *out);
int parse_bound(const char *tok, long long *out);
void upper_str(char *text);

void out_init(Out *o);
int out_add(Out *o, const char *fmt, ...);
void out_free(Out *o);

void store_init(Store *s);
Entity *entity_find(Store *s, const char *eid);
int store_insert(Store *s, const Entity *ent);
int store_remove(Store *s, const char *eid);
long long limit_of(Store *s, const char *cat);
int limit_set(Store *s, const char *cat, long long cents);

void hist_push_add(Store *s, const Entity *ent);
void hist_push_update(Store *s, const Entity *before);
void hist_push_del(Store *s, const Entity *before);
void hist_push_limit(Store *s, const char *cat, long long old, int had);
int hist_undo(Store *s, int n);

const char *do_add(Store *s, char *toks[], int ntok);
const char *do_update(Store *s, char *toks[], int ntok);
const char *do_del(Store *s, char *toks[], int ntok);
const char *do_limit(Store *s, char *toks[], int ntok);

const char *run_list(Store *s, char *toks[], int ntok, Out *out);
int collect_spend(Store *s, CatStat *out, int cap);
const char *run_rank(Store *s, char *toks[], int ntok, Out *out);
void report_lines(Store *s, Out *out);

#endif
