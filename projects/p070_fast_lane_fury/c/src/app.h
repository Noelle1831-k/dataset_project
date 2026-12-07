#ifndef APP_H
#define APP_H

#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARS 200
#define MAX_RESULTS 5000
#define MAX_DEPTH 64
#define MAX_LIMIT 100
#define DEFAULT_LIMIT 10
#define HASH_MOD 1000003
#define ID_LIMIT 16
#define NAME_LIMIT 20
#define TRACK_LIMIT 12
#define TOKEN_MAX 64
#define TOKEN_MAX_COUNT 8

typedef struct {
    char id[ID_LIMIT + 1];
    char name[NAME_LIMIT + 1];
    int speed;
    int grip;
    int reliability;
} Car;

typedef struct {
    char track[TRACK_LIMIT + 1];
    char car[ID_LIMIT + 1];
    int ms;
    int seq;
} RaceResult;

typedef struct {
    Car cars[MAX_CARS];
    int car_count;
    RaceResult results[MAX_RESULTS];
    int result_count;
    int seq;
} State;

typedef struct {
    int laps;
    int length_m;
    int turns;
    int surface_bp;
} TrackProfile;

typedef struct {
    int cars;
    int races;
    bool has_time;
    int best;
    int worst;
    int mean;
    int median;
} Stats;

typedef struct {
    State *items[MAX_DEPTH];
    int count;
} History;

int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
bool is_ascii_alnum(char ch);
bool parse_int(const char *text, long long *out);
bool parse_range(const char *text, int low, int high, int *out);
bool valid_token(const char *text, int limit);
bool parse_track(const char *text, char *out);

void copy_text(char *dst, size_t cap, const char *src);
unsigned int fold_code(const char *text);
void state_init(State *state);
Car *find_car(State *state, const char *cid);
int car_index(State *state, const char *cid);
void clone_state(State *dst, const State *src);
TrackProfile track_profile(const char *code);

bool field_bounds(const char *field, int *low, int *high);
const char *add_car(State *state, const char *cid, const char *name,
                    int speed, int grip, int rel);
const char *update_car(State *state, const char *cid, const char *field, int value);
const char *delete_car(State *state, const char *cid);
int race_time(const char *track, const Car *car);
bool record_race(State *state, const char *track, const Car *car, int *total);

void history_init(History *history);
void push_snapshot(History *history, const State *state);
bool rollback_state(History *history, State *state);
int history_depth(const History *history);

int list_cars(const State *state, int min_speed, Car *out, int max_out);
int cars_on_track(const State *state, const char *track,
                  char out[][ID_LIMIT + 1], int max_out);
bool fastest_for(const State *state, const char *track, const char *cid, RaceResult *out);

void sort_rows(RaceResult *rows, int count);
int rank_track(const State *state, const char *track, int limit,
               RaceResult *out, int max_out);
int clamp_limit(int value);

Stats compute_stats(const State *state);
int median_of(const int *ordered, int count);
void format_stats(const Stats *stats, char *out, size_t out_size);

#endif
