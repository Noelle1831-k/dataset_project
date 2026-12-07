#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 8
#define TOKEN_LEN 96
#define NAME_LEN 22
#define CAT_LEN 10
#define NOTE_LEN 26
#define HISTORY_LIMIT 240
#define LINE_LEN 192

typedef struct {
    char hex[8];
    int r;
    int g;
    int b;
    char note[NOTE_LEN];
} Color;

typedef struct {
    int id;
    char name[NAME_LEN];
    char cat[CAT_LEN];
    Color *colors;
    int count;
    int cap;
} Palette;

typedef struct {
    Palette *items;
    int count;
    int cap;
} Store;

typedef struct {
    char tok[MAX_TOKENS][TOKEN_LEN];
    int count;
} Tokens;

typedef struct {
    Store frames[HISTORY_LIMIT];
    int count;
} History;

typedef struct {
    int n;
    int avg;
    int minv;
    int maxv;
    int buckets;
    int contrast;
} Stats;

typedef struct {
    int palettes;
    int colors;
    int avg;
    int buckets;
} GlobalStats;

int tokenize_line(const char *line, Tokens *out);
int parse_uint(const char *tok, int lo, int hi, int *out);
int parse_hex(const char *tok, int *r, int *g, int *b);
int valid_name(const char *tok);
int parse_note(const char *tok, char *out);
int parse_category(const char *tok, char *out);
int arity(const Tokens *t, int low, int high);
void upper_copy(const char *src, char *dst, size_t cap);

void store_init(Store *st);
void store_free(Store *st);
Palette *store_get(Store *st, int pid);
int store_exists(Store *st, int pid);
Palette *store_create(Store *st, int pid, const char *name, const char *cat);
int store_clone(const Store *src, Store *dst);
int store_restore(Store *dst, const Store *src);
int store_ids(Store *st, int *out, int max);
int color_push(Palette *pal, const Color *col);
int color_make(const char *hex, const char *note, Color *out);

int mut_dispatch(Store *st, const char *cmd, const Tokens *t, char *line);

void hist_init(History *h);
int hist_commit(History *h, const Store *snap);
int hist_handle(Store *st, History *h, const Tokens *t, char *line);
void hist_free(History *h);

void query_handle(Store *st, const Tokens *t);
void rank_handle(Store *st, const Tokens *t);
void stats_handle(Store *st, const Tokens *t);

int tdiv(int a, int b);
int lum_of(const Color *col);
int hue_of(const Color *col);
int bucket_of(const Color *col);
int popcount(int mask);
int hue_mask(const Palette *pal);
Stats palette_stats(const Palette *pal);
int score_of(const Stats *st);
GlobalStats aggregate_stats(Store *st);

#endif
