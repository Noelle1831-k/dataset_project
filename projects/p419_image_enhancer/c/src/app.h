#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>

#define MAX_DIM 64
#define MAX_IMAGES 64
#define MAX_ID_LEN 16
#define MAX_HISTORY 4096
#define ID_SIZE 17
#define TOKEN_MAX 32

typedef struct Image {
    char iid[ID_SIZE];
    int w;
    int h;
    int *pix;
} Image;

typedef struct Store {
    Image *items[MAX_IMAGES];
    int count;
} Store;

typedef struct HistoryEntry {
    char iid[ID_SIZE];
    bool present;
    Image previous;
} HistoryEntry;

typedef struct History {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

typedef struct Stats {
    long long n;
    long long sum_r;
    long long sum_g;
    long long sum_b;
    int avg_r;
    int avg_g;
    int avg_b;
    int avg_l;
    int med_l;
    int min_l;
    int max_l;
    long long check;
} Stats;

Image *image_new(const char *iid, int w, int h, int r, int g, int b);
Image *image_clone(const Image *source);
void image_free(Image *image);
int image_offset(const Image *image, int x, int y);
void image_pixel(const Image *image, int x, int y, int *r, int *g, int *b);
void image_put(Image *image, int x, int y, int r, int g, int b);

void store_init(Store *store);
int store_count(const Store *store);
bool store_has(const Store *store, const char *iid);
Image *store_get(const Store *store, const char *iid);
bool store_add(Store *store, Image *image);
bool store_remove(Store *store, const char *iid);
bool store_replace(Store *store, Image *image, Image *replacement);
void store_clear(Store *store);

void history_init(History *history);
void history_record(History *history, const char *iid, const Image *previous);
int history_undo(History *history, Store *store, int count);
void history_clear(History *history);

int tokenize_line(char *line, char **tokens, int maximum);
bool parse_int(const char *token, long long *value);
bool parse_args(char **tokens, int count, int start, int amount, long long *out);
bool valid_id(const char *value);

int clamp_ll(long long value);
long long div_trunc(long long numerator, long long denominator);
int luma(int r, int g, int b);
void stats_compute(const Image *image, Stats *stats);
void histogram_counts(const Image *image, int bins[8]);

bool metric_supported(const char *metric);
int rank_value(const Image *image, const char *metric);
void top_print(const Store *store, int k, const char *metric);

void mutate_execute(Store *store, History *history, char **tokens, int count);
void query_execute(Store *store, char **tokens, int count);

#endif
