#ifndef PHOTO_FILTERIZER_APP_H
#define PHOTO_FILTERIZER_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IMAGES 64
#define MAX_DIM 64
#define CHANNELS 3
#define MAX_HISTORY 64
#define BUCKETS 8
#define BUCKET_WIDTH 32
#define CHECKSUM_MOD 1000009
#define MAX_TOKEN 80
#define MAX_LINE 8192
#define MAX_OUT 4096

typedef struct {
    char ident[17];
    int width;
    int height;
    int count;
    int *pixels;
    char last_filter[16];
    int applied;
} Image;

typedef struct {
    int *pixels;
    int length;
    char last_filter[16];
    int applied;
} Snapshot;

typedef struct {
    Snapshot *entries;
    int length;
    int capacity;
} History;

typedef struct {
    Image items[MAX_IMAGES];
    int count;
    History histories[MAX_IMAGES];
} Store;

int tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
bool is_int_token(const char *tok);
bool parse_integer(const char *tok, long long *out);
bool parse_range(const char *tok, long long low, long long high, long long *out);
bool valid_id(const char *tok);
bool parse_filter(const char *tok);
bool arity(int count, int wanted);

void init_store(Store *store);
int store_find(Store *store, const char *ident);
bool store_add(Store *store, const char *ident, int width, int height, int seed);
int store_ids(Store *store, char ids[][MAX_TOKEN]);
History *store_stack(Store *store, int index);
void store_free(Store *store);

bool push_snapshot(Store *store, int index);
bool undo_snapshot(Store *store, int index, int *remaining);

int clamp8(int value);
int blend_channel(int channel, int target, int intensity);
bool target_for(const char *name, int red, int green, int blue, int out[3]);
void apply_filter(Store *store, int index, const char *name, int intensity, char *out);

int selected_ids(Store *store, const char *filter_name, bool use_filter, char ids[][MAX_TOKEN]);
int histogram_count(const Image *image, int bucket);

void rank_line(Store *store, char ids[][MAX_TOKEN], int count, int limit, char *out);
void list_line(char ids[][MAX_TOKEN], int count, char *out);

int luma(int red, int green, int blue);
int mean_luma(const Image *image);
void channel_means(const Image *image, int *mean_red, int *mean_green, int *mean_blue);
void lum_extremes(const Image *image, int *low, int *high);
int checksum(const Image *image);
void preview_line(const Image *image, char *out);

#endif
