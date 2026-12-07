#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_MAX 20
#define FIELD_MAX 8
#define STORE_CAP 200
#define HISTORY_CAP 64
#define UNDO_MAX 32
#define TOKEN_MAX 8
#define TOKEN_LEN 64

typedef struct {
    char id[ID_MAX];
    int bpm;
    int pitch;
    int gain;
    int dur;
} Track;

typedef struct {
    Track items[STORE_CAP];
    int count;
    int capacity;
} Store;

typedef struct {
    int kind;
    Track track;
    char field[FIELD_MAX];
    int old_value;
} HistoryRecord;

typedef struct {
    HistoryRecord records[HISTORY_CAP];
    int count;
} History;

typedef struct {
    char id[ID_MAX];
    int score;
} RankEntry;

int split_tokens(const char *line, char tokens[][TOKEN_LEN], int max_tokens);
int parse_int(const char *text, int *out);
int valid_id(const char *text);
int valid_field(const char *field);
int field_bounds(const char *field, int *low, int *high);
int in_range(int value, int low, int high);

void store_init(Store *store, int capacity);
int store_size(const Store *store);
int store_index(const Store *store, const char *id);
int store_get(const Store *store, const char *id, Track *out);
int store_put(Store *store, const Track *track);
int store_remove(Store *store, const char *id, Track *out);
int store_sorted_ids(const Store *store, int *indices);

void history_init(History *history);
int history_size(const History *history);
void history_record_add(History *history, const Track *track);
void history_record_remove(History *history, const Track *track);
void history_record_set(History *history, const Track *track, const char *field,
                        int old_value);
int history_pop(History *history, HistoryRecord *out);

int load_track(Store *store, char **args, int nargs, Track *out, char *err);
int set_track(Store *store, char **args, int nargs, char *id_out, char *field_out,
              int *value, char *err);
int delete_track(Store *store, char **args, int nargs, Track *out, char *err);
int blend_tracks(Store *store, char **args, int nargs, Track *out, char *err);

void invert(Store *store, const HistoryRecord *record);
int undo(Store *store, History *history, int steps, int *done, char *err);
int parse_steps(char **args, int nargs, int *steps);

int parse_range(char **args, int nargs, int *lo, int *hi, char *err);
int scan_range(const Store *store, int lo, int hi, Track *out, int max_out);
void render_list(const Track *tracks, int count);

int score_of(const Track *track);
int parse_k(char **args, int nargs, int *k);
int rank_entries(const Store *store, RankEntry *out, int max_out);
void render_rank(const RankEntry *entries, int count);

void stats_line(const Store *store, char *buffer, int size);

#endif
