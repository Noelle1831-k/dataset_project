#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARS 64
#define MAX_TRACKS 32
#define MAX_RACES 512
#define MAX_HISTORY 1024
#define MAX_GEARS 16
#define MAX_ID_LEN 16
#define MAX_TOKENS 32
#define MAX_OUT_LINES 640
#define MAX_LINE_LEN 192

#define CMD_ERR 0
#define CMD_OK 1
#define CMD_QUIT 2

typedef struct {
    char id[MAX_ID_LEN + 1];
    long long top;
    long long accel;
    long long handling;
    long long races;
    long long best;
    long long wear;
    long long time;
} Car;

typedef struct {
    char id[MAX_ID_LEN + 1];
    long long length;
    long long corners;
    long long runs;
} Track;

typedef struct {
    char id[MAX_ID_LEN + 2];
    long long seq;
    char car[MAX_ID_LEN + 1];
    char track[MAX_ID_LEN + 1];
    long long time;
    long long score;
    long long shifts;
    long long wear;
    long long distance;
    int gear_count;
    long long gears[MAX_GEARS];
} Race;

typedef struct {
    char kind[8];
    char id[MAX_ID_LEN + 1];
} HistoryEntry;

typedef struct {
    Car cars[MAX_CARS];
    Track tracks[MAX_TRACKS];
    Race races[MAX_RACES];
    int car_count;
    int track_count;
    int race_count;
    long long next_race;
    HistoryEntry history[MAX_HISTORY];
    int history_count;
} Engine;

typedef struct {
    char lines[MAX_OUT_LINES][MAX_LINE_LEN];
    int count;
} Output;

/* parser.c: tokenizing, numeric parsing and output accumulation. */
void out_reset(Output *out);
void out_add(Output *out, const char *line);
int cli_split(char *line, char **tokens, int max);
bool cli_valid_id(const char *token);
bool cli_parse_int(const char *token, long long low, long long high, long long *out);
int cli_parse_gears(char **tokens, int count, long long *gears);

/* store.c: entity containers, lookup and capacity guarded insertion. */
void store_init(Engine *engine);
int store_find_car(const Engine *engine, const char *id);
int store_find_track(const Engine *engine, const char *id);
int store_add_car(Engine *engine, const char *id, long long top, long long accel, long long handling);
int store_add_track(Engine *engine, const char *id, long long length, long long corners);
int store_add_race(Engine *engine, const Race *record);

/* history.c: bounded rollback stack using exact inverse transitions. */
void history_record(Engine *engine, const char *kind, const char *id);
bool history_undo(Engine *engine, char *kind_out, char *id_out);
int cmd_undo(Engine *engine, char **tokens, int count, Output *out, char *err);

/* mutations.c: registration commands and race simulation. */
void split_segments(long long length, long long count, long long *parts);
bool is_curve(long long index, long long corners);
int cmd_car(Engine *engine, char **tokens, int count, Output *out, char *err);
int cmd_track(Engine *engine, char **tokens, int count, Output *out, char *err);
int cmd_run(Engine *engine, char **tokens, int count, Output *out, char *err);

/* query.c: track scoped archive filtering and listing. */
int cmd_list(Engine *engine, char **tokens, int count, Output *out, char *err);

/* ranking.c: deterministic leaderboard ordering. */
int cmd_top(Engine *engine, char **tokens, int count, Output *out, char *err);

/* analytics.c: aggregate statistics and full state dump. */
long long stat_median(long long *values, int count);
int cmd_stats(Engine *engine, char **tokens, int count, Output *out, char *err);
int cmd_state(Engine *engine, char **tokens, int count, Output *out, char *err);

#endif
