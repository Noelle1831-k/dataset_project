#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLORS 64
#define MAX_PALETTE 8
#define HISTORY_LIMIT 64
#define MAX_TOKENS 96
#define LINE_LIMIT 8192

typedef struct {
    int r;
    int g;
    int b;
} Color;

typedef struct {
    int r;
    int g;
    int b;
    int count;
} PaletteEntry;

typedef struct {
    char pid[17];
    int color_count;
    Color colors[MAX_COLORS];
    int palette_count;
    PaletteEntry palette[MAX_PALETTE];
    int has_palette;
} Photo;

typedef struct {
    Photo *items;
    int count;
    int capacity;
} Store;

typedef struct {
    Photo *frames[HISTORY_LIMIT];
    int counts[HISTORY_LIMIT];
    int depth;
} History;

int split_tokens(char *text, char *tokens[], int max_tokens);
int is_identifier(const char *token);
int parse_int(const char *token, int low, int high, int *value);
int parse_hex(const char *token, Color *color);
void format_hex(const Color *color, char *buffer);
int trunc_div(int num, int den);
int ci_equal(const char *left, const char *right);
void lower_copy(const char *source, char *target, int size);

void store_init(Store *store);
void store_free(Store *store);
Photo *store_find(Store *store, const char *pid);
int store_add(Store *store, const Photo *photo);
int store_remove(Store *store, const char *pid);
int store_palette_count(const Store *store);
Photo *store_clone(const Store *store, int *count_out);
void store_assign(Store *store, const Photo *items, int count);

void history_init(History *history);
void history_record(History *history, const Store *store);
int history_rollback(History *history, Store *store);
void history_free(History *history);

int build_palette(const Color *colors, int count, int limit, PaletteEntry *out);

void print_palette(const Photo *photo);
int match_best(const Photo *photo, const Color *target, Color *best);
void print_match(const Photo *photo, const Color *target);

void mutation_add(Store *store, History *history, const char *pid,
                  const Color *colors, int count);
void mutation_drop(Store *store, History *history, const char *pid);
void mutation_extract(Store *store, History *history, const char *pid, int limit);

int luminance(const Color *color);
void rgb_to_hsv(const Color *color, int *hue, int *sat, int *val);
void hsv_to_rgb(int hue, int sat, int val, Color *color);
void print_harmony(const char *scheme, const Color *base);
void print_stats(const Store *store);

#endif
