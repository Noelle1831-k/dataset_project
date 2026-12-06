#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UNSET (-1)
#define MAX_DIM 256
#define MAX_PIXELS 65536
#define MAX_HISTORY 128
#define BIN_COUNT 4096
#define MAX_TOKEN 64
#define MAX_ARGS 6
#define MAX_LINES 40
#define MAX_LINE_LEN 128

typedef struct {
    char ident[17];
    int width;
    int height;
    int *cells;
} Image;

typedef struct {
    char kind[8];
    char ident[17];
    int *indices;
    int *old_values;
    int count;
} HistoryEntry;

typedef struct {
    Image **images;
    int image_count;
    int image_cap;
    HistoryEntry *history;
    int history_count;
    int history_cap;
} Store;

typedef struct {
    char verb[16];
    char args[MAX_ARGS][MAX_TOKEN];
    int argc;
} Command;

typedef struct {
    int count;
    long long sum_red;
    long long sum_green;
    long long sum_blue;
} BinAccum;

typedef struct {
    int count;
    int key;
    int red;
    int green;
    int blue;
} BinRow;

typedef struct {
    char text[MAX_LINES][MAX_LINE_LEN];
    int count;
} Lines;

/* parser.c */
bool command_parse(const char *line, Command *cmd);
bool parse_int_strict(const char *tok, long long *out);
bool parse_scalar(const char *tok, long long lo, long long hi, long long *out);
bool parse_id(const char *tok, char *out, size_t cap);
bool parse_hex_color(const char *tok, int *out);
void hex_text(int packed, char *out, size_t cap);
int channel_of(int packed, int shift);
int pack_color(int red, int green, int blue);

/* store.c */
Store *store_new(void);
void store_free(Store *state);
Image *find_image(Store *state, const char *ident);
bool has_image(Store *state, const char *ident);
Image *create_image(Store *state, const char *ident, int width, int height);
void drop_image(Store *state, const char *ident);
int cell_index(const Image *image, int x, int y);
bool in_bounds(const Image *image, int x, int y);
int filled_count(const Image *image);
int *rect_cells(const Image *image, int x0, int y0, int x1, int y1, int *count_out);
bool valid_rect(const Image *image, int x0, int y0, int x1, int y1);

/* history.c */
void record_entry(Store *state, const char *kind, const char *ident,
                  const int *indices, const int *old_values, int count);
int history_depth(Store *state);
bool apply_undo(Store *state, char *kind_out, char *ident_out, int *restored);

/* query.c */
int red_of(int packed);
int green_of(int packed);
int blue_of(int packed);
int bin_id(int packed);
int occupied_bins(const int *colors, int count);
int luminance_of(int packed);
int *collect_colors(const Image *image, int *count_out);
int distinct_count(const int *colors, int count);
void channel_totals(const int *colors, int count, long long *sums);
void luminance_range(const int *colors, int count, int *low, int *high);
int *rect_scan(const Image *image, int x0, int y0, int x1, int y1, int *count_out);
bool color_in_range(int packed, const int *bounds);

/* mutations.c */
void cmd_img(Store *state, const Command *cmd, Lines *out);
void cmd_set(Store *state, const Command *cmd, Lines *out);
void cmd_shade(Store *state, const Command *cmd, Lines *out);
void cmd_undo(Store *state, const Command *cmd, Lines *out);

/* ranking.c */
void build_bins(const int *colors, int count, BinAccum *bins);
int rank_rows(const int *colors, int count, int limit, BinRow *rows);
void cmd_palette(Store *state, const Command *cmd, Lines *out, bool invert);

/* analytics.c */
int complement_color(int packed);
void render_palette(Lines *out, const char *verb, const char *ident,
                    const BinRow *rows, int count, bool invert);
void stats_line(const Image *image, const int *colors, int count, char *out, size_t cap);
void cmd_stats(Store *state, const Command *cmd, Lines *out);
void lines_addf(Lines *out, const char *fmt, ...);

#endif
