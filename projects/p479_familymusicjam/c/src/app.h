#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID_LEN 16
#define MAX_FIELD_LEN 10
#define MAX_INSTRUMENT_LEN 9
#define MAX_TOKENS 12
#define MAX_UNDO 64
#define DEFAULT_VOLUME 70
#define DEFAULT_MUTED 0

#define ERR_SYNTAX "SYNTAX"
#define ERR_ARG "ARG"
#define ERR_RANGE "RANGE"
#define ERR_DUP "DUP"
#define ERR_MISSING "MISSING"
#define ERR_EMPTY "EMPTY"

enum SortKey {
    SORT_ID = 0,
    SORT_TEMPO = 1,
    SORT_DURATION = 2,
    SORT_SCORE = 3
};

typedef struct {
    char id[MAX_ID_LEN + 1];
    char instrument[MAX_INSTRUMENT_LEN + 1];
    int tempo;
    int start;
    int duration;
    int volume;
    int muted;
} Track;

typedef struct {
    Track *items;
    int count;
    int capacity;
} Store;

typedef struct {
    int end;
    Track *rows;
    int row_count;
    int capacity;
} Lane;

typedef struct {
    char op[4];
    char id[MAX_ID_LEN + 1];
    char field[MAX_FIELD_LEN + 1];
    char prev_text[MAX_INSTRUMENT_LEN + 1];
    int prev;
    Track track;
} UndoRecord;

typedef struct {
    UndoRecord *items;
    int count;
    int capacity;
} History;

typedef struct {
    int has_instrument;
    char instrument[MAX_INSTRUMENT_LEN + 1];
    int sort_key;
    int limit;
} ListArgs;

typedef struct {
    int count;
    long long total_duration;
    int mean_tempo;
    int median_duration;
    int min_tempo;
    int max_tempo;
    int muted;
    int instruments;
    long long total_score;
} Stats;

int split_tokens(char *line, char *tokens[], int max_tokens);
int is_int_token(const char *tok);
int parse_integer(const char *tok, long *out);
int parse_bounded(const char *tok, int low, int high, int *out);
int is_instrument(const char *tok);
int is_field(const char *field);
int valid_id(const char *tok);
void to_lower_copy(const char *src, char *dst, size_t cap);
void to_upper_copy(const char *src, char *dst, size_t cap);

void track_init(Track *track, const char *id, const char *instrument, int tempo,
                int start, int duration, int volume, int muted);
int track_score(const Track *track);
void store_init(Store *store);
void store_free(Store *store);
int store_add(Store *store, const Track *track);
Track *store_get(Store *store, const char *id);
int store_remove(Store *store, const char *id, Track *out);
int store_copy_all(Store *store, Track **rows);

const char *field_value(const char *field, const char *tok, int *out);
void set_field_int(Track *track, const char *field, int value);
void cmd_add(Store *store, History *hist, char *tokens[], int n);
void cmd_set(Store *store, History *hist, char *tokens[], int n);
void cmd_del(Store *store, History *hist, char *tokens[], int n);

void history_init(History *hist);
void history_free(History *hist);
void history_push(History *hist, const UndoRecord *record);
int history_pop(History *hist, UndoRecord *out);
void cmd_undo(Store *store, History *hist, char *tokens[], int n);

long sort_value(const Track *track, int key);
void order_tracks(Track *rows, int n, int key, int descending);
void pack_lanes(const Track *rows, int n, Lane **out_lanes, int *lane_count, int *span);
void lanes_free(Lane *lanes, int lane_count);

int parse_list_args(char *tokens[], int n, ListArgs *args, const char **err);
int collect_tracks(Store *store, int has_instrument, const char *instrument, Track **rows);
void cmd_list(Store *store, char *tokens[], int n);
void cmd_mix(Store *store, char *tokens[], int n);

void compute_stats(const Track *rows, int n, Stats *st);
void cmd_stats(Store *store, char *tokens[], int n);

void dispatch_line(Store *store, History *hist, char *tokens[], int n);

#endif
