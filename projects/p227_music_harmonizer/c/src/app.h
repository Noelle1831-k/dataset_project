#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRACKS 128
#define MAX_NOTES 128
#define MAX_HARMONY 128
#define MAX_HISTORY 32
#define MAX_TOKENS 16
#define TOKEN_SIZE 64
#define ID_SIZE 32
#define LINE_SIZE 8192

typedef struct Event {
    int pitch;
    int duration;
    int src;
} Event;

typedef struct Track {
    char id[ID_SIZE];
    int root;
    int mode;
    int tempo;
    int level;
    int note_count;
    Event notes[MAX_NOTES];
    int harmony_count;
    Event harmony[MAX_HARMONY];
    int score;
} Track;

typedef struct Store {
    int count;
    Track tracks[MAX_TRACKS];
} Store;

typedef struct History {
    int count;
    int limit;
    Store *items[MAX_HISTORY];
} History;

typedef struct HarmonyResult {
    const char *error;
    int count;
    int coverage;
    int score;
} HarmonyResult;

int tokenize_line(char *line, char tokens[][TOKEN_SIZE], int max_tokens);
int parse_int(const char *text, int *value);
int valid_id(const char *text);
int parse_root(const char *text);
int parse_mode(const char *text);
int parse_style(const char *text);
int parse_field(const char *text);
const char *root_name(int root);
const char *mode_name(int mode);
const char *style_name(int style);
const char *field_name(int field);
int in_scale(int pitch, int root, int mode);

void store_init(Store *store);
Track *store_find(Store *store, const char *track_id);
int store_append(Store *store, const Track *track);
int store_remove(Store *store, const char *track_id);
Store *store_clone(const Store *store);
void store_restore(Store *store, const Store *snapshot);
int store_total_notes(const Store *store);
int store_total_harmony(const Store *store);

void history_init(History *history);
void history_push(History *history, const Store *store);
void history_drop_last(History *history);
int history_undo(History *history, Store *store);
void history_free(History *history);

int interval_for(int mode, int style);
int longest_run(const Event *notes, int count);
const char *add_track(Store *store, const char *track_id, int root, int mode,
                      int tempo, int level);
const char *add_note(Store *store, const char *track_id, int pitch,
                     int duration);
const char *update_track(Store *store, const char *track_id, int field,
                         int value);
const char *delete_track(Store *store, const char *track_id);
HarmonyResult harmonize_track(Store *store, const char *track_id, int style);
const char *normalized_set(int field, int value, char *buffer, size_t size);

void track_line(const Track *track, char *buffer, size_t size);
void query_all(Store *store);
void query_filter(Store *store, int minimum);
int query_show(Store *store, const char *track_id);

int precedes(const Track *left, const Track *right);
void ranking_print(Store *store, int limit);

int mean_value(const int *values, int count);
int median_value(const int *values, int count);
void stats_print(const Store *store);

#endif
