#ifndef SKY_APP_H
#define SKY_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SK_ID_MAX 32
#define SK_NAME_MAX 48
#define SK_CONS_MAX 24
#define SK_KIND_ADD 1
#define SK_KIND_UPDATE 2
#define SK_KIND_DEL 3

typedef struct {
    char sid[SK_ID_MAX + 1];
    char name[SK_NAME_MAX + 1];
    char cons[SK_CONS_MAX + 1];
    long long mag;
    long long ra;
    long long dec;
} Star;

typedef struct {
    int kind;
    Star star;
    Star previous;
} Action;

typedef struct {
    Star *stars;
    int count;
    int cap;
    Action *journal;
    int jcount;
    int jcap;
} Store;

typedef struct {
    long long count;
    long long total;
    long long mean;
    long long median;
    char brightest[SK_ID_MAX + 1];
    char faintest[SK_ID_MAX + 1];
} Stats;

void store_init(Store *store);
void store_free(Store *store);
int store_find(Store *store, const char *sid);
int store_add(Store *store, const Star *star);
int store_remove(Store *store, const char *sid);
long long store_size(Store *store);
long long store_cons_count(Store *store, const char *cons);

int tok_split(char *line, char **tokens, int max);
int valid_token(const char *text, int limit);
int parse_int_strict(const char *text, long long *out);
int in_range(long long value, long long low, long long high);
void copy_text(char *dst, size_t cap, const char *src);

const char *apply_add(Store *store, char **tokens, int n);
const char *apply_update(Store *store, char **tokens, int n);
const char *apply_delete(Store *store, char **tokens, int n);

long long journal_pending(Store *store);
long long undo_journal(Store *store, long long count);

int list_range(Store *store, const char *cons, long long low, long long high,
               Star *out);
long long zoom_box(Store *store, long long ra0, long long ra1,
                   long long dec0, long long dec1, char *label);

int rank_key_index(const char *key);
long long rank_key_value(const Star *star, int key);
int rank_topk(Store *store, long long k, int key, Star *out);

Stats summarize(Store *store, const char *cons);

int dispatch_line(Store *store, char *line);

#endif
