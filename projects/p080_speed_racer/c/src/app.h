#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARS 48
#define MAX_RACES 300
#define MAX_UNDO 400
#define ID_LEN 32
#define MAX_TOKENS 8

typedef struct {
    char cid[ID_LEN];
    int hp;
    int mass;
    int grip;
    int mode;
    int tuned;
} Car;

typedef struct {
    int rid;
    char cid[ID_LEN];
    int track;
    int ticks;
    int laps;
    long long total;
} Race;

typedef struct {
    char name[ID_LEN];
    int initialized;
    int car_count;
    Car cars[MAX_CARS];
    int race_count;
    Race races[MAX_RACES];
    int weather;
    int overrides[4];
} State;

typedef struct {
    State **frames;
    int depth;
} History;

const char *mode_name(int index);
const char *track_name(int index);
const char *weather_name(int index);
int mode_index(const char *text);
int track_index(const char *text);
int weather_index(const char *text);
int parse_int(const char *text, long long *out);
int parse_bounded(const char *text, long long low, long long high, int *out);
int valid_id(const char *text);
int tokenize(char *line, char *tokens[], int max_tokens);
int text_is(const char *text, const char *upper);
void print_err(const char *code);

void state_reset(State *state, const char *name);
Car *state_find_car(State *state, const char *cid);
const Car *state_peek_car(const State *state, const char *cid);
int max_rid(const State *state);
int races_for(const State *state, const char *cid);

void history_init(History *hist);
void history_clear(History *hist);
void history_push(History *hist, const State *state);
int history_undo(History *hist, State *state);
int history_depth(const History *hist);

long long analytics_simulate(int hp, int mass, int grip, int mode, int tuned,
                             int track, int ticks, int laps, int weather);
long long analytics_score(long long total, int mass);
int analytics_weather_for(const State *state, int track);
const Race *analytics_best_race(const State *state, const char *cid);
long long analytics_best_score(const State *state);
void analytics_stats(const State *state, char *args[], int argc);

void mutation_add_car(State *state, History *hist, char *args[], int argc);
void mutation_tune(State *state, History *hist, char *args[], int argc);
void mutation_race(State *state, History *hist, char *args[], int argc);
void mutation_weather(State *state, History *hist, char *args[], int argc);

void query_command(const State *state, char *args[], int argc);
void ranking_report(const State *state);

void dispatch(State *state, History *hist, char *tokens[], int count, int *stop);

#endif
