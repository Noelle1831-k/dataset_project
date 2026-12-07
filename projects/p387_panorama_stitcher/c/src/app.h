#ifndef PANORAMA_APP_H
#define PANORAMA_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACITY 256
#define COORD_LIMIT 1000000
#define LUM_LIMIT 10000
#define MODULUS 1000003
#define ID_MAX 16
#define TOKEN_MAX 16

typedef struct {
    char fid[ID_MAX + 1];
    int x;
    int y;
    int w;
    int h;
    int lum;
} Frame;

typedef struct {
    Frame frames[CAPACITY];
    int count;
} Store;

typedef struct {
    int kind;
    char fid[ID_MAX + 1];
    int old_x;
    int old_y;
    int old_lum;
} HistoryEntry;

typedef struct {
    HistoryEntry *entries;
    int count;
    int capacity;
    int marks[1025];
    int mark_count;
} History;

typedef struct {
    int x0;
    int y0;
    int x1;
    int y1;
} Region;

typedef struct {
    int shifted;
    int total_shift;
    int seams;
    int span;
} AlignResult;

typedef struct {
    int count;
    long long area;
    int mean;
    int median;
    int minimum;
    int maximum;
    int span;
    long long checksum;
} Stats;

typedef struct {
    int count;
    char ids[CAPACITY][ID_MAX + 1];
} IdList;

int split_tokens(char *line, char *tokens[], int max_tokens);
int count_args(int count, int expected);
int parse_integer(const char *token, int *value);
int parse_bounded(const char *token, int low, int high, int *value);
bool valid_id(const char *token);

bool store_insert(Store *store, const Frame *frame);
bool store_erase(Store *store, const char *fid);
Frame *store_find(Store *store, const char *fid);
int store_count(const Store *store);
int store_span_width(const Store *store);

void history_init(History *history);
void history_free(History *history);
void history_begin(History *history);
void history_record_add(History *history, const char *fid);
void history_record_move(History *history, const char *fid, int old_x, int old_y);
void history_record_lum(History *history, const char *fid, int old_lum);
int history_undo(History *history, Store *store);

const char *apply_add(Store *store, History *history, char *tokens[], int count);
const char *apply_move(Store *store, History *history, char *tokens[], int count);
const char *apply_expose(Store *store, History *history, char *tokens[], int count);
AlignResult align_frames(Store *store, History *history, int tolerance);

bool parse_region(char *tokens[], int count, Region *region, const char **error);
bool intersects(const Frame *frame, const Region *region);
void range_scan(const Store *store, const Region *region, IdList *result);

long long area_of(const Frame *frame);
int order_for_align(Store *store, Frame *out[]);
void rank_ids(const Store *store, int limit, IdList *result);

long long checksum_of(const Store *store);
Stats compute_stats(const Store *store);
void ids_line(char *out, const char *prefix, const IdList *ids);
void stats_line(char *out, const Stats *stats);

#endif
