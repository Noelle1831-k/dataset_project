#ifndef TRAFFIC_APP_H
#define TRAFFIC_APP_H

#include <ctype.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID 1000000
#define MAX_SEGMENTS 256
#define MAX_LANES 8
#define MAX_HOUR 23
#define MAX_OBS_PER_SEG 24
#define MAX_HISTORY 256
#define NAME_CAP 32
#define CLASS_CAP 16
#define OUT_CAP 16384

typedef struct {
    int used;
    int vehicles;
    int speed;
    int occ;
} Obs;

typedef struct {
    int used;
    int sid;
    char name[NAME_CAP];
    char cls[CLASS_CAP];
    int lanes;
    int length_m;
    Obs obs[MAX_OBS_PER_SEG];
} Segment;

typedef struct {
    Segment segs[MAX_SEGMENTS];
    int count;
} Store;

typedef struct {
    char name[NAME_CAP];
    char cls[CLASS_CAP];
    int lanes;
    int length_m;
    Obs obs[MAX_OBS_PER_SEG];
} Snapshot;

typedef struct {
    int kind;
    int sid;
    Snapshot snap;
    int hour;
    int had_prev;
    Obs prev;
} Action;

typedef struct {
    Action items[MAX_HISTORY];
    int count;
} History;

/* parser.c */
int split_line(char *line, char *tokens[], int max);
int is_blank(const char *line);
int parse_int(const char *tok, int *out);
int parse_bounded(const char *tok, int low, int high, int *out, const char **err);
int valid_name(const char *tok);
int parse_class(const char *tok);
int arity_of(const char *word);
int known_command(const char *word);
void out_add(char *out, int cap, const char *fmt, ...);

/* store.c */
void store_init(Store *st);
Segment *store_find(Store *st, int sid);
Segment *store_alloc(Store *st, int sid, const char *name, const char *cls, int lanes, int length_m);
int store_remove(Store *st, int sid);
int store_collect(Store *st, Segment **out, int cap);
Obs *slot_of(Segment *seg, int hour);
int put_obs(Segment *seg, int hour, int vehicles, int speed, int occ, Obs *prev);
void clear_obs(Segment *seg, int hour);
void take_snapshot(const Segment *seg, Snapshot *snap);
void apply_snapshot(Segment *seg, const Snapshot *snap);

/* history.c */
void history_record_add(History *hist, int sid);
void history_record_del(History *hist, const Segment *seg);
void history_record_obs(History *hist, int sid, int hour, int had_prev, const Obs *prev);
void history_undo(History *hist, Store *st, char *out, int cap);

/* mutations.c */
void cmd_add(Store *st, History *hist, char *tokens[], char *out, int cap);
void cmd_obs(Store *st, History *hist, char *tokens[], char *out, int cap);
void cmd_del(Store *st, History *hist, char *tokens[], char *out, int cap);
void cmd_undo(Store *st, History *hist, char *out, int cap);

/* query.c */
Segment *query_find(Store *st, const char *tok, const char **err);
int query_match(const Segment *seg, const char *cls, int min_len, int max_len);
void sort_by_length(Segment **rows, int n);
int observed_hours(const Segment *seg, int *hours, const Obs **slots, int cap);
void cmd_query(Store *st, char *tokens[], char *out, int cap);

/* ranking.c */
int clamp_int(int value, int low, int high);
int exposure_of(int length_m);
int peak_shift(int hour);
int kernel_weight(int hour, int other);
int obs_risk(const Segment *seg, const Obs *slot);
int forecast(Segment *seg, int hour);
void peak_risk(Segment *seg, int *risk, int *hour);
void cmd_predict(Store *st, char *tokens[], char *out, int cap);
void cmd_rank(Store *st, char *tokens[], char *out, int cap);

/* analytics.c */
const char *level_for(int value);
void cmd_stats(Store *st, char *tokens[], char *out, int cap);

/* main.c */
void dispatch(Store *st, History *hist, const char *word, char *tokens[], int ntok, char *out, int cap);

#endif
