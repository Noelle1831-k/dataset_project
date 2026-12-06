#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRACKS 256
#define MAX_KEYS 128
#define MAX_HISTORY 200
#define MAX_TOKENS 16
#define MAX_LINE 4096
#define MAX_NAME 64

typedef struct {
    long long frame;
    long long x;
    long long y;
    int ease;
} Keyframe;

typedef struct {
    int id;
    char name[MAX_NAME];
    char kind[8];
    Keyframe frames[MAX_KEYS];
    int key_count;
} Track;

typedef struct {
    Track tracks[MAX_TRACKS];
    int count;
} Store;

typedef struct {
    int op;
    int id;
    long long frame;
    Track snapshot;
} UndoAction;

typedef struct {
    UndoAction actions[MAX_HISTORY];
    int count;
} History;

int tokenize_line(char *line, char **tokens, int max_tokens);
bool is_digit_token(const char *tok);
bool parse_range(const char *tok, long long lo, long long hi, long long *out);
bool parse_id(const char *tok, int *out);
bool parse_frame(const char *tok, long long *out);
bool parse_coord(const char *tok, long long *out);
bool valid_name(const char *tok);
int kind_code(const char *tok);
int ease_code(const char *tok);
long long trunc_div(long long num, long long den);

Track *store_find(Store *store, int id);
int store_find_index(Store *store, int id);
bool store_add(Store *store, const Track *track);
bool store_remove_at(Store *store, int index, Track *out);
int key_find(const Track *track, long long frame);
bool key_insert(Track *track, long long frame, long long x, long long y, int ease);
bool key_remove(Track *track, long long frame);

void history_record(History *history, const UndoAction *action);
void history_undo(Store *store, History *history);

void cmd_def(Store *store, History *history, char **args, int argc);
void cmd_key(Store *store, History *history, char **args, int argc);
void cmd_del(Store *store, History *history, char **args, int argc);

bool sample_segment(const Keyframe *first, const Keyframe *second, long long frame,
                    long long *out_x, long long *out_y);
bool interpolate(const Track *track, long long frame, long long *out_x, long long *out_y);
void cmd_query(Store *store, char **args, int argc);
void cmd_list(Store *store, char **args, int argc);

long long track_motion(const Track *track);
long long median_value(const long long *values, int count);
void cmd_stats(Store *store, char **args, int argc);
void cmd_rank(Store *store, char **args, int argc);

#endif
