#ifndef RACING_DASH_COMMON_H
#define RACING_DASH_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define TRACK_LEN 10000
#define MAX_CARS 8
#define MAX_HISTORY 1024
#define MAX_ID 12
#define MAX_NAME 16
#define MAX_ARGS 16
#define MAX_KEY 16
#define MAX_VALUE 63
#define ENERGY_START 100

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef enum {
    CAR_ACTIVE = 0,
    CAR_FINISHED,
    CAR_RETIRED
} CarState;

typedef struct {
    bool initialized;
    char track[MAX_NAME + 1];
    int64_t laps;
    int64_t tick;
    int64_t finish_count;
} Race;

typedef struct {
    char car_id[MAX_ID + 1];
    char name[MAX_NAME + 1];
    int64_t power;
    int64_t grip;
    int64_t lane;
    bool gridded;
    int64_t dist;
    int64_t energy;
    CarState status;
    int64_t finish_tick;
    int64_t finish_seq;
} Car;

typedef struct {
    Car cars[MAX_CARS];
    int count;
} Registry;

typedef struct {
    Race race;
    Car cars[MAX_CARS];
    int car_count;
} Snapshot;

typedef struct {
    Snapshot history[MAX_HISTORY];
    int size;
} Journal;

typedef struct {
    Race race;
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    char command[24];
    char keys[MAX_ARGS][MAX_KEY + 1];
    char values[MAX_ARGS][MAX_VALUE + 1];
    int arg_count;
    char error[24];
    bool blank;
} ParsedLine;

void lex_decode(const char *line, ParsedLine *out);
const char *lex_arg(const ParsedLine *line, const char *key);
StatusCode lex_parse_int(const char *text, int64_t low, int64_t high,
                         int64_t *value);
int lex_valid_id(const char *text, char *out);
int lex_valid_name(const char *text, int low, int high, char *out);

Car dom_make_car(const char *car_id, const char *name, int64_t power,
                 int64_t grip);
int64_t dom_tick_gain(const Car *car, int64_t tick);
int64_t dom_energy_cost(const Car *car);
bool dom_apply_tick(Car *car, int64_t tick, int64_t race_laps);
const char *dom_attack_ready(const Car *attacker, const Car *target);
const char *dom_status_name(CarState status);

void reg_reset(Registry *reg);
int reg_add(Registry *reg, const Car *car);
Car *reg_find(Registry *reg, const char *car_id);
int reg_count(const Registry *reg);
int reg_gridded_count(const Registry *reg);
int reg_status_count(const Registry *reg, CarState status);
int reg_finished_count(const Registry *reg);
int reg_sorted_ids(const Registry *reg, int *indices, int capacity);
int reg_all(Registry *reg, Car **out, int capacity);
void reg_snapshot(const Registry *reg, Car *out, int *count);
void reg_restore(Registry *reg, const Car *records, int count);

void jrn_clear(Journal *journal);
void jrn_record(Journal *journal, const Race *race, const Registry *reg);
int jrn_size(const Journal *journal);
bool jrn_undo(Journal *journal, int64_t steps, Race *race, Registry *reg);

int64_t srch_laps_of(const Car *car);
int srch_filter(const Car **cars, int count, const char *status,
                int64_t min_energy, const Car **out, int capacity);
void srch_sort(const Car **cars, int count, const char *mode);
int srch_leaderboard(const Car **cars, int count, const char *status,
                     int64_t min_energy, const char *mode, const Car **out,
                     int top_k);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile90(const int64_t *values, int count);
void met_render_state(const Race *race, const Registry *reg, int history,
                      char *out, size_t capacity);
void met_render_row(int position, const Car *car, char *out, size_t capacity);
void met_render_standings(const Car **cars, int count, int top_k, char *out,
                          size_t capacity);
void met_render_stats(const Car **cars, int count, char *out, size_t capacity);

StatusCode ops_init(Engine *engine, const char *track, int64_t laps,
                    char *out, size_t capacity);
StatusCode ops_register(Engine *engine, const char *car_id, const char *name,
                        int64_t power, int64_t grip, char *out,
                        size_t capacity);
StatusCode ops_grid(Engine *engine, const char *car_id, int64_t lane,
                    char *out, size_t capacity);
StatusCode ops_step(Engine *engine, int64_t ticks, char *out, size_t capacity);
StatusCode ops_attack(Engine *engine, const char *attacker_id,
                      const char *target_id, char *out, size_t capacity);
StatusCode ops_undo(Engine *engine, int64_t steps, char *out, size_t capacity);

#endif
