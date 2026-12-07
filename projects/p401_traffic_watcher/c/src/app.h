#ifndef TRAFFIC_APP_H
#define TRAFFIC_APP_H

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SEGMENTS 128
#define MAX_HISTORY 256
#define MAX_TOKENS 16
#define TOKEN_LEN 64
#define ID_LEN 32
#define NAME_LEN 40

typedef struct {
    char id[ID_LEN];
    char name[NAME_LEN];
    int lanes;
    int length;
    int speed;
    int volume;
    int occupancy;
    int incidents;
    int score;
    char status[12];
    int delay;
} Segment;

typedef struct {
    Segment items[MAX_SEGMENTS];
    int count;
} Store;

typedef struct {
    char action[8];
    Store state;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int start;
    int len;
} History;

typedef struct {
    int n;
    int avg;
    int median;
    int max_score;
    long long delay_total;
    int incident_total;
    int free_count;
    int moderate_count;
    int heavy_count;
    int severe_count;
} Stats;

typedef enum {
    RES_OK = 0,
    ERR_SYNTAX = 1,
    ERR_RANGE = 2,
    ERR_DUP = 3,
    ERR_NOTFOUND = 4,
    ERR_FULL = 5,
    ERR_EMPTY = 6,
    ERR_UNKNOWN = 7
} Result;

const char *err_text(Result code);
int split_tokens(const char *line, char tokens[][TOKEN_LEN], int max_tokens);
int parse_integer(const char *token, int *out);
int parse_field(const char *token, int low, int high, int *out, Result *error);
int valid_id(const char *token);
int valid_name(const char *token);
int valid_status(const char *token);

const char *score_status(int score);
int compute_score(int lanes, int volume, int occupancy, int incidents);
int compute_delay(int length_m, int speed_kmh, int score);
void segment_init(Segment *segment, const char *id, const char *name,
                  int lanes, int length, int speed);
void segment_refresh(Segment *segment);

void store_init(Store *store);
int store_count(const Store *store);
Segment *store_find(Store *store, const char *id);
Segment *store_add(Store *store, const Segment *segment);
int store_remove(Store *store, const char *id);

void history_init(History *history);
int history_depth(const History *history);
void history_record(History *history, const Store *store, const char *action);
int history_undo(History *history, Store *store, char *action);

int select_segments(const Store *store, const char *wanted,
                    Segment *out[], int capacity);
int count_by_status(const Store *store, const char *status);
int valid_filter(const char *value);

void rank_segments(Segment *items[], int count);
int top_segments(const Store *store, int limit, const char *wanted,
                 Segment *out[], int capacity);
void rank_line(char *buffer, size_t size, int position,
               const Segment *segment);

void compute_stats(const Store *store, Stats *stats);
void format_stats(const Stats *stats, char *buffer, size_t size);

Result mutate_add(Store *store, History *history,
                  char tokens[][TOKEN_LEN], int count, Segment **added);
Result mutate_upd(Store *store, History *history,
                  char tokens[][TOKEN_LEN], int count, Segment **updated);
Result mutate_del(Store *store, History *history,
                  char tokens[][TOKEN_LEN], int count);
Result mutate_obs(Store *store, History *history,
                  char tokens[][TOKEN_LEN], int count, Segment **updated);

#endif
