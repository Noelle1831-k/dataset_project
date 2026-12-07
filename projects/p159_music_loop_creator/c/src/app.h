#ifndef APP_H
#define APP_H

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRACKS 200
#define MAX_ID 20
#define MAX_INSTRUMENT 16
#define MAX_PATTERN 600
#define MAX_UNDO 2000
#define MAX_TOKENS 8
#define MAX_TOKEN 640

typedef struct {
    char id[MAX_ID];
    char instrument[MAX_INSTRUMENT];
    char pattern[MAX_PATTERN];
    int beats;
    int bars;
    int gain;
    int active;
} Track;

typedef struct {
    Track items[MAX_TRACKS];
    int count;
    int tempo;
} Store;

enum UndoKind {
    UNDO_REMOVE = 0,
    UNDO_RESTORE = 1,
    UNDO_TEMPO = 2
};

typedef struct {
    int kind;
    char id[MAX_ID];
    Track track;
    int tempo;
} UndoRecord;

typedef struct {
    UndoRecord items[MAX_UNDO];
    int count;
} History;

typedef struct {
    char tokens[MAX_TOKENS][MAX_TOKEN];
    int count;
} TokenList;

void split_line(const char *line, TokenList *out);
int parse_int_token(const char *token, int lo, int hi, int *out);
int valid_id(const char *token);
int valid_instrument(const char *token);
int parse_pattern(const char *token, int *beats_out);
int parse_active(const char *token, int *out);
void lower_copy(const char *src, char *dst, size_t cap);
void upper_copy(const char *src, char *dst, size_t cap);

void store_init(Store *store);
int store_find(Store *store, const char *id);
int store_has(Store *store, const char *id);
Track *store_get(Store *store, const char *id);
int store_put(Store *store, const Track *track);
int store_remove(Store *store, const char *id);
int store_count(Store *store);
int store_is_full(Store *store);

int track_matches(const Track *track, const char *instrument, int min_bars);
int filter_tracks(Store *store, const char *instrument, int min_bars, Track *out, int cap);
int count_active(const Track *tracks, int count);
int total_beats(const Track *tracks, int count);

int compare_id(const Track *a, const Track *b);
void sort_tracks(Track *tracks, int count, const char *order);
int median_of(const int *values, int count);
int bar_span(const Track *tracks, int count);

void build_stats(Store *store, char *out, size_t cap);

void history_init(History *history);
void push_remove(History *history, const char *id);
void push_restore(History *history, const Track *track);
void push_tempo(History *history, int tempo);
int undo_steps(History *history, Store *store, int steps);

void do_add(Store *store, History *history, TokenList *args, char *out, size_t cap);
void do_set(Store *store, History *history, TokenList *args, char *out, size_t cap);
void do_del(Store *store, History *history, TokenList *args, char *out, size_t cap);
void do_tempo(Store *store, History *history, TokenList *args, char *out, size_t cap);

#endif
