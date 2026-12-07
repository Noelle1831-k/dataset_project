#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRACKS 64
#define MAX_SAMPLES 512
#define MAX_HISTORY 256
#define MAX_PUSH 32
#define AMP_MIN (-10000)
#define AMP_MAX 10000
#define MAX_DIGITS 9
#define ID_LEN 16
#define TITLE_LEN 32
#define STYLE_LEN 8
#define OUT_LEN 512
#define WAVE_LEN 96
#define TOKEN_MAX 40

typedef struct {
    char id[ID_LEN];
    char title[TITLE_LEN];
    char style[STYLE_LEN];
    int rate;
    int zoom;
    int pan;
    int rot;
    int samples[MAX_SAMPLES];
    int count;
} Track;

typedef struct {
    Track tracks[MAX_TRACKS];
    int count;
} Store;

typedef struct {
    char kind[8];
    char id[ID_LEN];
    int prev;
    int zoom;
    int pan;
    int rot;
    Track snapshot;
} Undo;

typedef struct {
    Undo entries[MAX_HISTORY];
    int count;
} History;

typedef struct {
    int count;
    int peak;
    long long energy;
    int mean;
    int rms;
    int zcr;
    int crest;
    int median;
} Metrics;

typedef struct {
    long long energy;
    int peak;
    int rms;
} Summary;

int split_tokens(char *line, char **tokens, int max_tokens);
int parse_int(const char *token, int *value);
int in_range(int value, int low, int high);
int valid_id(const char *token);
int valid_title(const char *token);
int valid_style(const char *token);
int trunc_div(int num, int den);
long long isqrt_ll(long long value);

void store_init(Store *store);
void make_track(Track *track, const char *id, const char *title, int rate,
                const char *style);
Track *store_find(Store *store, const char *id);
int store_has(const Store *store, const char *id);
int store_add(Store *store, const Track *track);
int store_drop(Store *store, const char *id);
int amplitude_ok(int value);

void history_init(History *history);
void record_def(History *history, const char *id);
void record_push(History *history, const char *id, int prev);
void record_view(History *history, const char *id, int zoom, int pan, int rot);
void record_drop(History *history, const Track *track);
void undo(Store *store, History *history, char *out);

void op_def(Store *store, History *history, int argc, char **argv, char *out);
void op_push(Store *store, History *history, int argc, char **argv, char *out);
void op_view(Store *store, History *history, int argc, char **argv, char *out);
void op_drop(Store *store, History *history, int argc, char **argv, char *out);

void compute_metrics(const Track *track, Metrics *metrics);
char wave_char(int value);
void render_wave(const Track *track, char *out);

long long track_energy(const Track *track);
int track_peak(const Track *track);
int rank_all(const Store *store, const Track **out);
const Track *best_track(const Store *store);
void track_summary(const Track *track, Summary *summary);

void show_lines(const Track *track, char *out);
void stats_line(const Store *store, char *out);

#endif
