#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OBS_HOURS 24
#define MAX_SEGMENTS 200
#define MAX_INCIDENTS 32
#define MAX_FRAMES 32
#define MAX_SCORE 20000
#define INCIDENT_WINDOW 4
#define MAX_ID 16
#define MAX_TOKENS 8
#define MAX_LINE 128
#define MAX_NODES 512
#define MAX_PATH 512

typedef struct {
    int hour;
    int severity;
} Incident;

typedef struct {
    char sid[MAX_ID + 1];
    char from[MAX_ID + 1];
    char to[MAX_ID + 1];
    int length;
    int capacity;
    int obs_cnt[OBS_HOURS];
    int obs_sum[OBS_HOURS];
    Incident incidents[MAX_INCIDENTS];
    int inc_count;
} Segment;

typedef struct {
    Segment segments[MAX_SEGMENTS];
    int count;
    int obs_total;
    int inc_total;
} Store;

typedef struct {
    Store *frames[MAX_FRAMES];
    int count;
    int limit;
} UndoStack;

typedef struct {
    int score;
    char sid[MAX_ID + 1];
} Row;

int split_tokens(char *line, char *tokens[], int max_tokens);
bool parse_int(const char *text, long long *out);
bool parse_bounded(const char *text, int low, int high, int *out);
bool valid_id(const char *text);
bool check_arity(int count, int expected);

void segment_init(Segment *seg, const char *sid, const char *from, const char *to,
                  int length, int capacity);
void segment_add_observation(Segment *seg, int hour, int flow);
void store_init(Store *s);
bool store_has(const Store *s, const char *sid);
bool store_full(const Store *s);
Segment *store_get(Store *s, const char *sid);
void store_insert(Store *s, const Segment *seg);
int store_all(const Store *s, Segment *out[MAX_SEGMENTS]);
int store_outgoing(const Store *s, const char *node, Segment *out[MAX_SEGMENTS]);

void cmd_add(Store *s, UndoStack *u, char *tokens[], int count, char *out,
             size_t out_size);
void cmd_obs(Store *s, UndoStack *u, char *tokens[], int count, char *out,
             size_t out_size);
void cmd_inc(Store *s, UndoStack *u, char *tokens[], int count, char *out,
             size_t out_size);

void undo_init(UndoStack *u);
bool undo_push(UndoStack *u, const Store *s);
bool undo_pop(UndoStack *u, Store *out);
void undo_free(UndoStack *u);

int hour_average(const Segment *seg, int hour);
int incident_penalty(const Segment *seg, int hour);
int predict_score(const Segment *seg, int hour);
int travel_cost(const Segment *seg, int hour);
bool shortest_path(const Store *s, const char *source, const char *target, int hour,
                   long long *cost, int *hops, char path[][MAX_ID + 1],
                   int *path_len);

int format_rank(const Store *s, int k, int hour, char lines[][MAX_LINE],
                int max_lines);

void format_stats(const Store *s, int hour, char *out, size_t out_size);

#endif
