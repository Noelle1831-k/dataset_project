#ifndef RACING_COMMON_H
#define RACING_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_CARS 128
#define MAX_HISTORY 50
#define MAX_ARGS 8
#define MAX_TOKEN 64
#define MAX_NAME 31
#define MAX_LINE 1024

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_COMPLETE,
    ST_DUPLICATE,
    ST_NO_HISTORY,
    ST_STATE,
    ST_UNKNOWN
} StatusCode;

typedef enum {
    MODE_PACE = 0,
    MODE_ATTACK = 1,
    MODE_CONSERVE = 2
} DriveMode;

typedef enum {
    CAR_ACTIVE = 0,
    CAR_FINISHED = 1
} CarStatus;

typedef struct {
    int64_t track;
    int64_t laps;
    int64_t surface;
} RaceConfig;

typedef struct {
    char cid[MAX_NAME + 1];
    char team[MAX_NAME + 1];
    int64_t speed;
    int64_t grip;
    int64_t boost;
    int mode;
    int64_t aggression;
    int64_t dist;
    int64_t lap;
    int64_t energy;
    int64_t score;
    int status;
    int64_t finish_pos;
} Car;

typedef struct {
    RaceConfig config;
    Car cars[MAX_CARS];
    int count;
    int64_t tick;
    char finish_order[MAX_CARS][MAX_NAME + 1];
    int finish_count;
} RaceState;

typedef struct {
    char command[MAX_TOKEN];
    int pair_count;
    char keys[MAX_ARGS][MAX_TOKEN];
    char values[MAX_ARGS][MAX_TOKEN];
} LexLine;

typedef struct {
    RaceState states[MAX_HISTORY];
    int count;
    int limit;
} Journal;

typedef struct {
    int64_t count;
    int64_t mean_score;
    int64_t median_score;
    int64_t p90_score;
    int64_t mean_distance;
} MetricSummary;

const char *status_code(StatusCode status);

StatusCode lex_parse(const char *raw, LexLine *out);
StatusCode lex_check_keys(const LexLine *line, const char *const *allowed, int allowed_count);
bool lex_has(const LexLine *line, const char *key);
StatusCode lex_get_name(const LexLine *line, const char *key, bool required,
                        char *out, size_t capacity);
StatusCode lex_get_int(const LexLine *line, const char *key, int64_t low, int64_t high,
                       bool required, int64_t *out);
StatusCode lex_get_choice(const LexLine *line, const char *key,
                          const char *const *choices, bool required,
                          char *out, size_t capacity);

void dom_init_state(RaceState *state, int64_t track, int64_t laps, int64_t surface);
int64_t dom_total_distance(const RaceConfig *config);
const char *dom_mode_name(int mode);
int64_t dom_mode_cost(int mode);
int64_t dom_mode_multiplier(int mode);
int dom_mode_from_text(const char *text);
bool dom_valid_fields(int64_t speed, int64_t grip, int64_t boost, int64_t aggression);
void dom_make_car(Car *car, const char *cid, const char *team, int64_t speed, int64_t grip,
                  int64_t boost, int mode, int64_t aggression);
int64_t dom_tick_delta(const Car *car, const RaceConfig *config);
int64_t dom_obstacle_loss(const Car *car);
int64_t dom_finish_bonus(int64_t position);

Car *reg_find(RaceState *state, const char *cid);
bool reg_has(RaceState *state, const char *cid);
StatusCode reg_add(RaceState *state, const Car *car);
int reg_count(const RaceState *state);
int reg_active_count(const RaceState *state);
int reg_finished_count(const RaceState *state);
int64_t reg_total_score(const RaceState *state);
int reg_team_count(const RaceState *state, const char *team);

StatusCode ops_apply_strategy(Car *car, int mode, int64_t aggression);
void ops_run_steps(RaceState *state, int64_t count);

void jrn_init(Journal *journal);
void jrn_push(Journal *journal, const RaceState *state);
StatusCode jrn_undo(Journal *journal, int steps, RaceState *out);
void jrn_clear(Journal *journal);
void jrn_pop(Journal *journal);
int jrn_depth(const Journal *journal);

int srch_select(const RaceState *state, const char *team, int64_t min_score, int *indices);
void srch_sort(const RaceState *state, int *indices, int count, int sort_mode);
int srch_rank(const RaceState *state, const char *team, int64_t min_score,
              int sort_mode, int top, int *indices);
int64_t srch_distance_span(const RaceState *state, const int *indices, int count);

void met_evaluate(const RaceState *state, const int *indices, int count, MetricSummary *out);
void met_print_car(const Car *car);
void met_print_rank(int rank, const Car *car);
void met_print_metric(const MetricSummary *summary);

#endif
