#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARS 32
#define MAX_HISTORY 128
#define MAX_NAME 16
#define MAX_TOKENS 8

typedef struct {
    int cid;
    char name[MAX_NAME + 1];
    int speed;
    int handling;
    int nitro;
    int fuel;
    int pos;
    int heat;
    int busted;
    int finished;
    int order;
} Car;

typedef struct {
    int initialized;
    int track_len;
    int start_fuel;
    int heat_limit;
    int tick;
    int actions;
    int nitro_used;
    int finish_counter;
    int car_count;
    Car cars[MAX_CARS];
} Snapshot;

typedef struct {
    int initialized;
    int track_len;
    int start_fuel;
    int heat_limit;
    int tick;
    int actions;
    int nitro_used;
    int finish_counter;
    int car_count;
    Car cars[MAX_CARS];
} Race;

typedef struct {
    Snapshot stack[MAX_HISTORY];
    int depth;
} History;

int tokenize(char *line, char **parts, int max_parts);
int parse_int(const char *text, int lo, int hi, int *out);
int parse_name(const char *text);
int parse_flag(const char *text, int *out);
int parse_status(const char *text, char *out);

void car_init(Car *car, int cid, const char *name, int speed, int handling,
    int nitro, int fuel);
void car_copy(Car *dst, const Car *src);
const char *car_status(const Car *car);
void race_reset(Race *race, int track_len, int fuel, int heat_limit);
void race_snapshot(const Race *race, Snapshot *snap);
void race_restore(Race *race, const Snapshot *snap);
int race_find(const Race *race, int cid);
int race_add(Race *race, const Car *car);
int race_full(const Race *race);

const char *handle_init(Race *race, char **parts, int count);
const char *handle_add(Race *race, char **parts, int count);
const char *handle_move(Race *race, char **parts, int count);

void history_init(History *hist);
void history_clear(History *hist);
void history_record(History *hist, const Race *race);
void history_discard(History *hist);
int history_undo(History *hist, Race *race, int count);
const char *handle_undo(Race *race, History *hist, char **parts, int count);

const char *handle_rank(Race *race, char **parts, int count);
const char *handle_query(Race *race, char **parts, int count);

int score_of(const Car *car);
int median_of(int *values, int count);
const char *handle_stats(Race *race, char **parts, int count);
const char *handle_eval(Race *race, char **parts, int count);

const char *dispatch(Race *race, History *hist, char **parts, int count);

#endif
