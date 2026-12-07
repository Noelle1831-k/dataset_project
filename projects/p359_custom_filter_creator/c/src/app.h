#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_IMAGES 64
#define MAX_FILTERS 64
#define MAX_PIXELS 1024
#define MAX_ID 25
#define LCG_MOD 2147483647LL
#define LCG_MUL 48271LL
#define SEED_MAX 1000000LL
#define CHECKSUM_MOD 1000000007LL

typedef struct {
    char id[MAX_ID];
    int w;
    int h;
    int *grid;
} Image;

typedef struct {
    char id[MAX_ID];
    int brightness;
    int contrast;
    int saturation;
    int blur;
} Filter;

typedef struct {
    char kind[8];
    char id[MAX_ID];
    int *grid;
    int count;
} HistoryEntry;

typedef struct {
    Image images[MAX_IMAGES];
    int image_count;
    Filter filters[MAX_FILTERS];
    int filter_count;
    HistoryEntry *history;
    int history_count;
    int history_cap;
    long long applies;
    long long undos;
} State;

typedef struct {
    long long checksum;
    int mean;
    int min_value;
    int max_value;
    int median;
} Metrics;

typedef struct {
    char id[MAX_ID];
    long long value;
} RankRow;

int split_tokens(char *line, char **tokens, int max_tokens);
int valid_id(const char *text);
int parse_int(const char *text, long long *out);
int in_range(long long value, long long low, long long high);
int is_quit(char **tokens, int count);

void init_state(State *state);
Image *find_image(State *state, const char *image_id);
Filter *find_filter(State *state, const char *filter_id);
Image *add_image(State *state, const char *image_id, int width, int height, int *grid);
Filter *add_filter(State *state, const char *filter_id, int brightness, int contrast,
                   int saturation, int blur);
void remove_image(State *state, const char *image_id);
void remove_filter(State *state, const char *filter_id);
int *gen_grid(int width, int height, long long seed);

int clamp_pixel(long long value);
long long trunc_div(long long value, long long denom);
long long grid_checksum(const int *grid, int count);
long long grid_sum(const int *grid, int count);
Metrics grid_metrics(const int *grid, int count);
long long sum_of_means(const State *state);

int record_image(State *state, const char *image_id);
int record_filter(State *state, const char *filter_id);
int record_apply(State *state, const char *image_id, int *old_grid, int count);
int undo_last(State *state, HistoryEntry *out);

int transform_grid(const int *grid, int width, int height, const Filter *preset, int *out);
void handle_image(State *state, char **tokens, int count, char *out);
void handle_filter(State *state, char **tokens, int count, char *out);
void handle_apply(State *state, char **tokens, int count, char *out);

void handle_query(State *state, char **tokens, int count, char *out);
void handle_hist(State *state, char **tokens, int count, char *out);
void handle_preview(State *state, char **tokens, int count, char *out);

long long metric_value(const Image *image, const char *metric);
void handle_rank(State *state, char **tokens, int count, char *out);

void stats_report(State *state, char *out);
void dispatch(State *state, char **tokens, int count, char *out);

#endif
