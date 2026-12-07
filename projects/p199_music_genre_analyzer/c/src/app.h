#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_LINE 4096
#define MAX_TOKENS 32
#define HISTORY_LIMIT 10000

typedef struct Track {
    int id;
    int bpm;
    int energy;
    int acoustic;
    int valence;
    int duration;
} Track;

typedef struct Store {
    Track *tracks;
    int count;
    int capacity;
} Store;

typedef struct Action {
    char op[8];
    int track_id;
    int has_before;
    Track before;
} Action;

typedef struct History {
    Action *actions;
    int count;
    int capacity;
} History;

typedef struct Prediction {
    char genre[16];
    int confidence;
    int runner;
    int margin;
} Prediction;

typedef struct QueryItem {
    Track track;
    Prediction prediction;
} QueryItem;

typedef struct Stats {
    int count;
    int avg_bpm;
    int avg_energy;
    int avg_acoustic;
    int avg_valence;
    int avg_duration;
    char top_genre[16];
    int top_count;
    int avg_confidence;
} Stats;

int tokenize_line(char *line, char **tokens, int capacity);
int parse_int_text(const char *text, long long *value);
int parse_id(const char *text, int *value);
int parse_field(const char *text, int low, int high, int *value);
int parse_track_args(char **args, int nargs, int *fields);
int parse_genre(const char *text, char *canonical);
int command_name(char **tokens, int ntokens, char *name);

void store_init(Store *store);
void store_free(Store *store);
int store_count(const Store *store);
bool store_has(const Store *store, int track_id);
Track *store_get(Store *store, int track_id);
bool store_add(Store *store, const Track *track);
bool store_remove(Store *store, int track_id);

void history_init(History *history);
void history_free(History *history);
bool history_record(History *history, const char *op, int track_id,
                    bool has_before, const Track *before);
bool history_undo(History *history, Store *store, char *op, int *track_id);

bool add_track(Store *store, History *history, char **args, int nargs,
               Track *out, char *error);
bool update_track(Store *store, History *history, char **args, int nargs,
                  Track *out, char *error);
bool delete_track(Store *store, History *history, char **args, int nargs,
                  int *track_id, char *error);

Prediction classify(const Track *track);
int distance_to(const Track *track, const int *profile);
int all_predictions(Store *store, Prediction (*classifier)(const Track *),
                    QueryItem *out, int capacity);
int matching(Store *store, const char *genre_filter,
             Prediction (*classifier)(const Track *), QueryItem *out, int capacity);
void top_genre(Store *store, Prediction (*classifier)(const Track *),
               char *genre, int *count);
int ranked(Store *store, const char *genre_filter, int limit,
           QueryItem *out, int capacity);

long long average_value(long long total, int count);
Stats compute_stats(Store *store);
void format_stats(const Stats *stats, char *out, int capacity);
int run_engine(void);

#endif
