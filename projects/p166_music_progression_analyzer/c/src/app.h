#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRACKS 32
#define MAX_CHORDS 24
#define MAX_HISTORY 64
#define TOKEN_MAX 256
#define TOKEN_COUNT 64
#define ID_MAX 20

typedef struct {
    int pc;
    int qual;
} Chord;

typedef struct {
    char tid[ID_MAX];
    int root;
    char mode[4];
    int tempo;
    int len;
    Chord chords[MAX_CHORDS];
} Track;

typedef struct {
    Track slots[MAX_TRACKS];
    int occupied[MAX_TRACKS];
    char order[MAX_TRACKS][ID_MAX];
    int order_count;
} Store;

typedef struct {
    char tid[ID_MAX];
    int has_snapshot;
    Track snapshot;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

typedef struct {
    int count;
    int first;
    int second;
} Pattern;

typedef struct {
    int distinct;
    int motion;
    int tension;
    int cadence;
    int complexity;
} Metrics;

typedef struct {
    int score;
    int length;
    char tid[ID_MAX];
} RankRow;

extern const int QUALITY_TENSION[7];
extern const int MAJOR_SCALE[7];
extern const int MINOR_SCALE[7];

int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
int parse_int_strict(const char *token, long long *out);
int valid_id(const char *token);
int parse_note(const char *token);
void note_name(int pc, char *out);
int parse_chord(const char *token, Chord *out);
void canonical_chord(Chord chord, char *out);

Track *store_get(Store *store, const char *tid);
int store_count(Store *store);
Track *store_put(Store *store, const Track *track);
void store_remove(Store *store, const char *tid);
void store_restore(Store *store, const char *tid, int has_snapshot, const Track *snapshot);
void track_copy(Track *dst, const Track *src);

void hist_record(History *hist, const char *tid, const Track *snapshot);
int hist_rollback(History *hist, Store *store, int count);

void cmd_load(Store *store, History *hist, char tokens[][TOKEN_MAX], int count);
void cmd_append(Store *store, History *hist, char tokens[][TOKEN_MAX], int count);
void cmd_set(Store *store, History *hist, char tokens[][TOKEN_MAX], int count);
void cmd_del(Store *store, History *hist, char tokens[][TOKEN_MAX], int count);
void cmd_undo(Store *store, History *hist, char tokens[][TOKEN_MAX], int count);

int chord_tension(int pc, int qual, int key_root, const char *mode);
const char *roman_numeral(int pc, int key_root, const char *mode, int qual);
void chord_rows(const Track *track, int lo, int hi);
Pattern interval_pattern(const Chord *chords, int len);

Metrics compute_metrics(const Track *track);
void analyze_track(const Track *track);
void analyze_all(Store *store);

int track_score(const Track *track);
int ordered_tracks(Store *store, RankRow *rows, int max_rows);
void cmd_rank(Store *store, char tokens[][TOKEN_MAX], int count);

void dispatch_line(Store *store, History *hist, char tokens[][TOKEN_MAX], int count);

#endif
