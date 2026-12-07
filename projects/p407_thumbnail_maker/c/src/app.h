#ifndef THUMBNAIL_APP_H
#define THUMBNAIL_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ASSETS 12
#define MAX_LAYERS 8
#define MAX_HISTORY 1000
#define GRID 32
#define CELLS 1024
#define TOKEN_MAX 64
#define MAX_TOKENS 10
#define OUT_SIZE 8192
#define CHECKSUM_MOD 1000000007LL

enum {
    KIND_INVALID = 0,
    KIND_TEXT = 1,
    KIND_SHAPE = 2
};

enum {
    FMT_NONE = 0,
    FMT_PNG = 1,
    FMT_JPG = 2,
    FMT_WEBP = 3
};

enum {
    FILTER_INVALID = 0,
    FILTER_GRAYSCALE = 1,
    FILTER_WARM = 2,
    FILTER_COOL = 3,
    FILTER_BRIGHT = 4,
    FILTER_CONTRAST = 5,
    FILTER_VINTAGE = 6
};

typedef struct {
    int r;
    int g;
    int b;
} Color;

typedef struct {
    int kind;
    int x;
    int y;
    int w;
    int h;
    Color color;
    char label[17];
    int label_len;
} Layer;

typedef struct {
    char id[16];
    int width;
    int height;
    Color bg;
    Layer layers[MAX_LAYERS];
    int layer_count;
    int filters;
    int last_format;
    int exports;
} Asset;

typedef struct {
    Asset assets[MAX_ASSETS];
    int asset_count;
} State;

typedef struct {
    int r;
    int g;
    int b;
} Pixel;

int split_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
bool valid_id(const char *text);
bool parse_uint(const char *text, int low, int high, int *value);
bool parse_color(const char *text, Color *color);
int parse_kind(const char *text);
int parse_format(const char *text);
int parse_filter(const char *text);
bool parse_label(const char *text, char *label, int *label_len);
const char *format_name(int fmt);
const char *filter_name(int filter);

void state_init(State *state);
int find_index(const State *state, const char *asset_id);
Asset *get_asset(State *state, const char *asset_id);
const Asset *get_asset_const(const State *state, const char *asset_id);
bool has_capacity(const State *state);
void build_asset(Asset *asset, const char *asset_id, int width, int height,
                 const Color *color);
void build_layer(Layer *layer, int kind, int x, int y, int w, int h,
                 const Color *color, const char *label, int label_len);
void remove_asset_at(State *state, int index);

void cmd_create(State *state, char tokens[][TOKEN_MAX], int count, char *out);
void cmd_add(State *state, char tokens[][TOKEN_MAX], int count, char *out);
void cmd_filter(State *state, char tokens[][TOKEN_MAX], int count, char *out);
void cmd_remove(State *state, char tokens[][TOKEN_MAX], int count, char *out);

void record_state(const State *state);
int history_depth(void);
void undo_command(State *state, char tokens[][TOKEN_MAX], int count, char *out);

int luminance(const Color *color);
int coverage_units(const Asset *asset);
int asset_score(const Asset *asset);
void make_preview(const Asset *asset, Pixel pixels[CELLS]);
void export_values(const Asset *asset, int fmt, int *size, long long *checksum);
void cmd_export(State *state, char tokens[][TOKEN_MAX], int count, char *out);
void stats_report(const State *state, char *out);

int score_of(const Asset *asset);
void order_assets(const Asset *assets[], int count);
int top_assets(const State *state, int count, int wanted, const Asset *rows[]);
void run_query(const State *state, char tokens[][TOKEN_MAX], int count, char *out);

#endif
