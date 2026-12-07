#ifndef SECURECAM_APP_H
#define SECURECAM_APP_H

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CAMS 128
#define MAX_EVENTS 2000
#define MAX_HISTORY 64
#define ID_MAX_LEN 32
#define INT_ABS_LIMIT 1000000000
#define TOKEN_MAX 24
#define RESULT_LINES 160
#define RESULT_WIDTH 200

typedef struct {
    char cid[ID_MAX_LEN + 1];
    char zone[ID_MAX_LEN + 1];
    int tier;
    int bitrate;
    int retention;
    int active;
    int alerts;
    int warns;
    int sev_sum;
} Camera;

typedef struct {
    Camera cams[MAX_CAMS];
    int cam_count;
    int events[MAX_EVENTS];
    int event_count;
} Snapshot;

typedef struct {
    Camera cams[MAX_CAMS];
    int cam_count;
    int events[MAX_EVENTS];
    int event_count;
    Snapshot history[MAX_HISTORY];
    int hist_count;
    int hist_start;
} State;

typedef struct {
    char *items[TOKEN_MAX];
    int count;
} TokenList;

typedef struct {
    int ok;
    int value;
} ParsedInt;

typedef struct {
    int ok;
    int value;
    const char *code;
} Bounded;

typedef struct {
    char lines[RESULT_LINES][RESULT_WIDTH];
    int count;
} Result;

void tokenize_line(char *line, TokenList *out);
int is_valid_id(const char *text);
int is_valid_kind(const char *text);
ParsedInt parse_int(const char *text);
int in_range(int value, int low, int high);
Bounded parse_bounded(const char *text, int low, int high);

const char *cam_state(const Camera *cam);
long long camera_footprint(const Camera *cam);
Camera *state_find(State *state, const char *cid);
int state_count(const State *state);
int state_add(State *state, const Camera *cam);
int state_drop(State *state, const char *cid);
int state_append_event(State *state, Camera *cam, int severity);
void state_snapshot(const State *state, Snapshot *snap);
void state_restore(State *state, const Snapshot *snap);
void result_add(Result *out, const char *format, ...);

void do_add(State *state, const TokenList *tokens, Result *out);
void do_update(State *state, const TokenList *tokens, Result *out);
void do_del(State *state, const TokenList *tokens, Result *out);
void do_event(State *state, const TokenList *tokens, Result *out);

void push_history(State *state);
int history_depth(const State *state);
void do_undo(State *state, const TokenList *tokens, Result *out);
const Snapshot *peek_history(const State *state);

void cam_line(const Camera *cam, char *buffer, size_t cap);
int ordered_cams(State *state, Camera *out);
void do_query(State *state, const TokenList *tokens, Result *out);

int risk_score(const Camera *cam);
void do_rank(State *state, const TokenList *tokens, Result *out);

long long footprint_total(State *state);
int lower_median(const int *values, int count);
void do_stats(State *state, const TokenList *tokens, Result *out);

void dispatch(State *state, const TokenList *tokens, Result *out);

#endif
