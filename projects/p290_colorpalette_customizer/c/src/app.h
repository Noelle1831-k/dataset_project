#ifndef APP_H
#define APP_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PALETTES 16
#define MAX_COLORS 64
#define MAX_HISTORY 32
#define MAX_TOKEN 12
#define OUT_SIZE 8192

typedef struct {
    int r;
    int g;
    int b;
} Color;

typedef struct {
    char id[17];
    char name[25];
    Color colors[MAX_COLORS];
    int count;
} Palette;

typedef struct {
    Palette palettes[MAX_PALETTES];
    int count;
} Snapshot;

typedef struct {
    Palette palettes[MAX_PALETTES];
    int count;
    Snapshot history[MAX_HISTORY];
    int history_count;
} Store;

void clean_line(char *line);
int split_tokens(char *line, char *tokens[], int max_tokens);
void uppercase(char *text);
int parse_int(const char *text, long *value);
int in_range(long value, long low, long high);
int valid_id(const char *text);
int valid_name(const char *text);
int parse_hex(const char *text, int *r, int *g, int *b);
void format_hex(int r, int g, int b, char *out, size_t cap);

Palette *find_palette(Store *store, const char *id);
int palette_count(Store *store);
void create_palette(Store *store, const char *id, const char *name);
int append_color(Palette *palette, Color color);

void history_record(Store *store);
int history_restore(Store *store);

int luminance(const Color *color);
int has_color(const Palette *palette, int r, int g, int b);
int filter_range(const Palette *palette, int low, int high, int *indices, int max_indices);
int ranked_indices(const Palette *palette, int low, int high, int *indices, int max_indices);
void rank_text(const Palette *palette, int requested, int low, int high, char *out, size_t cap);

void palette_create(Store *store, const char *id, const char *name, char *out, size_t cap);
void swatch_add(Store *store, const char *id, const char *hex_text, char *out, size_t cap);
void swatch_adjust(Store *store, const char *id, const char *index_text, const char *sat_text, const char *bright_text, const char *contrast_text, char *out, size_t cap);
void swatch_mix(Store *store, const char *id, const char *left_text, const char *right_text, const char *percent_text, char *out, size_t cap);
void stats_text(const Palette *palette, char *out, size_t cap);
void dispatch(Store *store, char *tokens[], int count, char *out, size_t cap, int *quit);

#endif
