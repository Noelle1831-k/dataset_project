#ifndef SPEED_MASTER_APP_H
#define SPEED_MASTER_APP_H

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_MAX_LEN 16
#define MAX_CARS 64
#define MAX_TRACKS 32
#define MAX_LAPS 1024
#define MAX_ACTIONS 4096
#define TOP_LIMIT 5
#define INT_LIMIT 100000000LL
#define MAX_TOKENS 16
#define TOKEN_LEN 64
#define MAX_REPLY 8
#define REPLY_LEN 256

typedef struct {
    char cid[ID_MAX_LEN + 1];
    long long top;
    long long accel;
    long long grip;
    long long boosts;
    long long laps;
    long long best_ms;
} Car;

typedef struct {
    char tid[ID_MAX_LEN + 1];
    long long length_m;
    long long corners;
} Track;

typedef struct {
    char cid[ID_MAX_LEN + 1];
    char tid[ID_MAX_LEN + 1];
    long long ms;
    int boosted;
    long long seq;
} Lap;

typedef struct {
    char kind[8];
    char cid[ID_MAX_LEN + 1];
    char tid[ID_MAX_LEN + 1];
    long long prev_best;
    int boosted;
} Action;

typedef struct {
    Car cars[MAX_CARS];
    int car_count;
    Track tracks[MAX_TRACKS];
    int track_count;
    Lap laps[MAX_LAPS];
    int lap_count;
    long long seq;
} Store;

typedef struct {
    Action actions[MAX_ACTIONS];
    int count;
} UndoStack;

typedef struct {
    char items[MAX_TOKENS][TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    char line[REPLY_LEN];
} ReplyLine;

typedef struct {
    ReplyLine lines[MAX_REPLY];
    int count;
} Reply;

typedef struct {
    long long ms;
    char cid[ID_MAX_LEN + 1];
} Entry;

int tokenize_line(const char *line, TokenList *out);
void command_name(const TokenList *tokens, char *out, int cap);
int is_id_char(char ch);
int is_valid_id(const char *text);
int parse_int_strict(const char *text, long long *out);
int in_range(long long value, long long low, long long high);
const char *parse_int_arg(const TokenList *tokens, int index, long long low,
                          long long high, long long *out);
const char *parse_id_arg(const TokenList *tokens, int index, char *out);

void store_init(Store *store);
void stack_init(UndoStack *stack);
Car *find_car(Store *store, const char *cid);
Track *find_track(Store *store, const char *tid);
int car_index(const Store *store, const char *cid);
const char *add_car(Store *store, const Car *car);
const char *add_track(Store *store, const Track *track);
const char *add_lap(Store *store, const Lap *lap);
int drop_car(Store *store, const char *cid);
int drop_track(Store *store, const char *tid);
int pop_lap(Store *store, Lap *out);

long long lap_time_ms(const Track *track, const Car *car, int boosted);
void cmd_car(Store *store, UndoStack *stack, const TokenList *tokens, Reply *reply);
void cmd_track(Store *store, UndoStack *stack, const TokenList *tokens, Reply *reply);
void cmd_run(Store *store, UndoStack *stack, const TokenList *tokens, Reply *reply);
void cmd_undo(Store *store, UndoStack *stack, const TokenList *tokens, Reply *reply);
void cmd_query(Store *store, UndoStack *stack, const TokenList *tokens, Reply *reply);
void cmd_best(Store *store, UndoStack *stack, const TokenList *tokens, Reply *reply);
void cmd_stats(Store *store, UndoStack *stack, const TokenList *tokens, Reply *reply);

void reply_line(Reply *reply, const char *text);
void reply_format(Reply *reply, const char *fmt, ...);
void record_action(UndoStack *stack, const Action *action);
void rewind_stack(Store *store, UndoStack *stack, Reply *reply);
int track_entries(const Store *store, const char *tid, Entry *out, int cap);
void sort_times(long long *values, int count);
long long median_ms(const long long *ordered, int count);
void format_dash(long long value, char *out, int cap);

int dispatch(Store *store, UndoStack *stack, const TokenList *tokens, Reply *reply);
int serve(void);

#endif
