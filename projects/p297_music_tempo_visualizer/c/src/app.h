#ifndef APP_H
#define APP_H

#include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 16
#define TOKEN_MAX 10

typedef struct {
    long long ms;
    int bpm;
} Sample;

typedef struct {
    char tid[MAX_ID + 1];
    long long base;
    Sample *samples;
    int count;
    int cap;
} Track;

typedef struct {
    Track *items;
    int count;
    int cap;
} Store;

typedef struct {
    char op[12];
    char id[MAX_ID + 1];
    long long ms;
    long long bpm;
} Record;

typedef struct {
    Record *items;
    int count;
    int cap;
    size_t limit;
} History;

typedef struct {
    bool ok;
    char code[10];
    char text[160];
    Record inverse;
} Outcome;

typedef struct {
    long long n;
    long long base;
    long long lo;
    long long hi;
    long long avg;
    long long median;
    long long spread;
    long long delta;
    long long dev;
    long long peak_ms;
} Stats;

typedef struct {
    char tid[MAX_ID + 1];
    long long delta;
    long long avg;
    int count;
} Row;

int tokenize(char *line, char *tokens[], int max_tokens);
bool parse_int(const char *token, long long *out);
bool valid_track_id(const char *tid);
bool parse_bpm(const char *token, long long low, long long high, int *out);
bool parse_ms(const char *token, long long *out);
bool parse_k(const char *token, int *out);
bool command_of(const char *token, char *out, size_t cap);

long long track_last_ms(const Track *track);
int track_index_of(const Track *track, long long ms);
bool track_add_sample(Track *track, long long ms, int bpm);
bool track_insert_sample(Track *track, long long ms, int bpm);
bool track_set_sample(Track *track, long long ms, int bpm);
bool track_del_sample(Track *track, long long ms);
Track *store_find(Store *store, const char *tid);
bool store_create(Store *store, const char *tid, long long base);
bool store_drop(Store *store, const char *tid);
void store_free(Store *store);

Outcome do_load(Store *store, char *args[], int nargs);
Outcome do_sample(Store *store, char *args[], int nargs);
Outcome do_set(Store *store, char *args[], int nargs);
Outcome do_del(Store *store, char *args[], int nargs);

void history_init(History *history);
bool history_push(History *history, const Record *record);
bool history_empty(const History *history);
bool history_pop(History *history, Record *out);
void history_label(const Record *record, char *out, size_t cap);
bool history_apply(Store *store, const Record *record);
void history_free(History *history);

bool format_range(const Track *track, long long low, long long high, char *out, size_t cap);

void compute_stats(const Track *track, Stats *stats);
bool format_stats(const Track *track, char *out, size_t cap);

bool format_rank(Store *store, int k, char *out, size_t cap);

int dispatch(Store *store, History *history, char *tokens[], int count, char *out, size_t cap);

#endif
