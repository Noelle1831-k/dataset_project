#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRACKS 64
#define MAX_CUES 2000
#define TOKEN_MAX 6
#define TOKEN_LEN 65
#define ID_LEN 33
#define LOG_CAPACITY 4096
#define ACTIVE 1
#define DROPPED 0
#define MAX_OFFSET 2000000LL
#define MIN_BP 5000
#define MAX_BP 20000

typedef struct {
    long long start;
    long long end;
    long long text;
} Cue;

typedef struct {
    char tid[ID_LEN];
    long long video_hash;
    int fps;
    int cap;
    int cue_count;
    Cue *cues;
    long long offset;
    int bp;
    int state;
} Track;

typedef struct {
    Track tracks[MAX_TRACKS];
    int count;
} Store;

typedef struct {
    char kind[8];
    char tid[ID_LEN];
    long long prev_a;
    long long prev_b;
} Record;

typedef struct {
    Record *records;
    int count;
    int capacity;
} UndoLog;

typedef struct {
    int count;
    char items[TOKEN_MAX][TOKEN_LEN];
} TokenList;

bool tokenize_line(const char *line, TokenList *out);
bool parse_bounded(const char *token, long long low, long long high, long long *out);
bool parse_ident(const char *token, char *out);

void store_init(Store *store);
void store_free(Store *store);
Track *store_find(Store *store, const char *tid);
Track *store_raw(Store *store, const char *tid);
bool store_exists(const Store *store, const char *tid);
Track *store_acquire(Store *store, const char *tid, long long video_hash, int fps, int cap);
int store_active_count(const Store *store);
int store_active_tracks(Store *store, Track **out);

long long effective_start(const Track *track, const Cue *cue);
long long effective_end(const Track *track, const Cue *cue);
long long effective_duration(const Track *track, const Cue *cue);

void undo_init(UndoLog *log);
void undo_free(UndoLog *log);
void undo_push(UndoLog *log, const char *kind, const char *tid, long long prev_a, long long prev_b);
void undo_apply(UndoLog *log, Store *store);

void cmd_load(Store *store, UndoLog *log, TokenList *args);
void cmd_cue(Store *store, UndoLog *log, TokenList *args);
void cmd_shift(Store *store, UndoLog *log, TokenList *args);
void cmd_drift(Store *store, UndoLog *log, TokenList *args);
void cmd_drop(Store *store, UndoLog *log, TokenList *args);

void cmd_query(Store *store, TokenList *args);
void cmd_top(Store *store, TokenList *args);
void cmd_stats(Store *store, TokenList *args);
long long total_timeline(Store *store);

void dispatch(Store *store, UndoLog *log, TokenList *parts);

#endif
