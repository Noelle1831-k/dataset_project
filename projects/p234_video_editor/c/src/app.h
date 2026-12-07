#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CLIPS 1000
#define MAX_HISTORY 100
#define MAX_TIME 1000000LL
#define MAX_GAIN 3000LL
#define MAX_INTENSITY 10000LL
#define MAX_OVERLAYS 64LL
#define MAX_ID 16
#define MAX_TOKENS 12

typedef struct {
    char id[MAX_ID + 1];
    long long start;
    long long duration;
    char kind;
    char filter[8];
    long long gain;
    long long intensity;
    long long overlays;
} Clip;

typedef struct {
    Clip clips[MAX_CLIPS];
    int count;
} Store;

typedef struct {
    char action[16];
    Store state;
} Snapshot;

typedef struct {
    Snapshot items[MAX_HISTORY];
    int head;
    int count;
} History;

typedef struct {
    long long score;
    Clip clip;
} Ranked;

int split_line(char *line, char **tokens, int limit);
bool parse_ll(const char *text, long long *value);
bool parse_bounded(const char *text, long long low, long long high, long long *value);
bool valid_id(const char *text);
bool valid_kind(const char *text);
bool valid_filter(const char *text);
long long filter_weight(const char *name);
long long trunc_div(long long numerator, long long denominator);

long long clip_end(const Clip *clip);
int store_find_index(const Store *store, const char *id);
Clip *store_find(Store *store, const char *id);
const Clip *store_find_const(const Store *store, const char *id);
bool store_insert(Store *store, const Clip *clip);
bool store_remove_at(Store *store, int index);
int store_count(const Store *store);

const char *add_clip(Store *store, const char *id, long long start,
                     long long duration, char kind, long long gain);
const char *trim_clip(Store *store, const char *id, long long duration);
const char *merge_clips(Store *store, const char *first_id,
                        const char *second_id, const char *new_id);
const char *effect_clip(Store *store, const char *id,
                        const char *filter_name, long long intensity);
const char *audio_clip(Store *store, const char *id, long long gain);
const char *overlay_clip(Store *store, const char *id, long long count);

void history_init(History *history);
void history_record(History *history, const Store *store, const char *action);
bool history_discard(History *history);
bool history_undo(History *history, Store *store, char *action_out);
const char *history_last_action(const History *history);

bool clip_intersects(const Clip *clip, long long low, long long high);
int query_collect(const Store *store, long long low, long long high, Clip *selected);
void render_query(const Store *store, long long low, long long high);
int filtered_count(const Store *store);
int kind_count(const Store *store, char kind);

long long score_clip(const Clip *clip);
int rank_items(const Store *store, long long limit, Ranked *ranked);
void render_rank(const Store *store, long long limit);
const char *best_clip_id(const Store *store);

long long duration_median(const Store *store);
void render_stats(const Store *store);
long long render_export(const Store *store, long long low, long long high);

#endif
