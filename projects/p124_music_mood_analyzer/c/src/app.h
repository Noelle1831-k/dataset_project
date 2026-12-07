#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID_LEN 24
#define MAX_TOKENS 16
#define MAX_TOKEN_LEN 64
#define MAX_TRACKS 2048
#define MAX_ROWS 2048

typedef struct {
    char id[MAX_ID_LEN + 8];
    int tempo;
    int energy;
    int valence;
    int acoustic;
    int score;
    char mood[16];
} Track;

typedef struct {
    Track *items;
    int count;
    int capacity;
    int revision;
} Store;

typedef struct {
    char op[8];
    char id[MAX_ID_LEN + 8];
    int present;
    Track snapshot;
} HistoryEntry;

typedef struct {
    HistoryEntry *entries;
    int count;
    int capacity;
} History;

typedef struct {
    int count;
    long long total;
    int mean;
    int maximum;
    int minimum;
    int euphoric;
    int calm;
    int energetic;
} Stats;

typedef struct {
    char items[MAX_TOKENS][MAX_TOKEN_LEN];
    int count;
} TokenList;

void tokenize_line(const char *line, TokenList *out);
int parse_int(const char *text, int *out);
int valid_id(const char *text);
void upper_copy(const char *text, char *out);
const char *validate_track_args(const TokenList *tokens, Track *out);

const char *classify_mood(int score, int energy, int valence);
int tempo_scaled(int tempo);

void store_init(Store *store);
void store_free(Store *store);
int store_has(const Store *store, const char *track_id);
Track *store_get(Store *store, const char *track_id);
int store_put(Store *store, const Track *track);
int store_remove(Store *store, const char *track_id);
int store_count(const Store *store);
int store_all(const Store *store, Track *out);

int add_track(Store *store, History *history, const char *track_id, const int *features);
int set_track(Store *store, History *history, const char *track_id, const int *features);
int delete_track(Store *store, History *history, const char *track_id);
void apply_snapshot(Store *store, const HistoryEntry *entry);

void history_init(History *history);
void history_free(History *history);
void history_push(History *history, const char *op, const char *track_id,
                  int present, const Track *pre);
int history_pop(History *history, HistoryEntry *out);
int history_empty(const History *history);

int resolve_mood(const char *text, char *out);
void format_show(const Track *track, char *out);
int filter_by_mood(const Track *in, int n, const char *mood, Track *out);
int count_mood(const Track *tracks, int n, const char *mood);

int better_track(const Track *left, const Track *right);
int sort_tracks(Track *tracks, int n);
int rank_select(const Track *in, int n, int k, Track *out);

void compute_stats(const Track *tracks, int n, Stats *out);
void format_stats(const Stats *stats, char *out);
int stats_spread(const Stats *stats);
const char *dominant_mood(const Stats *stats);

int main(void);

#endif
